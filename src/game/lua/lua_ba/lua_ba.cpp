#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/lua/cleanup.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_lua_ba.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"

namespace {
using namespace luascript;
const char* Text(std::uintptr_t va) { return reimpl::at<const char>(va); }
bool Is(LuaVar* value, std::uintptr_t type) { return value && Is_Kind_Of(value, type); }
LuaVar* Retain_As(LuaVar* value, std::uintptr_t type) {
    if (!Is(value, type)) return nullptr;
    Add_Ref(value);
    return value;
}
void Drop(LuaVar* value) { if (value) Release(value); }
// GameObjectTypeClass: the diagnostic name read by Lock_Tech and movement commands.
struct TypeFields { std::uint8_t Padding[0xf8]; game_stl::String Name; };
static_assert(offsetof(TypeFields, Name) == 0xf8);
// GameObjectClass interface-presence bytes, tested directly in the original.
struct ObjectFlags {
    std::uint8_t Padding[0x335]; std::uint8_t Planet_Interface;
    std::uint8_t Padding336[0x12]; std::uint8_t Team_Interface;
};
static_assert(offsetof(ObjectFlags, Planet_Interface) == 0x335);
static_assert(offsetof(ObjectFlags, Team_Interface) == 0x348);
// MovementCoordinatorClass: the vector checked after adding objects.
struct CoordinatorFields { std::uint8_t Padding[0x28]; game_stl::Vector<GameObjectClass*> Objects; };
static_assert(offsetof(CoordinatorFields, Objects) == 0x28);
// GameModeClass +0x18 is its object-selection manager; PlayerClass +0x4c is its ID.
struct ModeFields { std::uint8_t Padding[0x18]; leaf_c::Entry72Owner* Selection_Manager; };
struct PlayerFields { std::uint8_t Padding[0x4c]; std::int32_t ID; };
static_assert(offsetof(ModeFields, Selection_Manager) == 0x18);
static_assert(offsetof(PlayerFields, ID) == 0x4c);
// Selection entry: embedded sentinel at +8, traversed through Next (+8).
struct SelectionNode { void* Previous; SelectionNode* Next; void* Unknown10; MultiLinkedListMember* Member; };
struct SelectionEntry { std::uint64_t Unknown; SelectionNode Head; };
static_assert(offsetof(SelectionNode, Next) == 8);
static_assert(offsetof(SelectionNode, Member) == 0x18);
static_assert(offsetof(SelectionEntry, Head) == 8);
// Best_Of follows these three separate objects, then reads perception IDs at +0x478.
struct ForceOwnerFields { std::uint8_t Padding[0x28]; void* Owner; };
struct ForceOwnerLink { std::uint8_t Padding[0x38]; ForceOwnerFields* Context; };
struct ForceOwnerResult { std::uint8_t Padding[0x28]; ForceOwnerLink* Link; };
struct ForcePlayerFields { std::uint8_t Padding[0x58]; void* Wrapper; };
static_assert(offsetof(ForcePlayerFields, Wrapper) == 0x58);
struct PerceptionIDFields { std::uint8_t Padding[0x478]; std::int32_t ID; };
struct PlanetFields { std::uint8_t Padding[0x354]; std::int32_t ID; };
static_assert(offsetof(ForceOwnerFields, Owner) == 0x28);
static_assert(offsetof(ForceOwnerLink, Context) == 0x38);
static_assert(offsetof(ForceOwnerResult, Link) == 0x28);
static_assert(offsetof(PerceptionIDFields, ID) == 0x478);
static_assert(offsetof(PlanetFields, ID) == 0x354);
struct PerceptionContext {
    std::uint8_t Map[0x40]; void* Owner; game::AITargetLocationClass* Target; void* Player;
};
static_assert(offsetof(PerceptionContext, Map) == 0);
static_assert(offsetof(PerceptionContext, Owner) == 0x40);
static_assert(offsetof(PerceptionContext, Target) == 0x48);
static_assert(offsetof(PerceptionContext, Player) == 0x50);
static_assert(sizeof(PerceptionContext) == 0x58);
// Movement destination record, initialized by both movement bindings (0x68 bytes).
struct MovementDestination {
    float Position[3]; std::uint32_t Zero0C;
    std::uint32_t Zero10, Zero14; float Offset[3]; std::int32_t Kind;
    GameObjectClass* Target; std::uint64_t Zero30, Zero38; std::uint32_t Zero40; float Facing;
    std::uint32_t Flags, Avoidance, Zero50; float Distance;
    std::uint32_t Zero58; bool Flag5C, Flag5D;
    std::uint8_t Flag5E, Flag5F, Flag60, Flag61, Flag62, Flag63;
};
static_assert(offsetof(MovementDestination, Position) == 0);
static_assert(offsetof(MovementDestination, Zero0C) == 0xc);
static_assert(offsetof(MovementDestination, Zero10) == 0x10);
static_assert(offsetof(MovementDestination, Zero14) == 0x14);
static_assert(offsetof(MovementDestination, Offset) == 0x18);
static_assert(offsetof(MovementDestination, Kind) == 0x24);
static_assert(offsetof(MovementDestination, Target) == 0x28);
static_assert(offsetof(MovementDestination, Zero30) == 0x30);
static_assert(offsetof(MovementDestination, Zero38) == 0x38);
static_assert(offsetof(MovementDestination, Zero40) == 0x40);
static_assert(offsetof(MovementDestination, Facing) == 0x44);
static_assert(offsetof(MovementDestination, Flags) == 0x48);
static_assert(offsetof(MovementDestination, Avoidance) == 0x4c);
static_assert(offsetof(MovementDestination, Zero50) == 0x50);
static_assert(offsetof(MovementDestination, Distance) == 0x54);
static_assert(offsetof(MovementDestination, Zero58) == 0x58);
static_assert(offsetof(MovementDestination, Flag5C) == 0x5c);
static_assert(offsetof(MovementDestination, Flag5D) == 0x5d);
static_assert(offsetof(MovementDestination, Flag5E) == 0x5e);
static_assert(offsetof(MovementDestination, Flag5F) == 0x5f);
static_assert(offsetof(MovementDestination, Flag60) == 0x60);
static_assert(offsetof(MovementDestination, Flag61) == 0x61);
static_assert(offsetof(MovementDestination, Flag62) == 0x62);
static_assert(offsetof(MovementDestination, Flag63) == 0x63);
static_assert(sizeof(MovementDestination) == 0x68);
MovementDestination Destination() {
    MovementDestination result{};
    result.Offset[0] = result.Offset[1] = result.Offset[2] = 1e18f;
    result.Avoidance = 0x3f; result.Distance = 1e18f;
    result.Flag60 = 1; result.Flag63 = 1;
    return result;
}
void Signal(GameObjectClass* object) {
    leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),
        static_cast<SignalGeneratorClass*>(object), std::int32_t{11}, std::uintptr_t{0});
}
void Add_Object(void* system, game::MovementCoordinatorClass* coordinator, GameObjectClass* object) {
    leaf::Remove_Object_From_Coordinators_NM(system, object);
    Signal(object);
    coordinator->Add_Object(object, false);
}
}

