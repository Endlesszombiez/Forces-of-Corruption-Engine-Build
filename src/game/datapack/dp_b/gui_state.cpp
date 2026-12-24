#include "game/config/game_constants.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "core/hook.hpp"
#include <bit>
#include <new>
#include "game/foundation/memory.hpp"

namespace {
GUIDataPackClass* Allocate_GUI_Pack() {
    void* storage = foundation::Allocate(sizeof(GUIDataPackClass));
    return storage ? new (storage) GUIDataPackClass : nullptr;
}
float GUI_Time() {
    const std::uint32_t frame = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    const std::int32_t rate = *engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    // Native zero-extends EAX, converts RAX; rate uses signed CVTDQ2PS.
    return static_cast<float>(static_cast<std::uint64_t>(frame)) / static_cast<float>(rate);
}
}
namespace game {
// Original name unknown. Invalid nonzero states still allocate a GUI pack.
void Set_Object_GUI_State(GameObjectClass* object, std::int32_t state) {
    auto* pack = object->GUIData;
    if (!pack && state != 0) object->GUIData = pack = Allocate_GUI_Pack();
    if (state < 1 || state > 7) { if (pack) pack->Field_18 = 0; return; }
    // Preserve the second allocation attempt, and the native null dereference
    // if both original allocator calls fail.
    if (!pack) object->GUIData = pack = Allocate_GUI_Pack();
    pack->Field_18 = state == 2 ? 1 : state;
    if (state <= 3) {
        pack = object->GUIData;
        const float scale = *engine::config::Game_Constants_Field<float,0x11fc>();
        if (pack) { pack->Field_0C = scale; pack = object->GUIData; }
        const auto value = *engine::config::Game_Constants_Offset<std::int32_t>(state == 3 ? 0x1204 : 0x1200);
        if (pack) { pack->Field_10 = value; pack = object->GUIData; }
        const float time = GUI_Time();
        if (pack) {
            pack->Field_14 = std::bit_cast<std::int32_t>(time);
            if (auto* current = object->GUIData) current->Field_2C = state == 1 ? 1 : 3;
        }
    } else if (state == 4) {
        const float time = GUI_Time();
        pack = object->GUIData;
        if (pack) {
            pack->Field_14 = std::bit_cast<std::int32_t>(time);
            pack = object->GUIData;
            if (pack) {
                pack->Field_20 = *engine::config::Game_Constants_Field<std::int32_t,0x1210>();
                pack->Field_24 = *engine::config::Game_Constants_Field<std::int32_t,0x1214>();
                pack->Field_28 = *engine::config::Game_Constants_Field<std::int32_t,0x1218>();
            }
        }
    } else if (state == 5 || state == 6) {
        auto bits = *engine::config::Game_Constants_Field<std::uint32_t,0x121c>();
        if (state == 6) bits ^= 0x80000000u;
        if (auto* current = object->GUIData) current->Field_0C = std::bit_cast<float>(bits);
    } else {
        pack = object->GUIData;
        const auto value = *engine::config::Game_Constants_Field<std::int32_t,0x1224>();
        if (pack) { pack->Field_10 = value; pack = object->GUIData; }
        const float time = GUI_Time();
        if (pack) pack->Field_14 = std::bit_cast<std::int32_t>(time);
    }
}
REIMPL_REPLACE(0x140392ba0, Set_Object_GUI_State);
}
