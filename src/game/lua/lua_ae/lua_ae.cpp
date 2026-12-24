#include "game/camera/motion_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/ui/modal_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
// Function_Call (virtual slot 10) of the Lua script command classes (group
// lua_ae). Each command object is a LuaUserVar for one script-global function.
// rcx = the command object, rdx = the running script, r8 = the parameter
// table; the result is a table or nullptr.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/lua/lua_ae/leaf_api_lua_ae.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"

namespace leaf {
namespace {

namespace ls = luascript;

// The screen and camera object at 0x140a28c10 (rcx of the camera routines).

// The game mode manager at 0x140b15418 (polymorphic; read through its vtable).

// Virtual call on the manager. byte_offset is the slot's offset in its
// vtable: 0xf0 = tactical check (bool), 0xe0 = game mode state (int),
// 0x100 = RTS scene (pointer), 0xc8 = set the new environment (int argument).
template <class R, class... A>
R Manager_Call(std::uintptr_t byte_offset, A... args) {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    void** vtable = *static_cast<void***>(manager);
    using Fn = R (*)(void*, A...);
    return reinterpret_cast<Fn>(vtable[byte_offset / 8])(manager, args...);
}

// True in a tactical game (manager slot 0xf0).
bool Manager_Tactical() { return Manager_Call<bool>(0xf0); }

// The parameter handling shared by the number arguments. AddRef the
// parameter, test its type, keep a second reference on a match, then release
// the first one. Returns the kept reference, or nullptr (no reference is
// held in that case). The original tests the pointer before the type.
ls::LuaVar* Hold_Typed_Param(ls::LuaVar* value, std::uintptr_t type_info) {
    if (!value) return nullptr;
    ls::Add_Ref(value);
    return engine::lua::With_Reference(value,[&]()->ls::LuaVar* {
        if (!ls::Is_Kind_Of(value,type_info)) return nullptr;
        ls::Add_Ref(value); return value;
    });
}

double Number_Of(ls::LuaVar* value) { return static_cast<ls::LuaNumber*>(value)->Value; }

// The second number argument of the camera routines, after the first one is
// held in `holder` (the original's rbx). Its candidate gets an AddRef before
// the type test and a Release after it. A match that is a different object
// from `holder` releases `holder` and takes its own reference; the same
// object keeps the reference `holder` already has. A non-match releases
// `holder`. Returns the reference now held (nullptr when none).
ls::LuaVar* Hold_Second_Number(ls::LuaTable* params, ls::LuaVar*& holder) {
    ls::LuaVar* candidate = ls::Param(params, 1);
    if (candidate) ls::Add_Ref(candidate);
    return engine::lua::With_Reference(candidate,[&]()->ls::LuaVar* {
        auto* matched = candidate && ls::Is_Kind_Of(candidate,ls::type_info::kLuaNumber) ? candidate : nullptr;
        if (matched != holder) {
            if (holder) ls::Release(holder);
            holder=matched;
            if (holder) ls::Add_Ref(holder);
        }
        return holder;
    });
}

}  // namespace

// ---- LuaStringCompare (0x140255690) ----------------------------------------
// True when the two string parameters are equal (case-insensitive compare,
// 0x140775fec). Fewer than two parameters, or a non-string one, gives false.
ls::LuaTable* LuaStringCompare_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass*, ls::LuaTable* params) {
    bool equal = false;
    if (ls::Param_Count(params) >= 2) {
        ls::LuaVar* first = Hold_Typed_Param(ls::Param(params, 0), ls::type_info::kLuaString);
        ls::LuaVar* second = Hold_Typed_Param(ls::Param(params, 1), ls::type_info::kLuaString);
        if (first != nullptr && second != nullptr) {
            const auto result = foundation::Compare_Case_Insensitive(static_cast<ls::LuaString*>(first)->Value.c_str(),
                                                           static_cast<ls::LuaString*>(second)->Value.c_str());
            equal = result == 0;
        }
        if (second != nullptr) {
            ls::Release(second);
        }
        if (first != nullptr) {
            ls::Release(first);
        }
    }
    return ls::Return_Variable(self, ls::New_Bool(equal));
}

