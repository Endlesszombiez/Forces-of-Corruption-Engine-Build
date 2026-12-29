#include "game/audio/weather_audio.hpp"
#include "game/render/weather_system.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/modal_state.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
// Function_Call (virtual slot 10) of the Lua script command classes (group
// lua_ac). Each command object is a LuaUserVar for one script-global function.
// rcx = the command object, rdx = the running script, r8 = the parameter
// table; the result is a table or nullptr.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/io/verbose_log.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/lua/lua_ac/leaf_api_lua_ac.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"

namespace leaf {
namespace {

namespace ls = luascript;

// The screen and camera routines of this group act on the object at
// 0x140a28c10 (passed as rcx, the same in every one of them).

// The manager at 0x140b15418 is a polymorphic object: slot 0xe0 returns an
// int state, slot 0xf0 a bool (the same reads as leaf_bb and leaf_k).

// LuaExternalFunction: the command keeps two pointers after LuaUserVar. Their
// names are not known (the original name is unknown).
struct LuaExternalFunction : ls::LuaUserVar {
    std::uint8_t Unknown28[0x10];   // +0x28
    void* Target;                   // +0x38: first argument of 0x140243640
    void* Argument;                 // +0x40: third argument of 0x140243640
};
static_assert(offsetof(LuaExternalFunction, Target) == 0x38);
static_assert(offsetof(LuaExternalFunction, Argument) == 0x40);

// LuaScriptClass (opaque in lua_script.hpp): the two fields these methods use.
struct ScriptFields {
    std::uint8_t Unknown00[0x60];
    std::int32_t Thread_ID;         // +0x60: read by LuaGetThreadID
    std::uint8_t Unknown64[0x121 - 0x64];
    std::uint8_t Flag_121;          // +0x121: set by LuaScriptExit (the byte
                                    // Script_Error sets, see lua_script.hpp)
};
static_assert(offsetof(ScriptFields, Thread_ID) == 0x60);
static_assert(offsetof(ScriptFields, Flag_121) == 0x121);

// The manager at 0x140b15418 viewed as a struct: the int at +0x10 (its name
// is unknown; LuaGetTime scales it into seconds).
struct ManagerFields {
    std::uint8_t Unknown00[0x10];
    std::int32_t Field_10;          // +0x10
};
static_assert(offsetof(ManagerFields, Field_10) == 0x10);

// Virtual slot 0xe0 of the manager (int state).
std::int32_t Manager_State() {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    using State_Fn = std::int32_t (*)(void*);
    void** vtable = *static_cast<void***>(manager);
    return reinterpret_cast<State_Fn>(vtable[0xe0 / 8])(manager);
}

// Virtual slot 0xf0 of the manager (bool, returned in al).
bool Manager_Enabled() {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    using Enabled_Fn = bool (*)(void*);
    void** vtable = *static_cast<void***>(manager);
    return reinterpret_cast<Enabled_Fn>(vtable[0xf0 / 8])(manager);
}

// The parameter handling shared by the number arguments below. AddRef the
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

// A number argument (LuaNumber). Parameter count < 1: error, nullptr. A
// number: on_value(value). Anything else: error, then on_default().
const char* Number_Error(const char* text){return text;}
const char* Number_Error(std::uintptr_t address){return reimpl::at<const char>(address);}
template <class CountError,class TypeError,class OnValue, class OnDefault>
ls::LuaTable* Number_Argument(ls::LuaScriptClass* script, ls::LuaTable* params, CountError count_error,
                              TypeError type_error, OnValue on_value, OnDefault on_default) {
    if (ls::Param_Count(params) < 1) {
        leaf::Script_Error_VR(script, Number_Error(count_error));
        return nullptr;
    }
    ls::LuaVar* holder = Hold_Typed_Param(ls::Param(params, 0), ls::type_info::kLuaNumber);
    if (holder != nullptr) {
        engine::lua::With_Reference(holder,[&]{on_value(static_cast<ls::LuaNumber*>(holder)->Value);});
    } else {
        leaf::Script_Error_VR(script, Number_Error(type_error));
        on_default();
    }
    return nullptr;
}

// A bool argument (LuaBool) with a single error path for both the missing
// and the wrong-typed parameter. The callee runs between AddRef and Release.
const char* Bool_Error_Text(std::uintptr_t address) {return reimpl::at<const char>(address);}
const char* Bool_Error_Text(const char* text) {return text;}
template <class Text,class Apply>
ls::LuaTable* Bool_Argument(ls::LuaScriptClass* script, ls::LuaTable* params, Text count_error,
                            Text type_error, Apply apply) {
    if (ls::Param_Count(params) < 1) {
        leaf::Script_Error_VR(script, Bool_Error_Text(count_error));
        return nullptr;
    }
    ls::LuaVar* value = ls::Param(params, 0);
    if (value == nullptr || !ls::Is_Kind_Of(value, ls::type_info::kLuaBool)) {
        leaf::Script_Error_VR(script, Bool_Error_Text(type_error));
        return nullptr;
    }
    ls::Add_Ref(value);
    return engine::lua::With_Reference(value,[&]()->ls::LuaTable* {
        apply(static_cast<ls::LuaBool*>(value)->Value);
        return nullptr;
    });
}

}  // namespace

// ---- LuaDebugPrint (0x140255500) -------------------------------------------
// Prints a string parameter. Reads the first parameter without a count check
// (as the original does). Debug_Printf is empty in the retail build.
ls::LuaTable* LuaDebugPrint_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass*, ls::LuaTable* params) {
    ls::LuaVar* value = ls::Param(params, 0);
    if (value == nullptr || !ls::Is_Kind_Of(value, ls::type_info::kLuaString)) {
        return nullptr;
    }
    // The script supplied plain text, never a printf format.
    if (engine::verbose::Enabled())
        engine::verbose::Debug_Event("LuaDebugPrint", __LINE__, static_cast<ls::LuaString*>(value)->Value.c_str());
    return nullptr;
}

