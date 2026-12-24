#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/lua/lua_bb/leaf_api_lua_bb.hpp"

#include <immintrin.h>
#include "game/foundation/random_hash.hpp"
#include "game/lua/fleet_event.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"

namespace {
using namespace luascript;

const char* Text(std::uintptr_t address) { return reimpl::at<const char>(address); }
bool Is_Argument(LuaVar* value, std::uintptr_t type) {
    return value != nullptr && Is_Kind_Of(value, type);
}
GameObjectClass* Wrapped_Object(GameObjectWrapper* wrapper) {
    return reinterpret_cast<GameObjectClass*>(tiny::Get_Qword_Field<0x60>(wrapper));
}

// SmartPtr dynamic cast: preserve the temporary's references, including
// the extra AddRef preceding the type query in the cinematic/random commands.
LuaVar* Retain_Cast(LuaVar* value, std::uintptr_t type) {
    if (value == nullptr) return nullptr;
    Add_Ref(value);
    LuaVar* result = Is_Kind_Of(value, type) ? value : nullptr;
    if (result != nullptr) Add_Ref(result);
    Release(value);
    return result;
}

LuaNumber* Replace_Number(LuaNumber*& current, LuaVar* value) {
    if (value != nullptr) Add_Ref(value);
    auto* next = Is_Argument(value, luascript::type_info::kLuaNumber) ? static_cast<LuaNumber*>(value) : nullptr;
    if (current != next) {
        if (current != nullptr) Release(current);
        current = next;
        if (current != nullptr) Add_Ref(current);
    }
    if (value != nullptr) Release(value);
    return current;
}

LuaTable* Push_Result(LuaVar* value) {
    if (value == nullptr) return nullptr;
    LuaTable* result = Alloc_Lua_Table();
    Push(result, value);
    return result;
}

LuaNumber* Random_Number(std::int32_t low, std::int32_t high) {
    auto* result = static_cast<LuaNumber*>(game_stl::Game_New(sizeof(LuaNumber)));
    if (result == nullptr) return nullptr;
    const std::int32_t sample = foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), low, high);
    result->RefCount = 0;
    engine::lua::Initialize_Number_Header(result);
    // cvtdq2ps then cvtps2pd: rounding to float is observable for large bounds.
    result->Value = static_cast<double>(static_cast<float>(sample));
    return result;
}

// PlayerClass: Get_Enemy reads its optional matching-element owner at +0x360.
struct EnemyPlayerFields {
    std::uint8_t Padding00[0x360];
    void* Matching_Element_Owner;
};
static_assert(offsetof(EnemyPlayerFields, Matching_Element_Owner) == 0x360);
struct PlayerCacheNode {
    std::uint8_t Padding00[0x20];
    PlayerWrapper* Wrapper;
};
static_assert(offsetof(PlayerCacheNode, Wrapper) == 0x20);
struct PlayerCacheKey {
    void* Player;
    LuaScriptClass* Script;
    std::uint64_t Zero;
};
static_assert(offsetof(PlayerCacheKey, Player) == 0);
static_assert(offsetof(PlayerCacheKey, Script) == 8);
static_assert(offsetof(PlayerCacheKey, Zero) == 0x10);
struct PlayerCacheResult {
    PlayerCacheNode* Node;
    bool Inserted;
};
static_assert(offsetof(PlayerCacheResult, Node) == 0);
static_assert(offsetof(PlayerCacheResult, Inserted) == 8);
// PlayerWrapper's cache back-reference, written on cache insertion.
struct PlayerWrapperCacheFields {
    std::uint8_t Padding00[0x30];
    LuaScriptClass* Script;
};
static_assert(offsetof(PlayerWrapperCacheFields, Script) == 0x30);

// GameObjectTypeClass: Get_Bribe_Cost loads base cost and the bribing
// object's two planet-dependent multipliers at these offsets.
struct BribeTypeFields {
    std::uint8_t Padding00[0x2358];
    std::int32_t Base_Bribe_Cost;
    std::uint8_t Padding235C[0x84];
    float Unoccupied_Planet_Multiplier;
    float Occupied_Planet_Multiplier;
};
static_assert(offsetof(BribeTypeFields, Base_Bribe_Cost) == 0x2358);
static_assert(offsetof(BribeTypeFields, Unoccupied_Planet_Multiplier) == 0x23e0);
static_assert(offsetof(BribeTypeFields, Occupied_Planet_Multiplier) == 0x23e4);
// PlanetaryDataPackClass: -1 in +0x2f4 selects the unoccupied multiplier.
struct BribePlanetFields {
    std::uint8_t Padding00[0x2f4];
    std::int32_t Occupant;
};
static_assert(offsetof(BribePlanetFields, Occupant) == 0x2f4);

