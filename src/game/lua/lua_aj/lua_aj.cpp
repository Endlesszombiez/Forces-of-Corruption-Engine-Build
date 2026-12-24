#include "game/video/playback.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/modal_state.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
// Lua binding retry group lua_aj. Behavior follows the original disassembly,
// including continued execution after several Script_Error calls.
#include <bit>
#include <intrin.h>
#include "game/lua/lua_aj/leaf_api_lua_aj.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"

namespace leaf {
namespace {
namespace ls = luascript;
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is(ls::LuaVar* v, std::uintptr_t kind) { return v != nullptr && ls::Is_Kind_Of(v, kind); }
double Number(ls::LuaVar* v) { return static_cast<ls::LuaNumber*>(v)->Value; }
std::int32_t Thread_ID(ls::LuaVar* v) { return _mm_cvttsd_si32(_mm_set_sd(Number(v))); }

// The temporary SmartPtr is acquired before checking its type, and a matching
// value gets its own reference before the temporary is released.
ls::LuaVar* Hold(ls::LuaVar* v, std::uintptr_t kind) {
    if (v == nullptr) return nullptr;
    ls::Add_Ref(v);
    ls::LuaVar* held = nullptr;
    if (Is(v, kind)) { ls::Add_Ref(v); held = v; }
    ls::Release(v);
    return held;
}
void Drop(ls::LuaVar* v) { if (v != nullptr) ls::Release(v); }

// GameModeManagerClass's tactical-mode predicate, primary vtable slot 30.
struct ModeManager;
struct ModeManagerVTable {
    void* Slots00To29[30];
    bool (*Is_Tactical)(ModeManager*, ls::LuaScriptClass*, ls::LuaTable*);
};
struct ModeManager { ModeManagerVTable* VTable; };
static_assert(offsetof(ModeManagerVTable, Is_Tactical) == 0xf0);
bool Tactical(ls::LuaScriptClass* script, ls::LuaTable* params, const char* error) {
    auto* manager = *engine::modes::Manager_Field<ModeManager*,0x38>();
    if (manager->VTable->Is_Tactical(manager, script, params)) return true;
    leaf::Script_Error_VR(script, error);
    return false;
}
bool Tactical(ls::LuaScriptClass* script, ls::LuaTable* params, std::uintptr_t error) {return Tactical(script,params,Text(error));}
void* Screen() { return engine::ui::Modal_State(); }

// Interface-presence bytes are packed in the existing short array at +0x330.
bool Has_Team(GameObjectClass* object) {
    return (static_cast<std::uint16_t>(object->Unknown330[12]) & 0xff) != 0xff;
}
bool Has_Damage(GameObjectClass* object) {
    return (static_cast<std::uint16_t>(object->Unknown330[32]) & 0xff) != 0xff;
}
struct TypeNameFields {
    std::uint8_t Unknown00[0xf8];
    game_stl::String Name;
};
static_assert(offsetof(TypeNameFields, Name) == 0xf8);
const char* Type_Name(GameObjectClass* object) {
    return static_cast<TypeNameFields*>(object->Type)->Name.c_str();
}
struct Triple { float X, Y, Z; };
static_assert(sizeof(Triple) == 12);
struct BoneTransform { float Rows[3][4]; };
static_assert(sizeof(BoneTransform) == 0x30);
} // namespace

ls::LuaTable* LuaScriptWrapper_Set_Variable(lua_aj::LuaScriptWrapper* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (self->Script == nullptr) return nullptr;
    const auto count = ls::Param_Count(params);
    if (count != 2) { leaf::Script_Error_VR(script, "LuaScriptWrapper::Set_Variable -- invalid number of parameters.  Expected 2, got %d.", count); return nullptr; }
    auto* name = ls::Param(params, 0);
    if (!Is(name, ls::type_info::kLuaString)) { leaf::Script_Error_VR(script, "LuaScriptWrapper::Set_Variable -- invalid type for parameter 1.  Expected string."); return nullptr; }
    ls::Add_Ref(name);
    return engine::lua::With_Reference(name,[&]() -> ls::LuaTable* {
        auto* target=*reinterpret_cast<lua50::lua_State**>(reinterpret_cast<char*>(self->Script)+0x58);
        engine::lua::With_Target_Recovery(target,[&]{Forward_Object58_Two_Pointers_Entry(self->Script,ls::Param(params,1),const_cast<char*>(static_cast<ls::LuaString*>(name)->Value.c_str()));});
        return nullptr;
    });
}

ls::LuaTable* LuaScriptWrapper_Get_Variable(lua_aj::LuaScriptWrapper* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (self->Script == nullptr) return nullptr;
    const auto count = ls::Param_Count(params);
    if (count != 1) { leaf::Script_Error_VR(script, "LuaScriptWrapper::Get_Variable -- invalid number of parameters.  Expected 1, got %d.", count); return nullptr; }
    auto* name = ls::Param(params, 0);
    if (!Is(name, ls::type_info::kLuaString)) { leaf::Script_Error_VR(script, "LuaScriptWrapper::Get_Variable -- invalid type for parameter 1.  Expected string."); return nullptr; }
    ls::Add_Ref(name);
    return engine::lua::With_Reference(name,[&]() -> ls::LuaTable* {
        ls::LuaVar* value=nullptr;auto* target=*reinterpret_cast<lua50::lua_State**>(reinterpret_cast<char*>(self->Script)+0x58);
        engine::lua::With_Target_Recovery(target,[&]{value=static_cast<ls::LuaVar*>(Forward_Object58_Flag_Entry(self->Script,const_cast<char*>(static_cast<ls::LuaString*>(name)->Value.c_str()),1));});
        return value?ls::Return_Variable(self,value):nullptr;
    });
}

ls::LuaTable* LuaCreateThread_Get_Name(ls::LuaUserVar* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (ls::Param_Count(params) < 1) { Script_Error_VR(script,"LuaCreateThread::Get_Name -- Expected a thread id parameter."); return nullptr; }
    auto* id=ls::Param(params,0);
    if(!Is(id,ls::type_info::kLuaNumber)){Script_Error_VR(script,"LuaCreateThread::Get_Name -- Expected a number for thread id parameter.");return nullptr;}
    ls::Add_Ref(id);
    return engine::lua::With_Reference(id,[&]() -> ls::LuaTable* {
        void* name=Get_Record64_Payload(script,Thread_ID(id));
        return name?ls::Return_Variable(self,static_cast<ls::LuaString*>(engine::lua::New_String_Copy(name))):nullptr;
    });
}

ls::LuaTable* GameObjectWrapper_Get_Rate_Of_Damage_Taken(ls::GameObjectWrapper* self, ls::LuaScriptClass* script, ls::LuaTable*) {
    GameObjectClass* object = self->Object;
    float rate = 0.0f;
    if (object == nullptr) {
        ls::Script_Message(script, "GameObjectWrapper::Get_Rate_Of_Damage_Taken - object is already dead.");
    } else if (Has_Team(object)) {
        void* team = object->Get_Interface(0x16);
        if (team == nullptr) return nullptr;
        for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
            auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
            if (member != nullptr && Has_Damage(member)) {
                void* damage = member->Get_Interface(0x3e);
                if (damage != nullptr) rate += Get_Inner_Value_C_Or_Zero_Entry(damage);
            }
        }
    } else {
        void* damage = object->Get_Interface(0x3e);
        if (damage != nullptr) rate = Get_Inner_Value_C_Or_Zero_Entry(damage);
    }
    return ls::Return_Variable(self, ls::New_Number(static_cast<double>(rate)));
}

