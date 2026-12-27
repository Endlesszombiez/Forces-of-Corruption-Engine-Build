#include "game/events/hyper_jump.hpp"
#include "game/modes/formation_order.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/players/color_lookup.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/resources.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/window_state.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/statics/singletons.hpp"
#include <cmath>
#include <bit>
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
// Original names unknown. Object behavior indices and order state are
// evidenced by 0x1406acba3..0x1406acc16.
struct Order_Object_ZX {
    void** VTable;
    std::uint8_t Pad08[0x32b];
    std::uint8_t Behavior1;
    std::uint8_t Pad334[5];
    std::uint8_t Behavior7;
    std::uint8_t Pad33a;
    std::uint8_t Behavior9;
    std::uint8_t Pad33c[0x78];
    std::uint8_t OrdersActive;
};
static_assert(offsetof(Order_Object_ZX, Behavior1)==0x333);
static_assert(offsetof(Order_Object_ZX, Behavior7)==0x339);
static_assert(offsetof(Order_Object_ZX, Behavior9)==0x33b);
static_assert(offsetof(Order_Object_ZX, OrdersActive)==0x3b4);
struct Plan_State_ZX {
    std::uint8_t Pad[0x39c];
    std::uint32_t ObjectId;
};
static_assert(offsetof(Plan_State_ZX,ObjectId)==0x39c);
struct Plan_Object_ZX {
    std::uint8_t Pad[0x100];
    Plan_State_ZX* State;
};
static_assert(offsetof(Plan_Object_ZX,State)==0x100);
struct Registry_Owner_ZX {
    std::uint8_t Pad[0x18];
    void* Registry;
};
static_assert(offsetof(Registry_Owner_ZX,Registry)==0x18);
struct Vec3_ZX { float X,Y,Z; };
static_assert(sizeof(Vec3_ZX)==12);
struct Order_ZX {
    Vec3_ZX Position, Facing, Offset;
    std::int32_t Kind;
    void* Target;
    std::uint64_t Auxiliary;
    std::uint32_t Value;
    Vec3_ZX Direction;
    std::uint32_t Flags, Mask, Unknown50;
    float Weight;
    std::uint32_t Unknown58, Options, Options60;
    std::uint32_t Padding;
};
static_assert(offsetof(Order_ZX,Position)==0);
static_assert(offsetof(Order_ZX,Facing)==0xc);
static_assert(offsetof(Order_ZX,Offset)==0x18);
static_assert(offsetof(Order_ZX,Kind)==0x24);
static_assert(offsetof(Order_ZX,Target)==0x28);
static_assert(offsetof(Order_ZX,Auxiliary)==0x30);
static_assert(offsetof(Order_ZX,Value)==0x38);
static_assert(offsetof(Order_ZX,Direction)==0x3c);
static_assert(offsetof(Order_ZX,Flags)==0x48);
static_assert(offsetof(Order_ZX,Mask)==0x4c);
static_assert(offsetof(Order_ZX,Unknown50)==0x50);
static_assert(offsetof(Order_ZX,Weight)==0x54);
static_assert(offsetof(Order_ZX,Unknown58)==0x58);
static_assert(offsetof(Order_ZX,Options)==0x5c);
static_assert(offsetof(Order_ZX,Options60)==0x60);
static_assert(sizeof(Order_ZX)==0x68);
// Stack order at 1405abb57..1405abbbf. Tail padding is deliberately unwritten.
Order_ZX Make_Order_ZX(Vec3_ZX position) {
    Order_ZX order;
    const auto sentinel=std::bit_cast<float>(0x5d5e0b6bu);
    order.Position=position; order.Facing={0,0,0};
    order.Offset={sentinel,sentinel,sentinel}; order.Kind=1;
    order.Target=nullptr; order.Auxiliary=0; order.Value=0;
    order.Direction={0,0,0}; order.Flags=0; order.Mask=0x3f;
    order.Unknown50=0; order.Weight=sentinel; order.Unknown58=0;
    order.Options=0; order.Options60=0x1000001;
    return order;
}
struct Movement_State_ZX { std::uint8_t Pad[0xec]; std::uint32_t Value; };
static_assert(offsetof(Movement_State_ZX,Value)==0xec);
struct Moving_Object_ZX { std::uint8_t Pad[0x78]; Vec3_ZX Position; std::uint8_t Pad84[0x24]; Movement_State_ZX* Movement; };
static_assert(offsetof(Moving_Object_ZX,Position)==0x78);
static_assert(offsetof(Moving_Object_ZX,Movement)==0xa8);
struct Movement_Behavior_ZX { std::uint8_t Pad[0x28]; Moving_Object_ZX* Owner; };
static_assert(offsetof(Movement_Behavior_ZX,Owner)==0x28);
// Object type hierarchy links read at 1402afcd7 and 1402afd31.
struct Object_Type_ZX { std::uint8_t Pad[0xa60]; void* Parent; std::uint8_t PadA68[8]; Object_Type_ZX* Next; };
static_assert(offsetof(Object_Type_ZX,Parent)==0xa60);
static_assert(offsetof(Object_Type_ZX,Next)==0xa70);
struct Owned_Object_ZX { std::uint8_t Pad[0x58]; std::int32_t OwnerId; };
static_assert(offsetof(Owned_Object_ZX,OwnerId)==0x58);
struct Object_List_ZX { std::uint8_t Pad[8]; Owned_Object_ZX** Items; std::int32_t Count; };
static_assert(offsetof(Object_List_ZX,Items)==8);
static_assert(offsetof(Object_List_ZX,Count)==0x10);
struct Player_ZX { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; void* Filter; };
static_assert(offsetof(Player_ZX,Id)==0x4c);
static_assert(offsetof(Player_ZX,Filter)==0x68);
struct Mode_Owner_ZX { std::uint8_t Pad[0x20]; void* Mode; };
static_assert(offsetof(Mode_Owner_ZX,Mode)==0x20);
struct Object_Array_ZX {
    std::uint8_t Pad[0xe0]; void** Items; std::int32_t Count; std::uint32_t Flags;
};
static_assert(offsetof(Object_Array_ZX,Items)==0xe0);
static_assert(offsetof(Object_Array_ZX,Count)==0xe8);
static_assert(offsetof(Object_Array_ZX,Flags)==0xec);
struct Rule_ZX { void** VTable; std::uint8_t Pad[0x10]; game_stl::String Name; };
static_assert(offsetof(Rule_ZX,Name)==0x18);
struct Rule_Table_ZX { std::uint8_t Pad[0x1a98]; Rule_ZX** First; Rule_ZX** Last; };
static_assert(offsetof(Rule_Table_ZX,First)==0x1a98);
static_assert(offsetof(Rule_Table_ZX,Last)==0x1aa0);
struct Rule_Context_ZX { std::uint8_t Pad[0x10]; void* Object; Rule_Table_ZX* Rules; std::uint8_t Disabled; };
static_assert(offsetof(Rule_Context_ZX,Object)==0x10);
static_assert(offsetof(Rule_Context_ZX,Rules)==0x18);
static_assert(offsetof(Rule_Context_ZX,Disabled)==0x20);
struct Ability_Context_ZX { void* First; void* Second; std::uint8_t Flag10,Enabled,Flag12; std::uint8_t Pad[5]; };
static_assert(offsetof(Ability_Context_ZX,Enabled)==0x11);
static_assert(sizeof(Ability_Context_ZX)==0x18);

// Intrusive list: head member at +8, next at +8 of each node,
// object membership pointer at +0x18 (14073bfbf..14073c036).
struct Membership_Node_ZX { void* Reserved; Membership_Node_ZX* Next; void* Previous; std::uint8_t* Member; };
static_assert(offsetof(Membership_Node_ZX,Next)==8);
static_assert(offsetof(Membership_Node_ZX,Member)==0x18);
struct Membership_List_ZX { void* Reserved; Membership_Node_ZX Head; };
static_assert(offsetof(Membership_List_ZX,Head)==8);
struct Group_Order_ZX {
    void** VTable; std::uint8_t Pad08[0x38]; std::uint8_t Finished;
    std::uint8_t Pad41[0xf]; float Weight; std::uint8_t Pad54[4];
    Membership_List_ZX* List; void* DestinationList;
    std::uint8_t Pad68[0x20]; std::uint32_t Flags;
};
static_assert(offsetof(Group_Order_ZX,Finished)==0x40);
static_assert(offsetof(Group_Order_ZX,Weight)==0x50);
static_assert(offsetof(Group_Order_ZX,List)==0x58);
static_assert(offsetof(Group_Order_ZX,DestinationList)==0x60);
static_assert(offsetof(Group_Order_ZX,Flags)==0x88);
struct Coordinator_ZX { std::uint8_t Pad[0x28]; void** First; void** Last; };
static_assert(offsetof(Coordinator_ZX,First)==0x28);
static_assert(offsetof(Coordinator_ZX,Last)==0x30);
struct Weather_Values_ZX { float Intensity,Exposure,Fog; std::uint8_t Pad0c[8]; float Delay; };
static_assert(offsetof(Weather_Values_ZX,Intensity)==0);
static_assert(offsetof(Weather_Values_ZX,Exposure)==4);
static_assert(offsetof(Weather_Values_ZX,Fog)==8);
static_assert(offsetof(Weather_Values_ZX,Delay)==0x14);
struct Weather_ZX {
    std::uint8_t Pad[0x420]; void* Enabled; Weather_Values_ZX* Current;
    Weather_Values_ZX* Target; std::uint8_t Pad438[8]; void* Renderable;
    float Intensity; std::int32_t Timer[2]; std::uint8_t Transition;
    std::uint8_t Pad455[0x2b]; void* Scene;
};
static_assert(offsetof(Weather_ZX,Enabled)==0x420);
static_assert(offsetof(Weather_ZX,Current)==0x428);
static_assert(offsetof(Weather_ZX,Target)==0x430);
static_assert(offsetof(Weather_ZX,Renderable)==0x440);
static_assert(offsetof(Weather_ZX,Intensity)==0x448);
static_assert(offsetof(Weather_ZX,Timer)==0x44c);
static_assert(offsetof(Weather_ZX,Transition)==0x454);
static_assert(offsetof(Weather_ZX,Scene)==0x480);
struct Renderable_ZX { std::uint8_t Pad[0xd0]; void* Particles; };
static_assert(offsetof(Renderable_ZX,Particles)==0xd0);

// VehicleThiefDataPackClass, offsets evidenced at 14063fb17..14063fbee.
struct Vehicle_Thief_State_ZX {
    std::uint8_t Pad[8]; std::int32_t Transition;
    float StartTime; std::int32_t SourceType, TargetId;
};
static_assert(offsetof(Vehicle_Thief_State_ZX,Transition)==8);
static_assert(offsetof(Vehicle_Thief_State_ZX,StartTime)==0xc);
static_assert(offsetof(Vehicle_Thief_State_ZX,SourceType)==0x10);
static_assert(offsetof(Vehicle_Thief_State_ZX,TargetId)==0x14);
struct Thief_Object_ZX {
    std::uint8_t Pad[0x38]; std::uint8_t Signals[0x18]; std::int32_t TypeId;
    std::uint8_t Pad54[4]; std::int32_t OwnerId;
    std::uint8_t Pad5c[0x1c]; Vec3_ZX Position,Facing;
    std::uint8_t Pad90[0xf0]; Vehicle_Thief_State_ZX* ThiefState;
    std::uint8_t Pad188[0x110]; void* Type;
    std::uint8_t Pad2a0[0xca]; std::uint8_t Stunnable;
    std::uint8_t Pad36b[0x36]; std::uint8_t Flags3a1,Flags3a2;
};
static_assert(offsetof(Thief_Object_ZX,Signals)==0x38);
static_assert(offsetof(Thief_Object_ZX,TypeId)==0x50);
static_assert(offsetof(Thief_Object_ZX,OwnerId)==0x58);
static_assert(offsetof(Thief_Object_ZX,Position)==0x78);
static_assert(offsetof(Thief_Object_ZX,Facing)==0x84);
static_assert(offsetof(Thief_Object_ZX,ThiefState)==0x180);
static_assert(offsetof(Thief_Object_ZX,Type)==0x298);
static_assert(offsetof(Thief_Object_ZX,Stunnable)==0x36a);
static_assert(offsetof(Thief_Object_ZX,Flags3a1)==0x3a1);
static_assert(offsetof(Thief_Object_ZX,Flags3a2)==0x3a2);
struct Flagship_State_ZX { std::uint8_t Pad[0x31]; std::uint8_t Active; };
static_assert(offsetof(Flagship_State_ZX,Active)==0x31);

}
namespace leaf {
// Original name unknown. All paths return the explicitly zeroed eax.
std::uint32_t Handle_Activation_ZX(std::uintptr_t action) {
    if(engine::graphics::Process_Activation(action)) Update_Client_Size_ZP();
    return 0;
}
REIMPL_REPLACE(0x140177350,leaf::Handle_Activation_ZX);

void Unlock_Object_Orders_ZX(void*,void* object,std::uint32_t event) {
    if(!object) return;
    auto* obj=static_cast<Order_Object_ZX*>(object);
    auto unlock=[&](std::int32_t index) {
        // GameObjectClass/IRootClass slot 2 Get_Interface; BehaviorClass
        // slot 23 Count_Down (base implementation 0x1404c30a0).
        auto* behavior=static_cast<BehaviorClass*>(static_cast<GameObjectClass*>(object)->Get_Interface(index));
        behavior->Count_Down();
    };
    if(event!=1) {
        if(event!=3 && event!=4) return;
        if(obj->Behavior7!=0xff) unlock(7);
        if(obj->Behavior1!=0xff) unlock(1);
    }
    Lock_Current_Orders_ZH(obj,0);
    if(obj->Behavior9!=0xff) unlock(9);
    obj->OrdersActive=0;
}
REIMPL_REPLACE(0x1406acb80,leaf::Unlock_Object_Orders_ZX);

std::uintptr_t Remove_Plan_Object_ZX(void* self,void* object) {
    if(!static_cast<Plan_Object_ZX*>(self)->State) {
        Clear_AI_Plan_Model_PS(self,object);
    } else {
        auto* state=static_cast<Plan_Object_ZX*>(object)->State;
        if(state && state->ObjectId!=0x3fffff) {
            auto* manager=*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>();
            void* found=collision::Find_Object_By_Id(manager->Registry,state->ObjectId);
            if(found) {
                manager=*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>();
                Queue_Object_Removal_ZJ(manager->Registry,found);
            }
            state->ObjectId=0x3fffff;
        }
    }
    // Original tail-forward defines the removal boolean in AL; upper RAX is residual.
    // Normalize the actual native result for this recovered uintptr interface.
    return static_cast<std::uintptr_t>(gameobject::Remove_Radius_Object(object));
}
REIMPL_REPLACE(0x140719840,leaf::Remove_Plan_Object_ZX);
}

namespace leaf {
void Attach_Movement_Order_ZX(void* self,void* object) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
    auto* movement=static_cast<Movement_Behavior_ZX*>(self)->Owner->Movement;
    if(!movement) return;
    tiny::Set_Dword_Field<0x48>(movement,0x16);
    movement->Value=0;
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 1405abb1d: rcx manager, slot 69; other
    // volatile arguments belong to the preceding setter and are undefined.
    using GetSystem=void*(*)(void*);
    void* system=(*reinterpret_cast<GetSystem* const*>(manager))[69](manager);
    if(!system) return;
    void* coordinator=Create_Movement_Coordinator_UA(system);
    if(!coordinator) return;
    // Signature from call site 1405abb4c: rcx coordinator, rdx object,
    // r8d=0; r9 is the call-target vtable scratch.
    using Add=void(*)(void*,void*,std::uint32_t);
    (*reinterpret_cast<Add* const*>(coordinator))[3](coordinator,object,0);
    auto order=Make_Order_ZX(static_cast<Moving_Object_ZX*>(object)->Position);
    Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x1405abac0,leaf::Attach_Movement_Order_ZX);

void Spawn_Missing_Player_Types_ZX(void* self,void* player) {
    if(!player) return;
    auto* owner=static_cast<Mode_Owner_ZX*>(self);
    if(!owner->Mode) return;
    // Signature from call site 1402afc3e/1402afc54: rcx mode,
    // returns eax mode kind. First call also retains the input rdx player.
    using ModeKind=std::int32_t(*)(void*,void*);
    auto kind=(*reinterpret_cast<ModeKind* const*>(owner->Mode))[28](owner->Mode,player);
    const bool space=kind==2;
    if(!space) {
        using Kind=std::int32_t(*)(void*);
        if((*reinterpret_cast<Kind* const*>(owner->Mode))[28](owner->Mode)!=1) return;
    }
    const auto count=space ? static_cast<std::int32_t>(::tiny::Get_Dword_Field<0x310>(player))
                           : static_cast<std::int32_t>(::tiny::Get_Dword_Field<0x328>(player));
    auto* faction=static_cast<Player_ZX*>(player);
    for(std::int32_t i=0;i<count;++i) {
        auto* type=space ? reimpl::original<Object_Type_ZX*(*)(void*,std::int32_t)>(0x1402814b0)(player,i)
                         : reimpl::original<Object_Type_ZX*(*)(void*,std::int32_t)>(0x140281490)(player,i);
        if(!type || !List_Contains_Pointer(type,faction->Filter) || type->Parent) continue;
        bool found=false;
        for(auto* current=type;current;current=current->Next) {
            auto* list=static_cast<Object_List_ZX*>(Collect_Objects_Of_Type_BQ(self,current,nullptr));
            if(!list) return;
            const auto n=list->Count;
            for(std::int32_t j=0;j<n;++j) {
                auto* object=list->Items[j];
                if(object && object->OwnerId==faction->Id) { found=true; break; }
            }
            if(found) break;
        }
        if(found) continue;
        Vec3_ZX orientation{0,0,0},position{0,0,0};
        Create_Object_ZI(self,type,faction->Id,&position,&orientation,0,0);
    }
}
REIMPL_REPLACE(0x1402afc10,leaf::Spawn_Missing_Player_Types_ZX);

