#include "game/simulation/random_state.hpp"
// Lua binding group lua_am. See REPORT.txt for the unrecovered assignments.
#include "game/lua/lua_am/leaf_api_lua_am.hpp"

#include "game/foundation/random_hash.hpp"

namespace leaf {
namespace {

using luascript::LuaNumber;
using luascript::LuaTable;
using luascript::LuaVar;

// The temporary untyped SmartPtr and the typed SmartPtr each take a reference.
LuaNumber* Retain_Number(LuaVar* var) {
    if (var == nullptr) return nullptr;
    luascript::Add_Ref(var);
    LuaNumber* number = nullptr;
    if (luascript::Is_Kind_Of(var, luascript::type_info::kLuaNumber)) {
        luascript::Add_Ref(var);
        number = static_cast<LuaNumber*>(var);
    }
    luascript::Release(var);
    return number;
}

// Allocate before reading bounds or advancing the random state. A null upper
// bound selects the .rdata constant 1.0f at 0x1407ffaf8.
LuaNumber* Draw_Float(LuaNumber* lower, LuaNumber* upper) {
    auto* number = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (number == nullptr) return nullptr;
    const float right = upper == nullptr ? 1.0f : static_cast<float>(upper->Value);
    const float left = lower == nullptr ? 0.0f : static_cast<float>(lower->Value);
    const float value = foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), left, right);
    number->RefCount = 0;
    engine::lua::Initialize_Number_Header(number);
    number->Value = static_cast<double>(value);
    return number;
}

LuaTable* Default_Float() {
    LuaNumber* number = Draw_Float(nullptr, nullptr);
    if (number == nullptr) return nullptr;
    LuaTable* table = luascript::Alloc_Lua_Table();
    luascript::Push(table, number);
    return table;
}

}  // namespace

luascript::LuaTable* LuaGameRandom_Get_Float(luascript::LuaUserVar* self,
                                          luascript::LuaScriptClass* script, LuaTable* params) {
    if (luascript::Param_Count(params) == 0) return Default_Float();

    LuaNumber* first = Retain_Number(luascript::Param(params, 0));
    if (first == nullptr) {
        luascript::Script_Error(script, reimpl::at<const char>(0x140898800));
        return Default_Float();
    }

    LuaTable* result;
    if (luascript::Param_Count(params) == 1) {
        result = luascript::Return_Variable(self, Draw_Float(nullptr, first));
    } else {
        LuaNumber* second = Retain_Number(luascript::Param(params, 1));
        if (second == nullptr) {
            luascript::Script_Error(script, reimpl::at<const char>(0x140898840));
            result = luascript::Return_Variable(self, Draw_Float(nullptr, first));
        } else {
            result = luascript::Return_Variable(self, Draw_Float(first, second));
            luascript::Release(second);
        }
    }
    luascript::Release(first);
    return result;
}

}  // namespace leaf

REIMPL_REPLACE(0x1405461b0, leaf::LuaGameRandom_Get_Float);