ls::LuaTable* GameObjectWrapper_Get_Time_Till_Dead(ls::GameObjectWrapper* self, ls::LuaScriptClass* script, ls::LuaTable*) {
    GameObjectClass* object = self->Object;
    float duration = 1.0e18f;
    if (object == nullptr) {
        ls::Script_Message(script, "GameObjectWrapper::Get_Time_Till_Dead - object is already dead.");
        duration = 0.0f;
    } else if (Has_Team(object)) {
        void* team = object->Get_Interface(0x16);
        if (team == nullptr) return nullptr;
        float health = 0.0f, rate = 0.0f;
        std::int32_t count = collision::Interface_Member_Count(team);
        if (count > 0) {
            std::int32_t i = 0;
            do {
                auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
                if (member != nullptr && Has_Damage(member)) {
                    health += std::bit_cast<float>(member->Unknown5C);
                    void* damage = member->Get_Interface(0x3e);
                    if (damage != nullptr) rate += Get_Inner_Value_C_Or_Zero_Entry(damage);
                }
                ++i;
                count = collision::Interface_Member_Count(team);
            } while (i < count);
            if (rate != 0.0f) duration = health / rate; // Unordered also divides.
        }
    } else {
        void* damage = object->Get_Interface(0x3e);
        if (damage != nullptr) duration = Object_Recovery_Duration_CS(damage);
    }
    return ls::Return_Variable(self, ls::New_Number(static_cast<double>(duration)));
}