namespace leaf {
using namespace luascript;
namespace type_info = luascript::type_info;
LuaTable* LuaTransitionCinematicTargetKey_Function_Call(LuaUserVar*, LuaScriptClass* script, LuaTable* params) {
    if(Param_Count(params)<9){leaf::Script_Error_VR(script,"LuaTransitionCinematicTargetKey -- Expected 9 parameters");return nullptr;}
    float position[3]={1e18f,1e18f,1e18f};leaf::Resolve_Wrapper_Position_PU(Param(params,0),position,nullptr);
    if(position[0]==1e18f&&position[1]==1e18f&&position[2]==1e18f){leaf::Lua_Warning_WA(script,"LuaTransitionCinematicTargetKey -- Invalid parameter 1, expected a position.");return nullptr;}
    LuaNumber* number=nullptr;LuaVar* wrapper=nullptr;
    return engine::lua::With_Reference(number,[&]()->LuaTable* {
    return engine::lua::With_Reference(wrapper,[&]()->LuaTable* {
        auto replace=[&](std::uint64_t index){LuaVar* value=Param(params,index);if(value)Add_Ref(value);
            engine::lua::With_Reference(value,[&]{auto* next=Is(value,type_info::kLuaNumber)?static_cast<LuaNumber*>(value):nullptr;
                if(number!=next){if(number)Release(number);number=next;if(number)Add_Ref(number);}});
        };
        auto readFloat=[&](std::uint64_t index,const char* diagnostic,float& output){replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=static_cast<float>(number->Value);};
        auto readFlag=[&](std::uint64_t index,const char* diagnostic,bool& output){replace(index);if(!number)leaf::Script_Error_VR(script,diagnostic);else output=number->Value>0.0;};
        float duration=0,x=0,y=0,z=0;bool polar=false,flag=false,attached=false;
        readFloat(1,"LuaTransitionCinematicTargetKey -- Invalid parameter 2, expected a float",duration);
        readFloat(2,"LuaTransitionCinematicTargetKey -- Invalid parameter 3, expected a float",x);
        readFloat(3,"LuaTransitionCinematicTargetKey -- Invalid parameter 4, expected a float",y);
        readFloat(4,"LuaTransitionCinematicTargetKey -- Invalid parameter 5, expected a float",z);
        readFlag(5,"LuaTransitionCinematicTargetKey -- Invalid parameter 6, expected a float",polar);
        LuaVar* value=Param(params,6);GameObjectClass* object=nullptr;
        if(Is(value,type_info::kGameObjectWrapper)){wrapper=value;Add_Ref(wrapper);object=static_cast<GameObjectWrapper*>(wrapper)->Object;}
        readFlag(7,"LuaTransitionCinematicTargetKey -- Invalid parameter 8, expected a float",flag);
        readFlag(8,"LuaTransitionCinematicTargetKey -- Invalid parameter 9, expected a float",attached);
        leaf::Queue_Global_Rotation_QX(engine::ui::Modal_State(),position,duration,x,y,z,polar,object,flag,attached);
        return nullptr;
    });
    });
}
REIMPL_REPLACE(0x140545630, leaf::LuaTransitionCinematicTargetKey_Function_Call);

LuaTable* PlayerWrapper_Lock_Tech(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Player) return nullptr;
    const auto count = params ? Param_Count(params) : 0;
    if (count != 1) {
        Script_Error_VR(script, "PlayerWrapper::Lua_Lock_Tech -- invalid number of parameters.  Expected 1, got %d.", static_cast<int>(count));
        return nullptr;
    }
    LuaVar* wrapper = Retain_As(Param(params, 0), luascript::type_info::kGameObjectTypeWrapper);
    if (!wrapper) {
        Script_Error_VR(script, "PlayerWrapper::Lua_Lock_Tech -- invalid type for parameter 1.  Expected game object type.");
        return nullptr;
    }
    engine::lua::With_Reference(wrapper, [&] {
        auto* type = static_cast<GameObjectTypeWrapper*>(wrapper)->Type;
        if (!type) return;
        if (statics::Contains_Pointer<0x1c8, 0x1d0>(self->Player, type)) {
            Lua_Warning_WA(script, "PlayerWrapper::Lua_Lock_Tech -- type %s is already locked.", reinterpret_cast<TypeFields*>(type)->Name.c_str());
        } else {
            // Grow the destination before removing the old entry in case allocation fails.
            Add_Unique_Pointer_1c0_CB(self->Player, type);
            statics::Remove_From_Vector<0x1a8>(reinterpret_cast<std::uint8_t*>(self->Player), type);
        }
    });
    return nullptr;
}
REIMPL_REPLACE(0x140603b20, leaf::PlayerWrapper_Lock_Tech);

