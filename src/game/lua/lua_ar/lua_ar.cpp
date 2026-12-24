#include "game/story/event_mutators.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/lua/lua_ar/leaf_api_lua_ar.hpp"

#include <cstring>
#include <emmintrin.h>

#include "game/collision/collision_common.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"

namespace leaf {
namespace {
using namespace luascript;

struct TypeFields {
    std::uint8_t Unknown00[0xf8];
    game_stl::String Name;
    std::uint8_t Unknown118[0x28];
    game_stl::WString Display_Name;
};
static_assert(offsetof(TypeFields, Name) == 0xf8);
static_assert(offsetof(TypeFields, Display_Name) == 0x140);

struct PlayerFields {
    std::uint8_t Unknown00[0x68];
    void* Faction;
};
static_assert(offsetof(PlayerFields, Faction) == 0x68);

struct StoryEventFields {
    std::uint8_t Unknown00[0x2c0];
    game_stl::Vector<game_stl::WString> Dialog_Text;
};
static_assert(offsetof(StoryEventFields, Dialog_Text) == 0x2c0);

const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is_Argument(LuaVar* var, std::uintptr_t type) {
    return var != nullptr && Is_Kind_Of(var, type);
}

void* Faction(GameObjectClass* object) {
    auto* player = static_cast<PlayerFields*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), object->OwnerIndex));
    return player != nullptr ? player->Faction : nullptr;
}
const char* Object_Type_Name(GameObjectClass* object) {
    return static_cast<TypeFields*>(object->Type)->Name.c_str();
}

LuaVar* Retain_Argument(LuaTable* params, std::uint64_t index, std::uintptr_t type) {
    LuaVar* value = Param(params, index);
    if (!Is_Argument(value, type)) return nullptr;
    Add_Ref(value);
    return value;
}

void Release_If_Set(LuaVar* value) { if (value != nullptr) Release(value); }

// The original appends an ordinary MSVC wstring copy, using the game's
// allocation helper when the inline buffer cannot hold the text.
void Append_Dialog_Text(game_stl::Vector<game_stl::WString>* texts, const game_stl::WString* text) {
    if (texts == nullptr) return;
    game_stl::WString* destination = texts->Last;
    if (destination == texts->End) {
        static_cast<void*>(leaf::Insert_Wide_String_TC(texts, destination, text));
        return;
    }
    destination->Pointer = nullptr;
    destination->Size = 0;
    destination->Capacity = 0;
    const wchar_t* source = text->c_str();
    const std::uint64_t size = text->Size;
    if (size < 8) {
        std::memcpy(destination->Buffer, source, sizeof(destination->Buffer));
        destination->Size = size;
        destination->Capacity = 7;
    } else {
        const std::uint64_t requested = size | 7;
        const std::uint64_t capacity = requested > 0x7ffffffffffffffeULL ? 0x7ffffffffffffffeULL : requested;
        destination->Pointer = static_cast<wchar_t*>(Allocate_Count_Wchars_IY(destination, capacity + 1));
        foundation::Move_Bytes( destination->Pointer, source, size * 2 + 2);
        destination->Size = size;
        destination->Capacity = capacity;
    }
    ++texts->Last;
}
} // namespace

luascript::LuaTable* GameObjectWrapper_Build(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const std::uint64_t count = Param_Count(params);
    if (count - 1 > 1) {
        Script_Error(script, Text(0x14089ee90), count);
        return nullptr;
    }
    LuaVar* name = Retain_Argument(params, 0, luascript::type_info::kLuaString);
    LuaVar* type_wrapper = Retain_Argument(params, 0, luascript::type_info::kGameObjectTypeWrapper);
    LuaTable* result = [&]() -> LuaTable* {
        void* type = nullptr;
        if (type_wrapper != nullptr) {
            type = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(type_wrapper));
        } else if (name != nullptr) {
            auto* string = static_cast<LuaString*>(name);
            type = Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(), reinterpret_cast<const std::string*>(&string->Value));
            if (type == nullptr) {
                Script_Error(script, Text(0x14089eee8), string->Value.c_str());
                return nullptr;
            }
        } else {
            Script_Error(script, Text(0x14089ef30));
            return nullptr;
        }
        void* build_location = self->Object->Get_Interface(0x29);
        if (build_location == nullptr) {
            Script_Error(script, Text(0x14089ef90), Object_Type_Name(self->Object));
            return nullptr;
        }
        // Both helpers inspect the object passed in rdx, not the interface
        // in rcx. The first call retains rdx from the interface query.
        if (statics::Field_Of_Field_Or_Null<0x150, 8>(build_location, reinterpret_cast<const std::uint8_t*>(self->Object)) != nullptr ||
            statics::Field_Of_Field_Or_Null<0x150, 0x10>(build_location, reinterpret_cast<const std::uint8_t*>(self->Object)) != nullptr) {
            Script_Error(script, Text(0x14089efe0), Object_Type_Name(self->Object));
            return nullptr;
        }
        if (Param_Count(params) == 2) {
            LuaVar* check_rules = Retain_Argument(params, 1, luascript::type_info::kLuaBool);
            if (check_rules == nullptr) {
                Script_Error(script, Text(0x14089f030));
                return nullptr;
            }
            if (static_cast<LuaBool*>(check_rules)->Value) {
                bool available = false;
                const auto options = static_cast<std::int32_t>(Production_Option_Count_BW(self->Object->Type, Faction(self->Object)));
                for (std::int32_t i = 0; i < options; ++i) {
                    if (Production_Option_At_BW(self->Object->Type, Faction(self->Object), i) == type) {
                        available = true;
                        break;
                    }
                }
                const std::uint8_t allowed = static_cast<std::uint8_t>(leaf::Can_Issue_Build_Request_WC(build_location, self->Object));
                if ((static_cast<std::uint8_t>(available) & allowed) == 0) {
                    Script_Message(script, Text(0x14089f080), static_cast<TypeFields*>(type)->Name.c_str(), Object_Type_Name(self->Object));
                    LuaTable* rejected = Return_Variable(self, New_Bool(false));
                    Release(check_rules);
                    return rejected;
                }
            }
            Release(check_rules);
        }
        if (!static_cast<bool>(leaf::Start_Tactical_Construction_ZY(build_location, self->Object, type, self->Object->OwnerIndex, false, false))) {
            Script_Error(script, Text(0x14089f0d0), static_cast<TypeFields*>(type)->Name.c_str(), Object_Type_Name(self->Object));
            return nullptr;
        }
        return Return_Variable(self, New_Bool(true));
    }();
    Release_If_Set(type_wrapper);
    Release_If_Set(name);
    return result;
}
REIMPL_REPLACE(0x1405739c0, leaf::GameObjectWrapper_Build);

luascript::LuaTable* StoryEventWrapper_Add_Dialog_Text(lua_ag::StoryEventWrapper* self, LuaScriptClass* script, LuaTable* params) {
    return reinterpret_cast<luascript::LuaTable*>(engine::story::Add_Dialog_Text(self,script,params));
}

REIMPL_REPLACE(0x14073df60, leaf::StoryEventWrapper_Add_Dialog_Text);

} // namespace leaf