ls::LuaTable* GameObjectWrapper_Set_Targeting_Stickiness_Time_Threshold(ls::GameObjectWrapper* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (self->Object == nullptr) { ls::Script_Message(script, "GameObjectWrapper::Set_Targeting_Stickiness_Time_Threshold - object is already dead."); return nullptr; }
    const auto count = ls::Param_Count(params);
    if (count != 1) { ls::Script_Error(script, Text(0x14089bcf0), count); return nullptr; }
    auto* value = ls::Param(params, 0);
    if (!Is(value, ls::type_info::kLuaNumber)) { ls::Script_Error(script, Text(0x14089bd60)); return nullptr; }
    ls::Add_Ref(value);
    void* targeting = self->Object->Get_Interface(9);
    if (targeting != nullptr) Set_Float_158_Of_Sub_Entry(targeting, static_cast<float>(Number(value)));
    if (Has_Team(self->Object)) {
        void* team = self->Object->Get_Interface(0x16);
        for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
            auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
            if (member != nullptr) {
                targeting = member->Get_Interface(9);
                if (targeting != nullptr) Set_Float_158_Of_Sub_Entry(targeting, static_cast<float>(Number(value)));
            }
        }
    }
    ls::Release(value);
    return nullptr;
}

ls::LuaTable* GameObjectWrapper_Stop_SFX_Event(ls::GameObjectWrapper* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const auto count = ls::Param_Count(params);
    if (count < 1 || count > 2) { ls::Script_Error(script, Text(0x1408a1020), count); return nullptr; }
    auto* name = ls::Param(params, 0);
    if (!Is(name, ls::type_info::kLuaString)) { ls::Script_Error(script, Text(0x1408a1080)); return nullptr; }
    ls::Add_Ref(name);
    float fade = 0.0f;
    if (ls::Param_Count(params) == 2) {
        auto* value = ls::Param(params, 1);
        if (!Is(value, ls::type_info::kLuaNumber)) {
            ls::Script_Error(script, Text(0x1408a10e0));
            ls::Release(name);
            return nullptr;
        }
        ls::Add_Ref(value);
        fade = static_cast<float>(Number(value));
        ls::Release(value);
    }
    auto* text = static_cast<ls::LuaString*>(name);
    void* manager = audio::Primary_Sound_Manager_Field<void,0x0>();
    void* sound = Find_Name_Value_Sentinel18_Pointer_Entry(manager, &text->Value);
    if (sound == nullptr) {
        ls::Script_Error(script, Text(0x1408a1138), text->Value.c_str());
    } else if (!static_cast<bool>(leaf::Stop_Owner_Key_Sounds_TX(manager, sound, self->Object, fade))) {
        ls::Script_Message(script, "GameObjectWrapper::Stop_SFX_Event -- failed to stop SFX event %s.  Maybe it wasn't playing?", text->Value.c_str());
    }
    ls::Release(name);
    return nullptr;
}

ls::LuaTable* LuaPlayBinkMovie_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (ls::Param_Count(params) < 1) { leaf::Script_Error_VR(script, "LuaPlayBinkMovie -- Expected type name for parameter 1"); return nullptr; }
    auto* name = ls::Param(params, 0);
    if (!Is(name, ls::type_info::kLuaString)) { leaf::Script_Error_VR(script, "LuaPlayBinkMovie -- Expected type string for parameter 1"); return nullptr; }
    ls::Add_Ref(name);
    leaf::Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),
        static_cast<ls::LuaString*>(name)->Value.c_str(), std::uint8_t{0},
        static_cast<void (*)()>(nullptr), std::uint8_t{0}, std::uint8_t{0});
    auto* status = static_cast<ls::LuaVar*>(Create_BinkMovieBlockStatus_Entry(0x82a));
    ls::LuaTable* result = nullptr;
    if (status != nullptr) { result = ls::Alloc_Lua_Table(); ls::Push(result, status); }
    ls::Release(name);
    return result;
}

