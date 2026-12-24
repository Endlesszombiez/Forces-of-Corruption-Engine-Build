#include "game/lua/cleanup.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/players/registry_access.hpp"
#include "game/lua/lua_ao/leaf_api_lua_ao.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstring>
#include <immintrin.h>
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_abp/leaf_api_abp.hpp"

namespace leaf {
namespace {
using namespace luascript;
bool Kind(LuaVar* var, std::uintptr_t type) { return var && Is_Kind_Of(var, type); }
bool Count(LuaScriptClass* script, LuaTable* params, std::uint64_t expected, const char* command) {
    const auto count = Param_Count(params);
    if (count == expected) return true;
    Script_Error(script, "%s expected %u arguments and received %u.", command,
                 static_cast<unsigned>(expected), static_cast<unsigned>(count));
    return false;
}
struct TypeFields {
    std::uint8_t Padding00[0xf8];
    game_stl::String Name;
    std::uint8_t Padding118[0x1648 - 0x118];
    std::uint64_t Categories;
};
static_assert(offsetof(TypeFields, Name) == 0xf8);
static_assert(offsetof(TypeFields, Categories) == 0x1648);
struct CombatFields {
    std::uint8_t Padding00[0x132];
    bool Under_Ability_Effect;
    std::uint8_t Padding133[0x154 - 0x133];
    std::int32_t Current_Ability;
};
static_assert(offsetof(CombatFields, Under_Ability_Effect) == 0x132);
static_assert(offsetof(CombatFields, Current_Ability) == 0x154);
// Byte flags packed into the declared GameObjectClass::Unknown330 table.
bool Is_Team(const GameObjectClass* object) { return static_cast<std::uint8_t>(object->Unknown330[12]) != 0xff; }
bool Has_Invulnerable(const GameObjectClass* object) { return (static_cast<std::uint16_t>(object->Unknown330[38]) >> 8) != 0xff; }
bool Has_Buzz_Droids(const GameObjectClass* object) { return (static_cast<std::uint16_t>(object->Unknown330[35]) >> 8) != 0xff; }
bool Has_Alternate_Type(const GameObjectClass* object) { return (static_cast<std::uint16_t>(object->Unknown330[3]) >> 8) == 0xff; }
TypeFields* Type(GameObjectClass* object) {
    return static_cast<TypeFields*>(Has_Alternate_Type(object) ? Query_Slot2_Then_Forward(object) : object->Type);
}
LuaBool* Finish_Bool(LuaBool* result, bool value) {
    result->RefCount = 0;
    engine::lua::Initialize_Bool_Header(result);
    result->Value = value;
    return result;
}
struct UnitAnimationBlockStatus : LuaUserVar {
    void* Base_State;
    std::int32_t Animation;
    std::uint32_t Padding34;
};
static_assert(offsetof(UnitAnimationBlockStatus, Animation) == 0x30);
static_assert(sizeof(UnitAnimationBlockStatus) == 0x38);
void Set_Invulnerable(GameObjectClass* object, bool enable, GameObjectWrapper* wrapper = nullptr) {
    if (enable) {
        if (!Has_Invulnerable(object)) {
            // Original constructs this small string from .rdata chunks.
            game_stl::String name;
            std::memcpy(name.Buffer, "INVULNERABLE", 12);
            name.Buffer[12] = 0;
            name.Size = 12;
            name.Capacity = 15;
            void* ability = static_cast<void*>(leaf::Create_Named_Behavior_NL(&name));
            leaf::Attach_Behavior_PU(wrapper ? wrapper->Object : object, ability, false);
            game_stl::Tidy(&name);
        }
    } else if (Has_Invulnerable(object)) {
        void* behavior = object->Get_Interface(0x4b);
        leaf::Remove_Object_Attachment_TC(wrapper ? wrapper->Object : object, behavior);
    }
}
void Play(GameObjectClass* object, std::int32_t animation, std::uint32_t index, bool loop) {
    static_cast<bool>(leaf::Change_Object_Animation_YF(object, animation, index, loop, 0.33f, 1.0f,
                      std::int32_t{0}, std::int32_t{0}, false, false));
}
struct PlayerFields {
    std::uint8_t Padding00[0x4c];
    std::int32_t ID;
};
static_assert(offsetof(PlayerFields, ID) == 0x4c);
struct AIOwnerFields {
    std::uint8_t Padding00[0x360];
    void* AI;
};
static_assert(offsetof(AIOwnerFields, AI) == 0x360);
struct AIPlanFields {
    std::uint8_t Padding00[0x50];
    void* Plan;
};
static_assert(offsetof(AIPlanFields, Plan) == 0x50);
struct PlanFields {
    std::uint8_t Padding00[0x38];
    void* Listener;
};
static_assert(offsetof(PlanFields, Listener) == 0x38);
struct ListenerFields {
    std::uint8_t Padding00[0x28];
    void* Signal_Listener_VTable;
};
static_assert(offsetof(ListenerFields, Signal_Listener_VTable) == 0x28);
game::SubGameModeType Mode_Type() {
    auto* mode = game::Active_Game_Mode();
    return mode ? mode->Get_Sub_Mode_Type() : *engine::modes::Manager_Field<game::SubGameModeType,0x1c>();
}
void* Listener_Base(void* listener) {
    return listener ? &static_cast<ListenerFields*>(listener)->Signal_Listener_VTable : nullptr;
}
void Unlock(GameObjectClass* object, void* listener, LuaScriptClass* script, bool direct_type) {
    if (!static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(object))) {
        auto* type = direct_type ? static_cast<TypeFields*>(object->Type) : static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(object));
        Script_Message(script, "Orders for %s are already unlocked.", type->Name.c_str());
        return;
    }
    leaf::Lock_Current_Orders_ZH(object, false);
    auto* signal = static_cast<SignalGeneratorClass*>(object);
    void* listener_base = Listener_Base(listener);
    void* manager = statics::Signal_Generator();
    Find_Dword_Key_Or_Return_Self_JZ(manager, signal, listener_base, 10);
    listener_base = Listener_Base(listener);
    manager = statics::Signal_Generator();
    Find_Dword_Key_Or_Return_Self_JZ(manager, signal, listener_base, 11);
}
} // namespace