// ---- LuaCinematicZoom (0x1405412e0) ----------------------------------------
// Story mode only (the cinematic manager state at 0x140b27d8c is 4). Passes
// the two float parameters to the zoom routine 0x14049abe0 with the global
// 0x140b27a10.
ls::LuaTable* LuaCinematicZoom_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (ls::Param_Count(params) < 2) {
        leaf::Script_Error_VR(script, "LuaCinematicZoom -- Expected float param 1 time, float param 2 delta");
        return nullptr;
    }
    if (*engine::camera::Motion_Field<std::int32_t,0x37c>() != 4) {
        leaf::Script_Error_VR(script, "LuaCinematicZoom -- This command only when the cinematic manager is in story mode");
        return nullptr;
    }
    ls::LuaVar* first = Hold_Typed_Param(ls::Param(params, 0), ls::type_info::kLuaNumber);
    if (first == nullptr) {
        leaf::Script_Error_VR(script, "LuaCinematicZoom -- Invalid parameter 1, expected a float");
        return nullptr;
    }
    return engine::lua::With_Reference(first,[&]()->ls::LuaTable* {
    const float first_value = static_cast<float>(Number_Of(first));
    ls::LuaVar* second = Hold_Second_Number(params, first);
    if (second == nullptr) {
        leaf::Script_Error_VR(script, "LuaCinematicZoom -- Invalid parameter 2, expected a float");
        return nullptr;
    }
    const float second_value = static_cast<float>(Number_Of(second));
    leaf::Reset_Motion_Transition_SS(engine::camera::Motion_Field<void,0x0>(), first_value, second_value);
    return nullptr;
    });
}

// ---- LuaZoomCamera (0x140545eb0) -------------------------------------------
// Zooms the screen by the first float (default 0.5); the flag passed with it
// is true when the second float is above zero.
ls::LuaTable* LuaZoomCamera_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Manager_Tactical()) {
        leaf::Script_Error_VR(script, "LuaZoomCamera -- Command only valid in a tactical game."); return nullptr;
    }
    if (ls::Param_Count(params) < 2) {
        leaf::Script_Error_VR(script, "LuaZoomCamera -- Expected float parameter 1, float parameter 2"); return nullptr;
    }
    ls::LuaVar* holder=nullptr;
    return engine::lua::With_Reference(holder,[&]()->ls::LuaTable* {
        float zoom=0.5f;
        holder=Hold_Typed_Param(ls::Param(params,0),ls::type_info::kLuaNumber);
        if (holder) zoom=static_cast<float>(Number_Of(holder));
        else leaf::Script_Error_VR(script, "LuaZoomCamera -- Invalid parameter 1, expected a float");
        auto* second=Hold_Second_Number(params,holder);
        if (!second) leaf::Script_Error_VR(script, "LuaZoomCamera -- Invalid parameter 2, expected a float");
        leaf::Zoom_Tactical_Camera_ML(engine::ui::Modal_State(),zoom,static_cast<std::uint8_t>(second && Number_Of(second)>0.0));
        return nullptr;
    });
}

// ---- LuaSetCinematicEnvironment (0x1405441a0) ------------------------------
// Sets the RTS scene's environment flag from a bool parameter (0x1402769a0).
ls::LuaTable* LuaSetCinematicEnvironment_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (*engine::modes::Manager_Field<void*,0x38>() == nullptr) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897af8));
        return nullptr;
    }
    if (!Manager_Tactical()) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897b30));
        return nullptr;
    }
    void* scene = Manager_Call<void*>(0x100);
    if (scene == nullptr) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897b80));
        return nullptr;
    }
    if (ls::Param_Count(params) == 0) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897bd0));
        return nullptr;
    }
    ls::LuaVar* value = ls::Param(params, 0);
    if (value != nullptr && ls::Is_Kind_Of(value, ls::type_info::kLuaBool)) {
        ls::Add_Ref(value);
        leaf::Select_Cinematic_Lighting_UA(scene, static_cast<std::uint8_t>(static_cast<ls::LuaBool*>(value)->Value));
        ls::Release(value);
        return nullptr;
    }
    ls::Script_Error(script, reimpl::at<const char>(0x140897c10));
    return nullptr;
}