ls::LuaTable* LuaCreatePosition_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (ls::Param_Count(params) < 3) {
        leaf::Script_Error_VR(script, "LuaCreatePosition -- Expected 3 float parameters");
        return nullptr;
    }
    // Copy each coordinate while the argument table owns it. No held references
    // cross the diagnostic listener or the position factory.
    auto* x = ls::Param(params, 0);
    auto* y = ls::Param(params, 1);
    auto* z = ls::Param(params, 2);
    if (!Is(x, ls::type_info::kLuaNumber) || !Is(y, ls::type_info::kLuaNumber) || !Is(z, ls::type_info::kLuaNumber)) {
        leaf::Script_Error_VR(script, "LuaCreatePosition -- Invalid parameter, expected 3 floats");
        return nullptr;
    }
    Triple position{static_cast<float>(Number(x)), static_cast<float>(Number(y)), static_cast<float>(Number(z))};
    return ls::Return_Variable(self, static_cast<ls::LuaVar*>(Create_Record820_From_Triple_Entry(&position)));
}

ls::LuaTable* LuaCameraToFollow_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Tactical(script, params, "LuaScrollCameraTo -- Command only valid in a tactical game.")) return nullptr;
    GameObjectClass* object = nullptr;
    if (ls::Param_Count(params) != 0) {
        auto* value = ls::Param(params, 0);
        if (Is(value, ls::type_info::kGameObjectWrapper)) {
            ls::Add_Ref(value);
            object = static_cast<ls::GameObjectWrapper*>(value)->Object;
            ls::Release(value);
        }
    }
    if (ls::Param_Count(params) > 1) {
        auto* flag = Hold(ls::Param(params, 1), ls::type_info::kLuaNumber);
        if (flag != nullptr) {
            // The original computes flag > 0, but the recovered target overwrites
            // r8 before using it, so the flag has no effect.
            Drop(flag);
        }
    }
    Store_Target_Index_Field_Entry(Screen(), object);
    return nullptr;
}

ls::LuaTable* LuaScrollCameraTo_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Tactical(script, params, "LuaScrollCameraTo -- Command only valid in a tactical game.")) return nullptr;
    if (ls::Param_Count(params) < 1) { leaf::Script_Error_VR(script, "LuaScrollCameraTo -- Expected position parameter 1"); return nullptr; }
    Triple position{1.0e18f, 1.0e18f, 1.0e18f};
    static_cast<std::uint64_t>(leaf::Resolve_Wrapper_Position_PU(ls::Param(params, 0), &position, static_cast<Triple*>(nullptr)));
    if (position.X == 1.0e18f && position.Y == 1.0e18f && position.Z == 1.0e18f) {
        leaf::Lua_Warning_WA(script, "LuaScrollCameraTo -- Invalid position."); return nullptr;
    }
    GameObjectClass* target = nullptr;
    if (ls::Param_Count(params) > 1) {
        auto* value = ls::Param(params, 1);
        if (Is(value, ls::type_info::kGameObjectWrapper)) {
            ls::Add_Ref(value);
            target = static_cast<ls::GameObjectWrapper*>(value)->Object;
            ls::Release(value);
        }
    }
    Init_Vector_Record_Index_Entry(Screen(), &position, target);
    return nullptr;
}