LuaTable* GameObjectWrapper_Turn_To_Face(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Object) return nullptr;
    if (Param_Count(params) != 1) { Script_Error(script, "Turn_To_Face expects one argument. Received %d.", Param_Count(params)); return nullptr; }
    float position[3];
    if (!static_cast<bool>(leaf::Resolve_Wrapper_Position_PU(Param(params, 0), position, static_cast<void*>(nullptr)))) {
        Script_Error(script, "Turn_To_Face requires a position."); return nullptr;
    }
    void* system = game::Active_Game_Mode()->Get_Movement_Coordinator_System();
    if (!system) { Script_Error(script, "Turn_To_Face could not find a movement coordinator system."); return nullptr; }
    auto* coordinator = static_cast<game::MovementCoordinatorClass*>(leaf::Create_Movement_Coordinator_UA(system));
    if (!coordinator) { Script_Error(script, "Turn_To_Face could not create a movement coordinator."); return nullptr; }
    if (static_cast<bool>(leaf::Can_Move_Object_PU(system, self->Object))) Add_Object(system, coordinator, self->Object);
    else {
        if (reinterpret_cast<ObjectFlags*>(self->Object)->Team_Interface == 0xff) {
            Remove_Pointer_And_Delete_Entry(system, coordinator);
            Script_Error(script, "Cannot move %s.", static_cast<TypeFields*>(self->Object->Type)->Name.c_str());
            return nullptr;
        }
        void* team = self->Object->Get_Interface(0x16);
        if (!team) return nullptr;
        Signal(self->Object);
        for (std::int32_t i = 0; i < collision::Interface_Member_Count(team); ++i) {
            auto* member = static_cast<GameObjectClass*>(collision::Interface_Member_At(team, i));
            if (member) Add_Object(system, coordinator, member);
        }
    }
    auto* status = static_cast<LuaVar*>(statics::Allocate_Construct_With_Field<0x60, 0x1406ad850, 0x20>(0x824));
    LuaTable* units = Return_Variable(self, self);
    leaf::Subscribe_Force_Objects_QT(status, self, units, static_cast<GameObjectClass*>(nullptr));
    MovementDestination destination = Destination(); destination.Kind = 4;
    float angles[3];
    Direction_To_Euler_BV(angles, &self->Object->PositionX, position);
    destination.Zero50 = 0; destination.Distance = 0; destination.Zero58 = 0;
    destination.Facing = angles[2];
    leaf::Set_Movement_Destination_ZL(coordinator, &destination);
    return Return_Variable(self, status);
}
REIMPL_REPLACE(0x140581cd0, leaf::GameObjectWrapper_Turn_To_Face);