// ---- LuaGetThreadID (0x140255560) ------------------------------------------
// The script's thread id as a number.
ls::LuaTable* LuaGetThreadID_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass* script, ls::LuaTable*) {
    const auto* fields = reinterpret_cast<const ScriptFields*>(script);
    const double id = static_cast<double>(static_cast<float>(fields->Thread_ID));  // cvtdq2ps, cvtps2pd
    return ls::Return_Variable(self, ls::New_Number(id));
}

// ---- LuaScriptExit (0x140255610) -------------------------------------------
// Sets the script's flag byte at +0x121 and returns nothing.
ls::LuaTable* LuaScriptExit_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable*) {
    reinterpret_cast<ScriptFields*>(script)->Flag_121 = 1;
    return nullptr;
}

// ---- LuaScriptMessage (0x140255620) ----------------------------------------
// Passes a string parameter to the script's message routine 0x140248420.
ls::LuaTable* LuaScriptMessage_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!params || !ls::Param_Count(params)) return nullptr;
    ls::LuaVar* value = ls::Param(params, 0);
    if (value == nullptr || !ls::Is_Kind_Of(value, ls::type_info::kLuaString)) {
        return nullptr;
    }
    leaf::Log_Lua_Message_UP(script, "%s", static_cast<ls::LuaString*>(value)->Value.c_str());
    return nullptr;
}

// ---- LuaExternalFunction (0x1402593c0) -------------------------------------
// Calls 0x140243640 with the command's two pointers, the parameter table and
// a false flag (fifth argument). The routine returns a slot holding a
// LuaVar*; its result is returned as a table holding that variable, and the
// out slot is released last.
ls::LuaTable* LuaExternalFunction_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass*, ls::LuaTable* params) {
    auto* command = static_cast<LuaExternalFunction*>(self);
    if (command->Target == nullptr || command->Argument == nullptr) {
        return nullptr;
    }
    ls::LuaVar* out = nullptr;
    ls::LuaVar** slot = reinterpret_cast<ls::LuaVar**>(leaf::Invoke_Script_Callback_YQ(command->Target, reinterpret_cast<void**>(&out), command->Argument, params, false));
    ls::LuaTable* table = nullptr;
    if (slot != nullptr && *slot != nullptr) {
        table = ls::Return_Variable(self, *slot);
    }
    if (out != nullptr) {
        ls::Release(out);
    }
    return table;
}