ls::LuaTable* LuaRotateCameraBy_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Tactical(script, params, "LuaRotateCameraBy -- Command only valid in a tactical game.")) return nullptr;
    if (ls::Param_Count(params) < 2) { leaf::Script_Error_VR(script, "LuaRotateCameraBy -- Expected float parameter 1, float parameter 2"); return nullptr; }
    ls::LuaVar* held=nullptr;
    return engine::lua::With_Reference(held,[&]()->ls::LuaTable* {
        auto* candidate=ls::Param(params,0);
        if (candidate) ls::Add_Ref(candidate);
        engine::lua::With_Reference(candidate,[&] {
            if (Is(candidate,ls::type_info::kLuaNumber)) { ls::Add_Ref(candidate); held=candidate; }
        });
        float angle=0.0f;
        if (held) angle=static_cast<float>(Number(held));
        else leaf::Script_Error_VR(script, "LuaRotateCameraBy -- Invalid parameter 1, expected a float");
        candidate=ls::Param(params,1);
        if (candidate) ls::Add_Ref(candidate);
        engine::lua::With_Reference(candidate,[&] {
            auto* second=Is(candidate,ls::type_info::kLuaNumber)?candidate:nullptr;
            if (held!=second) {
                Drop(held); held=second;
                if (held) ls::Add_Ref(held);
            }
        });
        float time=0.0f;
        if (held) time=static_cast<float>(Number(held));
        else leaf::Script_Error_VR(script, "LuaRotateCameraBy -- Invalid parameter 2, expected a float");
        Store_Float_Pair_With_Target_Field_Entry(Screen(),angle,time);
        return nullptr;
    });
}

ls::LuaTable* LuaHideObject_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Tactical(script, params, "LuaTransitionCinematicTargetKey -- Command only valid in a tactical game.")) return nullptr;
    if (ls::Param_Count(params) < 2) { leaf::Script_Error_VR(script, "LuaHideObject -- Expected gameobject pointer parameter 1, float parameter 2"); return nullptr; }
    struct Held {ls::LuaVar* Wrapper;ls::LuaVar* Flag;} held{};
    return engine::lua::With_Cleanup(&held,+[](void* raw) noexcept {auto* h=static_cast<Held*>(raw);Drop(h->Flag);Drop(h->Wrapper);},[&]()->ls::LuaTable* {
        auto acquire=[&](ls::LuaVar* value,std::uintptr_t kind,ls::LuaVar*& destination){
            if(value)ls::Add_Ref(value);
            engine::lua::With_Reference(value,[&]{if(Is(value,kind)){ls::Add_Ref(value);destination=value;}});
        };
        acquire(ls::Param(params,0),ls::type_info::kGameObjectWrapper,held.Wrapper);
        GameObjectClass* object=nullptr;
        if(held.Wrapper)object=static_cast<ls::GameObjectWrapper*>(held.Wrapper)->Object;
        else leaf::Script_Error_VR(script, "LuaHideObject -- Invalid parameter 1, expected a game object");
        bool hide=true;
        acquire(ls::Param(params,1),ls::type_info::kLuaNumber,held.Flag);
        if(held.Flag)hide=Number(held.Flag)>0.0;
        else leaf::Script_Error_VR(script, "LuaHideObject -- Invalid parameter 2, expected a float");
        Set_Subobject_Flag_Entry(Screen(),object,static_cast<std::uint8_t>(hide));
        object->Flags3A2=static_cast<std::uint8_t>((object->Flags3A2&0xfe)|static_cast<std::uint8_t>(hide));
        return nullptr;
    });
}

ls::LuaTable* LuaHideSubObject_Function_Call(ls::LuaUserVar*, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (!Tactical(script, params, "LuaHideSubObject -- Command only valid in a tactical game.")) return nullptr;
    if (ls::Param_Count(params) < 3) { leaf::Script_Error_VR(script, "LuaHideSubObject -- Expected gameobject pointer parameter 1, float parameter 2, string parameter 3"); return nullptr; }
    struct Held {ls::LuaVar* Wrapper;ls::LuaVar* Flag;ls::LuaVar* Name;} held{};
    return engine::lua::With_Cleanup(&held,+[](void* raw) noexcept {auto* h=static_cast<Held*>(raw);Drop(h->Name);Drop(h->Flag);Drop(h->Wrapper);},[&]()->ls::LuaTable* {
        auto acquire=[&](ls::LuaVar* value,std::uintptr_t kind,ls::LuaVar*& destination){
            if(value)ls::Add_Ref(value);
            engine::lua::With_Reference(value,[&]{if(Is(value,kind)){ls::Add_Ref(value);destination=value;}});
        };
        acquire(ls::Param(params,0),ls::type_info::kGameObjectWrapper,held.Wrapper);
        GameObjectClass* object=nullptr;
        if(held.Wrapper)object=static_cast<ls::GameObjectWrapper*>(held.Wrapper)->Object;
        else leaf::Script_Error_VR(script, "LuaHideSubObject -- Invalid parameter 1, expected a game object");
        bool hide=true;
        acquire(ls::Param(params,1),ls::type_info::kLuaNumber,held.Flag);
        if(held.Flag)hide=Number(held.Flag)>0.0;
        else leaf::Script_Error_VR(script, "LuaHideSubObject -- Invalid parameter 2, expected a float");
        acquire(ls::Param(params,2),ls::type_info::kLuaString,held.Name);
        if(!held.Name)leaf::Script_Error_VR(script, "LuaHideSubObject -- invalid type for parameter 3.  Expected string.");
        // Native continuation dereferences invalid object/name after diagnostics.
        Set_Named_Resource_Flag_Entry(Screen(),object,static_cast<std::uint8_t>(hide),static_cast<ls::LuaString*>(held.Name)->Value.c_str());
        object->Flags3A2=static_cast<std::uint8_t>((object->Flags3A2&0xfe)|static_cast<std::uint8_t>(hide));
        return nullptr;
    });
}