void Destroy_Filtered_Objects_ZX(void* self,void* filter,std::uint8_t respawn) {
    auto* array=static_cast<Object_Array_ZX*>(self);
    std::int32_t source=array->Count;
    for(std::int32_t i=source-1;i>=0;--i,--source) {
        void* object=array->Items[i];
        if(!object) continue;
        if(filter) {
            auto* owner=static_cast<Player_ZX*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(
                ::players::Primary_Field<void>(),static_cast<Owned_Object_ZX*>(object)->OwnerId));
            if(owner && owner->Filter==filter) continue;
        }
        void* selectable=nullptr;
        while(Find_Selectable_In_Hierarchy_VM(object,&selectable)) {
            if(respawn) Schedule_Hero_Respawn_ZI(selectable,nullptr,0.0f,0);
            leaf_h::Release_Self_And_Child(static_cast<leaf_h::ReleasableObject*>(selectable));
        }
        Destroy_Object_ZI(object,1);
        if(i>=array->Count) continue;
        const auto remaining=array->Count-i-1;
        if(remaining) {
            if(array->Flags&0x80000000u) {
                std::memmove(array->Items+i,array->Items+source,static_cast<std::size_t>(static_cast<std::int64_t>(remaining)*8));
            } else if(remaining>0) {
                if(i>source) {
                    auto dest=i-1+remaining;
                    auto src=array->Count-1;
                    for(auto n=remaining;n;--n) array->Items[dest--]=array->Items[src--];
                } else {
                    for(auto j=i,n=remaining;n;--n,++j) array->Items[j]=array->Items[j+1];
                }
            }
        }
        --array->Count;
    }
}
REIMPL_REPLACE(0x1404b7670,leaf::Destroy_Filtered_Objects_ZX);

std::uint32_t Execute_Named_Ability_ZX(void* self,const char* name,void* target,std::uint8_t enabled) {
    if(!name) return 0;
    auto* context=static_cast<Rule_Context_ZX*>(self);
    auto* table=context->Rules;
    Rule_ZX* rule=nullptr;
    for(auto** item=table->First;item!=table->Last;++item) {
        if(*item && foundation::Compare_Case_Insensitive(name,(*item)->Name.c_str())==0) {
            rule=*item; break;
        }
    }
    if(!rule || !(Check_Mode_Filter_PN(self,rule,nullptr)&0xff) ||
        static_cast<std::uint32_t>(Query_Event_State_UB(self,rule))!=1) return 0;
    Ability_Context_ZX local;
    reimpl::original<Ability_Context_ZX*(*)(Ability_Context_ZX*)>(0x14048c760)(&local);
    local.Enabled=enabled;
    std::uint8_t result=0;
    if(context->Object && context->Rules && context->Disabled!=1) {
        std::uint8_t respawn=0;
        result=static_cast<std::uint8_t>(Execute_Special_Ability_NY(rule,context->Object,target,&local,&respawn));
        if(respawn==1) {
            // Signature from call site 14037b86a: rcx rule, returns xmm0
            // delay; no other argument is defined after Execute_Special_Ability.
            using Delay=float(*)(void*);
            const float delay=reinterpret_cast<Delay>(rule->VTable[12])(rule);
            Schedule_Hero_Respawn_ZI(context->Object,nullptr,delay,1);
            leaf_h::Release_Self_And_Child(static_cast<leaf_h::ReleasableObject*>(context->Object));
        }
    }
    reimpl::original<void(*)(Ability_Context_ZX*)>(0x14048c8b0)(&local);
    return result;
}
REIMPL_REPLACE(0x14037b750,leaf::Execute_Named_Ability_ZX);
}

namespace leaf {
void Move_Group_To_Position_ZX(void* self,const float* position,std::uint8_t clear) {
    auto* group=static_cast<Group_Order_ZX*>(self);
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 14073bf72: rcx manager; rdx position and
    // r8b clear retain this function's input values.
    using GetSystem=void*(*)(void*,const float*,std::uint8_t);
    void* system=(*reinterpret_cast<GetSystem* const*>(manager))[69](manager,position,clear);
    void* coordinator=system ? Create_Movement_Coordinator_UA(system) : nullptr;
    if(clear) {
        // Signature from call site 14073bf99: only rcx is defined,
        // rdx holds the vtable used to address slot 21.
        using Clear=void(*)(void*);
        reinterpret_cast<Clear>(group->VTable[21])(group);
    }
    if(!group->DestinationList || !group->List) { group->Finished=1; return; }
    auto* head=&group->List->Head;
    for(auto* node=head->Next;node!=head;node=node->Next) {
        void* object=node->Member ? node->Member-0x18 : nullptr;
        if(!object || !coordinator || !Can_Move_Object_PU(system,object)) continue;
        auto* member=static_cast<GameObjectClass*>(object);
        Attach_Intrusive_Membership_BP(group->DestinationList,static_cast<MultiLinkedListMember*>(member),1);
        Remove_Object_From_Coordinators_NM(system,object);
        // Signature from call site 14073c02f: rcx coordinator, rdx object,
        // r8d=0. The preceding direct call clobbers other volatile values.
        using Add=void(*)(void*,void*,std::uint32_t);
        (*reinterpret_cast<Add* const*>(coordinator))[3](coordinator,object,0);
    }
    if(!coordinator) return;
    auto* list=static_cast<Coordinator_ZX*>(coordinator);
    const auto count=static_cast<std::int32_t>(list->Last-list->First);
    if(!count) { Remove_Pointer_And_Delete_Entry(system,coordinator); return; }
    auto order=Make_Order_ZX({position[0],position[1],position[2]});
    order.Flags=group->Flags;
    // 0x140800804 is the exact 1e18 sentinel tested by ucomiss.
    if(group->Weight!=(0x1.bc16d6p+59f)) order.Weight=group->Weight;
    Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x14073bf40,leaf::Move_Group_To_Position_ZX);

void Update_Weather_Transition_ZX(void* self) {
    auto* weather=static_cast<Weather_ZX*>(self);
    if(!(Refresh_Weather_ZP(self,0)&0xff) || !weather->Enabled || !weather->Current) return;
    if(weather->Transition) {
        const float progress=reimpl::original<float(*)(void*)>(0x1404ad2a0)(weather->Timer);
        // minss uses its source for NaN and equality.
        const float blend=std::isnan(progress) || progress<=1.0f ? progress : 1.0f;
        float value=(1.0f-blend)*weather->Current->Exposure+weather->Target->Exposure*blend;
        RtsScene_Set_Exposure(weather->Scene,value,-1);
        value=(1.0f-blend)*weather->Current->Intensity+weather->Target->Intensity*blend;
        if(weather->Renderable) Set_Particle_Transition_YV(static_cast<Renderable_ZX*>(weather->Renderable)->Particles,0,&value,0.0f);
        Weather_Fade_To_YD(static_cast<void*>(&audio::Weather_Audio()),value);
        const float previous=weather->Intensity;
        // jb/jbe on unordered comparisons follow the original branches.
        if((previous<=0.5f && value>0.5f) || (previous>0.5f && !std::isnan(value) && value<=0.5f)) {
            weather->Intensity=value;
            Mark_Linked_Object_Interfaces_Dirty_OD((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry);
        } else weather->Intensity=value;
        value=(1.0f-blend)*weather->Current->Fog+weather->Target->Fog*blend;
        if(RtsScene_Get_Fog_Enabled(weather->Scene,-1)&0xff) RtsScene_Set_Fog_Blend(weather->Scene,value,-1);
    }
    if(!leaf_h::Span_Sum_Within_Global_Limit(reinterpret_cast<leaf_h::IntSpan*>(weather->Timer))) return;
    if(!weather->Transition) {
        weather->Transition=1;
        const float delay=weather->Current->Delay;
        Set_Registry_Value_And_Scaled(weather->Timer,foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),delay*0.3f,delay));
    } else Advance_Weather_ZQ(self);
}
REIMPL_REPLACE(0x14046a0c0,leaf::Update_Weather_Transition_ZX);
}

namespace leaf {
bool Transfer_Stolen_Vehicle_ZX(void*,void* source,void* target) {
    if(!source || !target) return false;
    auto* thief=static_cast<Thief_Object_ZX*>(source);
    auto* vehicle=static_cast<Thief_Object_ZX*>(target);
    auto* state=thief->ThiefState;
    if(!state || state->Transition!=0) return false;
    state->Transition=1;
    state->SourceType=vehicle->TypeId;
    const auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    const auto rate=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    state->Transition=0;
    state->StartTime=static_cast<float>(frame)/static_cast<float>(rate);
    void* particles=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reimpl::at<const char>(0x1408b2d10));
    if(particles) Create_Object_ZI((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,
        particles,thief->OwnerId,&thief->Position,&thief->Facing,1,0);
    if(Has_Unit_Ability_VO(target,0x2e)) {
        Vec3_ZX position{0,0,0};
        Perform_Ability_ZH(target,0x2e,1,&position,-1,0x3fffff);
    }
    state->TargetId=vehicle->OwnerId;
    Change_Object_Owner_ZH(target,thief->OwnerId,nullptr);
    vehicle->Flags3a2|=8;
    if(reimpl::original<std::uint8_t(*)(void*,std::int32_t)>(0x140372230)(vehicle->Type,-1)==1) {
        void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),state->TargetId);
        Query_Related_Player_Flag_OK((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,target,owner);
    }
    vehicle->Flags3a1|=0x10;
    if(vehicle->Stunnable!=0xff) {
        // GameObjectClass slot 2 Get_Interface, behavior index 56.
        void* behavior=static_cast<GameObjectClass*>(target)->Get_Interface(0x38);
        if(behavior) StunnableBehaviorClass_Clear_Flag_OY(behavior);
    }
    void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),thief->OwnerId);
    if(owner) {
        owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),thief->OwnerId);
        Remove_Object_Ids_KQ(owner,source);
    }
    auto* flagship=reimpl::original<Flagship_State_ZX*(*)(void*)>(0x140390740)(target);
    if(!flagship) return false;
    Transfer_Or_Destroy_Flagship_Members_ZI(flagship,target,source);
    Attach_And_Detach_Object_RS(flagship,target,source,0);
    flagship->Active=1;
    Register_Object_And_Children_OR((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,target,thief->OwnerId);
    void* signals=statics::Signal_Generator();
    Dispatch_Optional_Signal_UB(signals,thief->Signals,0x29,0);
    return true;
}
REIMPL_REPLACE(0x14063fae0,leaf::Transfer_Stolen_Vehicle_ZX);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
// Original names unknown; fields evidenced by 140045100.
struct Garrison_Type_ZX { std::uint8_t Pad[0x1688]; std::uint32_t SearchMask; };
static_assert(offsetof(Garrison_Type_ZX,SearchMask)==0x1688);
struct Garrison_Movement_ZX { std::uint8_t Pad[0x2a8]; std::int32_t Enabled; };
static_assert(offsetof(Garrison_Movement_ZX,Enabled)==0x2a8);
struct Garrison_Object_ZX {
 std::uint8_t Pad[0x78]; Vec3_ZX Position; std::uint8_t Pad84[0x24]; Garrison_Movement_ZX* Movement;
 std::uint8_t PadB0[0x1e8]; Garrison_Type_ZX* Type; std::uint8_t Pad2a0[0xe3]; std::uint8_t GarrisonBehavior;
};
static_assert(offsetof(Garrison_Object_ZX,Position)==0x78);
static_assert(offsetof(Garrison_Object_ZX,Movement)==0xa8);
static_assert(offsetof(Garrison_Object_ZX,Type)==0x298);
static_assert(offsetof(Garrison_Object_ZX,GarrisonBehavior)==0x383);
// Original stack rsp+40..ef; constructor's last write is +a8.
struct Garrison_Search_ZX {
 std::uint8_t Pad[0x20]; std::uint32_t Kind; Vec3_ZX Position;
 std::uint8_t Pad30[0x18]; float Radius; std::uint8_t Pad4c[0x12];
 std::uint8_t Flag5e,Flag5f; std::uint8_t Pad60[0x48]; std::uint32_t SearchMask; std::uint8_t TailAc[4];
};
static_assert(offsetof(Garrison_Search_ZX,Kind)==0x20);
static_assert(offsetof(Garrison_Search_ZX,Position)==0x24);
static_assert(offsetof(Garrison_Search_ZX,Radius)==0x48);
static_assert(offsetof(Garrison_Search_ZX,Flag5e)==0x5e);
static_assert(offsetof(Garrison_Search_ZX,Flag5f)==0x5f);
static_assert(offsetof(Garrison_Search_ZX,SearchMask)==0xa8);
static_assert(sizeof(Garrison_Search_ZX)==0xb0);
struct Direction_Group_ZX {
 std::uint8_t Pad[0x30]; std::uint8_t Listener[0x10]; std::uint32_t Frame; std::uint16_t State;
 std::uint8_t Pad46[2]; std::uint8_t* Source; std::uint8_t Pad50[8]; float Weight;
 std::uint8_t Pad5c[4]; void* Destination; Membership_List_ZX* Members;
};
static_assert(offsetof(Direction_Group_ZX,Listener)==0x30);
static_assert(offsetof(Direction_Group_ZX,Frame)==0x40);
static_assert(offsetof(Direction_Group_ZX,State)==0x44);
static_assert(offsetof(Direction_Group_ZX,Source)==0x48);
static_assert(offsetof(Direction_Group_ZX,Weight)==0x58);
static_assert(offsetof(Direction_Group_ZX,Destination)==0x60);
static_assert(offsetof(Direction_Group_ZX,Members)==0x68);
struct Frame_Mode_ZX { std::uint8_t Pad[0x10]; std::uint32_t Frame; };
static_assert(offsetof(Frame_Mode_ZX,Frame)==0x10);
struct Effect_Links_ZX { void* Primitive; void* Owner; void* Effect; void* Reserved; };
static_assert(offsetof(Effect_Links_ZX,Primitive)==0);
static_assert(offsetof(Effect_Links_ZX,Owner)==8);
static_assert(offsetof(Effect_Links_ZX,Effect)==0x10);
struct Plan_Effects_ZX { std::uint8_t Pad[0x2f0]; Effect_Links_ZX* Links; void* RenderEffect; };
static_assert(offsetof(Plan_Effects_ZX,Links)==0x2f0);
static_assert(offsetof(Plan_Effects_ZX,RenderEffect)==0x2f8);
struct Plan_Effect_Object_ZX { std::uint8_t Pad[0x38]; std::uint8_t Signals[0x18]; std::uint8_t Pad50[0xb0]; Plan_Effects_ZX* State; std::uint8_t Pad108[0x270]; std::uint8_t RechargeBehavior; };
static_assert(offsetof(Plan_Effect_Object_ZX,Signals)==0x38);
static_assert(offsetof(Plan_Effect_Object_ZX,State)==0x100);
static_assert(offsetof(Plan_Effect_Object_ZX,RechargeBehavior)==0x378);
template<class Fn> Fn Slot_ZX(void* object,std::size_t slot) {return (*reinterpret_cast<Fn* const*>(object))[slot];}
struct Fleet_Planet_ZX { std::uint8_t Pad[0x78]; Vec3_ZX Position; std::uint8_t Pad84[0x234]; void* Registry; };
static_assert(offsetof(Fleet_Planet_ZX,Position)==0x78);
static_assert(offsetof(Fleet_Planet_ZX,Registry)==0x2b8);
struct Fleet_State_ZX { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Fleet_State_ZX,Owner)==0x28);
}
namespace leaf {
void Issue_Garrison_Orders_ZX(void* self,void* object) {
 Clear_Selection_And_Release_Objects_BV(self);
 bool issued=false;
 if(object) {
  void* mode=*engine::modes::Manager_Field<void*,0x38>();
  // signature from call site 14004514d: rcx mode only, eax mode kind.
  auto kind=mode?Slot_ZX<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
  auto* unit=static_cast<Garrison_Object_ZX*>(object);
  if(kind==1) {
   Vec3_ZX position=unit->Position;
   if(unit->Movement && unit->Movement->Enabled) {
    Garrison_Search_ZX search;
    Construct_Spatial_State_KL(&search,object);
    search.Position=unit->Position;search.Kind=1;
    search.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(Get_Singleton_Token_TY(),object);
    search.Flag5e=0;search.SearchMask=unit->Type->SearchMask;search.Flag5f=1;
    Reset_Movement_Previews_UT(&search);
    Find_Ring_Position_NR(Get_Singleton_Token_TY(),&search,&position.X);
    Destroy_Path_Storage_UP(&search);
   }
   if(position.X==unit->Position.X && position.Y==unit->Position.Y && position.Z==unit->Position.Z) {
    auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* list=reimpl::original<Membership_List_ZX*(*)(void*,std::int32_t)>(0x1402ad080)((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,id);
    for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
     auto* target=reinterpret_cast<Garrison_Object_ZX*>(node->Member?node->Member-0x18:nullptr);
     if(target->GarrisonBehavior==0xff || !Check_Byte_Flags_And_Child(target) || !Masks_Overlap_Or_Unset_Entry(object,target))continue;
     void* event=game_stl::Game_New(0x68);
     if(event)event=Construct_Move_To_Garrison_Event_Entry(event);
     Select_Approach_Point_PI(event,object,target,4);
     Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);issued=true;
    }
   }
  }
 }
 if(issued)Play_Selection_Move_ZQ(self,nullptr);
 else Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
 *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc1>()=0;
 *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>()=0;
}
REIMPL_REPLACE(0x140045100,leaf::Issue_Garrison_Orders_ZX);
void Move_Group_Direction_ZX(void* self,std::uint8_t clear) {
 auto* group=static_cast<Direction_Group_ZX*>(self);
 auto* mode=*engine::modes::Manager_Field<Frame_Mode_ZX*,0x38>();group->Frame=mode?mode->Frame:0;
 (void)reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self));
 Vec3_ZX position;Find_Directional_Safe_Position_SN(self,&position.X);
 const auto sentinel=(0x1.bc16d6p+59f);
 if(position.X==sentinel && position.Y==sentinel && position.Z==sentinel){group->State=0x100;return;}
 void* manager=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 14073b226: only rcx; rdx is volatile after the position query.
 void* system=Slot_ZX<void*(*)(void*)>(manager,69)(manager);
 void* coordinator=system?Create_Movement_Coordinator_UA(system):nullptr;
 if(clear) {
  Initialize_Movement_Membership_UH(self);
  auto* source=group->Source?group->Source+0x38:nullptr;
  Attach_Signal_If_Present_QP(engine::signals::Get_Dispatcher(),source,group->Listener,0x10);
 }
 if(!group->Destination || !group->Members){group->State=0x100;return;}
 auto* head=&group->Members->Head;
 for(auto* node=head->Next;node!=head;node=node->Next) {
  void* object=node->Member?node->Member-0x18:nullptr;
  if(object && coordinator && Can_Move_Object_PU(system,object)) {
   Attach_Intrusive_Membership_BP(group->Destination,static_cast<MultiLinkedListMember*>(static_cast<GameObjectClass*>(object)),1);
   Remove_Object_From_Coordinators_NM(system,object);
   // signature from call site 14073b2ff: rcx coordinator, rdx object, r8d=0.
   Slot_ZX<void(*)(void*,void*,std::uint32_t)>(coordinator,3)(coordinator,object,0);
  }
 }
 if(!coordinator)return;
 auto* list=static_cast<Coordinator_ZX*>(coordinator);
 if(static_cast<std::int32_t>(list->Last-list->First)==0){Remove_Pointer_And_Delete_Entry(system,coordinator);return;}
 auto order=Make_Order_ZX(position);order.Weight=group->Weight;
 Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x14073b180,leaf::Move_Group_Direction_ZX);