// ---- LuaAllowLocalizedSFX (0x140541080) ------------------------------------
// Only when the manager reports enabled (slot 0xf0): stores the bool argument
// at 0x140b27ee0 and the dword 3 at 0x140b27ee4.
ls::LuaTable* LuaAllowLocalizedSFX_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Manager_Enabled()) {
        ls::Script_Error(script, reimpl::at<const char>(0x140897850));
        return nullptr;
    }
    return Bool_Argument(script, params, 0x140897898, 0x1408978d0, [](bool value) {
        *audio::Primary_Sound_Manager_Field<std::uint8_t,0x80>() = static_cast<std::uint8_t>(value);
        *audio::Primary_Sound_Manager_Field<std::int32_t,0x84>() = 3;
    });
}

// ---- LuaEnableFog (0x140541f10) --------------------------------------------
ls::LuaTable* LuaEnableFog_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Manager_Enabled()) {
        leaf::Script_Error_VR(script, "LuaEnableFog -- Command only valid in a land tactical game.");
        return nullptr;
    }
    return Bool_Argument(script, params, "LuaEnableFog -- Expected bool parameter 1", "LuaEnableFog -- invalid type for parameter 1.  Expected bool.", [](bool value) {
        leaf::Set_Animated_Lighting_UC(engine::ui::Modal_State(), value, 0, 0);
    });
}

// ---- LuaFadeScreenIn (0x140542080) -----------------------------------------
ls::LuaTable* LuaFadeScreenIn_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    return Number_Argument(
        script, params, "LuaFadeScreenIn -- Expected float parameter 1", "LuaFadeScreenIn -- Invalid parameter 1, expected a float",
        [](double value) { leaf::Enable_Pair_And_Set(engine::ui::Modal_State(), static_cast<float>(value)); },
        [] { leaf::Enable_Pair_And_Set(engine::ui::Modal_State(), 0.5f); });
}

// ---- LuaFadeScreenOut (0x140542180) ----------------------------------------
ls::LuaTable* LuaFadeScreenOut_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    return Number_Argument(
        script, params, "LuaFadeScreenOut -- Expected float parameter 1", "LuaFadeScreenOut -- Invalid parameter 1, expected a float",
        [](double value) { leaf::Start_Fade_RG(engine::ui::Modal_State(), static_cast<float>(value)); },
        [] { leaf::Start_Fade_RG(engine::ui::Modal_State(), 0.5f); });
}

// ---- LuaFindObjectType (0x140542280) ---------------------------------------
// Looks up the name (a string parameter) in the registry at 0x140b2f020 and
// returns the object type found for that record.
ls::LuaTable* LuaFindObjectType_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (ls::Param_Count(params) < 1) {
        leaf::Script_Error_VR(script, "LuaFindObjectType -- Expected type name for parameter 1");
        return nullptr;
    }
    ls::LuaVar* value = ls::Param(params, 0);
    if (value == nullptr || !ls::Is_Kind_Of(value, ls::type_info::kLuaString)) {
        leaf::Script_Error_VR(script, "LuaFindObjectType -- Expected type name for parameter 1");
        return nullptr;
    }
    ls::Add_Ref(value);
    return engine::lua::With_Reference(value,[&]()->ls::LuaTable* {
    auto* text = static_cast<ls::LuaString*>(value);
    ls::LuaTable* result = nullptr;
    void* record = leaf::Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),
                                                    reinterpret_cast<const std::string*>(&text->Value));
    if (record != nullptr) {
        ls::LuaVar* type = static_cast<ls::LuaVar*>(leaf::Create_Type_Wrapper_YD(record, script));
        result = ls::Return_Variable(self, type);
    }
    return result;
    });
}

// ---- LuaForceWeather (0x140542370) -----------------------------------------
// When the manager's state is 1, runs 0x140468500 on the global at 0x140b30b40.
ls::LuaTable* LuaForceWeather_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass*, ls::LuaTable*) {
    if (Manager_State() == 1) {
        leaf::Advance_Weather_Forward_ZS(static_cast<void*>(&engine::graphics::Weather_System()));
    }
    return nullptr;
}