// GalacticFreeStoreClass::Move_Object: AI context is at +0x38 and
// its pending SmartPtr<FreeStoreMovementBlockStatus> vector is at +0x138.
struct AIContextLink {
    std::uint8_t Padding00[0x28];
    AIContextLink* Link;
};
static_assert(offsetof(AIContextLink, Link) == 0x28);
struct FreeStoreFields {
    std::uint8_t Padding00[0x38];
    AIContextLink* Context;
    std::uint8_t Padding40[0xf8];
    game_stl::Vector<LuaVar*> Pending_Moves;
};
static_assert(offsetof(FreeStoreFields, Context) == 0x38);
static_assert(offsetof(FreeStoreFields, Pending_Moves) == 0x138);
struct MovementPlayerFields {
    std::uint8_t Padding00[0x4c];
    std::uint32_t ID;
};
static_assert(offsetof(MovementPlayerFields, ID) == 0x4c);
struct ModeOwnerFields {
    std::uint8_t Padding00[0x18];
    void* Owner;
};
static_assert(offsetof(ModeOwnerFields, Owner) == 0x18);
// Fleet behavior's owner argument is explicitly loaded before 0x140432730.
struct FleetBehaviorFields {
    std::uint8_t Padding00[0x28];
    void* Object;
};
static_assert(offsetof(FleetBehaviorFields, Object) == 0x28);
// GameObjectClass interface-map bytes: 0xff means interface absent.
struct MovementObjectFlags {
    std::uint8_t Padding00[0x335];
    std::uint8_t Planet;
    std::uint8_t Fleet;
    std::uint8_t Land_Unit;
};
static_assert(offsetof(MovementObjectFlags, Planet) == 0x335);
static_assert(offsetof(MovementObjectFlags, Fleet) == 0x336);
static_assert(offsetof(MovementObjectFlags, Land_Unit) == 0x337);
// GameObjectTypeClass's internal name used by the blockade warning.
struct MovementTypeFields {
    std::uint8_t Padding00[0xf8];
    game_stl::String Name;
};
static_assert(offsetof(MovementTypeFields, Name) == 0xf8);
MovementObjectFlags* Interfaces(GameObjectClass* object) {
    return reinterpret_cast<MovementObjectFlags*>(object);
}
AIContextLink* Movement_Owner(FreeStoreFields* store) {
    return store->Context->Link->Link;
}
std::uint32_t Movement_Player_ID(FreeStoreFields* store) {
    return reinterpret_cast<MovementPlayerFields*>(Movement_Owner(store)->Link)->ID;
}
// Both camera commands reuse one retained numeric parameter across their
// reads. Invalid numbers report an error and leave the corresponding default.
void Read_Camera_Float(LuaNumber*& number, LuaTable* params, std::uint64_t index,
                       LuaScriptClass* script, std::uintptr_t error, float& output) {
    Replace_Number(number, Param(params, index));
    if (number == nullptr) Script_Error(script, Text(error));
    else output = static_cast<float>(number->Value);
}
void Read_Camera_Flag(LuaNumber*& number, LuaTable* params, std::uint64_t index,
                      LuaScriptClass* script, std::uintptr_t error, bool& output) {
    Replace_Number(number, Param(params, index));
    if (number == nullptr) Script_Error(script, Text(error));
    else output = number->Value > 0.0;
}
}