// ---- LuaSetNewEnvironment (0x1405448a0) ------------------------------------
// Sets the game mode's environment from an int parameter (the number, cut
// toward zero, through manager slot 0xc8).
ls::LuaTable* LuaSetNewEnvironment_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (*engine::modes::Manager_Field<void*,0x38>() == nullptr) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897d00));
        return nullptr;
    }
    if (!Manager_Tactical()) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897d30));
        return nullptr;
    }
    if (Manager_Call<void*>(0x100) == nullptr) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897d70));
        return nullptr;
    }
    if (ls::Param_Count(params) == 0) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897db8));
        return nullptr;
    }
    ls::LuaVar* value = Hold_Typed_Param(ls::Param(params, 0), ls::type_info::kLuaNumber);
    if (value != nullptr) {
        Manager_Call<void, std::int32_t>(0xc8, static_cast<std::int32_t>(Number_Of(value)));
        ls::Release(value);
        return nullptr;
    }
    ls::Script_Error(script, reimpl::at<const char>(0x140897df0));
    return nullptr;
}

// ---- LuaPromoteToSpaceCinematicLayer (0x1405433f0) -------------------------
// Land or space tactical game (manager state 1 or 2). Passes the object's
// position, with 20000 added to the height, to 0x1403abb80.
ls::LuaTable* LuaPromoteToSpaceCinematicLayer_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script,
                                                           ls::LuaTable* params) {
    if (!Manager_Tactical()) {
        leaf::Script_Error_VR(script, "LuaPromoteToSpaceCinematicLayer -- Command only valid in a tactical game.");
        return nullptr;
    }
    if (Manager_Call<std::int32_t>(0xe0) != 1 && Manager_Call<std::int32_t>(0xe0) != 2) {
        leaf::Script_Error_VR(script, "LuaPromoteToSpaceCinematicLayer -- Command only valid in a land or space tactical game.");
        return nullptr;
    }
    if (ls::Param_Count(params) == 0) {
        leaf::Script_Error_VR(script, "LuaPromoteToSpaceCinematicLayer -- Expected gameobject parameter 1");
        return nullptr;
    }
    ls::LuaVar* target = ls::Param(params, 0);
    if (target != nullptr && ls::Is_Kind_Of(target, ls::type_info::kGameObjectWrapper)) {
        ls::Add_Ref(target);
        return engine::lua::With_Reference(target,[&]()->ls::LuaTable* {
        GameObjectClass* object = static_cast<ls::GameObjectWrapper*>(target)->Object;
        if (object != nullptr) {
            float position[3];
            position[0] = object->PositionX;
            position[1] = object->PositionY;
            position[2] = object->PositionZ + 20000.0f;
            leaf::Move_Object_And_Children_XN(object, position);
        }
        return nullptr;
        });
    }
    leaf::Script_Error_VR(script, "LuaPromoteToSpaceCinematicLayer -- Invalid parameter 1, expected a game object");
    return nullptr;
}

}  // namespace leaf

REIMPL_REPLACE(0x140255690, leaf::LuaStringCompare_Function_Call);
REIMPL_REPLACE(0x1405412e0, leaf::LuaCinematicZoom_Function_Call);
REIMPL_REPLACE(0x140545eb0, leaf::LuaZoomCamera_Function_Call);
REIMPL_REPLACE(0x1405441a0, leaf::LuaSetCinematicEnvironment_Function_Call);
REIMPL_REPLACE(0x1405448a0, leaf::LuaSetNewEnvironment_Function_Call);
REIMPL_REPLACE(0x1405433f0, leaf::LuaPromoteToSpaceCinematicLayer_Function_Call);