// ---- LuaGetTime (0x1405428b0) ----------------------------------------------
// The manager's int at +0x10 (0 without a manager), times the float at
// 0x140b0a344 (a writable global, read at run time), as a number.
ls::LuaTable* LuaGetTime_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass*, ls::LuaTable*) {
    std::int32_t tick = 0;
    const auto* manager = *engine::modes::Manager_Field<ManagerFields*,0x38>();
    if (manager != nullptr) {
        tick = manager->Field_10;
    }
    const float seconds = static_cast<float>(tick) * *engine::simulation::Synchronizer_Field<float,0x24>();
    return ls::Return_Variable(self, ls::New_Number(static_cast<double>(seconds)));
}

// ---- LuaIsMultiplayerMode (0x140542d60) ------------------------------------
// True when the object at 0x140b153e0 has Kind 1, 2 or 4, or when the byte at
// 0x140b1574e is set.
ls::LuaTable* LuaIsMultiplayerMode_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass*, ls::LuaTable*) {
    const bool flag = leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) ||
                      *events::Scheduled_Field<std::uint8_t,0xbe>() != 0;
    return ls::Return_Variable(self, ls::New_Bool(flag));
}

// ---- LuaLetterBoxIn (0x140542e20) ------------------------------------------
ls::LuaTable* LuaLetterBoxIn_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    return Number_Argument(
        script, params, "LuaLetterBoxIn -- Expected float parameter 1", "LuaLetterBoxIn -- Invalid parameter 1, expected a float",
        [](double value) { leaf::Start_Modal_Transition_XL(engine::ui::Modal_State(), static_cast<float>(value)); },
        [] { leaf::Start_Modal_Transition_XL(engine::ui::Modal_State(), 0.5f); });
}

// ---- LuaLetterBoxOut (0x140542f60) -----------------------------------------
ls::LuaTable* LuaLetterBoxOut_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    return Number_Argument(
        script, params, "LuaLetterBoxOut -- Expected float parameter 1", "LuaLetterBoxOut -- Invalid parameter 1, expected a float",
        [](double value) { leaf::Timer_Apply_Pending_Scaled_Value(engine::ui::Modal_State(), static_cast<float>(value)); },
        [] { leaf::Timer_Apply_Pending_Scaled_Value(engine::ui::Modal_State(), 0.5f); });
}

// ---- LuaLockControls (0x140543060) -----------------------------------------
// Stores (number > 0) in the byte at 0x140a28c91. A wrong type stores 0 after
// the error report. A missing parameter returns without storing.
ls::LuaTable* LuaLockControls_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    return Number_Argument(
        script, params, "LuaLockControls -- Expected float parameter 1", "LuaLockControls -- Invalid parameter 1, expected a float",
        [](double value) { *engine::ui::Modal_Field<std::uint8_t,0x81>() = static_cast<std::uint8_t>(value > 0.0); },
        [] { *engine::ui::Modal_Field<std::uint8_t,0x81>() = 0; });
}

// ---- LuaPointCamera (0x1405432d0) ------------------------------------------
// The manager must be enabled (slot 0xf0). The first parameter is turned into
// a point by 0x1404990b0; a point still equal to the 0x5d5e0b6b marker in all
// three floats is reported, otherwise the first two floats go to 0x14044bac0.
ls::LuaTable* LuaPointCamera_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Manager_Enabled()) {
        leaf::Script_Error_VR(script, "LuaPointCamera -- Command only valid in a tactical game.");
        return nullptr;
    }
    if (ls::Param_Count(params) < 1) {
        leaf::Script_Error_VR(script, "LuaPointCamera -- Expected position parameter 1");
        return nullptr;
    }
    ls::LuaVar* value = ls::Param(params, 0);
    const float marker = 1.0e18f;  // bits 0x5d5e0b6b
    float xyz[3] = {marker, marker, marker};
    leaf::Resolve_Wrapper_Position_PU(value, xyz, nullptr);
    if (xyz[0] == marker && xyz[1] == marker && xyz[2] == marker) {
        leaf::Lua_Warning_WA(script, "LuaPointCamera -- Invalid position.");
        return nullptr;
    }
    float point[2] = {xyz[0], xyz[1]};
    leaf::Set_Active_Camera_Position_QX(nullptr, point, 0, 0);  // r8/r9 undefined at 0x1405433d0
    return nullptr;
}