namespace leaf {
using namespace luascript;

LuaTable* LuaGameRandom_Function_Call(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) == 0) return Push_Result(Random_Number(0, 0xffff));
    auto* first = static_cast<LuaNumber*>(Retain_Cast(Param(params, 0), luascript::type_info::kLuaNumber));
    if (first == nullptr) {
        Script_Error(script, Text(0x140898880));
        return Push_Result(Random_Number(0, 0xffff));
    }
    const std::int32_t low = _mm_cvttsd_si32(_mm_set_sd(first->Value));
    LuaTable* result;
    if (Param_Count(params) == 1) {
        result = Return_Variable(self, Random_Number(0, low));
    } else {
        auto* second = static_cast<LuaNumber*>(Retain_Cast(Param(params, 1), luascript::type_info::kLuaNumber));
        if (second == nullptr) {
            Script_Error(script, Text(0x1408988b8));
            result = Return_Variable(self, Random_Number(0, low));
        } else {
            const std::int32_t high = _mm_cvttsd_si32(_mm_set_sd(second->Value));
            result = Return_Variable(self, Random_Number(low, high));
            Release(second);
        }
    }
    Release(first);
    return result;
}
REIMPL_REPLACE(0x1405423a0, leaf::LuaGameRandom_Function_Call);

LuaTable* LuaSetCinematicTargetKey_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if (Param_Count(params) < 8) {
        leaf::Script_Error_VR(script, "LuaSetCinematicTargetKey -- Expected 8 parameters");
        return nullptr;
    }
    float position[3] = {1e18f, 1e18f, 1e18f};
    leaf::Resolve_Wrapper_Position_PU(Param(params, 0), position, nullptr);
    if (position[0] == 1e18f && position[1] == 1e18f && position[2] == 1e18f) {
        leaf::Lua_Warning_WA(script, "LuaSetCinematicTargetKey -- Invalid parameter 1, expected a position.");
        return nullptr;
    }
    LuaNumber* number=nullptr;
    LuaVar* object=nullptr;
    return engine::lua::With_Reference(number,[&]()->LuaTable* {
    return engine::lua::With_Reference(object,[&]()->LuaTable* {
        // Retain the query temporary separately from the reusable numeric owner.
        // Cleanup covers both C++ exceptions and the VM's nonlocal error exit.
        auto replace=[&](std::uint64_t index) {
            LuaVar* value=Param(params,index);if(value)Add_Ref(value);
            engine::lua::With_Reference(value,[&] {
                auto* next=Is_Argument(value,luascript::type_info::kLuaNumber)?static_cast<LuaNumber*>(value):nullptr;
                if(number!=next){if(number)Release(number);number=next;if(number)Add_Ref(number);}
            });
        };
        auto readFloat=[&](std::uint64_t index,const char* diagnostic,float& output) {
            replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=static_cast<float>(number->Value);
        };
        auto readFlag=[&](std::uint64_t index,const char* diagnostic,bool& output) {
            replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=number->Value>0.0;
        };
        float a=0,b=0,c=0;bool polar=false,flag=false,attached=false;
        readFloat(1,"LuaSetCinematicTargetKey -- Invalid parameter 2, expected a float",a);
        readFloat(2,"LuaSetCinematicTargetKey -- Invalid parameter 3, expected a float",b);
        readFloat(3,"LuaSetCinematicTargetKey -- Invalid parameter 4, expected a float",c);
        readFlag(4,"LuaSetCinematicTargetKey -- Invalid parameter 5, expected a float",polar);
        GameObjectClass* target=nullptr;LuaVar* value=Param(params,5);
        if(Is_Argument(value,luascript::type_info::kGameObjectWrapper)){object=value;Add_Ref(object);target=Wrapped_Object(static_cast<GameObjectWrapper*>(object));}
        readFlag(6,"LuaSetCinematicTargetKey -- Invalid parameter 7, expected a float",flag);
        readFlag(7,"LuaSetCinematicTargetKey -- Invalid parameter 8, expected a float",attached);
        leaf::Global_Rotation_Key_QQ(engine::ui::Modal_State(),position,a,b,c,polar,target,flag,attached);
        return nullptr;
    });
    });
}
REIMPL_REPLACE(0x1405442e0, leaf::LuaSetCinematicTargetKey_Function_Call);