LuaTable* GameObjectWrapper_Guard_Target(GameObjectWrapper* self, LuaScriptClass* script, LuaTable* params, std::uint32_t flags) {
    if (!game::Active_Game_Mode() || !game::Active_Game_Mode()->Is_Tactical()) { Script_Error(script, "Move requires a tactical mode."); return nullptr; }
    if (!Param_Count(params)) { Script_Error(script, "Move expects a destination. Received %d arguments.", 0); return nullptr; }
    if (!self->Object) { Script_Error(script, "Move failed because this object is dead."); return nullptr; }
    if (static_cast<bool>(leaf::GameObject_Has_Active_Locomotion_PF(self->Object))) {
        auto* type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
        Script_Message(script, "Move failed because %s is locked into existing orders.", type->Name.c_str()); return nullptr;
    }
    auto* units = static_cast<LuaTable*>(Retain_As(Param(params, 0), type_info::kLuaTable));
    std::uint32_t index = units ? 1 : 0;
    if (static_cast<std::int32_t>(Param_Count(params)) <= static_cast<std::int32_t>(index)) {
        Script_Error(script, "Move expects %d arguments. Received %d.", index + 1, Param_Count(params)); Drop(units); return nullptr;
    }
    auto* ai = static_cast<AITargetLocationWrapper*>(Retain_As(Param(params,index),type_info::kAITargetLocationWrapper));
    auto* object = static_cast<GameObjectWrapper*>(Retain_As(Param(params,index),type_info::kGameObjectWrapper));
    LuaVar* force = Retain_As(Param(params,index),type_info::kTaskForceClass);
    auto* position = static_cast<PositionWrapper*>(Retain_As(Param(params,index),type_info::kPositionWrapper));
    LuaTable* result = nullptr;
    auto execute = [&]() -> LuaTable* {
        if ((ai && !ai->Target) || (object && !object->Object)) {
            Script_Error(script, "Move failed because the target is dead."); return nullptr;
        }
        if (!ai && !object && !force && !position) {
            auto* type = static_cast<TypeFields*>(leaf::GameObject_Get_Effective_Type_OV(self->Object));
            Script_Error(script,"Invalid destination for %s.",type->Name.c_str()); return nullptr;
        }
        if (!units) {
            units = Alloc_Lua_Table();
            if (!units) return nullptr;
            Add_Ref(units);
            Push(units,self);
        }
        GameObjectClass* target = nullptr;
        float destination[3]{};
        const float* source = nullptr;
        if (ai) {
            if (flags & 3) {
                target = ai->Target->Get_Target_Object();
                if (target == self->Object || target == self->Object->Unknown2B0) target = nullptr;
            }
            if (!target) source = ai->Target->Get_Position();
        } else if (object) {
            if (flags & 3) {
                target = object->Object;
                if (target == self->Object || target == self->Object->Unknown2B0) target = nullptr;
            }
            if (!target) source = &object->Object->PositionX;
        } else if (force) {
            if (flags & 2) {
                for (std::uint32_t i=0; static_cast<std::int32_t>(i) < static_cast<std::int32_t>(leaf::TaskForce_Get_Unit_Count_SF(force)); ++i) {
                    GameObjectWrapper* temporary = nullptr;
                    auto** entry = static_cast<GameObjectWrapper**>(Get_Entry_To_Out_Then_Slot0_Entry(force,&temporary,i));
                    auto* candidate = (*entry)->Object;
                    Drop(temporary);
                    if (candidate != self->Object && candidate != self->Object->Unknown2B0) { target=candidate; break; }
                }
            }
            if (!target) source = reinterpret_cast<game::TaskForceClass*>(force)->Get_Position(destination);
        } else if (position) {
            destination[0]=position->X; destination[1]=position->Y; destination[2]=position->Z;
        }
        if (source) { destination[0]=source[0]; destination[1]=source[1]; destination[2]=source[2]; }
        ++index;
        std::uint32_t avoidance = 0x3f;
        auto* mode = game::Active_Game_Mode();
        const auto kind = mode ? mode->Get_Sub_Mode_Type() : *engine::modes::Manager_Field<game::SubGameModeType,0x1c>();
        if (kind == game::SubGameModeType::Space && static_cast<std::int32_t>(index)<static_cast<std::int32_t>(Param_Count(params))) {
            auto* text = static_cast<LuaString*>(Retain_As(Param(params,index),type_info::kLuaString));
            if (text) {
                auto* conversion = reinterpret_cast<game::EnumConversionClass<std::uint32_t>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Collision));
                if (!conversion->String_To_Enum(&text->Value,&avoidance)) {
                    Script_Error(script,"Unknown space collision type %s.",text->Value.c_str()); Release(text); return nullptr;
                }
                avoidance = ~avoidance; ++index; Release(text);
            }
        }
        float distance = 1e18f;
        if (static_cast<std::int32_t>(index)<static_cast<std::int32_t>(Param_Count(params))) {
            auto* number=static_cast<LuaNumber*>(Retain_As(Param(params,index),type_info::kLuaNumber));
            if (number) { distance=static_cast<float>(number->Value); Release(number); }
        }
        void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
        if (!system) { Script_Error(script,"Move could not find a movement coordinator system."); return nullptr; }
        auto* coordinator=static_cast<game::MovementCoordinatorClass*>(leaf::Create_Movement_Coordinator_UA(system));
        if (!coordinator) { Script_Error(script,"Move could not create a movement coordinator."); return nullptr; }
        for (std::uint32_t i=0; static_cast<std::int32_t>(i)<static_cast<std::int32_t>(Param_Count(units)); ++i) {
            LuaVar* value=Param(units,i);
            if (!Is(value,type_info::kGameObjectWrapper)) { Script_Error(script,"Entry %d in the movement list is not a game object.",i); continue; }
            auto* unit=static_cast<GameObjectWrapper*>(value)->Object;
            if (!unit) continue;
            leaf::Prepare_Movement_ZL(unit);
            if (static_cast<bool>(leaf::Can_Move_Object_PU(system,unit))) Add_Object(system,coordinator,unit);
            else if (reinterpret_cast<ObjectFlags*>(unit)->Team_Interface==0xff) {
                Script_Message(script,"Cannot move %s.",static_cast<TypeFields*>(unit->Type)->Name.c_str());
            } else {
                void* team=unit->Get_Interface(0x16);
                if (!team) return nullptr;
                Signal(unit);
                for (std::int32_t j=0;j<collision::Interface_Member_Count(team);++j) {
                    auto* member=static_cast<GameObjectClass*>(collision::Interface_Member_At(team,j));
                    if (member) Add_Object(system,coordinator,member);
                }
            }
        }
        if (static_cast<std::int32_t>(reinterpret_cast<CoordinatorFields*>(coordinator)->Objects.size())==0) {
            Remove_Pointer_And_Delete_Entry(system, coordinator);
            Script_Message(script,"No units could move."); return nullptr;
        }
        auto* status=static_cast<LuaVar*>(statics::Allocate_Construct_With_Field<0x60,0x1406ad850,0x20>(0x824));
        leaf::Subscribe_Force_Objects_QT(status,self,units,target);
        MovementDestination order=Destination();
        if (target) { order.Kind=3; order.Target=target; }
        else { order.Kind=1; order.Position[0]=destination[0]; order.Position[1]=destination[1]; order.Position[2]=destination[2]; }
        order.Flags=flags; order.Avoidance=avoidance; order.Distance=distance;
        leaf::Set_Movement_Destination_ZL(coordinator,&order);
        return Return_Variable(self,status);
    };
    result=execute(); Drop(position); Drop(force); Drop(object); Drop(ai); Drop(units); return result;
}
REIMPL_REPLACE(0x14057da90, leaf::GameObjectWrapper_Guard_Target);