LuaTable* GameObjectWrapper_Is_Ability_Active(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (!Count(script, params, 1, "Is_Ability_Active")) return nullptr;
    LuaVar* var = Param(params, 0);
    if (!Kind(var, luascript::type_info::kLuaString)) {
        Script_Error(script, "Is_Ability_Active expects an ability name.");
        return nullptr;
    }
    Add_Ref(var);
    auto* name = static_cast<LuaString*>(var);
    std::int32_t ability = 0;
    LuaTable* table = nullptr;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, "Unknown ability %s.", name->Value.c_str());
    } else {
        auto* result = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
        if (result) Finish_Bool(result, static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(self->Object, ability, true)));
        table = Return_Variable(self, result);
    }
    Release(var);
    return table;
}

LuaTable* GameObjectWrapper_Is_Ability_Autofire(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (!Count(script, params, 1, "Is_Ability_Autofire")) return nullptr;
    LuaVar* var = Param(params, 0);
    if (!Kind(var, luascript::type_info::kLuaString)) {
        Script_Error(script, "Is_Ability_Autofire expects an ability name.");
        return nullptr;
    }
    Add_Ref(var);
    auto* name = static_cast<LuaString*>(var);
    std::int32_t ability = 0;
    LuaTable* table = nullptr;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, "Unknown autofire ability %s.", name->Value.c_str());
    } else {
        auto* result = static_cast<LuaBool*>(game_stl::Game_New(sizeof(LuaBool)));
        if (result) Finish_Bool(result, static_cast<bool>(leaf::Is_Ability_Available_VR(self->Object, ability)));
        table = Return_Variable(self, result);
    }
    Release(var);
    return table;
}

LuaTable* GameObjectWrapper_Is_Ability_Ready(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!Count(script, params, 1, "Is_Ability_Ready")) return nullptr;
    if (!self->Object) return nullptr;
    LuaVar* var = Param(params, 0);
    if (!Kind(var, luascript::type_info::kLuaString)) {
        Script_Error(script, "Is_Ability_Ready expects an ability name.");
        return nullptr;
    }
    Add_Ref(var);
    auto* name = static_cast<LuaString*>(var);
    std::int32_t ability = 0;
    LuaTable* table = nullptr;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, "Unknown ability %s.", name->Value.c_str());
    } else {
        bool ready = false;
        if (!static_cast<bool>(leaf::Has_Unit_Ability_VO(self->Object, ability))) {
            Script_Message(script, "%s lacks the requested ability %s.", static_cast<TypeFields*>(self->Object->Type)->Name.c_str(), name->Value.c_str());
        } else if (static_cast<bool>(leaf::Object_Owner_Permitted_NF(self->Object, ability))) {
            ready = static_cast<bool>(leaf::Can_Perform_Object_Action_VN(self->Object, ability, true, true));
            if (!ready) {
                auto* combat = reinterpret_cast<CombatFields*>(self->Object->TacticalCombatantData);
                ready = combat && combat->Current_Ability == ability;
            }
        }
        table = Return_Variable(self, New_Bool(ready));
    }
    Release(var);
    return table;
}