void Remove_Plan_Effects_ZX(void* self,void* object,void* target) {
 Remove_Named_Object_Effect(self,object,target,0);
 auto* unit=static_cast<Plan_Effect_Object_ZX*>(object);auto* state=unit->State;
 auto* manager=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1407158af: rcx manager, full rax checked.
 if(state && manager && Slot_ZX<void*(*)(void*)>(manager,32)(manager)) {
  bool removed=false;auto* links=state->Links;
  if(links) {
   if(links->Primitive)reimpl::original<void(*)(void*)>(0x14037f9d0)(links->Primitive);
   // signature from call site 1407158f7: rcx owner, rdx effect, no other defined arguments.
   if(links->Effect && links->Owner)Slot_ZX<void(*)(void*,void*)>(links->Owner,6)(links->Owner,links->Effect);
   // signature from call sites 140715909/922/93a/948: rcx reference; slot 1 release.
   if(links->Effect){Slot_ZX<void(*)(void*)>(links->Effect,1)(links->Effect);links->Effect=nullptr;}
   links->Owner=nullptr;
   void* primitive=links->Primitive;
   void* effect=nullptr;
   if(primitive){Slot_ZX<void(*)(void*)>(primitive,1)(primitive);links->Primitive=nullptr;effect=links->Effect;}
   primitive=nullptr;
   if(effect){Slot_ZX<void(*)(void*)>(effect,1)(effect);primitive=links->Primitive;}
   if(primitive)Slot_ZX<void(*)(void*)>(primitive,1)(primitive);
   game_stl::Game_Delete(links,0x20);state->Links=nullptr;removed=true;
  }
  if(state->RenderEffect){reimpl::original<void(*)(void*)>(0x1407dcd00)(state->RenderEffect);state->RenderEffect=nullptr;removed=true;}
  if(removed && unit->RechargeBehavior!=0xff){
   void* behavior=static_cast<GameObjectClass*>(object)->Get_Interface(0x46);
   if(behavior)Arm_Modified_Recharge_VV(behavior,0x37);
  }
 }
 Vec3_ZX zero{0,0,0};Perform_Ability_ZH(object,0x37,0,&zero,-1,0x3fffff);
 // Caller 14071538f ignores rax; tail dispatcher is void (rule 7).
 Dispatch_Optional_Signal_UB(statics::Signal_Generator(),unit->Signals,0x29,0);
}
REIMPL_REPLACE(0x140715870,leaf::Remove_Plan_Effects_ZX);
void* Create_Named_Galactic_Fleet_ZX(void*,void* type,void* object,std::int32_t owner) {
 void* fleetType=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),foundation::Galactic_Fleet_Type_Name);
 if(!fleetType)return nullptr;
 auto* planet=static_cast<Fleet_Planet_ZX*>(object);Vec3_ZX position=planet->Position,orientation{0,0,0};
 void* fleet=Create_Object_ZI(planet->Registry,fleetType,owner,&position,&orientation,1,0);
 // GameObjectClass slot 2 Get_Interface (140401739), r8 is vtable scratch.
 void* behavior=static_cast<GameObjectClass*>(fleet)->Get_Interface(4);
 auto& next=*&events::Fleet_Name_Sequence();const auto number=next++;
 auto* text=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_OBJECT_GALACTIC_FLEET"));
 wchar_t buffer[128];Format_Wide_Counted_IY(buffer,128,L"%s %d",text->c_str(),number);
 game_stl::WString name;name.Pointer=nullptr;name.Size=0;name.Capacity=7;
 std::uint64_t length=0;while(buffer[length])++length;Assign_Wide_Text_TC(&name,buffer,length);
 game_stl::WString copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=0;
 if(name.Size<8){std::memcpy(copy.Buffer,name.c_str(),16);copy.Capacity=7;}
 else {auto capacity=name.Size|7; if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
  copy.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&copy,capacity+1));std::memmove(copy.Pointer,name.c_str(),name.Size*2+2);copy.Capacity=capacity;}
 copy.Size=name.Size;Assign_Member_WString_And_Tidy_ST(behavior,fleet,&copy);
 Attach_Fleet_To_Planet_XL(behavior,fleet,object,0,0);Set_Fleet_Tether_Target_YL(behavior,fleet,nullptr,0);
 game_stl::Tidy(&name);
 void* member=Create_Object_ZI(planet->Registry,type,owner,&position,&orientation,1,0);
 Attach_Team_Member_WE(behavior,static_cast<Fleet_State_ZX*>(behavior)->Owner,member);
 return fleet;
}
REIMPL_REPLACE(0x140401660,leaf::Create_Named_Galactic_Fleet_ZX);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
namespace {
struct Preview_Mode_ZX {std::uint8_t Pad[0x20];void* Objects;};
static_assert(offsetof(Preview_Mode_ZX,Objects)==0x20);
struct Surface_Record_ZX {game_stl::String Type;std::uint8_t Pad[0xe0];std::uint8_t Attach;std::uint8_t Pad101[7];};
static_assert(offsetof(Surface_Record_ZX,Attach)==0x100);static_assert(sizeof(Surface_Record_ZX)==0x108);
struct Surface_State_ZX {void* Object;std::uint8_t Pad08[8];Surface_Record_ZX* Records;std::uint8_t Pad18[0x11];std::uint8_t Attached;};
static_assert(offsetof(Surface_State_ZX,Object)==0);static_assert(offsetof(Surface_State_ZX,Records)==0x10);static_assert(offsetof(Surface_State_ZX,Attached)==0x29);
struct Surface_Object_ZX {std::uint8_t Pad[0x84];Vec3_ZX Facing;std::uint8_t Pad90[0x1c4];float X;std::uint8_t Pad258[0xc];float Y;std::uint8_t Pad268[0xc];float Z;std::uint8_t Pad278[0x28];void* Renderable;};
static_assert(offsetof(Surface_Object_ZX,Facing)==0x84);static_assert(offsetof(Surface_Object_ZX,X)==0x254);static_assert(offsetof(Surface_Object_ZX,Y)==0x264);static_assert(offsetof(Surface_Object_ZX,Z)==0x274);static_assert(offsetof(Surface_Object_ZX,Renderable)==0x2a0);
struct Surface_Render_ZX {std::uint8_t Pad[0xac];std::int32_t Bone;};static_assert(offsetof(Surface_Render_ZX,Bone)==0xac);
struct Surface_List_ZX {std::uint8_t Pad[0xd0];void** First;void** Last;};static_assert(offsetof(Surface_List_ZX,First)==0xd0);static_assert(offsetof(Surface_List_ZX,Last)==0xd8);
struct Effect_Behavior_ZX {std::uint8_t Pad[0x40];std::uint8_t Enabled;};static_assert(offsetof(Effect_Behavior_ZX,Enabled)==0x40);
struct Name_Event_ZX {std::int32_t Kind;std::uint32_t Pad;game_stl::String Name;};static_assert(offsetof(Name_Event_ZX,Kind)==0);static_assert(offsetof(Name_Event_ZX,Name)==8);
struct Battle_Record_ZX {std::int32_t Id;std::uint32_t Reserved,Value;};static_assert(offsetof(Battle_Record_ZX,Id)==0);static_assert(offsetof(Battle_Record_ZX,Value)==8);
}
namespace leaf {
void Create_Surface_Effect_ZX(void* self,void* object,std::int32_t index) {
 auto* state=static_cast<Surface_State_ZX*>(self);
 auto registry=[](){return (*engine::modes::Manager_Field<Preview_Mode_ZX*,0x38>())->Objects;};
 if(state->Object){Queue_Object_Removal_ZJ(registry(),state->Object);state->Object=nullptr;state->Attached=0;}
 void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),state->Records[index].Type.c_str());if(!type)return;
 auto* unit=static_cast<Surface_Object_ZX*>(object);Vec3_ZX position{unit->X,unit->Y,unit->Z},facing=unit->Facing;
 auto* player=static_cast<Player_ZX*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
 state->Object=Create_Object_ZI(registry(),type,player->Id,&position,&facing,1,0);if(!state->Object)return;
 auto* behavior=static_cast<Effect_Behavior_ZX*>(static_cast<GameObjectClass*>(state->Object)->Get_Interface(12));if(behavior)behavior->Enabled=1;
 if(!state->Object || !state->Records[index].Attach || !unit->Renderable)return;
 void* render=unit->Renderable;
 // signature from call sites 1405ee363 and 1405ee4ee: rcx render; slots 0/1 AddRef/Release, not deleting destructors.
 Slot_ZX<void(*)(void*)>(render,0)(render);
 void* model=game::Get_Hierarchy_Model(render);
 if(model) {
  auto bone=Find_Owner_String_Index_RW(model,"B_SurfaceFX");
  if(bone>=0) {
   bool attach=true;
   if(static_cast<Surface_Render_ZX*>(unit->Renderable)->Bone==-1) {
    void* effect=nullptr;
    if(state->Object) {
     auto* effectObject=static_cast<Surface_Object_ZX*>(state->Object);
     if(effectObject->Renderable)effect=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(effectObject->Renderable));
     if(effect) {
      // signature from call site 1405ee3e8: rcx effect, returns chain pointer.
      auto* chain=static_cast<game_stl::ListNode*>(Slot_ZX<void*(*)(void*)>(effect,4)(effect));
      while(chain && chain!=engine::graphics::Emitter_Type<game_stl::ListNode>())chain=chain->Prev;
      if(!chain)effect=nullptr;
     }
    }
    auto* list=reinterpret_cast<Surface_List_ZX*>(::tiny::Get_Qword_Field<0xd0>(effect));
    auto count=static_cast<std::int32_t>(list->Last-list->First);std::int32_t property=0;
    for(std::int32_t i=0;i<count;++i) {
     if(!attach)break;
     void* item=reimpl::original<void*(*)(void*,std::int32_t,void*)>(0x140172d60)(list,i,nullptr);
     if(Get_Render_Property_BY(item,0x34,&property))attach=attach && property==0;
    }
   }
   if(attach){Vec3_ZX zero{0,0,0};Attach_To_Parent_XN(state->Object,object,static_cast<std::uint32_t>(bone),&zero.X);state->Attached=1;}
   else if(state->Object){Queue_Object_Removal_ZJ(registry(),state->Object);state->Object=nullptr;state->Attached=0;}
  }
 }
 Slot_ZX<void(*)(void*)>(render,1)(render);
}
REIMPL_REPLACE(0x1405ee200,leaf::Create_Surface_Effect_ZX);
void Handle_Player_Ready_Event_ZX(void* event) {
 auto* input=static_cast<Name_Event_ZX*>(event);void* dialog=engine::modes::Global_Dialog_Votes();
 if(input->Kind==1) {
  if(input->Name.Size==27 && std::memcmp(input->Name.c_str(),"IDC_DIALOG_BOX_BUTTON_RIGHT",27)==0)Set_Player_Values_PU(dialog,2,0);
  if(input->Name.Size==26 && std::memcmp(input->Name.c_str(),"IDC_DIALOG_BOX_BUTTON_LEFT",26)==0)Set_Player_Values_PU(dialog,1,0);
  return;
 }
 if(input->Kind!=12)return;
 Update_Player_Ready_Dialog_VA();
 // Import slot confirmed as timeGetTime.
 auto now=engine::timing::Clock_Ticks();
 auto& start=engine::ui::Auto_Resolve_Vote().Started;
 if(start && now-engine::timing::Clock_Origin()-start>*engine::config::Game_Constants_Field<std::uint32_t,0x2f4>()*1000u){start=0;Set_Player_Values_PU(dialog,2-(*engine::config::Game_Constants_Field<std::uint8_t,0x2f2>()!=0),0);}
 std::int32_t unknown=0,ready=0,waiting=0;
 reimpl::original<void(*)(void*,std::int32_t*,std::int32_t*,std::int32_t*)>(0x1404906f0)(dialog,&unknown,&waiting,&ready);
 auto special=[](){return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());};
 if((unknown==0 && ready==0)||(!special() && waiting==1)) {
  reimpl::original<void(*)()>(0x140086cf0)();
  if(engine::ui::Auto_Resolve_Vote().Mode!=2)Show_Auto_Resolve_Dialog_VF(0);
  else {Collect_Team_Ids_KU();Show_Auto_Resolve_Dialog_VG(0);}
  *engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=0;return;
 }
 if(unknown && (special()||ready!=1))return;
 const bool space=engine::ui::Auto_Resolve_Vote().Mode==2;
 reimpl::original<void(*)()>(0x140086cf0)();
 auto* registry=(*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry;
 auto* record=static_cast<Battle_Record_ZX*>(space?Get_Item_470_If_Count_Positive_Entry(registry):Get_Head_If_Count_Entry(registry));
 void* object=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,record->Id);
 auto value=record->Value;
 if(*engine::modes::Manager_Field<std::int32_t,0x2c>()>0)Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(),1);
 Activate_Battle_Load_ZP(*engine::modes::Manager_Field<std::uint32_t,0x18>(),space?2:1,object,value,nullptr,0,nullptr);
}
REIMPL_REPLACE(0x140086d40,leaf::Handle_Player_Ready_Event_ZX);
}

#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include <xmmintrin.h>
namespace {
struct Compass_ZX {std::uint8_t Pad[0x820];void* BuildType;std::uint8_t Pad828[0x68];void* Object;};
static_assert(offsetof(Compass_ZX,BuildType)==0x820);static_assert(offsetof(Compass_ZX,Object)==0x890);
struct Compass_Mode_ZX {std::uint8_t Pad[0x90];void* Camera;};static_assert(offsetof(Compass_Mode_ZX,Camera)==0x90);
struct Selection_Count_ZX {std::uint8_t Pad[0x30];std::int32_t Count;};static_assert(offsetof(Selection_Count_ZX,Count)==0x30);
struct Cash_State_ZX {std::uint8_t Pad[8];std::int32_t Owner;float Progress;};static_assert(offsetof(Cash_State_ZX,Owner)==8);static_assert(offsetof(Cash_State_ZX,Progress)==12);
struct Cash_Type_ZX {std::uint8_t Pad[0x79];std::uint8_t CanCapture;std::uint8_t Pad7a[0x1f36];float Income,Radius,Duration;};
static_assert(offsetof(Cash_Type_ZX,CanCapture)==0x79);static_assert(offsetof(Cash_Type_ZX,Income)==0x1fb0);static_assert(offsetof(Cash_Type_ZX,Radius)==0x1fb4);static_assert(offsetof(Cash_Type_ZX,Duration)==0x1fb8);
struct Cash_Registry_ZX {std::uint8_t Pad[0x63c];std::uint8_t Color;};static_assert(offsetof(Cash_Registry_ZX,Color)==0x63c);
struct Cash_Object_ZX {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_ZX Position;std::uint8_t Pad84[0x114];Cash_State_ZX* Cash;std::uint8_t Pad1a0[0xf8];Cash_Type_ZX* Type;void* Model;std::uint8_t Pad2a8[0x10];Cash_Registry_ZX* Registry;};
static_assert(offsetof(Cash_Object_ZX,Owner)==0x58);static_assert(offsetof(Cash_Object_ZX,Position)==0x78);static_assert(offsetof(Cash_Object_ZX,Cash)==0x198);static_assert(offsetof(Cash_Object_ZX,Type)==0x298);static_assert(offsetof(Cash_Object_ZX,Model)==0x2a0);static_assert(offsetof(Cash_Object_ZX,Registry)==0x2b8);
struct Cash_AI_ZX {std::uint8_t Pad[0x108];std::uint8_t Enabled;};static_assert(offsetof(Cash_AI_ZX,Enabled)==0x108);
struct Cash_Player_ZX {std::uint8_t Pad[0x4c];std::int32_t Id,Color;std::uint8_t Pad54[0x14];Cash_AI_ZX* AI;};static_assert(offsetof(Cash_Player_ZX,Id)==0x4c);static_assert(offsetof(Cash_Player_ZX,Color)==0x50);static_assert(offsetof(Cash_Player_ZX,AI)==0x68);
}
namespace leaf {
bool Create_Movement_Compass_ZX(void* self,const float* start,const float* end) {
 auto* compass=static_cast<Compass_ZX*>(self);if(compass->Object)return false;
 auto* table=::players::Primary_Field<void>();auto id=Current_Pointer_Field_4C(table);
 auto* selection=reimpl::original<Selection_Count_ZX*(*)(void*,std::int32_t)>(0x1402ad080)((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,id);if(selection->Count<1)return false;
 void* key=First_Element_With_Flag_108((&engine::factions::Primary()));
 auto* player=reimpl::original<Player_ZX*(*)(void*,void*)>(0x140294d30)(table,key);
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1400400e3: rcx mode, eax kind.
 auto kind=mode?Slot_ZX<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 mode=*engine::modes::Manager_Field<void*,0x38>();
 Vec3_ZX first,second;float orientation[16];void* type;
 if(kind==2) {
  float origin[4],direction[4];
  auto project=[&](const float* screen){Camera_Pixel_Ray_RY(static_cast<Compass_Mode_ZX*>(*engine::modes::Manager_Field<void*,0x38>())->Camera,_mm_cvtt_ss2si(_mm_set_ss(screen[0])),_mm_cvtt_ss2si(_mm_set_ss(screen[1])),origin,direction);
   return Vec3_ZX{(((origin[0]+direction[0])-origin[0])/((direction[2]+origin[2])-origin[2]))*(0.0f-origin[2])+origin[0],(((origin[1]+direction[1])-origin[1])/((direction[2]+origin[2])-origin[2]))*(0.0f-origin[2])+origin[1],0};};
  first=project(start);
  if(Determine_Interaction_Cursor_ZR(self,nullptr,&first.X,end,compass->BuildType,nullptr)!=4)return false;
  second=project(end);Direction_To_Euler_BV(orientation,&first,&second);
  type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reimpl::at<const char>(0x1408005f8));
 }else if(kind==1 && mode) {
  first={0,0,0};Screen_Terrain_Point_TA(mode,_mm_cvtt_ss2si(_mm_set_ss(start[0])),_mm_cvtt_ss2si(_mm_set_ss(start[1])),&first.X);first.Z+=2.0f;
  if(Determine_Interaction_Cursor_ZR(self,nullptr,&first.X,end,compass->BuildType,nullptr)!=4)return false;
  second={0,0,0};Screen_Terrain_Point_TA(mode,_mm_cvtt_ss2si(_mm_set_ss(end[0])),_mm_cvtt_ss2si(_mm_set_ss(end[1])),&second.X);second.X+=2.0f;second.Y+=2.0f;second.Z+=2.0f;
  Direction_To_Euler_BV(orientation,&first,&second);type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reimpl::at<const char>(0x140800610));
 }else return false;
 compass->Object=Create_Object_ZI((*engine::modes::Manager_Field<Preview_Mode_ZX*,0x38>())->Objects,type,player->Id,&first,orientation,1,0);return true;
}
REIMPL_REPLACE(0x140040040,leaf::Create_Movement_Compass_ZX);
std::uint32_t Update_Cash_Point_ZX(void* self,void* object,std::int32_t frame) {
 auto* behavior=static_cast<BehaviorClass*>(self);behavior->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto unit=[&](){return reinterpret_cast<Cash_Object_ZX*>(behavior->Owner);};auto* state=unit()->Cash;if(!state)return 0x650000;
 std::int32_t candidate=-1;bool multiple=false;
 for(std::int32_t i=0;i<*::players::Primary_Field<std::int32_t, 0x28>();++i) {
  auto* player=(*::players::Primary_Field<Cash_Player_ZX**, 0x20>())[i];if(!player)continue;
  auto position=unit()->Position;
  auto* list=static_cast<Object_List_ZX*>(Query_Radius_Objects_VY(unit()->Registry,-1,player->Id,&position.X,unit()->Type->Radius,0x7fffffff,0));
  if(!list || !list->Count)continue;
  const auto count=list->Count;
  for(std::int32_t j=0;j<count;++j) {
   if(!reinterpret_cast<Cash_Object_ZX*>(list->Items[j])->Type->CanCapture)continue;
   if(candidate!=-1){multiple=true;break;}candidate=player->Id;break;
  }
  if(multiple)break;
 }
 if(!multiple && candidate!=-1 && candidate!=unit()->Owner)state->Owner=candidate;
 bool changed=false;
 if(state->Owner!=-1) {
  float duration=unit()->Type->Duration;
  if(duration!=0.0f) {
   float step=(1.0f/duration)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
   // CashPointBehaviorClass / BehaviorClass slot 5 Get_Update_Period.
   step*=static_cast<float>(behavior->Get_Update_Period());
   if(state->Owner==unit()->Owner){auto progress=step+state->Progress;state->Progress=(std::isnan(progress)||progress<=1.0f)?progress:1.0f;}
   else {state->Progress-=step;if(state->Progress<=0.0f){Change_Object_Owner_ZH(unit(),state->Owner,nullptr);state->Progress=0.0f;}}
   changed=true;
  }
 }
 auto* player=::players::Native_Index_Lookup<Cash_Player_ZX*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),unit()->Owner);
 if((!player->AI || !player->AI->Enabled) && state->Owner==player->Id && state->Progress>=1.0f) {
  float amount=unit()->Type->Income/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());amount*=static_cast<float>(behavior->Get_Update_Period());Player_Add_Credits_NF(player,amount,0);
 }
 if(changed && unit()->Registry->Color) {
  void* color=players::Lookup_Color(player->Color);
  float original[4];Copy_Float4(original,static_cast<const float*>(color));float blended[4];
  if(player->AI && player->AI->Enabled)original[0]=original[1]=original[2]=0;
  blended[0]=original[0]*state->Progress;blended[1]=original[1]*state->Progress;blended[2]=original[2]*state->Progress;
  if(unit()->Model)Set_Model_Color_WL(unit()->Model,blended,0);

 }
 return 0x650000;
}
REIMPL_REPLACE(0x140621370,leaf::Update_Cash_Point_ZX);
}