LuaTable* PlayerWrapper_Select_Object(PlayerWrapper* self, LuaScriptClass* script, LuaTable* params) {
    if (!self->Player) return nullptr;
    if (Param_Count(params)!=1) { Script_Error(script,Text(0x1408aacf0),Param_Count(params)); return nullptr; }
    auto* wrapper=static_cast<GameObjectWrapper*>(Retain_As(Param(params,0),type_info::kGameObjectWrapper));
    if (!wrapper || !wrapper->Object) {
        Script_Error(script,Text(0x1408aad50)); Drop(wrapper); return nullptr;
    }
    const auto player=reinterpret_cast<PlayerFields*>(self->Player)->ID;
    auto manager=[] { return reinterpret_cast<ModeFields*>(game::Active_Game_Mode())->Selection_Manager; };
    Lookup_And_Attach_Entry(manager(),static_cast<std::uint32_t>(wrapper->Object->Unknown50),player);
    auto* entry=reinterpret_cast<SelectionEntry*>(leaf_c::Entry72_At(manager(),player));
    using Callback=void (*)(DynamicVectorClass<GameObjectClass*>*,std::int32_t);
    if (entry && Current_Pointer_Field_4C(::players::Primary_Field<void>())==player && *engine::simulation::Auto_Resolve_Field<Callback,0x20>()) {
        DynamicVectorClass<GameObjectClass*> selected{};
        reimpl::use_original_vtable(&selected,0x140800488); selected.IsAllocated=-1;
        for (auto* node=entry->Head.Next;node!=&entry->Head;node=node->Next) {
            auto* object=node->Member ? static_cast<GameObjectClass*>(node->Member) : nullptr;
            if (!object) continue;
            if (selected.ActiveCount>=selected.VectorMax) {
                const auto capacity=selected.VectorMax;
                const auto growth=capacity/10<10 ? 10 : capacity/10;
                Resize_Pointer_Vector_BV(&selected,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),false,true);
            }
            selected.Vector[selected.ActiveCount++]=object;
        }
        (*engine::simulation::Auto_Resolve_Field<Callback,0x20>())(&selected,0);
        reimpl::use_original_vtable(&selected,0x140800488);
        if (selected.Vector) {
            if (selected.IsAllocated) {
                using GetHeap=void* (*)(); using FreeHeap=int (*)(void*,std::uint32_t,void*);
                auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
                (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,selected.Vector);
            } else reimpl::call<void>(0x140769c94,selected.Vector);
        }
    }
    Release(wrapper); return nullptr;
}
REIMPL_REPLACE(0x140603f60, leaf::PlayerWrapper_Select_Object);