LuaTable* GameObjectWrapper_Is_Good_Against(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    LuaVar* var = Param(params, 0); // No count check in the original.
    GameObjectWrapper* wrapper = nullptr;
    if (Kind(var, luascript::type_info::kGameObjectWrapper)) { Add_Ref(var); wrapper = static_cast<GameObjectWrapper*>(var); }
    var = Param(params, 0);
    AITargetLocationWrapper* target = nullptr;
    if (Kind(var, luascript::type_info::kAITargetLocationWrapper)) { Add_Ref(var); target = static_cast<AITargetLocationWrapper*>(var); }
    LuaTable* result = nullptr;
    GameObjectClass* object = nullptr;
    if (!wrapper && !target) {
        Script_Error(script, "Is_Good_Against requires a target object.");
    } else if ((wrapper && !wrapper->Object) || (target && !target->Target)) {
        Script_Error(script, "The target no longer exists.");
    } else {
        object = wrapper ? wrapper->Object : target->Target->Get_Target_Object();
        if (!object) {
            game_stl::String name;
            auto* text = target->Target->Get_Name(&name);
            Script_Error(script, "No object at target %s.", text->c_str());
            game_stl::Tidy(&name);
        } else {
            auto* other_type = Type(object);
            auto* own_type = Type(self->Object);
            const auto categories = other_type->Categories;
            float maximum = 0.0f;
            for (std::uint32_t bit = 0; bit != 64; ++bit) {
                const auto mask = std::uint64_t{1} << bit;
                if (categories & mask) {
                    const float value = static_cast<float>(leaf::Average_Effect_Values_LA(own_type, nullptr, mask));
                    // COMISS/JA retains the old value only when strictly greater; NaNs replace it.
                    if (!(maximum > value)) maximum = value;
                }
            }
            auto* boolean = New_Bool(maximum > 1.0f);
            if (boolean) { result = Alloc_Lua_Table(); Push(result, boolean); }
        }
    }
    if (target) Release(target);
    if (wrapper) Release(wrapper);
    return result;
}

LuaTable* GameObjectWrapper_Is_Under_Effects_Of_Ability(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!Count(script, params, 1, "Is_Under_Effects_Of_Ability")) return nullptr;
    LuaVar* var = Param(params, 0);
    if (!Kind(var, luascript::type_info::kLuaString)) { Script_Error(script, "Expected an ability name."); return nullptr; }
    Add_Ref(var);
    auto* name = static_cast<LuaString*>(var);
    std::int32_t ability = 0;
    LuaTable* table = nullptr;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, "Unknown ability %s.", name->Value.c_str());
    } else {
        bool value = false;
        bool return_value = true;
        if (ability == 0x1e) {
            auto* combat = reinterpret_cast<CombatFields*>(self->Object->TacticalCombatantData);
            value = combat && combat->Under_Ability_Effect;
        } else if (ability == 0x29) {
            if (Has_Buzz_Droids(self->Object)) {
                void* behavior = self->Object->Get_Interface(0x45);
                if (!behavior) return_value = false;
                else value = tiny::Dword_Field_Equals<0x3c, 0>(behavior);
            }
        } else {
            Script_Error(script, "Cannot query effects of ability %s.", name->Value.c_str());
        }
        if (return_value) table = Return_Variable(self, New_Bool(value));
    }
    Release(var);
    return table;
}

LuaTable* GameObjectWrapper_Get_Position(GameObjectWrapper* self, LuaScriptClass*, LuaTable*) {
    if (!self->Object || !self->Position) return nullptr;
    self->Position->X = self->Object->PositionX;
    self->Position->Y = self->Object->PositionY;
    self->Position->Z = self->Object->PositionZ;
    auto* position = self->Position;
    if (!position) return nullptr;
    return Return_Variable(self, position);
}