#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
namespace {
struct Flight_Object_ZX {std::uint8_t Pad[0x78];Vec3_ZX Position,Facing;std::uint8_t Pad90[0x210];void* Model;std::uint8_t Pad2a8[0x10];void* Registry;std::uint8_t Pad2c0[0xe2];std::uint8_t Flags;};
static_assert(offsetof(Flight_Object_ZX,Position)==0x78);static_assert(offsetof(Flight_Object_ZX,Facing)==0x84);static_assert(offsetof(Flight_Object_ZX,Model)==0x2a0);static_assert(offsetof(Flight_Object_ZX,Registry)==0x2b8);static_assert(offsetof(Flight_Object_ZX,Flags)==0x3a2);
struct Flight_Behavior_ZX {std::uint8_t Pad[0x28];Flight_Object_ZX* Owner;};static_assert(offsetof(Flight_Behavior_ZX,Owner)==0x28);
struct Flight_State_ZX {std::uint8_t Pad[0x14];Vec3_ZX Direction;std::uint8_t Pad20[0xc];Vec3_ZX Start;std::uint8_t Pad38[0x24];std::int32_t Target;std::uint32_t Flags;};
static_assert(offsetof(Flight_State_ZX,Direction)==0x14);static_assert(offsetof(Flight_State_ZX,Start)==0x2c);static_assert(offsetof(Flight_State_ZX,Target)==0x5c);static_assert(offsetof(Flight_State_ZX,Flags)==0x60);
struct Flight_Center_ZX {std::uint8_t Pad[0x628];Vec3_ZX Center;};static_assert(offsetof(Flight_Center_ZX,Center)==0x628);
struct Projectile_Type_ZX {std::uint8_t Pad[0x4bc];float Acceleration;std::uint8_t Pad4c0[0x1b28];std::uint32_t Kind;};static_assert(offsetof(Projectile_Type_ZX,Acceleration)==0x4bc);static_assert(offsetof(Projectile_Type_ZX,Kind)==0x1fe8);
struct Projectile_State_ZX {
 std::uint8_t Pad[8];void* Target;std::int32_t TargetId;std::uint8_t Pad14[0x28];Vec3_ZX Endpoint;
 std::uint8_t Pad48[0x10];std::int32_t SourceId;std::uint32_t Flags;std::uint8_t Pad60[4];std::uint32_t Value64,Value68;float Distance;std::uint32_t Kind;
 Vec3_ZX Facing,Start;std::uint8_t Pad8c[4];float Speed;
};
static_assert(offsetof(Projectile_State_ZX,Target)==8);static_assert(offsetof(Projectile_State_ZX,TargetId)==0x10);static_assert(offsetof(Projectile_State_ZX,Endpoint)==0x3c);static_assert(offsetof(Projectile_State_ZX,SourceId)==0x58);static_assert(offsetof(Projectile_State_ZX,Flags)==0x5c);static_assert(offsetof(Projectile_State_ZX,Value64)==0x64);static_assert(offsetof(Projectile_State_ZX,Value68)==0x68);static_assert(offsetof(Projectile_State_ZX,Distance)==0x6c);static_assert(offsetof(Projectile_State_ZX,Kind)==0x70);static_assert(offsetof(Projectile_State_ZX,Facing)==0x74);static_assert(offsetof(Projectile_State_ZX,Start)==0x80);static_assert(offsetof(Projectile_State_ZX,Speed)==0x90);
struct Projectile_Object_ZX {std::uint8_t Pad[0x50];std::int32_t Id;std::uint32_t Reserved;std::int32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_ZX Position,Facing;std::uint8_t Pad90[0x58];Projectile_State_ZX* State;std::uint8_t PadF0[0x1a8];Projectile_Type_ZX* Type;};
static_assert(offsetof(Projectile_Object_ZX,Id)==0x50);static_assert(offsetof(Projectile_Object_ZX,Owner)==0x58);static_assert(offsetof(Projectile_Object_ZX,Position)==0x78);static_assert(offsetof(Projectile_Object_ZX,Facing)==0x84);static_assert(offsetof(Projectile_Object_ZX,State)==0xe8);static_assert(offsetof(Projectile_Object_ZX,Type)==0x298);
float Sine_ZX(float v){if((std::bit_cast<std::uint32_t>(v)&0x7f800000u)<=0x1d000000u)return v;return foundation::Sine(v);}
float Cosine_ZX(float v){if((std::bit_cast<std::uint32_t>(v)&0x7f800000u)<=0x1d000000u)return 1;return foundation::Cosine(v);}
}
namespace leaf {
bool Initialize_Space_Flight_ZX(void* self,void* stateObject,std::uint32_t* result) {
 auto* behavior=static_cast<Flight_Behavior_ZX*>(self);auto* state=static_cast<Flight_State_ZX*>(stateObject);
 *result=0x650000;state->Flags=0;Vec3_ZX start=behavior->Owner->Position,position,direction;state->Start=start;
 // SimpleSpaceLocomotorBehaviorClass / LocomotorCommonClass slot 84,
 // implementation 14042c1c0 reads rcx/rdx/r8/r9 and stack output (no xmm arguments).
 Slot_ZX<void(*)(void*,Vec3_ZX*,Vec3_ZX*,Vec3_ZX*,Vec3_ZX*)>(self,84)(self,&start,&behavior->Owner->Facing,&position,&direction);
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(behavior->Owner),&position.X,0);Lock_Current_Orders_ZH(behavior->Owner,1);
 state->Direction=direction;auto scale=*engine::camera::Motion_Field<float,0x16c>();direction.X*=scale;direction.Y*=scale;direction.Z*=scale;
 if(!*events::Scheduled_Field<std::uint8_t,0xbe>()){Set_Flag_Pair(behavior->Owner->Model,1);behavior->Owner->Flags|=1;}
 auto center=static_cast<Flight_Center_ZX*>(behavior->Owner->Registry)->Center;
 Vec3_ZX farPoint{direction.X+center.X,direction.Y+center.Y,direction.Z+center.Z};
 Vec3_ZX normal{center.X-farPoint.X,center.Y-farPoint.Y,center.Z-farPoint.Z};
 float length=foundation::Square_Root((normal.Y*normal.Y+normal.X*normal.X)+normal.Z*normal.Z);
 if(length>0){auto inverse=1.0f/length;normal.X*=inverse;normal.Y*=inverse;normal.Z*=inverse;}
 auto dot=(farPoint.X*normal.X+normal.Y*farPoint.Y)+normal.Z*farPoint.Z;
 Vec3_ZX difference{dot*normal.X-position.X,dot*normal.Y-position.Y,dot*normal.Z-position.Z};
 auto denominator=((start.Y-position.Y)*normal.Y+normal.X*(start.X-position.X))+(start.Z-position.Z)*normal.Z;
 float numerator=(difference.Y*normal.Y+normal.X*difference.X)+difference.Z*normal.Z;
 auto absolute=static_cast<float>(foundation::Absolute(static_cast<double>(denominator)));
 Vec3_ZX intersection;
 if(!(absolute>=(0x1.a36e2ep-14f)))intersection={0,0,0};
 else {auto t=numerator/denominator;intersection={position.X+t*(start.X-position.X),position.Y+(start.Y-position.Y)*t,position.Z+(start.Z-position.Z)*t};}
 auto dx=start.X-intersection.X,dy=start.Y-intersection.Y,dz=start.Z-intersection.Z;
 length=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
 if(length<*engine::camera::Motion_Field<float,0x1ac>())*engine::camera::Motion_Field<float,0x1ac>()=length;
 if(length>*engine::camera::Motion_Field<float,0x1b0>())*engine::camera::Motion_Field<float,0x1b0>()=length;
 state->Target=-1;tiny::Set_Dword_Field<0x48>(state,4);*result=0x650000;return true;
}
REIMPL_REPLACE(0x140627590,leaf::Initialize_Space_Flight_ZX);
bool Spawn_Projectile_Copy_ZX(void* self,void* source,void* owner,void* target,float spread) {
 if(!source || !owner)return false;
 auto* behavior=static_cast<Flight_Behavior_ZX*>(self);auto* original=reinterpret_cast<Projectile_Object_ZX*>(behavior->Owner)->State;if(!original)return true;
 auto* unit=static_cast<Projectile_Object_ZX*>(source);Vec3_ZX facing;
 if(!target){facing={0,0,static_cast<float>(static_cast<double>(unit->Facing.Z)+180.0)};facing.Z+=leaf_h::Random_Float_Between(-spread,spread);facing.Z=Wrap_Degrees_To_0_360(facing.Z);
  if(leaf_h::Random_Unit()<0.5f){facing.Y+=leaf_h::Random_Float_Between(*reimpl::at<float>(0x14086769c),*reimpl::at<float>(0x14085acb4));facing.Y=::Wrap_Degrees_180(facing.Y);}
 }else {
  float scratch[16];auto* t=static_cast<Projectile_Object_ZX*>(target);auto* point=gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(target),scratch);
  float dx=unit->Position.X-point[0],dy=unit->Position.Y-point[1],dz=unit->Position.Z-point[2];
  auto distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
  auto* predicted=static_cast<Vec3_ZX*>(Predict_Position_RM(target,distance/(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*original->Speed)));Vec3_ZX aim=*predicted;
  point=gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(target),scratch);aim.X+=point[0]-t->Position.X;aim.Y+=point[1]-t->Position.Y;aim.Z+=point[2]-t->Position.Z;
  Direction_To_Euler_BV(&facing,&unit->Position,&aim);
 }
 auto* shot=static_cast<Projectile_Object_ZX*>(Create_Object_ZI((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,unit->Type,static_cast<Owned_Object_ZX*>(owner)->OwnerId,&unit->Position,&facing,1,0));
 auto* state=shot->State;if(!state)return false;state->Target=target;state->TargetId=-1;state->Flags=0;state->SourceId=static_cast<Projectile_Object_ZX*>(owner)->Id;state->Start=unit->Position;state->Facing=facing;
 state->Speed=collision::Collision_Type_Speed(unit->Type,nullptr);state->Distance=unit->Type->Acceleration;state->Value64=original->Value64;state->Value68=original->Value68;state->Kind=0x10;
 auto kind=unit->Type->Kind;if(((kind-4u)&0xfffffff9u)==0 && kind!=10){auto cosine=Cosine_ZX(facing.Z),sine=Sine_ZX(facing.Z);state->Endpoint={((cosine-sine*0.0f)*300.0f)+unit->Position.X,((cosine*0.0f+sine)*300.0f)+unit->Position.Y,0.0f*300.0f+unit->Position.Z};original->Distance=300.0f;}
 if(target){void* listener=static_cast<GameObjectClass*>(static_cast<void*>(shot))->Get_Interface(8);if(listener)listener=static_cast<std::uint8_t*>(listener)+0x18;
  Attach_Signal_If_Present_QP(engine::signals::Get_Dispatcher(),static_cast<std::uint8_t*>(target)+0x38,listener,0x28);}
 return true;
}
REIMPL_REPLACE(0x1404cca10,leaf::Spawn_Projectile_Copy_ZX);
}