ls::LuaTable* GameObjectWrapper_Can_Land_On_Planet(ls::GameObjectWrapper* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const auto count = ls::Param_Count(params);
    if (count != 1) { ls::Script_Error(script, Text(0x1408a1510), count); return nullptr; }
    auto* value = ls::Param(params, 0);
    if (!Is(value, ls::type_info::kGameObjectWrapper)) { ls::Script_Error(script, Text(0x1408a1570)); return nullptr; }
    ls::Add_Ref(value);
    GameObjectClass* planet = static_cast<ls::GameObjectWrapper*>(value)->Object;
    ls::LuaTable* result = nullptr;
    if (planet == nullptr || (static_cast<std::uint16_t>(planet->Unknown330[2]) >> 8) == 0xff ||
        (static_cast<std::uint16_t>(self->Object->Unknown330[3]) >> 8) == 0xff ||
        static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(planet->Type, planet)) == 0 ||
        Flags_Mask_Test_Or_Call_810(planet->Type, static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(self->Object)))) {
        result = ls::Return_Variable(self, ls::New_Bool(false));
    } else {
        void* landing = planet->Get_Interface(3);
        if (landing != nullptr) {
            auto* boolean = static_cast<ls::LuaBool*>(game_stl::Game_New(sizeof(ls::LuaBool)));
            if (boolean != nullptr) {
                const auto count_landed = Count_Entries_Without_Flag2_Entry(landing, planet);
                engine::lua::Initialize_Bool_Header(boolean);
                boolean->RefCount = 0;
                boolean->Value = count_landed < *engine::config::Game_Constants_Field<std::int32_t,0x10c8>();
            }
            result = ls::Return_Variable(self, boolean);
        }
    }
    ls::Release(value);
    return result;
}

ls::LuaTable* GameObjectWrapper_Get_Bone_Position(ls::GameObjectWrapper* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if (self->Object == nullptr) return nullptr;
    const auto count = ls::Param_Count(params);
    if (count != 1) { ls::Script_Error(script, Text(0x14089f9a0), count); return nullptr; }
    auto* name = ls::Param(params, 0);
    if (!Is(name, ls::type_info::kLuaString)) { ls::Script_Error(script, Text(0x14089fa00)); return nullptr; }
    ls::Add_Ref(name);
    ls::LuaTable* result = nullptr;
    if (self->Object->Unknown2A0 == nullptr || game::Get_Hierarchy_Model(self->Object->Unknown2A0) == nullptr) {
        ls::Script_Error(script, Text(0x14089fa60), Type_Name(self->Object));
    } else {
        const auto index = static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(self->Object->Unknown2A0), static_cast<ls::LuaString*>(name)->Value.c_str()));
        if (index < 0) {
            ls::Script_Error(script, Text(0x14089faa0), static_cast<ls::LuaString*>(name)->Value.c_str(), Type_Name(self->Object));
        } else {
            BoneTransform transform;
            static_cast<bool>(leaf::alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(self->Object->Unknown2A0), index, &transform));
            Triple position{transform.Rows[0][3], transform.Rows[1][3], transform.Rows[2][3]};
            result = ls::Return_Variable(self, static_cast<ls::LuaVar*>(Create_Record820_From_Triple_Entry(&position)));
        }
    }
    ls::Release(name);
    return result;
}