LuaTable* GameObjectWrapper_Make_Invulnerable(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (!Count(script, params, 1, "Make_Invulnerable")) return nullptr;
    if (!game::Active_Game_Mode() || !game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error(script, "Cannot change invulnerability on this object."); return nullptr;
    }
    LuaVar* var = Param(params, 0);
    if (!Kind(var, luascript::type_info::kLuaBool)) { Script_Error(script, "Make_Invulnerable requires a boolean."); return nullptr; }
    Add_Ref(var);
    auto* flag = static_cast<LuaBool*>(var);
    if (Is_Team(self->Object)) {
        void* team = self->Object->Get_Interface(0x16);
        if (team) {
            for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
                auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
                if (member) Set_Invulnerable(member, flag->Value);
            }
        }
    } else Set_Invulnerable(self->Object, flag->Value, self);
    Release(var);
    return nullptr;
}

LuaTable* GameObjectWrapper_Play_Animation(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    const auto count = Param_Count(params);
    if (count - 2 > 1) { Script_Error(script, "Play_Animation expects two or three arguments and received %u.", static_cast<unsigned>(count)); return nullptr; }
    LuaVar* name_var = Param(params, 0);
    if (!Kind(name_var, luascript::type_info::kLuaString)) { Script_Error(script, "Expected an animation name."); return nullptr; }
    Add_Ref(name_var);
    auto* name = static_cast<LuaString*>(name_var);
    std::int32_t animation;
    LuaTable* table = nullptr;
    if (!game::Model_Anim_Types()->String_To_Enum(&name->Value, &animation)) {
        Script_Error(script, "Unknown animation %s.", name->Value.c_str());
    } else {
        LuaVar* flag_var = Param(params, 1);
        if (!Kind(flag_var, luascript::type_info::kLuaBool)) Script_Error(script, "The animation loop flag must be a boolean.");
        else {
            Add_Ref(flag_var);
            std::uint32_t index = 0xffff;
            bool valid = true;
            if (Param_Count(params) == 3) {
                LuaVar* number = Param(params, 2);
                if (!Kind(number, luascript::type_info::kLuaNumber)) { Script_Error(script, "Expected a numeric animation index."); valid = false; }
                else {
                    Add_Ref(number);
                    // CVTTSD2SI r64, then the low dword is forwarded.
                    index = static_cast<std::uint32_t>(_mm_cvttsd_si64(_mm_set_sd(static_cast<LuaNumber*>(number)->Value + 0.5)));
                    Release(number);
                }
            }
            if (valid) {
                bool create_status = true;
                if (Is_Team(self->Object)) {
                    void* team = self->Object->Get_Interface(0x16);
                    if (!team) create_status = false;
                    else for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
                        auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
                        if (member) Play(member, animation, index, static_cast<LuaBool*>(flag_var)->Value);
                    }
                } else Play(self->Object, animation, index, static_cast<LuaBool*>(flag_var)->Value);
                if (create_status) {
                    auto* status = static_cast<UnitAnimationBlockStatus*>(game_stl::Game_New(sizeof(UnitAnimationBlockStatus)));
                    if (status) {
                        Construct_Blocking_Status(status);
                        status->Animation = -1;
                        reimpl::use_original_vtable(status, 0x14089a628);
                    }
                    // Original dereferences null here if allocation failed.
                    status->Pool_Index = 0x826;
                    Set_Field30_After_Base_Call_Entry(status, reinterpret_cast<std::uintptr_t>(self), static_cast<std::uint32_t>(animation));
                    table = Return_Variable(self, status);
                }
            }
            Release(flag_var);
        }
    }
    Release(name_var);
    return table;
}

LuaTable* GameObjectWrapper_Set_Single_Ability_Autofire(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (!Count(script, params, 2, "Set_Single_Ability_Autofire")) return nullptr;
    LuaVar* name_var = Param(params, 0);
    if (!Kind(name_var, luascript::type_info::kLuaString)) { Script_Error(script, "Expected an ability name for autofire."); return nullptr; }
    Add_Ref(name_var);
    auto* name = static_cast<LuaString*>(name_var);
    std::int32_t ability = 0;
    if (!game::Unit_Ability_Types()->String_To_Enum(&name->Value, &ability)) {
        Script_Error(script, "Unknown autofire ability %s.", name->Value.c_str());
    } else {
        LuaVar* flag = Param(params, 1);
        if (!Kind(flag, luascript::type_info::kLuaBool)) Script_Error(script, "The autofire flag must be a boolean.");
        else {
            Add_Ref(flag);
            leaf::Set_Ability_State_WC(self->Object, ability, static_cast<LuaBool*>(flag)->Value, reinterpret_cast<std::uint64_t>(script));
            Release(flag);
        }
    }
    Release(name_var);
    return nullptr;
}