LuaTable* LuaTransitionCinematicCameraKey_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if(Param_Count(params)<9){leaf::Script_Error_VR(script,"LuaTransitionCinematicCameraKey -- Expected 9 parameters");return nullptr;}
    float position[3]={1e18f,1e18f,1e18f};leaf::Resolve_Wrapper_Position_PU(Param(params,0),position,nullptr);
    if(position[0]==1e18f&&position[1]==1e18f&&position[2]==1e18f){leaf::Lua_Warning_WA(script,"LuaTransitionCinematicCameraKey -- Invalid parameter 1, expected a position.");return nullptr;}
    LuaNumber* number=nullptr;LuaVar* wrapper=nullptr;
    return engine::lua::With_Reference(number,[&]()->LuaTable* {
    return engine::lua::With_Reference(wrapper,[&]()->LuaTable* {
        auto replace=[&](std::uint64_t index){LuaVar* value=Param(params,index);if(value)Add_Ref(value);
            engine::lua::With_Reference(value,[&]{auto* next=Is_Argument(value,luascript::type_info::kLuaNumber)?static_cast<LuaNumber*>(value):nullptr;
                if(number!=next){if(number)Release(number);number=next;if(number)Add_Ref(number);}});
        };
        auto readFloat=[&](std::uint64_t index,const char* diagnostic,float& output){replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=static_cast<float>(number->Value);};
        auto readFlag=[&](std::uint64_t index,const char* diagnostic,bool& output){replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=number->Value>0.0;};
        float duration=0,x=0,y=0,z=0;bool polar=false,flag=false,attached=false;
        readFloat(1,"LuaTransitionCinematicCameraKey -- Invalid parameter 2, expected a float",duration);
        readFloat(2,"LuaTransitionCinematicCameraKey -- Invalid parameter 3, expected a float",x);
        readFloat(3,"LuaTransitionCinematicCameraKey -- Invalid parameter 4, expected a float",y);
        readFloat(4,"LuaTransitionCinematicCameraKey -- Invalid parameter 5, expected a float",z);
        readFlag(5,"LuaTransitionCinematicCameraKey -- Invalid parameter 6, expected a float",polar);
        LuaVar* value=Param(params,6);GameObjectClass* object=nullptr;
        if(Is_Argument(value,luascript::type_info::kGameObjectWrapper)){wrapper=value;Add_Ref(wrapper);object=Wrapped_Object(static_cast<GameObjectWrapper*>(wrapper));}
        readFlag(7,"LuaTransitionCinematicCameraKey -- Invalid parameter 8, expected a float",flag);
        readFlag(8,"LuaTransitionCinematicCameraKey -- Invalid parameter 9, expected a float",attached);
        leaf::Forward_Global_Movement_QW(engine::ui::Modal_State(),position,duration,x,y,z,polar,object,flag,attached);
        return nullptr;
    });
    });
}
REIMPL_REPLACE(0x140544fc0, leaf::LuaTransitionCinematicCameraKey_Function_Call);

LuaTable* PlayerWrapper_Get_Enemy(PlayerWrapper* self, LuaScriptClass* script, LuaTable*) {
    if (self->Player == nullptr) return nullptr;
    auto* player = reinterpret_cast<EnemyPlayerFields*>(self->Player);
    void* enemy = player->Matching_Element_Owner != nullptr
        ? Lookup_Matching_Element_Owner_Entry(player->Matching_Element_Owner)
        : static_cast<void*>(leaf::First_Player_With_Flag_OS(self->Player));
    if (enemy == nullptr) return nullptr;
    return Return_Variable(self,static_cast<PlayerWrapper*>(engine::lua::Wrap_Player(enemy,script)));
}
REIMPL_REPLACE(0x1406028d0, leaf::PlayerWrapper_Get_Enemy);