LuaTable* FindTargetClass_Best_Of(LuaUserVar* self, LuaScriptClass* script, LuaTable* params) {
    // The original leaves r8 holding params, even though the format uses %d.
    if (Param_Count(params)!=3) { leaf::Script_Error_VR(script,"Find_Best_Of -- invalid number of parameters.  Expected 3, got %d.",params); return nullptr; }
    LuaVar* force=Retain_As(Param(params,0),type_info::kTaskForceClass);
    if (!force) { leaf::Script_Error_VR(script,"Find_Best_Of -- invalid type for parameter 1.  Expected taskforce."); return nullptr; }
    auto* targets=static_cast<LuaTable*>(Retain_As(Param(params,1),type_info::kLuaTable));
    if (!targets) { leaf::Script_Error_VR(script,"Find_Best_Of -- invalid type for parameter 2.  Expected table of targets."); Release(force); return nullptr; }
    auto* name=static_cast<LuaString*>(Retain_As(Param(params,2),type_info::kLuaString));
    LuaTable* result=nullptr;
    if (!name) leaf::Script_Error_VR(script,"Find_Best_Of -- invalid type for parameter 3.  Expected string.");
    else {
        using Lookup=void* (*)(void*,const game_stl::String*);
        void* function=engine::ai::Get_Perception_Function(engine::ai::Perception_Manager_Slot(),&name->Value);
        if (!function) leaf::Script_Error_VR(script,"Find_Best_Of -- unrecognized perception function %s.",name->Value.c_str());
        else {
            void* forceOwner=reinterpret_cast<game::TaskForceClass*>(force)->UnknownF0;
            auto* first=static_cast<ForceOwnerResult*>(leaf::Get_Target_Child_Value_UB(forceOwner));
            auto* owner=first->Link->Context;
            void* player=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(static_cast<ForcePlayerFields*>(forceOwner)->Wrapper));
            const auto playerID=static_cast<PerceptionIDFields*>(player)->ID;
            std::int32_t ownerID=-1, currentID=-1;
            if (Owner_Index_Lookup_Field30(owner->Owner)) ownerID=static_cast<PerceptionIDFields*>(Owner_Index_Lookup_Field30(owner->Owner))->ID;
            if (void* current=First_Flagged62_Element_Entry(::players::Primary_Field<void>())) currentID=static_cast<PerceptionIDFields*>(current)->ID;
            double best=0.0; std::uint32_t bestIndex=0xffffffff;
            for (std::uint32_t i=0;i<Param_Count(targets);++i) {
                PerceptionContext context;
                Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(owner));
                auto setID=[&](std::uintptr_t key,std::int32_t id) { leaf::Insert_Evaluator_Alias_QQ(&context,*reinterpret_cast<std::int32_t*>(&engine::ai::Perception_Token_Slot(key)),id); };
                setID(0x140a43c4c,playerID);
                if (ownerID!=-1) setID(0x140a43c50,ownerID);
                if (currentID!=-1) setID(0x140a43c5c,currentID);
                context.Player=player;
                auto* object=static_cast<GameObjectWrapper*>(Retain_As(Param(targets,i),type_info::kGameObjectWrapper));
                auto* ai=static_cast<AITargetLocationWrapper*>(Retain_As(Param(targets,i),type_info::kAITargetLocationWrapper));
                bool evaluate=false;
                if (object) {
                    auto* unit=object->Object;
                    if (!object->Object) leaf::Lua_Warning_WA(script,"Find_Best_OF -- target in target list is already dead.");
                    else {
                        if (reinterpret_cast<ObjectFlags*>(unit)->Planet_Interface==0xff) {
                            game_stl::String text;
                            auto* value=static_cast<game_stl::String*>(leaf::Construct_Object_Key_TZ(&text,unit));
                            leaf::Insert_Resolved_Pointer_RH(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),value);
                            if (text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
                        } else setID(0x140a43c58,reinterpret_cast<PlanetFields*>(unit->PlanetaryData)->ID);
                        evaluate=true;
                    }
                } else if (ai) {
                    if (!ai->Target) leaf::Lua_Warning_WA(script,"Find_Best_OF -- target in target list is already dead.");
                    else {
                        const auto value=ai->Target->VTable->Unknown_Slot_5(ai->Target);
                        Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),reinterpret_cast<void*>(value));
                        context.Target=ai->Target; evaluate=true;
                    }
                } else leaf::Lua_Warning_WA(script,"Find_Best_Of -- unsupported entry in target list: these should be game objects or AI targets.");
                if (evaluate) {
                    double score=0.0;
                    using Evaluate=void (*)(void*,PerceptionContext*,double*);
                    engine::ai::Evaluate_Perception(function,&context,&score);
                    if (score>best) { best=score; bestIndex=i; }
                }
                Drop(ai); Drop(object);
                statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&context));
            }
            if (bestIndex!=0xffffffff) result=Return_Variable(self,Param(targets,bestIndex));
        }
    }
    Drop(name); Release(targets); Release(force); return result;
}
REIMPL_REPLACE(0x140697450, leaf::FindTargetClass_Best_Of);
}