#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/core/debug.hpp"
namespace {
struct Damped_ZX {float Value,Target,Velocity,Duration,Inverse;};static_assert(sizeof(Damped_ZX)==0x14);
struct Camera_Settings_ZX {
 std::uint8_t Pad[0x3c];float PitchTime;std::uint8_t Pad40[0x10];float ZoomTime;
 std::uint8_t Pad54[0x54];float FovTime;std::uint8_t PadAc[4];float TransitionZoom,TransitionYaw,TransitionPitch;
 std::uint8_t PadBc[4];float ShakeDuration,MaxZoom,OverviewYaw,Fov;std::uint8_t Terrain;std::uint8_t PadD1[3];float UpTime,DownTime;
};
static_assert(offsetof(Camera_Settings_ZX,PitchTime)==0x3c);static_assert(offsetof(Camera_Settings_ZX,ZoomTime)==0x50);static_assert(offsetof(Camera_Settings_ZX,FovTime)==0xa8);static_assert(offsetof(Camera_Settings_ZX,TransitionZoom)==0xb0);static_assert(offsetof(Camera_Settings_ZX,TransitionYaw)==0xb4);static_assert(offsetof(Camera_Settings_ZX,TransitionPitch)==0xb8);static_assert(offsetof(Camera_Settings_ZX,ShakeDuration)==0xc0);static_assert(offsetof(Camera_Settings_ZX,MaxZoom)==0xc4);static_assert(offsetof(Camera_Settings_ZX,OverviewYaw)==0xc8);static_assert(offsetof(Camera_Settings_ZX,Fov)==0xcc);static_assert(offsetof(Camera_Settings_ZX,Terrain)==0xd0);static_assert(offsetof(Camera_Settings_ZX,UpTime)==0xd4);static_assert(offsetof(Camera_Settings_ZX,DownTime)==0xd8);
struct Camera_Transition_ZX {
 std::uint8_t Pad[0x10];float Yaw,YawRate;Vec3_ZX Position;std::uint8_t Pad24[0xc];Damped_ZX Zoom,Pitch,Height;
 std::uint8_t Pad6c[0x1c];std::int32_t Mode;std::uint8_t Transition;std::uint8_t Pad8d[3];std::int32_t Shakes;std::uint32_t ShakeValue;float ShakeTime;std::int32_t Enter,Overview,Exit;
 float SavedYaw,SavedYawRate,SavedZoom,SavedPitch,SavedFov;Vec3_ZX SavedPosition;std::uint8_t PadC8[0x30];Damped_ZX Fov;
 std::uint8_t Pad10c[2];std::uint8_t Custom;std::uint8_t Pad10f[0x39];Camera_Settings_ZX* Settings;
};
static_assert(offsetof(Camera_Transition_ZX,Yaw)==0x10);static_assert(offsetof(Camera_Transition_ZX,YawRate)==0x14);static_assert(offsetof(Camera_Transition_ZX,Position)==0x18);static_assert(offsetof(Camera_Transition_ZX,Zoom)==0x30);static_assert(offsetof(Camera_Transition_ZX,Pitch)==0x44);static_assert(offsetof(Camera_Transition_ZX,Height)==0x58);static_assert(offsetof(Camera_Transition_ZX,Mode)==0x88);static_assert(offsetof(Camera_Transition_ZX,Transition)==0x8c);static_assert(offsetof(Camera_Transition_ZX,Shakes)==0x90);static_assert(offsetof(Camera_Transition_ZX,ShakeValue)==0x94);static_assert(offsetof(Camera_Transition_ZX,ShakeTime)==0x98);static_assert(offsetof(Camera_Transition_ZX,Enter)==0x9c);static_assert(offsetof(Camera_Transition_ZX,Overview)==0xa0);static_assert(offsetof(Camera_Transition_ZX,Exit)==0xa4);static_assert(offsetof(Camera_Transition_ZX,SavedYaw)==0xa8);static_assert(offsetof(Camera_Transition_ZX,SavedYawRate)==0xac);static_assert(offsetof(Camera_Transition_ZX,SavedZoom)==0xb0);static_assert(offsetof(Camera_Transition_ZX,SavedPitch)==0xb4);static_assert(offsetof(Camera_Transition_ZX,SavedFov)==0xb8);static_assert(offsetof(Camera_Transition_ZX,SavedPosition)==0xbc);static_assert(offsetof(Camera_Transition_ZX,Fov)==0xf8);static_assert(offsetof(Camera_Transition_ZX,Custom)==0x10e);static_assert(offsetof(Camera_Transition_ZX,Settings)==0x148);
struct Terrain_Mode_ZX {std::uint8_t Pad[0x338];void* Terrain;};static_assert(offsetof(Terrain_Mode_ZX,Terrain)==0x338);
struct Construction_Type_ZX {std::uint8_t Pad[0xcc];std::uint8_t Persistent;std::uint8_t PadCd[0x2b];game_stl::String Name;std::uint8_t Pad118[0x8d8];Construction_Type_ZX* Finished;std::uint8_t Pad9f8[0x68];void* Parent;std::uint8_t PadA68[0x9f8];void* Sound;std::uint8_t Pad1468[0x38];void* CompleteSound;};
static_assert(offsetof(Construction_Type_ZX,Persistent)==0xcc);static_assert(offsetof(Construction_Type_ZX,Name)==0xf8);static_assert(offsetof(Construction_Type_ZX,Finished)==0x9f0);static_assert(offsetof(Construction_Type_ZX,Parent)==0xa60);static_assert(offsetof(Construction_Type_ZX,Sound)==0x1460);static_assert(offsetof(Construction_Type_ZX,CompleteSound)==0x14a0);
struct Construction_State_ZX {std::uint8_t Pad[8];void* Temporary;void* Finished;std::uint8_t Pad18[8];std::int32_t Owner;};static_assert(offsetof(Construction_State_ZX,Temporary)==8);static_assert(offsetof(Construction_State_ZX,Finished)==0x10);static_assert(offsetof(Construction_State_ZX,Owner)==0x20);
struct Construction_Object_ZX {std::uint8_t Pad[0x38];std::uint8_t Signals[0x18];std::int32_t Id;std::uint32_t Reserved;std::int32_t Owner;std::uint8_t Pad5c[0x28];Vec3_ZX Facing;std::uint8_t Pad90[0xc0];Construction_State_ZX* State;std::uint8_t Pad158[0x140];Construction_Type_ZX* Type;std::uint8_t Pad2a0[0x18];void* Registry;std::uint8_t Pad2c0[0x9d];std::uint8_t Behavior2b;std::uint8_t Pad35e[0xd];std::uint8_t Behavior39;std::uint8_t Pad36c[0x5f];std::uint8_t Flag;};
static_assert(offsetof(Construction_Object_ZX,Signals)==0x38);static_assert(offsetof(Construction_Object_ZX,Id)==0x50);static_assert(offsetof(Construction_Object_ZX,Owner)==0x58);static_assert(offsetof(Construction_Object_ZX,Facing)==0x84);static_assert(offsetof(Construction_Object_ZX,State)==0x150);static_assert(offsetof(Construction_Object_ZX,Type)==0x298);static_assert(offsetof(Construction_Object_ZX,Registry)==0x2b8);static_assert(offsetof(Construction_Object_ZX,Behavior2b)==0x35d);static_assert(offsetof(Construction_Object_ZX,Behavior39)==0x36b);static_assert(offsetof(Construction_Object_ZX,Flag)==0x3cb);
struct Construction_AI_ZX {std::uint8_t Pad[0x2648];void* StopSound;std::uint8_t Pad2650[8];void* FinishSound;};static_assert(offsetof(Construction_AI_ZX,StopSound)==0x2648);static_assert(offsetof(Construction_AI_ZX,FinishSound)==0x2658);
struct Construction_Event_ZX {void* VTable;void* Type;std::uint32_t Value;std::int32_t Timer[2];std::uint32_t Flags;std::int32_t Owner,Index;std::uint32_t Reserved;std::int32_t Id;void* Object;};
static_assert(offsetof(Construction_Event_ZX,Type)==8);static_assert(offsetof(Construction_Event_ZX,Value)==0x10);static_assert(offsetof(Construction_Event_ZX,Timer)==0x14);static_assert(offsetof(Construction_Event_ZX,Flags)==0x1c);static_assert(offsetof(Construction_Event_ZX,Owner)==0x20);static_assert(offsetof(Construction_Event_ZX,Index)==0x24);static_assert(offsetof(Construction_Event_ZX,Reserved)==0x28);static_assert(offsetof(Construction_Event_ZX,Id)==0x2c);static_assert(offsetof(Construction_Event_ZX,Object)==0x30);
}
namespace leaf {
void Update_Camera_Transition_ZX(void* self,float elapsed) {
 auto* c=static_cast<Camera_Transition_ZX*>(self);auto settings=[&](){return c->Custom?c->Settings:engine::camera::Tactical_Settings_As<Camera_Settings_ZX>(engine::camera::Tactical_Kind::Unlocked);};auto* s=settings();
 auto kind=[](void* m){return Slot_ZX<std::int32_t(*)(void*)>(m,28)(m);};
 void* mode=*engine::modes::Manager_Field<void*,0x38>();void* terrain=nullptr;
 // GameModeClass slot 28 Get_Mode_Type; signature from call sites 1402cf350/552/6de.
 if(mode && kind(mode)==1)terrain=static_cast<Terrain_Mode_ZX*>(mode)->Terrain;
 float height=0;
 if(terrain && settings() && settings()->Terrain){height=Terrain_Bilinear_Height_CE(terrain,c->Position.X,c->Position.Y);auto base=::tiny::Get_Float_Field<0x200>(terrain);if(!(height>base))height=::tiny::Get_Float_Field<0x200>(terrain);c->Height.Target=height;}
 else {c->Height.Value=0;c->Height.Target=0;c->Height.Velocity=0;}
 c->Position.Z=height;c->Zoom.Duration=s->ZoomTime;c->Zoom.Inverse=1.0f/s->ZoomTime;c->Pitch.Duration=s->PitchTime;c->Pitch.Inverse=1.0f/s->PitchTime;c->Fov.Duration=s->FovTime;c->Fov.Inverse=1.0f/s->FovTime;
 c->Height.Duration=c->Height.Target>c->Height.Value?s->UpTime:s->DownTime;c->Height.Inverse=1.0f/c->Height.Duration;
 if(!*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()){Advance_Damped_Value(&c->Zoom,elapsed);Advance_Damped_Value(&c->Pitch,elapsed);Advance_Damped_Value(&c->Height,elapsed);Advance_Damped_Value(&c->Fov,elapsed);}
 else {for(auto* d:{&c->Zoom,&c->Pitch,&c->Height,&c->Fov}){d->Value=d->Target;d->Target=d->Target;d->Velocity=0;}}
 if(c->Shakes>0)c->ShakeTime=elapsed+c->ShakeTime;
 if(c->ShakeTime>s->ShakeDuration){c->Shakes=0;c->ShakeValue=0;c->ShakeTime=0;}
 if(c->Enter>0 && --c->Enter==0){s=settings();auto k=kind(*engine::modes::Manager_Field<void*,0x38>());if(static_cast<std::uint32_t>(k-1)<2 && c->Mode==0){Change_Mode_Disable_Count_ZR(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);++*engine::ui::Input_Disable_Count_Field<std::uint32_t>();}
  if(c->Mode==0){c->SavedYaw=c->Yaw;c->SavedYawRate=c->YawRate;c->SavedPitch=c->Pitch.Target;c->SavedZoom=c->Zoom.Target;c->SavedFov=c->Fov.Target;c->SavedPosition=c->Position;}
  c->Zoom.Value=s->TransitionZoom;c->Zoom.Target=s->TransitionZoom;c->Yaw=s->TransitionYaw;c->Pitch.Value=s->TransitionPitch;c->Pitch.Target=s->TransitionPitch;c->Pitch.Velocity=0;c->Transition=1;c->Mode=1;
  engine::graphics::Set_Terrain_Baked_Mode(0);Update_Shadow_Graphics_WV(engine::modes::Manager_Field<void,0x0>());
 }
 if(c->Exit>0 && --c->Exit==0 && c->Mode){c->Yaw=c->SavedYaw;c->YawRate=c->SavedYawRate;c->Transition=0;c->Mode=0;c->Pitch.Value=c->SavedPitch;c->Pitch.Target=c->SavedPitch;c->Fov.Value=c->SavedFov;c->Fov.Target=c->SavedFov;c->Zoom.Value=c->SavedZoom;c->Zoom.Target=c->SavedZoom;c->Pitch.Velocity=c->Zoom.Velocity=c->Fov.Velocity=0;c->Shakes=0;c->ShakeValue=0;c->ShakeTime=0;
  engine::graphics::Set_Terrain_Baked_Mode(0);Update_Shadow_Graphics_WV(engine::modes::Manager_Field<void,0x0>());
  auto k=kind(*engine::modes::Manager_Field<void*,0x38>());if(static_cast<std::uint32_t>(k-1)<2){Change_Mode_Disable_Count_ZR(engine::ui::Command_Bar_At<void,0x140b27f60>(),1);auto& count=*engine::ui::Input_Disable_Count_Field<std::int32_t>();count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1);if(count<0)count=0;}
 }
 if(c->Overview>0 && --c->Overview==0){s=settings();float zoom=(100000.0f);c->Transition=1;c->Mode=2;mode=*engine::modes::Manager_Field<void*,0x38>();
  if(mode){float bounds[6]; // GameModeClass slot 65 writes center/extents; signature from 1402cf766.
   Slot_ZX<void(*)(void*,float*)>(mode,65)(mode,bounds);auto extent=bounds[4]>bounds[3]?bounds[4]:bounds[3];
   float factor=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
   float angle=(s->Fov/ (2.0f))*factor;
   zoom=extent/std::tan(angle);
  }
  zoom=zoom<s->MaxZoom?zoom:s->MaxZoom;c->Zoom.Velocity=0;c->Zoom.Value=zoom;c->Zoom.Target=zoom;c->Yaw=s->OverviewYaw;c->YawRate=0;engine::graphics::Set_Terrain_Baked_Mode(1);
 }
}
REIMPL_REPLACE(0x1402cf2f0,leaf::Update_Camera_Transition_ZX);
void Finish_Tactical_Construction_ZX(void* self,void* building,void* temporary) {
 if(!building||!temporary)return;auto* unit=static_cast<Construction_Object_ZX*>(building);auto* state=unit->State;if(!state||!state->Temporary||state->Temporary!=temporary)return;
 auto* type=static_cast<Construction_Object_ZX*>(temporary)->Type->Finished;if(!type)return;
 auto* players=::players::Primary_Field<void>();
 if(state->Owner==Current_Pointer_Field_4C(players)){auto* t=static_cast<Construction_Object_ZX*>(temporary)->Type;void* sound=t->CompleteSound?t->CompleteSound:t->Sound;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0,0,0);}
 Post_Constructed_Type_UQ(static_cast<std::uint8_t*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,nullptr,type);
 auto ai=[&](std::int32_t owner){auto* player=::players::Native_Index_Lookup<Player_ZX*(*)(void*,std::int32_t)>()(players,owner);return player?static_cast<Construction_AI_ZX*>(player->Filter):nullptr;};
 auto* player=ai(static_cast<Owned_Object_ZX*>(temporary)->OwnerId);if(player->StopSound)Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(),player->StopSound,temporary,0);
 const auto owner=state->Owner;state->Owner=-1;void* listener=self?static_cast<std::uint8_t*>(self)+0x18:nullptr;
 void* signals=engine::signals::Get_Dispatcher();void* source=state->Temporary?static_cast<Construction_Object_ZX*>(state->Temporary)->Signals:nullptr;
 Find_Dword_Key_Or_Return_Self_JZ(signals,source,listener,0x28);
 float speed=Get_Speed_Fraction_RN(state->Temporary);Vec3_ZX position;Object_Bone_Position_TD(self,&position,building);position.Z+=0.1f; // Exact shipped float 0x3dcccccd.
 auto* finished=static_cast<Construction_Object_ZX*>(Create_Object_ZI(unit->Registry,type,owner,&position,&unit->Facing,1,0));
 if(!finished){reimpl::original<void(*)(void*,std::uint8_t)>(0x140391310)(state->Temporary,1);state->Temporary=nullptr;return;}
 Notify_Behaviors_And_Players_RI(finished);state->Finished=finished;
 if(finished->Behavior39!=0xff)Append_Object_To_Global_Vector_LU_Entry(finished);
 signals=engine::signals::Get_Dispatcher();Attach_Signal_If_Present_QP(signals,finished->Signals,listener,0x28);
 player=ai(finished->Owner);if(player->FinishSound)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),player->FinishSound,finished,0,0);
 Debug_Printf("%s: Tactical construction of final '%s' is complete.\012",unit->Type->Name.c_str(),finished->Type->Name.c_str());
 if(finished->Behavior2b!=0xff){void* behavior=static_cast<GameObjectClass*>(static_cast<void*>(finished))->Get_Interface(0x2b);if(behavior)reimpl::original<void(*)(void*,void*,void*)>(0x140524b30)(behavior,finished,building);}
 (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(finished,building);finished->Flag=unit->Flag;
 if(unit->Type->Persistent==1)Update_Persistent_Position_TY(self,building,finished,1);
 Construction_Event_ZX event;engine::production::Install_Construction_Table(&event);event.Type=nullptr;event.Value=0;Store_Pair_With_Global_Base(event.Timer,0);event.Id=unit->Id;event.Flags=0;event.Index=-1;event.Reserved=0;event.Type=type;event.Owner=owner;event.Object=finished;
 signals=engine::signals::Get_Dispatcher();Dispatch_Optional_Signal_UB(signals,unit->Signals,0x22,reinterpret_cast<std::uintptr_t>(&event));
 if(type->Parent){auto* list=static_cast<Object_List_ZX*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,type->Parent,nullptr));if(list)for(std::int32_t i=0;i<list->Count;++i){void* obj=list->Items[i];if(obj&&Relate_Flag_Owner_Pair_Entry(obj,static_cast<std::uint32_t>(unit->Owner),0)==1)reimpl::original<void(*)(void*,std::uint8_t)>(0x140391310)(obj,1);}}
 gameobject::Update_Scaled_Unknown5C(static_cast<GameObjectClass*>(static_cast<void*>(finished)),speed);
 signals=engine::signals::Get_Dispatcher();source=state->Temporary?static_cast<Construction_Object_ZX*>(state->Temporary)->Signals:nullptr;Dispatch_Optional_Signal_UB(signals,source,1,reinterpret_cast<std::uintptr_t>(finished));
 reimpl::original<void(*)(void*,std::uint8_t)>(0x140391310)(state->Temporary,1);state->Temporary=nullptr;
}
REIMPL_REPLACE(0x14042e890,leaf::Finish_Tactical_Construction_ZX);
}

#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
namespace {
// LandBomberLocomotorBehaviorClass, vtable 1408b3568, slot 97.
struct Bomber_Object_ZX {std::uint8_t Pad[0x298];void* Type;};
static_assert(offsetof(Bomber_Object_ZX,Type)==0x298);
struct Bomber_Path_ZX {std::uint8_t Pad[0x60];std::uint32_t Cursor;};
static_assert(offsetof(Bomber_Path_ZX,Cursor)==0x60);
struct Path_Plane_ZX {float X,Y,NormalX,NormalY;};
static_assert(sizeof(Path_Plane_ZX)==0x10);
}
namespace leaf {
bool Advance_Bomber_Path_ZX(void* self,void* path,std::uintptr_t pass_r8,const float* input,const float* facing,float* position,float* angles) {
 (void)pass_r8;
 auto owner=[&](){return static_cast<Flight_Behavior_ZX*>(self)->Owner;};
 void* type=reinterpret_cast<Bomber_Object_ZX*>(owner())->Type;
 std::memcpy(position,input,12);std::memcpy(angles,facing,12);
 auto radians=[](float v){return ((0x1.921fb6p+1f*2.0f)/360.0f)*v;};
 if(!path){float pitch=radians(-facing[1]);float cp=Cosine_ZX(pitch);float yaw=radians(facing[2]);float sy=Sine_ZX(yaw);float cy=Cosine_ZX(yaw);float sp=Sine_ZX(pitch);
  auto* object=owner();auto* effective=GameObject_Get_Effective_Type_OV(object);float speed=collision::Collision_Type_Speed(effective,object);
  position[0]=(cy*cp)*speed+input[0];position[2]=speed*sp+input[2];position[1]=speed*(sy*cp)+input[1];return true;
 }
 float speed=collision::Collision_Type_Speed(type,owner());float budget=Scaled_Field_38C_By_Mode(type);float savedBudget=budget;
 float pitchBudget=::leaf::Scaled_Field_3A0_By_Mode(type);float remaining=speed;
 while(!leaf_h::Cursor_At_Last_Or_Empty(static_cast<leaf_h::Entries52Owner*>(path))){
  Vec3_ZX direction{};
  if(!Get_Path_Segment_Delta(path,static_cast<Bomber_Path_ZX*>(path)->Cursor,&direction.X))return false;
  direction.Z=0;float length=foundation::Square_Root((direction.Y*direction.Y+direction.X*direction.X)+0.0f);
  if(length>0){float inv=1.0f/length;direction.X*=inv;direction.Y*=inv;direction.Z*=inv;}
  Path_Plane_ZX plane;
  behaviors::Locomotor_Path_Bisector(path,&plane,owner());
  if(static_cast<double>(plane.NormalY*(position[1]-plane.Y)+plane.NormalX*(position[0]-plane.X))< (-0x1.0624dd2f1a9fcp-10)){
   float target[4];Path_Facing_Angles_ZO(self,target,path,position);float current[4];std::memcpy(current,angles,12);
   if(budget>0){Advance_Positive_Heading_LB(self,current,target,&savedBudget,&pitchBudget,angles);budget=savedBudget;}
   bool aligned=Euler_Angles_Within_CU(current,target,(0x1.a36e2ep-14f));
   if(speed==0){if(aligned)Advance_Progress_SG(path);return true;}
   float pitch=radians(-angles[1]);float cp=Cosine_ZX(pitch);float yaw=radians(angles[2]);float sy=Sine_ZX(yaw)*cp;float cy=Cosine_ZX(yaw)*cp;float sp=Sine_ZX(pitch);
   float px=position[0],py=position[1];float dx=direction.X,dy=direction.Y;
   length=foundation::Square_Root(dy*dy+dx*dx);
   if(static_cast<double>(length)>0.0){float inv=1.0f/length;dx*=inv;dy*=inv;}
   float nx=plane.NormalX,ny=-plane.NormalY;
   float cross=static_cast<float>(foundation::Absolute(static_cast<double>(nx*dy+dx*ny)));
   if(cross!=1.0f){float divisor=dx*nx-dy*ny;
    if(divisor!=0){float t=((plane.X-px)*dy-(plane.Y-py)*dx)/divisor;
     float x=px-(plane.X+t*ny),y=py-(plane.Y+t*nx);
     float distance=foundation::Square_Root(x*x+y*y);
     float dot=(direction.X*cy+direction.Y*sy)+sp*direction.Z;
     if(dot!=0){float travel=static_cast<float>(foundation::Absolute(static_cast<double>(distance/dot)));
      float step=remaining>travel?travel:remaining;
      position[1]=sy*step+position[1];position[2]=position[2]+sp*step;position[0]=cy*step+position[0];
      // COMISS/JBE also exits for unordered operands.
      if(!(remaining>travel))return true;remaining-=travel;
     }
    }
   }
   budget=savedBudget;
  }
  Advance_Progress_SG(path);
 }
 float pitch=radians(-angles[1]);float cp=Cosine_ZX(pitch);float horizontal[2];auto* v=Degrees_To_Cos_Sin_LB_Entry(angles,horizontal);
 float y=cp*v[1],x=cp*v[0];float z=Sine_ZX(pitch);
 position[2]=z*remaining+position[2];position[1]=y*remaining+position[1];position[0]=x*remaining+position[0];return true;
}
REIMPL_REPLACE(0x140645bd0,leaf::Advance_Bomber_Path_ZX);
}

