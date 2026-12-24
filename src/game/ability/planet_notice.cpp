#include "game/ability/planet_notice.hpp"
#include "game/ability/callbacks.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include <string_view>

namespace engine::abilities {
namespace {
struct Planet_Type { std::uint8_t pad[0x140]; game_stl::WString Name; };
struct Player { std::uint8_t pad[0x68]; void* Faction; };
static_assert(offsetof(Planet_Type, Name) == 0x140);
static_assert(offsetof(Player, Faction) == 0x68);

std::string_view Notice_Key(Planet_Notice kind) {
    switch (kind) {
        case Planet_Notice::Remove_Corruption: return "TEXT_REMOVE_CORRUPTION_BEGIN";
        case Planet_Notice::Corruption: return "TEXT_CORRUPTION_BEGIN";
        case Planet_Notice::Credit_Siphon: return "TEXT_SIPHON_BEGIN";
    }
    return {};
}
}

bool Notify_Planet_Order(Planet_Notice kind, std::int32_t issuer, void* target) {
    const auto notify = Callbacks().Notification;
    auto* registry = ::players::Primary_Field<void>();
    auto* local = static_cast<Player*>(leaf::Current_Pointer(registry));
    if (!notify || !local || !local->Faction || issuer < 0 ||
        issuer != leaf::Current_Pointer_Field_4C(registry)) return false;

    auto* planet = static_cast<GameObjectClass*>(target);
    if (!planet || !planet->Type || planet->OwnerIndex < 0) return false;
    const auto& name = static_cast<Planet_Type*>(planet->Type)->Name;
    auto* owner = static_cast<Player*>(::collision::Find_Owner_By_Index(registry, planet->OwnerIndex));
    if (!name.Size || !owner || !owner->Faction) return false;
    auto* color = leaf::Select_Field_By_Current(owner->Faction, 0);
    const auto key = Notice_Key(kind);
    if (!color || key.empty()) return false;

    struct Strings {
        game_stl::String key{};
        game_stl::WString localized{}, formatted{};
        ~Strings() { game_stl::Tidy(&formatted); game_stl::Tidy(&localized); game_stl::Tidy(&key); }
    } text;
    text.localized.Capacity = text.formatted.Capacity = 7;
    game_stl::Construct_Empty(&text.key);
    leaf::Assign_String_TA(&text.key, key.data(), key.size());
    if (!leaf::Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(), &text.key, &text.localized, 0)
        || !text.localized.Size) return false;
    if (!leaf::Format_Wide_String_TZ(&text.formatted, text.localized.c_str(), name.c_str())
        || !text.formatted.Size) return false;
    notify(&text.formatted, color, "i_information00.tga",
           reinterpret_cast<void*>(&leaf::Focus_And_Select_Campaign_Object_ABA), target);
    return true;
}
}