LuaTable* GameObjectWrapper_Show_Emitter(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (!Count(script, params, 2, "Show_Emitter")) return nullptr;
    LuaVar* name_var = Param(params, 0);
    if (!Kind(name_var, luascript::type_info::kLuaString)) { Script_Error(script, "Expected an emitter name."); return nullptr; }
    Add_Ref(name_var);
    auto* name = static_cast<LuaString*>(name_var);
    std::int32_t emitter;
    if (!game::Emitter_Types()->String_To_Enum(&name->Value, &emitter)) {
        Script_Error(script, "Unknown emitter %s.", name->Value.c_str());
    } else {
        LuaVar* flag = Param(params, 1);
        if (!Kind(flag, luascript::type_info::kLuaBool)) Script_Error(script, "The emitter visibility flag must be a boolean.");
        else {
            Add_Ref(flag);
            void* model = self->Object->Unknown2A0;
            if (model) leaf::Set_Visibility_State_VS(model, emitter, static_cast<LuaBool*>(flag)->Value);
            Release(flag);
        }
    }
    Release(name_var);
    return nullptr;
}

LuaTable* GameObjectWrapper_Teleport_And_Face(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (!game::Active_Game_Mode() || !game::Active_Game_Mode()->Is_Tactical()) {
        Script_Error(script, "Teleport_And_Face is unavailable here."); return nullptr;
    }
    if (!Count(script, params, 1, "Teleport_And_Face")) return nullptr;
    LuaVar* var = Param(params, 0);
    if (Kind(var, luascript::type_info::kPositionWrapper)) {
        Add_Ref(var);
        Script_Error(script, "Teleport_And_Face needs a position.");
        Release(var);
        return nullptr;
    }
    var = Param(params, 0);
    if (!Kind(var, luascript::type_info::kGameObjectWrapper)) { Script_Error(script, "Teleport_And_Face needs an object."); return nullptr; }
    Add_Ref(var);
    auto* object = static_cast<GameObjectWrapper*>(var)->Object;
    if (!object) Script_Error(script, "The destination object no longer exists.");
    else {
        Forward_Object_Tail(self->Object);
        leaf::Move_Object_And_Children_XN(self->Object, &object->PositionX);
        Set_Object_Position_Pair(self->Object, reinterpret_cast<const float*>(&object->Unknown84));
    }
    Release(var);
    return nullptr;
}

LuaTable* GameObjectWrapper_Unlock_Current_Orders(GameObjectWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (!self->Object) return nullptr;
    auto* owner = static_cast<AIOwnerFields*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), self->Object->OwnerIndex));
    if (!owner) return nullptr;
    if (!tiny::Qword_Field_Nonzero<0x360>(owner)) {
        auto* type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
        Script_Error(script, "Cannot unlock orders for %s without an AI owner.", type->Name.c_str());
    } else if (static_cast<std::uint8_t>(self->Object->Unknown3B4) != 0) {
        auto* type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
        Script_Error(script, "A hero clash has locked orders for %s.", type->Name.c_str());
    } else {
        auto* ai = static_cast<AIPlanFields*>(leaf::Find_Current_Global_Child_ST(owner->AI, static_cast<std::int32_t>(Mode_Type())));
        void* listener = static_cast<PlanFields*>(ai->Plan)->Listener;
        const auto mode = Mode_Type();
        if (mode == game::SubGameModeType::Land && Is_Team(self->Object)) {
            void* team = self->Object->Get_Interface(0x16);
            if (team) for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
                auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
                if (member) Unlock(member, listener, script, true);
            }
        } else {
            if (!static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(self->Object))) {
                auto* type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
                Script_Message(script, "Orders for %s are already unlocked.", type->Name.c_str());
            } else {
                leaf::Lock_Current_Orders_ZH(self->Object, false);
                auto* signal = static_cast<SignalGeneratorClass*>(self->Object);
                void* listener_base = Listener_Base(listener);
                void* manager = statics::Signal_Generator();
                Find_Dword_Key_Or_Return_Self_JZ(manager, signal, listener_base, 10);
                signal = static_cast<SignalGeneratorClass*>(self->Object);
                listener_base = Listener_Base(listener);
                manager = statics::Signal_Generator();
                Find_Dword_Key_Or_Return_Self_JZ(manager, signal, listener_base, 11);
            }
        }
    }
    return nullptr;
}