#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
namespace {
// HarassBehaviorClass (1408a29b8 slot 6) uses the object's team proxy in land mode.
struct Harass_Object_ZX {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Vec3_ZX Position;std::uint8_t Pad84[0x8c];void* Team;std::uint8_t Pad118[0x180];void* Type;std::uint8_t Pad2a0[0xa8];std::uint8_t TeamBehavior;};
static_assert(offsetof(Harass_Object_ZX,Owner)==0x58);static_assert(offsetof(Harass_Object_ZX,Position)==0x78);static_assert(offsetof(Harass_Object_ZX,Team)==0x110);static_assert(offsetof(Harass_Object_ZX,Type)==0x298);static_assert(offsetof(Harass_Object_ZX,TeamBehavior)==0x348);
struct Harass_Type_ZX {std::uint8_t Pad[0x204c];float Radius;};static_assert(offsetof(Harass_Type_ZX,Radius)==0x204c);
struct Harass_Node_ZX {void* Reserved;std::uint8_t* ObjectLink;void* Reserved10;Harass_Node_ZX* Next;};
static_assert(offsetof(Harass_Node_ZX,ObjectLink)==8);static_assert(offsetof(Harass_Node_ZX,Next)==0x18);
struct Harass_Query_ZX {void* Reserved;Harass_Node_ZX* First;};static_assert(offsetof(Harass_Query_ZX,First)==8);
struct Harass_Cell_ZX {std::uint8_t Pad[0x90];std::uint8_t Cells;};static_assert(offsetof(Harass_Cell_ZX,Cells)==0x90);
}
namespace leaf {
std::uint32_t Update_Harass_ZX(void* self,void* object,std::int32_t frame){
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto mode=[](){return *engine::modes::Manager_Field<void*,0x38>();};
 // GameModeClass slots 28/65/48/69: signatures from call sites
 // 14058dd43, 14058dee0, 14058e041, 14058e19a (rcx; rcx/rdx for output/query).
 auto kind=[&](){auto* m=mode();return m?Slot_ZX<std::int32_t(*)(void*)>(m,28)(m):*engine::modes::Manager_Field<std::int32_t,0x1c>();};
 auto owner=[&](){return reinterpret_cast<Harass_Object_ZX*>(static_cast<Flight_Behavior_ZX*>(self)->Owner);};
 auto proxy=[&](Harass_Object_ZX* o)->void*{if(kind()==1&&o->TeamBehavior!=0xff)return Get_First_Node_Link(o->Team);return o;};
 if(GameObjectClass_Has_Active_Orders_OI(proxy(static_cast<Harass_Object_ZX*>(object))))return 0x650000;
 auto* type=static_cast<Harass_Type_ZX*>(GameObject_Get_Effective_Type_OV(owner()));float radius=type->Radius;if(radius==0)return 0x650000;
 struct Box {Vec3_ZX Center,Extent;} box{owner()->Position,{radius,radius,radius}};
 auto* query=static_cast<Harass_Query_ZX*>(reinterpret_cast<void*>(::tiny::Get_Qword_Field<0xd8>(static_cast<Registry_Owner_ZX*>(mode())->Registry)));
 Query_Spatial_Bounds_VW(query,&box);Harass_Object_ZX* best=nullptr;float value=0;
 for(auto* node=query->First;node;node=node->Next){auto* candidate=node->ObjectLink?reinterpret_cast<Harass_Object_ZX*>(node->ObjectLink-0x28):nullptr;
  if(candidate&&Relate_Related_Owner_Pair_Entry(candidate,static_cast<std::uint32_t>(static_cast<Harass_Object_ZX*>(object)->Owner),0)){
   float v=Get_Type_Scaled_Value_MC(candidate->Type);if(!(value>=v)){best=candidate;value=v;}
  }
 }
 if(!best||GameObjectClass_Has_Active_Orders_OI(proxy(owner())))return 0x650000;
 float bounds[6];auto* m=mode();Slot_ZX<void(*)(void*,float*)>(m,65)(m,bounds);
 auto* o=owner();Vec3_ZX direction{(o->Position.X-best->Position.X)+(bounds[0]-o->Position.X),(bounds[1]-o->Position.Y)+(o->Position.Y-best->Position.Y),(bounds[2]-o->Position.Z)+(o->Position.Z-best->Position.Z)};
 Normalize_Vector3_Fast_BP(&direction);float scale=Get_Object_Scale_WI(best->Type,best);
 Vec3_ZX destination{direction.X*scale+best->Position.X,direction.Y*scale+best->Position.Y,direction.Z*scale+best->Position.Z};
 auto clamp=[](float v,float center,float extent){float low=center-extent;if(low>v)return low;float high=extent+center;return high<v?high:v;};
 destination.X=clamp(destination.X,bounds[0],bounds[3]);destination.Y=clamp(destination.Y,bounds[1],bounds[4]);
 if(void* threat=*engine::modes::Tactical_Perception_Grid_Field<void*>()){
  float* result=nullptr;bool queried=false;
  if(kind()==1){m=mode();auto* cell=static_cast<Harass_Cell_ZX*>(Slot_ZX<void*(*)(void*,Vec3_ZX*)>(m,48)(m,&destination));if(cell){queried=true;void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner()->Owner);result=Least_Threat_Cell_Position_CD(*engine::modes::Tactical_Perception_Grid_Field<void*>(),&direction.X,&cell->Cells,~std::uint64_t{0},player);}}
  else {queried=true;float width=*engine::config::Game_Constants_Field<float,0x10d0>();float rectangle[4]{destination.X-width/ *reimpl::at<float>(0x1408007d4),destination.Y-width/ *reimpl::at<float>(0x1408007d4),width,width};void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner()->Owner);result=Find_Least_Threat_Cell_CJ(*engine::modes::Tactical_Perception_Grid_Field<void*>(),&direction.X,rectangle,~std::uint64_t{0},player);}
  if(queried)std::memcpy(&destination,result,12);
 }
 Order_ZX order=Make_Order_ZX(destination);m=mode();void* manager=Slot_ZX<void*(*)(void*)>(m,69)(m);if(!manager)return 0x650000;
 void* unit;bool team=kind()==1&&owner()->TeamBehavior!=0xff;
 if(team)unit=Get_First_Node_Link(owner()->Team);else unit=owner();
 void* formation=gameobject::Locomotor_Formation(manager,unit);if(!formation)return 0x650000;
 Remove_Object_From_Formation_ZH(formation,unit);
 // Non-team path reloads Owner after the removal call.
 if(!team)unit=owner();
 formation=gameobject::Locomotor_Formation(manager,unit);if(formation)Queue_Formation_Command_ZJ(formation,&order);
 return 0x650000;
}
REIMPL_REPLACE(0x14058dd10,leaf::Update_Harass_ZX);
}

#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
namespace {
struct Bank_State_ZX {std::uint8_t Pad[0x14];Vec3_ZX Delta;std::uint8_t Pad20[0xcc];float Distance;std::uint8_t PadF0[0x100];void* Formation;};
static_assert(offsetof(Bank_State_ZX,Delta)==0x14);static_assert(offsetof(Bank_State_ZX,Distance)==0xec);static_assert(offsetof(Bank_State_ZX,Formation)==0x1f0);
struct Bank_Object_ZX {std::uint8_t Pad[0x38];std::uint8_t Signals[0x18];std::uint8_t Pad50[0x28];Vec3_ZX Position,Facing,Bank;std::uint8_t Pad9c[0xc];Bank_State_ZX* State;std::uint8_t PadB0[0x1e8];void* Type;};
static_assert(offsetof(Bank_Object_ZX,Signals)==0x38);static_assert(offsetof(Bank_Object_ZX,Position)==0x78);static_assert(offsetof(Bank_Object_ZX,Facing)==0x84);static_assert(offsetof(Bank_Object_ZX,Bank)==0x90);static_assert(offsetof(Bank_Object_ZX,State)==0xa8);static_assert(offsetof(Bank_Object_ZX,Type)==0x298);
struct Bank_Type_ZX {std::uint8_t Pad[0x1e24];float Height;std::uint8_t Pad1e28[0x2f0];float Separation;};static_assert(offsetof(Bank_Type_ZX,Height)==0x1e24);static_assert(offsetof(Bank_Type_ZX,Separation)==0x2118);
struct Bank_Formation_ZX {std::uint8_t Pad[0x1dc];std::int32_t LastFrame;std::uint8_t Pad1e0[0x60];std::uint8_t Notified;};static_assert(offsetof(Bank_Formation_ZX,LastFrame)==0x1dc);static_assert(offsetof(Bank_Formation_ZX,Notified)==0x240);
}
namespace leaf {
bool Update_Banked_Movement_ZX(void* self){
 auto owner=[&](){return reinterpret_cast<Bank_Object_ZX*>(static_cast<Flight_Behavior_ZX*>(self)->Owner);};auto* state=owner()->State;if(!state)return true;
 auto radians=[](float v){return ((0x1.921fb6p+1f*2.0f)/360.0f)*v;};
 float angle=radians(owner()->Facing.Z);float sy=Sine_ZX(angle),cy=Cosine_ZX(angle);
 Vec3_ZX next{state->Distance*cy+owner()->Position.X,state->Distance*sy+owner()->Position.Y,owner()->Position.Z+0.0f};
 Vec3_ZX target{0,owner()->Bank.Y,owner()->Bank.Z};Vec3_ZX bank{};
 float heading=Scaled_Field_38C_By_Mode(owner()->Type);float pitch=::leaf::Scaled_Field_3A0_By_Mode(owner()->Type);
 Advance_Banked_Angles_LB(self,&owner()->Bank.X,&target.X,&heading,&pitch,&bank.X,true);
 Predict_Flight_Height_ZN(self,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),&next.X,&bank.X,state->Distance,0);Set_Object_Position_Pair(owner(),&bank.X);
 void* formation=state->Formation;
 // GameModeClass slot 69 at 14063e494 (rcx); coordinator slots 3/5 at
 // 14063e4eb (rcx/rdx/r8d) and 14063e57a (rcx), signatures from call sites.
 if(!formation){void* mode=*engine::modes::Manager_Field<void*,0x38>();void* manager=Slot_ZX<void*(*)(void*)>(mode,69)(mode);if(!manager)return true;
  void* group=Find_Group_For_Object_BX(manager,owner());if(!group){Remove_Object_From_Coordinators_NM(manager,owner());group=Create_Movement_Coordinator_UA(manager);if(!group)return true;Slot_ZX<void(*)(void*,void*,std::uint32_t)>(group,3)(group,owner(),0);Order_ZX order=Make_Order_ZX(owner()->Position);Set_Movement_Destination_ZL(group,&order);}
  Slot_ZX<void(*)(void*)>(group,5)(group);formation=state->Formation;
 }
 if(formation&&!::tiny::Dword_Field_Equals<0x1d0, 0>(formation)&&!::tiny::Dword_Field_Equals<0x1d0, 1>(formation)){
  auto* f=static_cast<Bank_Formation_ZX*>(formation);if(f->Notified){auto* o=owner();void* signal=o?o->Signals:nullptr;void* dispatcher=engine::signals::Get_Dispatcher();Dispatch_Optional_Signal_UB(dispatcher,signal,10,0);}
  std::uint32_t deadline=static_cast<std::uint32_t>(f->LastFrame)+*engine::simulation::Synchronizer_Field<std::uint32_t,0x20>()*2+1;
  if(static_cast<std::int32_t>(deadline)< *engine::simulation::Synchronizer_Field<std::int32_t,0x0>()){
   // The original does not initialize this order's Z until either query returns.
   Vec3_ZX uninitializedPosition;uninitializedPosition.X=0;uninitializedPosition.Y=0;
   Order_ZX order=Make_Order_ZX(uninitializedPosition);
   void* queued=Find_Queued_Target_CF(formation,nullptr,-1);
   if(queued){auto* position=gameobject::Get_Position_With_Type_Offset(static_cast<GameObjectClass*>(queued),&target.X);std::memcpy(&order.Position,position,12);
    float separation=static_cast<Bank_Type_ZX*>(GameObject_Get_Effective_Type_OV(owner()))->Separation;
    float y=owner()->Position.Y-order.Position.Y,x=owner()->Position.X-order.Position.X;
    float distance=foundation::Square_Root(y*y+x*x);float radius=GameObject_Get_Bounds_Radius_OV(queued);
    if(radius+separation* *reimpl::at<float>(0x140800908)>distance){float horizontal[2];auto* v=Degrees_To_Cos_Sin_LB_Entry(&owner()->Facing,horizontal);order.Position.X+=v[0]*separation;order.Position.Y+=v[1]*separation;order.Position.Z+=separation*0.0f;order.Position.Z+=static_cast<Bank_Type_ZX*>(owner()->Type)->Height;f->Notified=1;}
    order.Flags=4;Queue_Formation_Command_ZJ(formation,&order);
   }else{float separation=*reimpl::at<float>(0x140a4432c)* *engine::config::Game_Constants_Field<float,0x147c>();
    void* command=foundation::First_Movement_Order(formation);float* result=Clamp_Position_To_Mode_PT(command,&target.X,owner());std::memcpy(&order.Position,result,12);
    float y=owner()->Position.Y-order.Position.Y,x=owner()->Position.X-order.Position.X;float distance=foundation::Square_Root(x*x+y*y);
    Vec3_ZX offset;
    if(separation* *reimpl::at<float>(0x140800908)>distance){float horizontal[2];auto* v=Degrees_To_Cos_Sin_LB_Entry(&owner()->Facing,horizontal);offset={-v[0],-v[1],-0.0f};f->Notified=1;}
    else {target={order.Position.X-owner()->Position.X,order.Position.Y-owner()->Position.Y,0};normalize_constraint_vector(&target.X);float spread=*reimpl::at<float>(0x140a44330);float random=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),-spread,spread);float rotation=radians(random);float c=Cosine_ZX(rotation),s=Sine_ZX(rotation);offset={target.X*c-target.Y*s,target.X*s+target.Y*c,target.Z};}
    order.Flags=4;order.Position.X+=offset.X*separation;order.Position.Y+=offset.Y*separation;order.Position.Z+=offset.Z*separation;Queue_Formation_Command_ZJ(formation,&order);
    float scale=Object_Type_Mode_Scale_OQ(owner()->Type,owner());::tiny::Set_Float_Field<0x21c>(formation,scale);
   }
  }
 }
 Vec3_ZX old=owner()->Position;Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(owner()),&next.X,0);
 if(old.X!=next.X||old.Y!=next.Y||old.Z!=next.Z)state->Delta={next.X-old.X,next.Y-old.Y,next.Z-old.Z};return true;
}
REIMPL_REPLACE(0x14063e2b0,leaf::Update_Banked_Movement_ZX);
}

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
namespace {
struct Tooltip_Link_ZX {void* Reserved;void* Type;};static_assert(offsetof(Tooltip_Link_ZX,Type)==8);
struct Tooltip_Type_ZX {std::uint8_t Pad[0x140];game_stl::WString Title;std::uint8_t Pad160[0x7f8];Tooltip_Link_ZX* Alternate;std::int32_t AlternateCount;std::uint8_t Pad964[0x14];Tooltip_Link_ZX* Parent;std::int32_t ParentCount;std::uint8_t Pad984[0xe9c];game_stl::String Icon;std::uint8_t Pad1840[0x270];game_stl::Vector<void*> Behaviors;std::uint8_t Pad1ac8[0x658];std::int32_t Amount;};
static_assert(offsetof(Tooltip_Type_ZX,Title)==0x140);static_assert(offsetof(Tooltip_Type_ZX,Alternate)==0x958);static_assert(offsetof(Tooltip_Type_ZX,AlternateCount)==0x960);static_assert(offsetof(Tooltip_Type_ZX,Parent)==0x978);static_assert(offsetof(Tooltip_Type_ZX,ParentCount)==0x980);static_assert(offsetof(Tooltip_Type_ZX,Icon)==0x1820);static_assert(offsetof(Tooltip_Type_ZX,Behaviors)==0x1ab0);static_assert(offsetof(Tooltip_Type_ZX,Amount)==0x2120);
struct Tooltip_Panel_ZX {std::uint8_t Pad[0x560];std::uint8_t Output[0x1bbc];std::int32_t Mode;std::uint8_t Pad2120[0x30];void* Object;};static_assert(offsetof(Tooltip_Panel_ZX,Output)==0x560);static_assert(offsetof(Tooltip_Panel_ZX,Mode)==0x211c);static_assert(offsetof(Tooltip_Panel_ZX,Object)==0x2150);
void Copy_Wide_ZX(game_stl::WString* out,const game_stl::WString* source){auto n=source->Size;auto* text=source->c_str();out->Size=n;if(n<8){std::memcpy(out->Buffer,text,16);out->Capacity=7;}else{std::uint64_t cap=n|7;if(cap>0x7ffffffffffffffe)cap=0x7ffffffffffffffe;out->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(out,cap+1));std::memcpy(out->Pointer,text,n*2+2);out->Capacity=cap;}}
}
namespace leaf {
void Populate_Type_Tooltip_ZX(void* self,void* type,std::uint8_t show_cost,void* object){
 auto* t=static_cast<Tooltip_Type_ZX*>(type);auto* panel=static_cast<Tooltip_Panel_ZX*>(self);void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // GameModeClass slot 28, signature from call site 1402f161b: rcx, eax result.
 std::int32_t kind=mode?Slot_ZX<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 std::int32_t amount=Field_Pair_By_Index(type,kind);amount=amount?static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(amount)):t->Amount;
 game_stl::String icon;Copy_String_Construct(&icon,&t->Icon);game_stl::WString title,body;Copy_Wide_ZX(&title,&t->Title);Copy_Wide_ZX(&body,static_cast<game_stl::WString*>(Get_Selection_Or_Localized_Name_VU(type,object)));
 std::int32_t credits=0;if(show_cost){credits=static_cast<std::uint32_t>(panel->Mode-2)<2?Int32_9F8_Or_9FC_Entry(type):static_cast<std::int32_t>(Get_Type_Cost_VS(type,panel->Object));}
 wchar_t space[16];leaf::Format_Wide_Counted_IY(space,16,L" ");
 game_stl::WString footer;footer.Size=0;footer.Capacity=7;footer.Buffer[0]=0;Assign_Wide_Text_TC(&footer,space,std::wcslen(space));
 auto* base=t;if(t->ParentCount)base=static_cast<Tooltip_Type_ZX*>(t->Parent->Type);if(base->AlternateCount)base=static_cast<Tooltip_Type_ZX*>(t->Alternate->Type);
 DynamicVectorClass<game_stl::String> icons;engine::modes::Install_Vector_Table(&icons,engine::modes::Vector_Kind::Strings);icons.Vector=nullptr;icons.ActiveCount=0;icons.VectorMax=0;icons.IsAllocated=0;
 for(std::uint32_t i=0;i<base->Behaviors.size();++i){auto id=static_cast<std::uint32_t>(collision::Type_Behavior_Index(base,static_cast<std::int32_t>(static_cast<std::int32_t>(i))));
  if(engine::ability::Flag2b(engine::ability::Table_As<void>(),id)){
   game_stl::String name;auto* result=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),static_cast<std::int32_t>(i),base);Append_Dynamic_String_UB(&icons,result);game_stl::Tidy(&name);
  }
 }
 Populate_Detail_Panel_ZD(self,amount,icon.c_str(),&title,&body,credits,&footer,&icons,::engine::constants::Scalar_One,::engine::constants::Scalar_One,0,nullptr);
 if(Has_Restricted_Unit_VU(self,object)){
  game_stl::WString disabled;Copy_Wide_ZX(&disabled,static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_TOOLTIP_SPECIAL_ABILITY_DISABLED")));
  auto widget=leaf_c::Global_Table72_Value(0x1e7);Create_Wrapped_Text_YY(self,reinterpret_cast<void*>(widget),&disabled,panel->Output,nullptr,1,0,0,0,0);
  Assign_Wide_Text_TC(&disabled,L" ",1);widget=leaf_c::Global_Table72_Value(0x1e7);Create_Wrapped_Text_YY(self,reinterpret_cast<void*>(widget),&disabled,panel->Output,nullptr,1,0,0,0,0);game_stl::Tidy(&disabled);
 }
 Create_Localized_Type_Labels_ZG(self,type,0);Build_Object_Description_ZP(self,type,object);
 // The local starts with allocation flag clear; the recovered Add preserves it.
 if(icons.Vector)leaf::Delete_Strings_KO(icons.Vector,3);
 game_stl::Tidy(&footer);game_stl::Tidy(&body);game_stl::Tidy(&title);game_stl::Tidy(&icon);
}
REIMPL_REPLACE(0x1402f15d0,leaf::Populate_Type_Tooltip_ZX);
}