ls::LuaTable* LuaCreateThread_Function_Call(ls::LuaUserVar* self, ls::LuaScriptClass* script, ls::LuaTable* params) {
    if(ls::Param_Count(params)<1){Script_Error_VR(script,"LuaCreateThread -- Expected a LuaFunction parameter.");return nullptr;}
    auto* name=ls::Param(params,0);
    if(!Is(name,ls::type_info::kLuaString)){Script_Error_VR(script,"LuaCreateThread -- Expected a string for function name.");return nullptr;}
    ls::Add_Ref(name);
    return engine::lua::With_Reference(name,[&]() -> ls::LuaTable* {
        auto* text=static_cast<ls::LuaString*>(name);
        auto* function=static_cast<ls::LuaVar*>(Forward_Object58_Flag_Entry(script,const_cast<char*>(text->Value.c_str()),0));
        auto* held=Hold(function,ls::type_info::kLuaFunctionVoid);
        return engine::lua::With_Reference(held,[&]() -> ls::LuaTable* {
            if(!held){Script_Error_VR(script,"LuaCreateThread -- \"%s\" does not evaluate to a lua function.",text->Value.c_str());return nullptr;}
            auto* number=static_cast<ls::LuaNumber*>(game_stl::Game_New(sizeof(ls::LuaNumber)));
            void* pending=number;
            return engine::lua::With_Cleanup(&pending,+[](void* p) noexcept {auto*& value=*static_cast<void**>(p);if(value)game_stl::Game_Delete(value,0x18);},[&]() -> ls::LuaTable* {
                ls::LuaVar* argument=nullptr;
                if(number && ls::Param_Count(params)>1){argument=ls::Param(params,1);if(argument)ls::Add_Ref(argument);}
                return engine::lua::With_Reference(argument,[&]() -> ls::LuaTable* {
                    if(number){const auto id=leaf::Create_Script_Thread_YV(script,text->Value.c_str(),argument,0);engine::lua::Initialize_Number_Header(number);number->Value=static_cast<double>(static_cast<float>(id));}
                    pending=nullptr; // Return_Variable owns a zero-reference result on allocation failure.
                    return ls::Return_Variable(self,number);
                });
            });
        });
    });
}

} // namespace leaf
REIMPL_REPLACE(0x140255080, leaf::LuaCreateThread_Function_Call);
REIMPL_REPLACE(0x140255aa0, leaf::LuaCreateThread_Get_Name);
REIMPL_REPLACE(0x140258450, leaf::LuaScriptWrapper_Get_Variable);
REIMPL_REPLACE(0x140258bd0, leaf::LuaScriptWrapper_Set_Variable);
REIMPL_REPLACE(0x140541170, leaf::LuaCameraToFollow_Function_Call);
REIMPL_REPLACE(0x140541c00, leaf::LuaCreatePosition_Function_Call);
REIMPL_REPLACE(0x140542970, leaf::LuaHideObject_Function_Call);
REIMPL_REPLACE(0x140542b20, leaf::LuaHideSubObject_Function_Call);
REIMPL_REPLACE(0x140543170, leaf::LuaPlayBinkMovie_Function_Call);
REIMPL_REPLACE(0x1405435a0, leaf::LuaRotateCameraBy_Function_Call);
REIMPL_REPLACE(0x140543a60, leaf::LuaScrollCameraTo_Function_Call);
REIMPL_REPLACE(0x1405742b0, leaf::GameObjectWrapper_Can_Land_On_Planet);
REIMPL_REPLACE(0x140577c10, leaf::GameObjectWrapper_Get_Bone_Position);
REIMPL_REPLACE(0x140579820, leaf::GameObjectWrapper_Get_Rate_Of_Damage_Taken);
REIMPL_REPLACE(0x140579bf0, leaf::GameObjectWrapper_Get_Time_Till_Dead);
REIMPL_REPLACE(0x140580ac0, leaf::GameObjectWrapper_Set_Targeting_Stickiness_Time_Threshold);
REIMPL_REPLACE(0x140581430, leaf::GameObjectWrapper_Stop_SFX_Event);