// ---- LuaResumeHyperspaceIn (0x140543570) -----------------------------------
// When the manager's state is 2, clears the byte at 0x140b27d5f.
ls::LuaTable* LuaResumeHyperspaceIn_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass*, ls::LuaTable*) {
    if (Manager_State() == 2) {
        *engine::camera::Motion_Field<std::uint8_t,0x34f>() = 0;
    }
    return nullptr;
}

// ---- LuaStartCinematicCamera (0x140544a10) ---------------------------------
// With no parameter the flag is true. A parameter must be a bool.
ls::LuaTable* LuaStartCinematicCamera_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    bool flag = true;
    if (ls::Param_Count(params) != 0) {
        ls::LuaVar* value = ls::Param(params, 0);
        if (value == nullptr || !ls::Is_Kind_Of(value, ls::type_info::kLuaBool)) {
            leaf::Script_Error_VR(script, "LuaStartCinematicCamera -- invalid type for parameter 1.  Expected bool.");
            return nullptr;
        }
        ls::Add_Ref(value);
        flag = static_cast<ls::LuaBool*>(value)->Value;
        ls::Release(value);
    }
    leaf::Restore_Global_Camera_YF(engine::ui::Modal_State(), flag);
    return nullptr;
}

// ---- LuaSuspendAI (0x140544ec0) --------------------------------------------
ls::LuaTable* LuaSuspendAI_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    return Number_Argument(
        script, params, "LuaSuspendAI -- Expected float parameter 1", "LuaSuspendAI -- Invalid parameter 1, expected a float",
        [](double value) { leaf::Set_AI_Flag_TX(engine::ui::Modal_State(), value > 0.0); },
        [] { leaf::Set_AI_Flag_TX(engine::ui::Modal_State(), false); });
}

// ---- LuaTransitionToTacticalCamera (0x140545ca0) ---------------------------
ls::LuaTable* LuaTransitionToTacticalCamera_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script,
                                                          ls::LuaTable* params) {
    return Number_Argument(
        script, params, "LuaTransitionToTacticalCamera -- Expected float parameter 1", "LuaTransitionToTacticalCamera -- Invalid parameter 1, expected a float",
        [](double value) { leaf::Return_Global_Camera_SD(engine::ui::Modal_State(), static_cast<float>(value)); },
        [] { leaf::Return_Global_Camera_SD(engine::ui::Modal_State(), 1.0f); });
}

// ---- LuaWeatherAudioPause (0x140545da0) ------------------------------------
// The manager must be enabled. A bool parameter picks the routine on the
// global at 0x140b2b3b0: true runs 0x1402d7050, false runs 0x1402d28e0.
ls::LuaTable* LuaWeatherAudioPause_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Manager_Enabled()) {
        ls::Script_Error(script, reimpl::at<const char>(0x140898020));
        return nullptr;
    }
    if (ls::Param_Count(params) < 1) {
        ls::Script_Error(script, reimpl::at<const char>(0x140898068));
        return nullptr;
    }
    ls::LuaVar* value = ls::Param(params, 0);
    if (value == nullptr || !ls::Is_Kind_Of(value, ls::type_info::kLuaBool)) {
        ls::Script_Error(script, reimpl::at<const char>(0x1408980a0));
        return nullptr;
    }
    ls::Add_Ref(value);
    void* audio = static_cast<void*>(&audio::Weather_Audio());
    if (static_cast<ls::LuaBool*>(value)->Value) {
        leaf::Increment_Enabled_Counter_RV(audio);
    } else {
        leaf::Decrement_Count_Clamped(audio);
    }
    ls::Release(value);
    return nullptr;
}

// ---- LuaFOWRevealCommandClass (0x140698f80) --------------------------------
// Returns the command object itself, wrapped in a result table (a null object
// returns nullptr).
ls::LuaTable* LuaFOWRevealCommandClass_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass*, ls::LuaTable*) {
    if (self == nullptr) {
        return nullptr;
    }
    return ls::Return_Variable(self, self);
}