#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
namespace {
struct Reinforce_Player_ZX {std::uint8_t Pad[0x4c];std::int32_t Id;std::uint8_t Pad50[0x278];void** Types;std::int32_t Count;};static_assert(offsetof(Reinforce_Player_ZX,Id)==0x4c);static_assert(offsetof(Reinforce_Player_ZX,Types)==0x2c8);static_assert(offsetof(Reinforce_Player_ZX,Count)==0x2d0);
struct Reinforce_Record_ZX {std::uint8_t Pad[0x20];std::int32_t* Objects;std::int32_t Count;};static_assert(offsetof(Reinforce_Record_ZX,Objects)==0x20);static_assert(offsetof(Reinforce_Record_ZX,Count)==0x28);
struct Reinforce_Persistent_ZX {std::uint8_t Pad[0x40];std::uint8_t Map;};static_assert(offsetof(Reinforce_Persistent_ZX,Map)==0x40);
struct Reinforce_Type_ZX {std::uint8_t Pad[0xf8];game_stl::String Name;};static_assert(offsetof(Reinforce_Type_ZX,Name)==0xf8);
struct Reinforce_Object_ZX {std::uint8_t Pad[0x54];std::int32_t PersistentId;};static_assert(offsetof(Reinforce_Object_ZX,PersistentId)==0x54);
}
namespace leaf {
void* Spawn_From_Reinforcement_Pool_ZX(void* self,void* script,void* arguments){
 (void)self;using namespace luascript;auto* params=static_cast<LuaTable*>(arguments);
 if(Param_Count(params)!=3){Script_Error_VR(script,"Spawn_From_Reinforcement_Pool -- Invalid number of parameters.  Expected 3, got %d",Param_Count(params));return nullptr;}
 auto* type=Param(params,0);if(type&&Is_Kind_Of(type,luascript::type_info::kGameObjectTypeWrapper))type->AddRef();else type=nullptr;
 auto* player=Param(params,2);if(player&&Is_Kind_Of(player,luascript::type_info::kPlayerWrapper))player->AddRef();else player=nullptr;
 auto cleanup=[&](void* result)->void*{if(player)player->Release();if(type)type->Release();return result;};
 auto get=[](void* wrapper){return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(wrapper));};
 if(!player||!get(player)){Script_Error_VR(script,"Spawn_From_Reinforcement_Pool -- Invalid parameter for player.");return cleanup(nullptr);}
 if(!type){Script_Error_VR(script,"Spawn_From_Reinforcement_Pool -- Invalid parameter for type.");return cleanup(nullptr);}
 Vec3_ZX position{std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu)};
 Resolve_Wrapper_Position_PU(Param(params,1),&position,nullptr);
 float sentinel=(0x1.bc16d6p+59f);if(position.X==sentinel&&position.Y==sentinel&&position.Z==sentinel){Script_Error_VR(script,"Spawn_From_Reinforcement_Pool -- Invalid position parameter.");return cleanup(nullptr);}
 std::int32_t persistentId=0x3fffff;void* mode=*engine::modes::Manager_Field<void*,0x38>();auto* manager=engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>();
 auto warn=[&](){auto* t=static_cast<Reinforce_Type_ZX*>(get(type));Lua_Warning_WA(script,"Spawn_From_Reinforcement_Pool -- player has no objects of type %s in reinforcement pool.",t->Name.c_str());};
 if(leaf_c::Item_After_Match(manager,mode)){
  auto* persistent=static_cast<Reinforce_Persistent_ZX*>(Find_Successor_Field_498_Entry(manager,mode));if(!persistent)return cleanup(nullptr);
  auto id=static_cast<Reinforce_Player_ZX*>(get(player))->Id;void* out[2];auto** found=static_cast<Reinforce_Record_ZX**>(Insert_Persistent_Units_QP(&persistent->Map,out,&id));auto* record=*found;std::int32_t i=0;
  for(;i<record->Count;++i){persistentId=record->Objects[i];if(persistentId!=0x3fffff){auto* galactic=static_cast<Registry_Owner_ZX*>(Find_Child_By_Id(manager,0));void* object=collision::Find_Object_By_Id(galactic->Registry,static_cast<std::uint32_t>(persistentId));if(object){void* effective=GameObject_Get_Effective_Type_OV(object);void* wanted=get(type);if(effective==wanted){record->Objects[i]=0x3fffff;break;}}}}
  if(i>=record->Count){warn();return cleanup(nullptr);}
 }else{
  void* wanted=get(type);auto* p=static_cast<Reinforce_Player_ZX*>(get(player));std::int32_t i=0;if(p->Types){for(;i<p->Count;++i)if(p->Types[i]==wanted)break;}else i=p->Count;
  if(i>=p->Count||i==-1){warn();return cleanup(nullptr);}Player_Remove_Object_Slot(get(player),i);
 }
 DynamicVectorClass<void*> spawned;reimpl::use_original_vtable(&spawned,0x140800488);spawned.Vector=nullptr;spawned.ActiveCount=0;spawned.VectorMax=0;spawned.IsAllocated=-1;
 Vec3_ZX origin{};float orientation[4];Direction_To_Euler_BV(orientation,&position,&origin);auto* p=static_cast<Reinforce_Player_ZX*>(get(player));void* wanted=get(type);
 Create_Type_Members_ZI((*engine::modes::Manager_Field<Registry_Owner_ZX*,0x38>())->Registry,wanted,&position,orientation,p->Id,nullptr,&spawned,1,0,0);
 auto* inner=Alloc_Lua_Table();if(inner)inner->AddRef();
 for(std::int32_t i=0;i<spawned.ActiveCount;++i){if(persistentId!=0x3fffff)static_cast<Reinforce_Object_ZX*>(spawned.Vector[i])->PersistentId=persistentId;
  auto* wrapped=static_cast<LuaVar*>(Wrap_Game_Object_RP(spawned.Vector[i],script,1));if(wrapped)wrapped->AddRef();
  if(inner->Value.Last==inner->Value.End)Emplace_Reallocate(&inner->Value,inner->Value.Last,&wrapped);else{*inner->Value.Last=wrapped;if(wrapped)wrapped->AddRef();++inner->Value.Last;}if(wrapped)wrapped->Release();
 }
 LuaTable* result=nullptr;if(inner){result=Alloc_Lua_Table();inner->AddRef();LuaVar* value=inner;if(result->Value.Last==result->Value.End)Emplace_Reallocate(&result->Value,result->Value.Last,&value);else{*result->Value.Last=inner;inner->AddRef();++result->Value.Last;}inner->Release();inner->Release();}
 reimpl::use_original_vtable(&spawned,0x140800488);
 if(spawned.Vector){if(spawned.IsAllocated){auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,spawned.Vector);}else game_stl::Game_Delete(spawned.Vector,0);}
 return cleanup(result);
}
REIMPL_REPLACE(0x1406aa200,leaf::Spawn_From_Reinforcement_Pool_ZX);
}

#include <intrin.h>
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
namespace {
struct Formation_Record_ZX {std::uint8_t Pad[0x58];game_stl::Vector<std::uint8_t> Path;std::uint8_t Pad70[0x154];std::int32_t Passability;std::uint8_t Pad1c8[0x64];std::int32_t Rank;std::uint8_t Pad230[0x48];};
static_assert(offsetof(Formation_Record_ZX,Path)==0x58);static_assert(offsetof(Formation_Record_ZX,Passability)==0x1c4);static_assert(offsetof(Formation_Record_ZX,Rank)==0x22c);static_assert(sizeof(Formation_Record_ZX)==0x278);
struct Formation_Placer_ZX {std::uint8_t Pad[0x44];float Facing;std::uint32_t Flags;std::uint8_t Pad4c[0x10];std::uint8_t FixedFacing;};static_assert(offsetof(Formation_Placer_ZX,Facing)==0x44);static_assert(offsetof(Formation_Placer_ZX,Flags)==0x48);static_assert(offsetof(Formation_Placer_ZX,FixedFacing)==0x5c);
struct Formation_Path_Query_ZX {Vec3_ZX Start,End;void* Object;std::int32_t Passability,Flags;void* Ignored;float Width,Scale;std::uint32_t Reserved;std::uint16_t Enabled;std::uint8_t Flag3e,Flag3f;std::uint16_t Tail;};
static_assert(offsetof(Formation_Path_Query_ZX,Object)==0x18);static_assert(offsetof(Formation_Path_Query_ZX,Passability)==0x20);static_assert(offsetof(Formation_Path_Query_ZX,Ignored)==0x28);static_assert(offsetof(Formation_Path_Query_ZX,Width)==0x30);static_assert(offsetof(Formation_Path_Query_ZX,Scale)==0x34);static_assert(offsetof(Formation_Path_Query_ZX,Reserved)==0x38);static_assert(offsetof(Formation_Path_Query_ZX,Enabled)==0x3c);static_assert(offsetof(Formation_Path_Query_ZX,Tail)==0x40);
struct Placement_Rect_ZX {std::uint8_t Data[0x20];};
}
namespace leaf {
void Place_Land_Formations_ZX(void* self,void* input,void* ignored_objects){
 engine::modes::Formation_Selection<Formation_Record_ZX> order;
 auto* selected=&order.Groups;
 auto* records=static_cast<game_stl::Vector<Formation_Record_ZX>*>(input);
 auto first=[](void* group){return reimpl::original<void*(*)(void*,std::uint32_t)>(0x14041b480)(group,0);};
 for(std::uint32_t i=0;i<records->size();++i){auto* record=records->First+i;if(record){void* object=first(record);if(object&&static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)))==0x10){if(selected->Last==selected->End){std::uint64_t value=reinterpret_cast<std::uint64_t>(record);Insert_Qword_Vector_TB(selected,selected->Last,&value);}else *selected->Last++=record;}}}
 if(!selected->size())return;Vec3_ZX sum{};
 for(std::uint32_t i=0;i<selected->size();++i){Vec3_ZX center{};Nearest_Eligible_To_Centroid_PZ(selected->First[i],&center.X);sum.X+=center.X;sum.Y+=center.Y;sum.Z+=center.Z;}
 float inv=1.0f/static_cast<float>(selected->size());Vec3_ZX average{sum.X*inv,sum.Y*inv,sum.Z*inv};order.Average={average.X,average.Y,average.Z};
 using Compare=bool(*)(const void*,const void*);using Sort=void(*)(Formation_Record_ZX**,Formation_Record_ZX**,std::int64_t,Compare);
 auto sort=[&](std::uintptr_t compare){reimpl::original<Sort>(0x1402998c0)(selected->First,selected->Last,static_cast<std::int64_t>(selected->size()),reimpl::original<Compare>(compare));};sort(0x14043b320);
 auto* leader=selected->First[0];Prepare_Formation_Path_ZJ(leader,1);auto count=static_cast<std::uint32_t>((leader->Path.Last-leader->Path.First)/0x34);if(count<2)return;
 auto point=[&](std::uint32_t n){return static_cast<float*>(Get_Entry_Clamped(&leader->Path,n));};auto* a=point(0);auto* b=point(1);Vec3_ZX start{b[0]-a[0],b[1]-a[1],0};a=point(count-2);b=point(count-1);Vec3_ZX end{b[0]-a[0],b[1]-a[1],0};Normalize_Vector3_Fast_BP(&start);Normalize_Vector3_Fast_BP(&end);
 float axisX=end.X,axisY=end.Y;auto* placer=static_cast<Formation_Placer_ZX*>(self);
 auto radians=[](float v){return ((0x1.921fb6p+1f*2.0f)/360.0f)*v;};
 if(placer->FixedFacing){float wrapped=::Wrap_Degrees_180(placer->Facing);float angle=radians(wrapped);axisY=Sine_ZX(angle);axisX=Cosine_ZX(angle);if(*engine::config::Game_Constants_Field<std::uint8_t,0x1550>())end={axisX,axisY,0};}
 float dot=(end.Y*start.Y+end.X*start.X)+end.Z*start.Z;float clamped=-1.0f;if(!(-1.0f>dot))clamped=1.0f<dot?1.0f:dot;
 float rotation=reimpl::original<float(*)(float)>(0x1407823c8)(clamped);float sign=0.0f>end.Y*start.X-end.X*start.Y?-1.0f:1.0f;rotation*=sign;
 void* object=first(leader);void* command=static_cast<void*>(foundation::Last_Formation_Order(leader));Vec3_ZX center;Clamp_Position_To_Mode_PT(command,&center.X,object);Vec3_ZX original=center;
 const auto originalCount=selected->size();bool multiple=originalCount>1,force=false;game_stl::Vector<Placement_Rect_ZX> rectangles{};
 std::uint32_t attempt=0;
 for(;;++attempt){bool tryPlacement=true;
  if(attempt>40){force=true;center=original;}else if(force){center=original;}else if(attempt){
   float radius=static_cast<float>(((attempt+7)>>3)*20);float theta=radians(static_cast<float>(attempt&7)* 45.0f);float c=Cosine_ZX(theta),s=Sine_ZX(theta);
   center={original.X+(radius*c-s*0.0f),original.Y+(radius*s+c*0.0f),original.Z+0.0f};auto passability=selected->First[0]->Passability;
   if(!Region_Cell_Is_Passable_CM(&engine::modes::Collision_Grid(),&center.X,passability,0)||!reimpl::original<bool(*)(void*,const float*,const float*,std::int32_t,std::uint32_t)>(0x14050ee10)(&engine::modes::Collision_Grid(),&center.X,&original.X,passability,0))tryPlacement=false;
   if(tryPlacement){std::int32_t result=0;auto* finder=engine::modes::Land_Pathfinder();
    if(!reimpl::original<bool(*)(void*,const float*,const float*,std::int32_t,std::int32_t*)>(0x1405a4c10)(finder,&center.X,&original.X,passability,&result)){
     Formation_Path_Query_ZX query;query.Start=center;query.End=original;query.Ignored=nullptr;query.Width=1;query.Scale=1.5f;query.Reserved=0;query.Flag3e=0;query.Tail=0;query.Flags=0;query.Passability=passability;query.Object=first(selected->First[0]);query.Enabled=1;query.Flag3f=0;
     // 0xf8 bytes from rsp+0x138 to the first saved XMM register.
     alignas(8) std::uint8_t path[0xf8];Init_Default_Record(path);void* manager=reimpl::original<void*(*)()>(0x1403b7cb0)();bool found=(Refine_Path_Clearance_YO(manager,&query,path)&0xff)!=0;
     if(found){float y=center.Y-original.Y,x=center.X-original.X,z=center.Z-original.Z;float distance=foundation::Square_Root((y*y+x*x)+z*z);float length=Compute_Path_Length_BU(path);if(length>distance*1.8f)tryPlacement=false;} // Detour limit, 0x140869960
     else tryPlacement=false;reinterpret_cast<LocomotorSubObject*>(path)->~LocomotorSubObject();
    }
   }
  }
  if(!tryPlacement)continue;bool success=true;float axis[2]{axisX,axisY};
  for(std::uint32_t i=0;i<selected->size();++i){auto* record=selected->First[i];Vec3_ZX p{};Nearest_Eligible_To_Centroid_PZ(record,&p.X);float dy=p.Y-average.Y,dx=p.X-average.X;
   auto exponent=(std::bit_cast<std::uint32_t>(rotation)>>23)&0xff;float c=exponent>0x3a?foundation::Cosine(rotation):1.0f;float s=exponent>0x3a?foundation::Sine(rotation):rotation;
   Vec3_ZX direction{dx*c-s*dy,c*dy+dx*s,0};float length;
   if(i==0&&originalCount<=1)direction={-end.X,-end.Y,-end.Z};else {length=foundation::Square_Root((direction.Y*direction.Y+direction.X*direction.X)+0.0f);if(length==0)direction={-end.X,-end.Y,-end.Z};}
   length=foundation::Square_Root((direction.Y*direction.Y+direction.X*direction.X)+direction.Z*direction.Z);if(length==0)direction={1,0,0};
   float squared=(direction.Y*direction.Y+direction.X*direction.X)+direction.Z*direction.Z;
   if(squared>0){float half=squared* (0.5f);auto bits=0x5f375a86-static_cast<std::uint32_t>(std::bit_cast<std::int32_t>(squared)>>1);float reciprocal=std::bit_cast<float>(bits);float k=(1.5f);reciprocal*=k-(half*reciprocal)*reciprocal;reciprocal=(k-(half*reciprocal)*reciprocal)*reciprocal;direction.X*=reciprocal;direction.Y*=reciprocal;direction.Z*=reciprocal;}
   success=success&&Find_Formation_Placement_YS(record,&center.X,axis,&direction.X,multiple?1:0,i==0?1:0,&rectangles,ignored_objects,force?1:0);if(!success)break;
  }
  if(success)break;
 }
 if(!(placer->Flags&0x80)){order.Direction={end.X,end.Y,end.Z};order.Origin={center.X,center.Y,center.Z};sort(0x14043b110);}else sort(0x14043b420);
 for(std::uint32_t i=0;i<selected->size();++i)selected->First[i]->Rank=static_cast<std::int32_t>(i);
 if(rectangles.First)game_stl::Free_Storage(&rectangles);
}
REIMPL_REPLACE(0x140439360,leaf::Place_Land_Formations_ZX);
}