LuaTable* GameObjectTypeWrapper_Get_Bribe_Cost(GameObjectTypeWrapper* self, LuaScriptClass* script, LuaTable* params) {
    float cost = static_cast<float>(reinterpret_cast<BribeTypeFields*>(self->Type)->Base_Bribe_Cost);
    const bool no_params = Param_Count(params) == 0;
    GameObjectClass* planet = nullptr;
    if (!no_params) planet = static_cast<GameObjectClass*>(leaf::Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
    if (no_params || planet == nullptr) return Return_Variable(self,New_Number(static_cast<double>(cost)));
    LuaVar* value = Param(params, 0);
    if (!Is_Argument(value, luascript::type_info::kGameObjectWrapper)) {
        Script_Error(script, Text(0x1408abb60));
        return nullptr;
    }
    Add_Ref(value);
    auto* object = static_cast<GameObjectWrapper*>(value);
    LuaTable* result = nullptr;
    if (Wrapped_Object(object) == nullptr) {
        Script_Error(script, Text(0x1408abbd0));
    } else if (planet->PlanetaryData != nullptr) {
        const bool unoccupied = reinterpret_cast<BribePlanetFields*>(planet->PlanetaryData)->Occupant == -1;
        const auto* type = static_cast<BribeTypeFields*>(Wrapped_Object(object)->Type);
        cost *= unoccupied ? type->Unoccupied_Planet_Multiplier : type->Occupied_Planet_Multiplier;
        result = Return_Variable(self, New_Number(static_cast<double>(cost)));
    }
    Release(value);
    return result;
}
REIMPL_REPLACE(0x1406053e0, leaf::GameObjectTypeWrapper_Get_Bribe_Cost);

LuaTable* GalacticFreeStoreClass_Move_Object(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    auto* store = reinterpret_cast<FreeStoreFields*>(self);
    const bool pause_count = *engine::modes::Manager_Field<std::int32_t,0x2c>() > 0;
    bool paused = false;
    if (*engine::modes::Manager_Field<std::uint8_t,0xf0>() != 0 ||
        static_cast<std::int32_t>(audio::Speech_Field<game_stl::Vector<void*>,0x60>()->size()) != 0) {
        if (!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
            paused = Has_Current_Owner_Record_BZ(reinterpret_cast<ModeOwnerFields*>(game::Active_Game_Mode())->Owner);
        }
    }
    if (paused || pause_count) {
        Script_Message(script, "GalacticFreeStoreClass::Move_To -- Galactic mode is currently paused.  Move not possible, try again later.");
        return Push_Result(New_Bool(false));
    }
    const std::uint64_t count = Param_Count(params);
    if (count < 2) {
        Script_Error(script, "GalacticFreeStoreClass::Move_To -- Only %d parameters provided, needed 2", count);
        return Push_Result(New_Bool(false));
    }
    LuaVar* target_value = Param(params, 1);
    auto* target = Is_Argument(target_value, luascript::type_info::kAITargetLocationWrapper)
        ? static_cast<AITargetLocationWrapper*>(target_value) : nullptr;
    LuaVar* object_value = Param(params, 0);
    auto* object = Is_Argument(object_value, luascript::type_info::kGameObjectWrapper)
        ? static_cast<GameObjectWrapper*>(object_value) : nullptr;
    GameObjectClass* destination = nullptr;
    if (target != nullptr) destination = target->Target->Get_Target_Object();
    if (destination == nullptr) {
        LuaVar* value = Param(params, 1);
        if (Is_Argument(value, luascript::type_info::kGameObjectWrapper)) destination = Wrapped_Object(static_cast<GameObjectWrapper*>(value));
    }
    if (object == nullptr || Wrapped_Object(object) == nullptr ||
        !Find_Object_Keyed_Node_Flag_JM(self, Wrapped_Object(object), std::uint64_t{0}, std::uint8_t{1})) {
        Script_Error(script, "GalacticFreeStoreClass::Move_To -- Parameter 1 is not a valid freestore object.");
        return Push_Result(New_Bool(false));
    }
    if (destination == nullptr) {
        Script_Error(script, "GalacticFreeStoreClass::Move_To -- Parameter 2 is not a valid destination.");
        return Return_Variable(self, New_Bool(false));
    }
    GameObjectClass* restricted = Wrapped_Object(object)->Unknown2B0;
    if (restricted != nullptr) {
        if (Interfaces(restricted)->Planet == 0xff) {
            if (Interfaces(restricted)->Fleet == 0xff) restricted = nullptr;
            else restricted = restricted->Unknown2B0;
        }
        if (restricted != nullptr) {
            void* behavior = restricted->Get_Interface(3);
            if (behavior != nullptr && Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(behavior), restricted) == 0) {
                Script_Message(script, "GalacticFreeStoreClass::Move_To -- Unit is on a restricted planet and cannot be moved.");
                return Return_Variable(self, New_Bool(false));
            }
        }
    }
    if (static_cast<bool>(leaf::Candidate_Already_Handled_NF(self, Wrapped_Object(object)))) {
        Script_Message(script, "GalacticFreeStoreClass::Move_To -- Unit is already in the middle of a move.");
        return Return_Variable(self, New_Bool(false));
    }
    if (Wrapped_Object(object)->Unknown2B0 == destination) return Return_Variable(self, New_Bool(true));
    if (Wrapped_Object(object)->Unknown2B0->Unknown2B0 == destination) return Return_Variable(self, New_Bool(true));

    GameObjectClass* moving = Wrapped_Object(object);
    if (Interfaces(moving)->Land_Unit != 0xff) {
        GameObjectClass* planet = moving->Unknown2B0;
        if (planet != nullptr && Interfaces(planet)->Planet != 0xff) {
            void* behavior = planet->Get_Interface(3);
            if (First_Eligible_Team_Object_Is_Hostile_CC(behavior, planet)) {
                auto* type = static_cast<MovementTypeFields*>(Wrapped_Object(object)->Unknown2B0->Type);
                Script_Message(script, "GalacticFreeStoreClass::Move_To -- Unit cannot be launched into orbit, %s must be under blockade.", type->Name.c_str());
                return Return_Variable(self, New_Bool(false));
            }
            const auto planet_id = static_cast<std::uint32_t>(planet->Unknown50);
            const auto unit_id = static_cast<std::uint32_t>(moving->Unknown50);
            engine::lua::Execute_Fleet_Event(planet_id, planet_id, unit_id, 4, Movement_Player_ID(store));
            engine::lua::Execute_Fleet_Event(planet_id, 0x3fffff, unit_id, 0, Movement_Player_ID(store));
        }
    }
    GameObjectClass* fleet = Wrapped_Object(object)->Unknown2B0;
    if (fleet == nullptr || Interfaces(fleet)->Fleet == 0xff) {
        Script_Error(script, "GalacticFreeStoreClass::Move_To -- Can't get object's fleet.");
        return Return_Variable(self, New_Bool(false));
    }
    void* fleet_behavior = fleet->Get_Interface(4);
    if (tiny::Get_Dword_Through_Second<0xc0, 0x18>(fleet_behavior, static_cast<FleetBehaviorFields*>(fleet_behavior)->Object) > 1) {
        GameObjectClass* planet = fleet->Unknown2B0;
        const std::uint32_t player_id = Movement_Player_ID(store);
        const auto planet_id = static_cast<std::uint32_t>(planet->Unknown50);
        const auto unit_id = static_cast<std::uint32_t>(Wrapped_Object(object)->Unknown50);
        engine::lua::Execute_Fleet_Event(planet_id, static_cast<std::uint32_t>(fleet->Unknown50), unit_id, 2, player_id);
        engine::lua::Execute_Fleet_Event(planet_id, 0x3fffff, unit_id, 0, player_id);
        fleet = Wrapped_Object(object)->Unknown2B0;
        if (fleet == nullptr || Interfaces(fleet)->Fleet == 0xff) {
            Script_Error(script, "GalacticFreeStoreClass::Move_To -- Can't get object's fleet.");
            return Return_Variable(self, New_Bool(false));
        }
    }
    auto* status = static_cast<LuaUserVar*>(game_stl::Game_New(0x68));
    if (status != nullptr) status = static_cast<LuaUserVar*>(Construct_Free_Store_Movement_Status_CY(status));
    // The native code also stores through null after allocation failure.
    status->Pool_Index = 0x814;
    AIContextLink* owner = Movement_Owner(store);
    auto* destination_wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(destination, script, true));
    auto* fleet_wrapper = static_cast<LuaVar*>(leaf::Wrap_Game_Object_RP(fleet, script, true));
    const bool next_hop=leaf::Initialize_Transit_Status_UW(status, fleet_wrapper, destination_wrapper, owner->Link, 0.0f);
    if(engine::development::Background()&&engine::development::Environment("EAW_FORK_CONFLICT_EXPLORE")=="1"){
        std::fprintf(stderr,"Fork AI movement status initialized: next_hop=%u type=%u fleet=%u destination=%u\n",unsigned(next_hop),status->Pool_Index,static_cast<unsigned>(fleet->Unknown50),static_cast<unsigned>(destination->Unknown50));std::fflush(stderr);
    }
    LuaVar* temporary = status;
    Add_Ref(temporary);
    if (store->Pending_Moves.Last != store->Pending_Moves.End) {
        *store->Pending_Moves.Last = temporary;
        Add_Ref(temporary);
        ++store->Pending_Moves.Last;
    } else {
        leaf::Insert_Reference_SV(&store->Pending_Moves, store->Pending_Moves.Last, &temporary);
    }
    Release(temporary);
    return Return_Variable(self, New_Bool(true));
}
REIMPL_REPLACE(0x14068f5b0, leaf::GalacticFreeStoreClass_Move_Object);
}