namespace leaf {
LuaTable* FindTargetClass_Function_Call(LuaUserVar* self,LuaScriptClass* script,LuaTable* params){
    const auto count=Param_Count(params);
    if(count<3||count>5){Script_Error_VR(script,"FindTarget -- Invalid number of parameters: expected between 3 and 5, got %d.",count);return nullptr;}
    LuaVar* retained=Retain_As(Param(params,0),type_info::kTaskForceClass);
    if(!retained){Script_Error_VR(script,"FindTarget -- Parameter 1 is not a valid taskforce.");return nullptr;}
    return engine::lua::With_Reference(retained,[&]()->LuaTable*{
        auto* name=Param(params,1);if(!Is(name,type_info::kLuaString)){Script_Error_VR(script,"FindTarget -- Parameter 2 is not a valid string");return nullptr;}
        auto* text=&static_cast<LuaString*>(name)->Value;
        void* function=engine::ai::Get_Perception_Function(engine::ai::Perception_Manager_Slot(),text);
        if(!function){Script_Error_VR(script,"FindTarget -- unrecognized perception function %s.",text->c_str());return nullptr;}
        auto* goal=Param(params,2);if(!Is(goal,type_info::kLuaString)){Script_Error_VR(script,"FindTarget -- Parameter 3 is not a valid string.");return nullptr;}
        std::int32_t application=0;void* converter=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Goal_Application);
        using Convert=bool(*)(void*,const game_stl::String*,std::int32_t*);
        auto* goal_name=&static_cast<LuaString*>(goal)->Value;
        if(!reinterpret_cast<Convert>((*static_cast<void***>(converter))[4])(converter,goal_name,&application)){Script_Error_VR(script,"FindTarget -- unrecognized goal application %s.",goal_name->c_str());return nullptr;}
        if(application==16){Script_Error_VR(script,"FindTarget -- can't find a target for a global goal!");return nullptr;}
        float factor=0.0f,radius=0.0f;
        if(count>3){auto* value=Param(params,3);if(!Is(value,type_info::kLuaNumber)){Script_Error_VR(script,"FindTarget -- fourth parameter is not a valid number.");return nullptr;}
            const double probability=static_cast<LuaNumber*>(value)->Value;
            if(probability<=0.0||probability>1.0){Script_Error_VR(script,"FindTarget -- Probability of selecting best target is not in (0,1].");return nullptr;}
            factor=1.0f/static_cast<float>(probability)-1.0f;
        }
        // Fork contract: an omitted radius imposes no distance limit. The
        // shipped three-argument branch instead reads an unwritten home slot.
        if(count>4){auto* value=Param(params,4);if(!Is(value,type_info::kLuaNumber)){Script_Error_VR(script,"FindTarget -- fifth parameter is not a valid number.");return nullptr;}radius=static_cast<float>(static_cast<LuaNumber*>(value)->Value);}
        auto* force=reinterpret_cast<game::TaskForceClass*>(retained);void* plan=force->UnknownF0;
        auto* first=static_cast<ForceOwnerResult*>(Get_Target_Child_Value_UB(plan));auto* perception=first->Link->Context;
        void* player=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(static_cast<ForcePlayerFields*>(plan)->Wrapper));
        const auto owner_id=static_cast<PerceptionIDFields*>(player)->ID;
        std::int32_t enemy_id=-1,local_id=-1;
        if(auto* enemy=Owner_Index_Lookup_Field30(perception->Owner))enemy_id=static_cast<PerceptionIDFields*>(enemy)->ID;
        if(auto* local=First_Flagged62_Element_Entry(::players::Primary_Field<void>()))local_id=static_cast<PerceptionIDFields*>(local)->ID;
        using Targets=game_stl::Vector<game::AITargetLocationClass*>*(*)(void*);
        auto* targets=reinterpret_cast<Targets>((*static_cast<void***>(static_cast<void*>(perception)))[8])(perception);
        struct Weighted {game::AITargetLocationClass* Target;float Cumulative;std::uint32_t Padding;};static_assert(sizeof(Weighted)==16);
        game_stl::Vector<Weighted> weighted{};
        return engine::lua::With_Cleanup(&weighted,+[](void* p) noexcept{game_stl::Free_Storage(static_cast<game_stl::Vector<Weighted>*>(p));},[&]()->LuaTable*{
            auto append=[&](game::AITargetLocationClass* target,float weight){Weighted item{target,(weighted.First==weighted.Last?0.0f:weighted.Last[-1].Cumulative)+weight,0};if(weighted.Last==weighted.End)leaf::Insert_Words16_SW(&weighted,weighted.Last,&item);else *weighted.Last++=item;};
            double best_score=0.0;game::AITargetLocationClass* best=nullptr;const float radius_squared=radius*radius;
            for(auto* at=targets->First;at!=targets->Last;++at){auto* target=*at;void* ai=tiny::Get_Qword_Field<0x360>(player)?reinterpret_cast<void*>(tiny::Get_Qword_Field<0x360>(player)):nullptr;
                if(!target->VTable->Unknown_Slot_4(target,static_cast<std::uint32_t>(application),ai))continue;
                PerceptionContext context;Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(perception));
                engine::lua::With_Cleanup(&context,+[](void* p) noexcept{foundation::Destroy_Trivial_Hash_Map32(p);},[&]{
                    Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),owner_id);
                    if(enemy_id!=-1)Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),enemy_id);
                    if(local_id!=-1)Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),local_id);
                    Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),reinterpret_cast<void*>(target->VTable->Unknown_Slot_5(target)));
                    context.Target=target;context.Player=player;double score=0.0;if(!engine::ai::Evaluate_Perception(function,&context,&score))return;
                    if(radius_squared>0.0f){const float* point=target->Get_Position();float scratch[24];const float* origin=force->Get_Position(scratch);const float dx=origin[0]-point[0],dy=origin[1]-point[1],dz=origin[2]-point[2];if((dx*dx+dy*dy)+dz*dz>radius_squared)return;}
                    if(!(score<best_score||score==best_score)){const float previous=static_cast<float>(best_score);if(previous>0.0f)append(best,previous);best=target;best_score=score;}
                    else {const float weight=static_cast<float>(score);if(weight>0.0f)append(target,weight);}
                });
            }
            auto* selected=best;if(weighted.First!=weighted.Last&&factor!=0.0f){const float bonus=weighted.Last[-1].Cumulative/factor;if(bonus>0.0f)append(best,bonus);selected=static_cast<game::AITargetLocationClass*>(Pick_Cumulative_Weighted_Entry_CP(&weighted));}
            if(!selected)return nullptr;
            LuaVar* wrapper=nullptr;if(auto* object=selected->Get_Target_Object())wrapper=static_cast<LuaVar*>(Wrap_Game_Object_RP(object,script,1));else wrapper=static_cast<LuaVar*>(Get_Target_Location_Wrapper_XU(selected,script,1));
            return Return_Variable(self,wrapper);
        });
    });
}
}
REIMPL_REPLACE(0x140697a20,leaf::FindTargetClass_Function_Call);