// ---- LuaPlayMusicClass (0x1406a6830) ---------------------------------------
// Exactly one parameter, a string. Calls 0x1402d2070 on the global at
// 0x140b27dc0 with the string, 12, 0 and true.
ls::LuaTable* LuaPlayMusicClass_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    const std::uint64_t parameter_count = ls::Param_Count(params);
    if (parameter_count != 1) {
        leaf::Script_Error_VR(script, "Play_Music -- invalid number of parameters.  Expected 1, got %d.", parameter_count);
        return nullptr;
    }
    ls::LuaVar* value = ls::Param(params, 0);
    if (value == nullptr || !ls::Is_Kind_Of(value, ls::type_info::kLuaString)) {
        leaf::Script_Error_VR(script, "Play_Music -- invalid type for parameter 1.  Expected string.");
        return nullptr;
    }
    ls::Add_Ref(value);
    return engine::lua::With_Reference(value,[&]() -> ls::LuaTable* {
    auto* text = static_cast<ls::LuaString*>(value);
    leaf::Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(), &text->Value, std::int32_t{12}, std::int32_t{0},
                       true);
    return nullptr;
    });
}

}  // namespace leaf

// Not recovered (see REPORT.txt):
//   0x140541e20 LuaDoEndCinematicCleanup: an 8-argument call (0x1402a9ff0) and
//               a load from absolute address 0 in the disassembly.
//   0x1406a33e0 LuaGameMessageClass: unrecovered 0x1401fa680 and 0x1402dd630
//               with a Float4 temporary.

REIMPL_REPLACE(0x140255500, leaf::LuaDebugPrint_Function_Call);
REIMPL_REPLACE(0x140255560, leaf::LuaGetThreadID_Function_Call);
REIMPL_REPLACE(0x140255610, leaf::LuaScriptExit_Function_Call);
REIMPL_REPLACE(0x140255620, leaf::LuaScriptMessage_Function_Call);
REIMPL_REPLACE(0x1402593c0, leaf::LuaExternalFunction_Function_Call);
REIMPL_REPLACE(0x140541080, leaf::LuaAllowLocalizedSFX_Function_Call);
REIMPL_REPLACE(0x140541f10, leaf::LuaEnableFog_Function_Call);
REIMPL_REPLACE(0x140542080, leaf::LuaFadeScreenIn_Function_Call);
REIMPL_REPLACE(0x140542180, leaf::LuaFadeScreenOut_Function_Call);
REIMPL_REPLACE(0x140542280, leaf::LuaFindObjectType_Function_Call);
REIMPL_REPLACE(0x140542370, leaf::LuaForceWeather_Function_Call);
REIMPL_REPLACE(0x1405428b0, leaf::LuaGetTime_Function_Call);
REIMPL_REPLACE(0x140542d60, leaf::LuaIsMultiplayerMode_Function_Call);
REIMPL_REPLACE(0x140542e20, leaf::LuaLetterBoxIn_Function_Call);
REIMPL_REPLACE(0x140542f60, leaf::LuaLetterBoxOut_Function_Call);
REIMPL_REPLACE(0x140543060, leaf::LuaLockControls_Function_Call);
REIMPL_REPLACE(0x1405432d0, leaf::LuaPointCamera_Function_Call);
REIMPL_REPLACE(0x140543570, leaf::LuaResumeHyperspaceIn_Function_Call);
REIMPL_REPLACE(0x140544a10, leaf::LuaStartCinematicCamera_Function_Call);
REIMPL_REPLACE(0x140544ec0, leaf::LuaSuspendAI_Function_Call);
REIMPL_REPLACE(0x140545ca0, leaf::LuaTransitionToTacticalCamera_Function_Call);
REIMPL_REPLACE(0x140545da0, leaf::LuaWeatherAudioPause_Function_Call);
REIMPL_REPLACE(0x140698f80, leaf::LuaFOWRevealCommandClass_Function_Call);
REIMPL_REPLACE(0x1406a6830, leaf::LuaPlayMusicClass_Function_Call);