#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
namespace {
struct Fleet_Entry_ZX {void* Object;void* Category[3];void* Widget[3];std::uint8_t Pad38[0x150];};static_assert(offsetof(Fleet_Entry_ZX,Category)==8);static_assert(offsetof(Fleet_Entry_ZX,Widget)==0x20);static_assert(sizeof(Fleet_Entry_ZX)==0x188);
struct Fleet_UI_ZX {std::uint8_t Pad[0xde0];Fleet_Entry_ZX* Entries;std::uint8_t PadDe8[0x1368];void* Selected;std::uint8_t Pad2158[8];void* SelectedWidget;std::uint8_t Pad2168[0x40];std::uint8_t CallbackArmed;std::uint8_t Pad21a9[0x627];void(*Callback)();};
static_assert(offsetof(Fleet_UI_ZX,Entries)==0xde0);static_assert(offsetof(Fleet_UI_ZX,Selected)==0x2150);static_assert(offsetof(Fleet_UI_ZX,SelectedWidget)==0x2160);static_assert(offsetof(Fleet_UI_ZX,CallbackArmed)==0x21a8);static_assert(offsetof(Fleet_UI_ZX,Callback)==0x27d0);
struct Fleet_Containment_ZX {std::uint8_t Pad[0x18];std::int32_t Count;};static_assert(offsetof(Fleet_Containment_ZX,Count)==0x18);
struct Fleet_Object_ZX {std::uint8_t Pad[0xc0];Fleet_Containment_ZX* Containment;std::uint8_t PadC8[0x2d8];std::uint8_t Flags;};static_assert(offsetof(Fleet_Object_ZX,Containment)==0xc0);static_assert(offsetof(Fleet_Object_ZX,Flags)==0x3a0);
struct Fleet_Behavior_ZX {std::uint8_t Pad[0x28];void* Owner;};static_assert(offsetof(Fleet_Behavior_ZX,Owner)==0x28);
struct Fleet_Widget_ZX {std::uint8_t Pad[0xa8];std::int32_t Id;};static_assert(offsetof(Fleet_Widget_ZX,Id)==0xa8);
struct Fleet_Player_Data_ZX {std::uint8_t Pad[0x108];std::uint8_t Enabled;};static_assert(offsetof(Fleet_Player_Data_ZX,Enabled)==0x108);
struct Fleet_Player_ZX {std::uint8_t Pad[0x68];Fleet_Player_Data_ZX* Data;};static_assert(offsetof(Fleet_Player_ZX,Data)==0x68);
struct Fleet_Owner_ZX {std::uint32_t Reserved;std::int32_t Id;};static_assert(offsetof(Fleet_Owner_ZX,Id)==4);
struct Fleet_Context_ZX {void* Player;void* Source;void* Destination;std::uint8_t Allowed,First,Second,Flag1b,Flag1c,Flag1d;std::uint8_t Pad[2];};
static_assert(offsetof(Fleet_Context_ZX,Player)==0);static_assert(offsetof(Fleet_Context_ZX,Source)==8);static_assert(offsetof(Fleet_Context_ZX,Destination)==0x10);static_assert(offsetof(Fleet_Context_ZX,Allowed)==0x18);static_assert(offsetof(Fleet_Context_ZX,First)==0x19);static_assert(offsetof(Fleet_Context_ZX,Second)==0x1a);static_assert(offsetof(Fleet_Context_ZX,Flag1b)==0x1b);static_assert(offsetof(Fleet_Context_ZX,Flag1c)==0x1c);static_assert(offsetof(Fleet_Context_ZX,Flag1d)==0x1d);static_assert(sizeof(Fleet_Context_ZX)==0x20);
void Init_Fleet_Vector_ZX(DynamicVectorClass<void*>* v){engine::modes::Install_Vector_Table(v,engine::modes::Vector_Kind::Object_Pointers);v->Vector=nullptr;v->ActiveCount=0;v->VectorMax=0;v->IsAllocated=0;}
void Free_Fleet_Vector_ZX(DynamicVectorClass<void*>* v){engine::modes::Install_Vector_Table(v,engine::modes::Vector_Kind::Object_Pointers);if(v->Vector){if(v->IsAllocated){auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v->Vector);}else game_stl::Game_Delete(v->Vector,0);v->VectorMax=0;v->Vector=nullptr;v->ActiveCount=0;}}
}
namespace leaf {
void Update_Fleet_Entry_ZX(void* self,std::int32_t index){
 auto* ui=static_cast<Fleet_UI_ZX*>(self);auto* entry=ui->Entries+index;if(!entry)return;
 // GameObjectClass slot 2 Get_Interface, at 1403eb6c4/91a/eca/1403ec124.
 void* planetary=static_cast<GameObjectClass*>(entry->Object)->Get_Interface(3);if(!planetary)return;
 void* previous=nullptr;std::int32_t selectedIndex=-1;
 // Unknown GUI receiver: signatures from call sites. Slot 15 at 1403eb726
 // uses rcx/dl; 1403eb955/f1f uses rcx/edx. Slot 20 at 1403eb76e,
 // 1403eb9d3/1403ec026 uses rcx/rdx/r8d (r9 is the vtable scratch).
 auto hidden=[](void* widget,std::uint8_t flag){Slot_ZX<void(*)(void*,std::uint8_t)>(widget,15)(widget,flag);};
 auto text=[](void* widget,const char* value){Slot_ZX<void(*)(void*,const char*,std::uint32_t)>(widget,20)(widget,value,0);};
 auto preset=[&](void* widget,std::uint32_t value){auto apply=Slot_ZX<void(*)(void*,const char*,std::uint32_t)>(widget,20);const char* name=statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(widget), value);apply(widget,name,0);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::uintptr_t>(value)),0);};
 for(std::int32_t i=0;i<3;++i){if(entry->Widget[i]==ui->SelectedWidget){previous=entry->Category[i];selectedIndex=i;}entry->Category[i]=nullptr;hidden(entry->Widget[i],1);}
 if(entry->Object==ui->Selected){for(std::int32_t i=0x274;i<=0x276;++i){void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(i));if(!widget)return;text(widget,nullptr);Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(~std::uintptr_t{0}),0);}}
 auto* objects=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(entry->Object));void* player=Current_Pointer(::players::Primary_Field<void>());if(!player)return;
 auto gate=[](void* o){return static_cast<std::uint8_t>(Get_Object_Gate(o))!=0;};
 auto eligible=[&](void* o){if(!o||!entry->Object)return false;void* source=entry->Object;auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());return Relate_Flag_Owner_Pair_Entry(o,static_cast<std::uint32_t>(id),0)||(Object_Is_Visible_Or_Special_OR(source,-1)&&!gate(o));};
 auto dead=[](void* o){auto* containment=static_cast<Fleet_Object_ZX*>(o)->Containment;return containment&&containment->Count==0;};
 bool grouped=false;
 for(std::int32_t i=0;i<objects->ActiveCount;++i){void* o=objects->Vector[i];if(eligible(o)){o=objects->Vector[i];if(dead(o))reimpl::original<void(*)(void*,std::uint8_t)>(0x140391310)(o,1);else if(!Child_Id_Lookup_Then_Flag_Clear(o,player,0)){grouped=true;break;}}}
 if(!grouped)grouped=Planetary_Find_Owner_NF(planetary)!=player;
 if(!grouped){DynamicVectorClass<void*> fleet;Init_Fleet_Vector_ZX(&fleet);bool allGated=true;void* lastBehavior=nullptr;
  for(std::int32_t i=0;i<objects->ActiveCount;++i){void* o=objects->Vector[i];if(!eligible(o))continue;void* behavior=static_cast<GameObjectClass*>(o)->Get_Interface(4);auto kind=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x48>(behavior,o));
   if(static_cast<std::uint32_t>(kind-1)<2&&!entry->Category[kind]){entry->Category[kind]=o;hidden(entry->Widget[kind],0);auto* b=static_cast<Fleet_Behavior_ZX*>(behavior);auto allowed=static_cast<std::uint8_t>(Selection_Matches_Masks_OW(behavior,b->Owner));Update_Fleet_From_Object_WE(self,o,entry->Widget[kind],allowed);
    if(entry->Object==ui->Selected){void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value((kind==2)+0x275));if(widget){allowed=static_cast<std::uint8_t>(Selection_Matches_Masks_OW(behavior,b->Owner));if(allowed)preset(widget,1);else if(gate(o))preset(widget,0);}}
   }else if(kind==0){if(!entry->Category[0])entry->Category[0]=o;if(entry->Widget[0])hidden(entry->Widget[0],0);Append_Contained_Objects_CF(o,&fleet,0);if(!gate(o))allGated=false;lastBehavior=behavior;}
  }
  if(fleet.ActiveCount>0){bool allowed=Selection_Matches_Category_Limits_MJ(lastBehavior,&fleet);Update_Fleet_Widget_VZ(self,&fleet,entry->Widget[0],allowed?1:0,0);if(entry->Object==ui->Selected){void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x274));if(widget){if(allowed)preset(widget,1);else if(allGated)preset(widget,0);}}}
  Free_Fleet_Vector_ZX(&fleet);
 }else{auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());DynamicVectorClass<void*> all,groups[3];Init_Fleet_Vector_ZX(&all);for(auto& g:groups)Init_Fleet_Vector_ZX(&g);std::uint8_t allowed[3]{1,1,1},gated[3]{1,1,1},present[3]{0,0,0};
  for(std::int32_t i=0;i<3;++i)Collect_Objects_By_Tag_BU(planetary,entry->Object,i,&all);
  for(std::int32_t i=0;i<all.ActiveCount;++i){void* o=all.Vector[i];if(!o)continue;if(dead(o)){reimpl::original<void(*)(void*,std::uint8_t)>(0x140391310)(o,1);continue;}
   auto owner=static_cast<Fleet_Owner_ZX*>(Get_Cached_Owner_Value_KR(o))->Id;o=all.Vector[i];if(!eligible(o))continue;void* behavior=static_cast<GameObjectClass*>(all.Vector[i])->Get_Interface(4);auto kind=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x48>(behavior,all.Vector[i]));present[kind]=1;if(owner==id){if(kind==0)kind=2;}else kind=0;
   if(!entry->Category[kind]){entry->Category[kind]=all.Vector[i];hidden(entry->Widget[kind],0);}Append_Contained_Objects_CF(all.Vector[i],&groups[kind],0);auto* b=static_cast<Fleet_Behavior_ZX*>(behavior);if(!static_cast<std::uint8_t>(Selection_Matches_Masks_OW(behavior,b->Owner)))allowed[kind]=0;if(!gate(all.Vector[i]))gated[kind]=0;
  }
  for(std::int32_t i=0;i<3;++i){Update_Fleet_Widget_VZ(self,&groups[i],entry->Widget[i],allowed[i],0);if(entry->Object==ui->Selected){void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(i+0x274));if(widget){if(allowed[i]&&present[i])preset(widget,1);else if(gated[i]&&present[i])preset(widget,0);}}}
  for(std::int32_t i=2;i>=0;--i)Free_Fleet_Vector_ZX(&groups[i]);Free_Fleet_Vector_ZX(&all);
 }
 if(ui->SelectedWidget&&selectedIndex>=0&&previous!=entry->Category[selectedIndex]){Select_Component_UC(self,nullptr,0,0);if(ui->Callback&&ui->CallbackArmed){
  // signature from call site 1403ebbd2: target in rax; all volatile
  // arguments are left over from Select_Component_UC, so no arguments.
  ui->Callback();ui->CallbackArmed=0;
 }}
 if(!ui->SelectedWidget||((static_cast<std::uint32_t>(static_cast<Fleet_Widget_ZX*>(ui->SelectedWidget)->Id)-0x1f2)&0xffffffef)){Update_Ability_Buttons_WF(self,entry,true);return;}
 float color[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,0x19,0x55,0x97,0xff);game_stl::Vector<void*> path{};
 auto row=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(ui->SelectedWidget),0);auto* selected=ui->Entries+static_cast<std::int64_t>(row);auto category=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(ui->SelectedWidget),1);void* selectedObject=selected->Category[category];player=Current_Pointer(::players::Primary_Field<void>());
 auto initializeContext=[&](Fleet_Context_ZX& c,void* source,void* destination){reimpl::original<void*(*)(void*)>(0x1403eeff0)(&c);c.Player=player;c.Source=source;c.Destination=destination;};
 auto manager=[](){return engine::modes::Get_Galactic_Pathfinder();};
 auto emptyWidgets=[&](){for(std::int32_t i=0;i<3;++i){if(entry->Category[i])continue;void* w=entry->Widget[i];text(w,nullptr);const char* name=reimpl::original<const char*(*)(void*,std::uint32_t)>(0x14034be00)(w,0);
   // signatures from call sites 1403ebd04/23/33/49 and
   // 1403ec21e/23b/24b/261: rcx/rdx; no defined XMM arguments.
   Slot_ZX<void(*)(void*,const char*)>(w,22)(w,name);w=entry->Widget[i];name=reimpl::original<const char*(*)(void*,std::uint32_t)>(0x14034c5e0)(w,2);Slot_ZX<void(*)(void*,const char*)>(w,23)(w,name);w=entry->Widget[i];Slot_ZX<void(*)(void*,const float*)>(w,2)(w,color);hidden(entry->Widget[i],0);w=entry->Widget[i];Slot_ZX<void(*)(void*,std::uint32_t)>(w,27)(w,0);
  }};
 if(static_cast<Fleet_Widget_ZX*>(ui->SelectedWidget)->Id==0x202){void* destination=entry->Object;void* source=selected->Object;Fleet_Context_ZX context;initializeContext(context,source,destination);context.Allowed=static_cast<Fleet_Player_ZX*>(player)->Data->Enabled!=0;context.First=0;context.Second=0;context.Flag1b=1;Find_Object_Path_WS(manager(),&context,&path);emptyWidgets();}
 else if(selectedObject&&!(static_cast<Fleet_Object_ZX*>(selectedObject)->Flags&2)){void* behavior=static_cast<GameObjectClass*>(selectedObject)->Get_Interface(4);void* destination=entry->Object;void* source=selected->Object;bool isGated=gate(selectedObject);Fleet_Context_ZX context;initializeContext(context,source,destination);context.Allowed=static_cast<Fleet_Player_ZX*>(player)->Data->Enabled||isGated;context.First=isGated;context.Second=isGated;context.Flag1b=1;
  if(Find_Object_Path_WS(manager(),&context,&path)){if((!behavior||static_cast<std::uint8_t>(Containment_Can_Leave_CI(behavior))||selected==entry)&&(!Can_Affect_Contained_Object_PB(self,selectedObject,entry->Object)||gate(selectedObject)))emptyWidgets();Update_Ability_Buttons_WF(self,entry,false);}
  else if(engine::hyper_jump::Eligible(selectedObject,source,destination,true)) {
   engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,220,137,44,255);
   emptyWidgets();
  }
 }
 if(path.First)game_stl::Free_Storage(&path);
}
REIMPL_REPLACE(0x1403eb680,leaf::Update_Fleet_Entry_ZX);
}