LuaTable* LuaFOWRevealCommandClass_Disable_Rendering(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) { Script_Error_VR(script, "LuaFOWRevealCommandClass -- Command only valid in a tactical game."); return nullptr; }
    bool disable = false;
    if (Param_Count(params) != 0) {
        LuaVar* var = Param(params, 0);
        if (Kind(var, luascript::type_info::kLuaBool)) Add_Ref(var);
        else var = nullptr;
        // The original faults for an invalid argument instead of reporting an error.
        disable = !static_cast<LuaBool*>(var)->Value;
        Release(var);
    }
    engine::visibility::Fog_Of_War_Enabled() = disable;
    engine::graphics::Set_Fog_Of_War_Rendering(static_cast<std::uint8_t>(disable));
    return nullptr;
}

LuaTable* LuaFOWRevealCommandClass_Temporary_Reveal(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (!game::Active_Game_Mode()->Is_Tactical()) { Script_Error_VR(script, "LuaFOWRevealCommandClass -- Command only valid in a tactical game."); return nullptr; }
    if (Param_Count(params) < 2) { Script_Error_VR(script, "LuaFOWRevealCommandClass -- Requires 2 parameters: (player, object, [radius])."); return nullptr; }
    LuaVar* player_var = Param(params, 0);
    if (!Kind(player_var, luascript::type_info::kPlayerWrapper)) { Script_Error_VR(script, "LuaFOWRevealCommandClass -- Expected player object as first parameter."); return nullptr; }
    Add_Ref(player_var);
    return engine::lua::With_Reference(player_var,[&]() -> LuaTable* {
    LuaVar* object_var = Param(params, 1);
    if (!Kind(object_var, luascript::type_info::kGameObjectWrapper)) Script_Error_VR(script, "LuaFOWRevealCommandClass -- Expected object as 2nd parameter.");
    else {
        Add_Ref(object_var);
        return engine::lua::With_Reference(object_var,[&]() -> LuaTable* {
        LuaVar* radius_var = nullptr;
        return engine::lua::With_Reference(radius_var,[&]() -> LuaTable* {
        float radius = 0.0f;
        bool valid = true;
        if (Param_Count(params) > 2) {
            LuaVar* candidate = Param(params, 2);
            if (!Kind(candidate, luascript::type_info::kLuaNumber)) { Script_Error_VR(script, "LuaFOWRevealCommandClass -- Expected number as 3rd parameter."); valid = false; }
            else { radius_var=candidate; Add_Ref(radius_var); radius = static_cast<float>(static_cast<LuaNumber*>(radius_var)->Value); }
        }
        if (valid) {
            auto* object = static_cast<GameObjectWrapper*>(object_var)->Object;
            auto* player = reinterpret_cast<PlayerFields*>(static_cast<PlayerWrapper*>(player_var)->Player);
            leaf::Mark_Object_Grid_Circle_ABP(game::Active_Game_Mode(), player->ID, object, radius);

        }
        return nullptr;
        });
        });
    }
    return nullptr;
    });
}
} // namespace leaf

REIMPL_REPLACE(0x14057b2a0, leaf::GameObjectWrapper_Is_Ability_Active);
REIMPL_REPLACE(0x14057b410, leaf::GameObjectWrapper_Is_Ability_Autofire);
REIMPL_REPLACE(0x14057b580, leaf::GameObjectWrapper_Is_Ability_Ready);
REIMPL_REPLACE(0x14057bb60, leaf::GameObjectWrapper_Is_Good_Against);
REIMPL_REPLACE(0x14057c600, leaf::GameObjectWrapper_Is_Under_Effects_Of_Ability);
REIMPL_REPLACE(0x14057d220, leaf::GameObjectWrapper_Get_Position);
REIMPL_REPLACE(0x14057d550, leaf::GameObjectWrapper_Make_Invulnerable);
REIMPL_REPLACE(0x14057e6c0, leaf::GameObjectWrapper_Play_Animation);
REIMPL_REPLACE(0x140580750, leaf::GameObjectWrapper_Set_Single_Ability_Autofire);
REIMPL_REPLACE(0x140581120, leaf::GameObjectWrapper_Show_Emitter);
REIMPL_REPLACE(0x140581ac0, leaf::GameObjectWrapper_Teleport_And_Face);
REIMPL_REPLACE(0x140581fd0, leaf::GameObjectWrapper_Unlock_Current_Orders);
REIMPL_REPLACE(0x1406a53b0, leaf::LuaFOWRevealCommandClass_Disable_Rendering);
REIMPL_REPLACE(0x1406a5cf0, leaf::LuaFOWRevealCommandClass_Temporary_Reveal);
