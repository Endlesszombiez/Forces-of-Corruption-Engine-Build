#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/render/radar_database.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Original names unknown; movement/order and garrison recovery, group ZL.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "core/hook.hpp"
#include "leaf_api_zl.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include <intrin.h>
#include <cmath>
#include "game/foundation/random_hash.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include <windows.h>
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <bit>
#include <initializer_list>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot_ZL(void* p, std::size_t n) { return (*static_cast<F**>(p))[n]; }
struct Position_ZL { float X,Y,Z; };
static_assert(sizeof(Position_ZL)==12);
// DestinationClass, 0x68 stride: field evidence 140410619..140410704.
struct Order_ZL {
    Position_ZL Position, Facing, Offset;
    std::int32_t Kind;
    void* Target;
    std::uint64_t Auxiliary;
    std::uint32_t Value;
    Position_ZL Direction;
    std::uint32_t Flags, Unknown4c, Unknown50;
    float Weight;
    std::uint32_t Unknown58;
    std::uint8_t Options[8];
    std::uint32_t Padding;
};
FIELD(Order_ZL,Position,0); FIELD(Order_ZL,Facing,0xc); FIELD(Order_ZL,Offset,0x18);
FIELD(Order_ZL,Kind,0x24); FIELD(Order_ZL,Target,0x28); FIELD(Order_ZL,Auxiliary,0x30);
FIELD(Order_ZL,Value,0x38); FIELD(Order_ZL,Direction,0x3c); FIELD(Order_ZL,Flags,0x48);
FIELD(Order_ZL,Unknown4c,0x4c); FIELD(Order_ZL,Unknown50,0x50); FIELD(Order_ZL,Weight,0x54);
FIELD(Order_ZL,Unknown58,0x58); FIELD(Order_ZL,Options,0x5c); static_assert(sizeof(Order_ZL)==0x68);
// GameObjectClass partial view; 14038f706 and 1403afe76 establish the fields.
struct Object_ZL {
    void** VTable; std::uint8_t Pad08[0x48]; std::int32_t Id, Unknown54, Owner;
    std::uint8_t Pad5c[0x1c]; Position_ZL Position, Facing;
    std::uint8_t Pad90[0x18]; void* LocomotorData;
    std::uint8_t Padb0[0x48]; void* GarrisonMembers;
    std::uint8_t Pad100[0x110]; void* Garrison;
    std::uint8_t Pad218[0x80]; void* Type; void* Model; void* Unknown2a8;
    Object_ZL* Linked; void* Mode;
    std::uint8_t Pad2c0[0x73]; std::int8_t LocomotorIndex;
    std::uint8_t Pad334[0x14]; std::int8_t TeamIndex;
    std::uint8_t Pad349[0x3a]; std::int8_t GarrisonIndex;
    std::uint8_t Pad384[0x1c]; std::uint8_t Flags, Flags1, Flags2;
};
FIELD(Object_ZL,VTable,0); FIELD(Object_ZL,Id,0x50); FIELD(Object_ZL,Owner,0x58);
FIELD(Object_ZL,Position,0x78); FIELD(Object_ZL,Facing,0x84); FIELD(Object_ZL,LocomotorData,0xa8);
FIELD(Object_ZL,GarrisonMembers,0xf8); FIELD(Object_ZL,Garrison,0x210); FIELD(Object_ZL,Type,0x298);
FIELD(Object_ZL,Model,0x2a0); FIELD(Object_ZL,Linked,0x2b0); FIELD(Object_ZL,Mode,0x2b8);
FIELD(Object_ZL,LocomotorIndex,0x333); FIELD(Object_ZL,TeamIndex,0x348);
FIELD(Object_ZL,GarrisonIndex,0x383); FIELD(Object_ZL,Flags,0x3a0); FIELD(Object_ZL,Flags2,0x3a2);
struct Garrison_ZL { std::uint8_t Pad[8]; std::int32_t State; std::uint8_t Padc[0x10]; std::uint32_t Unknown1c; float Scale; std::uint32_t Unknown24; float Rate,Time; std::int32_t Target; };
FIELD(Garrison_ZL,State,8); FIELD(Garrison_ZL,Unknown1c,0x1c); FIELD(Garrison_ZL,Scale,0x20);
FIELD(Garrison_ZL,Rate,0x28); FIELD(Garrison_ZL,Time,0x2c); FIELD(Garrison_ZL,Target,0x30);
struct Garrison_Members_ZL { std::uint8_t Pad[0x20]; Object_ZL** Objects; std::int32_t Count; };
FIELD(Garrison_Members_ZL,Objects,0x20); FIELD(Garrison_Members_ZL,Count,0x28);
struct Unit_ZL { game_stl::Vector<Object_ZL*> Objects; std::uint8_t Pad18[0xd0]; game_stl::Vector<Order_ZL> Orders; std::uint8_t Pad100[0x100]; Position_ZL Destination; std::uint8_t Pad20c[0x14]; void* TargetData; std::uint8_t Pad228[0x20]; void* Listener; };
FIELD(Unit_ZL,Objects,0); FIELD(Unit_ZL,Orders,0xe8); FIELD(Unit_ZL,Destination,0x200);
FIELD(Unit_ZL,TargetData,0x220); FIELD(Unit_ZL,Listener,0x248);
// The state dword lies inside the otherwise unused span of Unit_ZL.
struct Unit_State_ZL { std::uint8_t Pad[0x1c0]; std::int32_t State; }; FIELD(Unit_State_ZL,State,0x1c0);
struct Coordinator_ZL { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Units; game_stl::Vector<Object_ZL*> Objects; Order_ZL Order; };
FIELD(Coordinator_ZL,Units,0x10); FIELD(Coordinator_ZL,Objects,0x28); FIELD(Coordinator_ZL,Order,0x40);
struct Unit_Container_ZL { std::uint8_t Pad[0x10]; Unit_ZL Unit; }; FIELD(Unit_Container_ZL,Unit,0x10);
struct Owner_Behavior_ZL { std::uint8_t Pad[0x28]; Object_ZL* Owner; }; FIELD(Owner_Behavior_ZL,Owner,0x28);
struct Player_ZL { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; void* Type; }; FIELD(Player_ZL,Id,0x4c); FIELD(Player_ZL,Type,0x68);
struct Player_Type_ZL { std::uint8_t Pad[0x750]; void* EjectSfx; }; FIELD(Player_Type_ZL,EjectSfx,0x750);
struct Mode_ZL { std::uint8_t Pad[0x18]; void* Objects; void* Queries; }; FIELD(Mode_ZL,Objects,0x18); FIELD(Mode_ZL,Queries,0x20);
struct Reference_Node_ZL { Reference_Node_ZL* Previous; Reference_Node_ZL* Next; void* Unknown; void* Member; };
FIELD(Reference_Node_ZL,Next,8); FIELD(Reference_Node_ZL,Member,0x18);
struct Reference_List_ZL { void* VTable; Reference_Node_ZL Head; void* Unknown28; std::int32_t Count,One,Tag; std::uint32_t Padding; void* Tail; };
FIELD(Reference_List_ZL,Head,8); FIELD(Reference_List_ZL,Count,0x30); static_assert(sizeof(Reference_List_ZL)==0x48);
void* Signal_ZL(Object_ZL* object) { return object ? static_cast<SignalGeneratorClass*>(reinterpret_cast<GameObjectClass*>(object)) : nullptr; }
void* Interface_ZL(Object_ZL* object, std::int32_t id) { return reinterpret_cast<GameObjectClass*>(object)->Get_Interface(id); }
// Cross-group callee reads rcx, edx, r8b, r9, stack int32 and uint32; AL result.
void Clear_Ability_ZL(Object_ZL* object,std::int32_t ability) {
    Position_ZL zero{0,0,0};
    ::leaf::Perform_Ability_ZH(object,ability,0,&zero,-1,0x3fffff);
}
Order_ZL Default_Order_ZL() {
    Order_ZL order;
    order.Position={0,0,0}; order.Facing={0,0,0};
    const float sentinel=std::bit_cast<float>(0x5d5e0b6bu);
    order.Offset={sentinel,sentinel,sentinel};
    order.Kind=1; order.Target=nullptr; order.Auxiliary=0; order.Value=0;
    order.Direction={0,0,0}; order.Flags=0; order.Unknown4c=0x3f;
    order.Unknown50=0; order.Weight=sentinel; order.Unknown58=0;
    order.Options[0]=0; order.Options[1]=0; order.Options[2]=0; order.Options[3]=0;
    order.Options[4]=1; order.Options[5]=0; order.Options[6]=0; order.Options[7]=1;
    return order;
}
} // namespace

namespace leaf {
void Prepare_Movement_ZL(void* raw) {
    auto* object=static_cast<Object_ZL*>(raw);
    if(Is_Unit_Ability_Enabled_VU(object,5,1)) Clear_Ability_ZL(object,5);
    if(Is_Unit_Ability_Enabled_VU(object,0x22,1)) Clear_Ability_ZL(object,0x22);
    if(Is_Unit_Ability_Enabled_VU(object,0x29,1)) Clear_Ability_ZL(object->Linked ? object->Linked : object,0x29);
    if(Is_Unit_Ability_Enabled_VU(object,6,1)) Clear_Ability_ZL(object,6);
    if(object->Garrison && static_cast<Garrison_ZL*>(object->Garrison)->State && object->GarrisonIndex!=-1)
        Disconnect_Garrison_Target_PB(Interface_ZL(object,0x51));
}
REIMPL_REPLACE(0x14038f5d0,leaf::Prepare_Movement_ZL);

void Pop_Movement_Order_ZL(void* raw) {
    auto* self=static_cast<Unit_ZL*>(raw);
    auto count=self->Orders.Last-self->Orders.First;
    if(static_cast<std::uint32_t>(count)<=1) return;
    Order_ZL order;
    std::memcpy(&order,count ? self->Orders.Last-1 : static_cast<Order_ZL*>(foundation::Last_Formation_Order_Fallback()),0x64);
    auto* target=static_cast<Object_ZL*>(order.Target);
    bool keep=Has_Mask_Bits_SD(&order,0x10);
    --self->Orders.Last;
    if(order.Options[2]) { order.Flags|=8; Prepend_Record104_UA(self,&order); }
    if(target) {
        bool found=false;
        auto remaining=self->Orders.Last-self->Orders.First;
        for(std::uint32_t i=0;i<static_cast<std::uint32_t>(remaining);++i) {
            auto* current=static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(remaining) ? self->Orders.First+i : static_cast<Order_ZL*>(foundation::Movement_Order_Fallback());
            if(current->Target==target) { found=true; break; }
        }
        if(!found && self->Listener) {
            Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),Signal_ZL(target),self->Listener,0x10);
            Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),Signal_ZL(target),self->Listener,0x1a);
            Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),Signal_ZL(target),self->Listener,0x2e);
        }
        if(self->TargetData) {
            reinterpret_cast<LocomotorElement*>(self->TargetData)->~LocomotorElement();
            game_stl::Game_Delete(self->TargetData,0x70); self->TargetData=nullptr;
        }
    }
    auto objectCount=self->Objects.Last-self->Objects.First;
    if(static_cast<std::int32_t>(objectCount)!=0) {
        Position_ZL result;
        auto* current=self->Orders.Last!=self->Orders.First ? self->Orders.Last-1 : static_cast<Order_ZL*>(foundation::Last_Formation_Order_Fallback());
        auto* position=Clamp_Position_To_Mode_PT(current,reinterpret_cast<float*>(&result),objectCount ? *self->Objects.First : nullptr);
        self->Destination={position[0],position[1],position[2]};
    }
    reinterpret_cast<Unit_State_ZL*>(self)->State=order.Kind==3 ? 5 : 0;
    auto* mode=game::Active_Game_Mode();
    // GameModeClass slot 71; signature from call site 1404108b5: only rcx defined.
    void* controller=Slot_ZL<void*(*)(void*)>(mode,71)(mode);
    if(static_cast<std::int32_t>(objectCount)!=0) {
        for(std::uint64_t i=0;i<static_cast<std::uint32_t>(objectCount);++i) {
            Object_ZL* object=i<static_cast<std::uint64_t>(self->Objects.Last-self->Objects.First) ? self->Objects.First[i] : nullptr;
            if(order.Flags&0x40) Dispatch_Optional_Signal_UB(statics::Signal_Generator(),Signal_ZL(object),0x2a,0);
            if(controller && static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)))) {
                void* locomotor=Interface_ZL(object,1);
                struct Output { Position_ZL Point; std::uint32_t Padding; } output;
                // Locomotor slot 61; signature from call site 1404109ba: rcx, rdx output; r8 is vtable scratch.
                auto* value=Slot_ZL<const float*(*)(void*,void*)>(locomotor,61)(locomotor,&output);
                Set_Object_Position_Pair(object,value);
            }
            if(!keep && Is_Unit_Ability_Enabled_VU(object,5,1)) Clear_Ability_ZL(object,5);
        }
    }
}
REIMPL_REPLACE(0x1404105a0,leaf::Pop_Movement_Order_ZL);

void Set_Movement_Destination_ZL(void* raw,const void* value) {
    auto* self=static_cast<Coordinator_ZL*>(raw); auto* order=static_cast<const Order_ZL*>(value);
    auto* mode=game::Active_Game_Mode();
    auto kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    auto* target=static_cast<Object_ZL*>(order->Target);
    if(kind==2 && target && target->Linked && target->Linked->TeamIndex!=-1) return;
    if(order->Kind==3 && !target) return;
    for(auto p=self->Objects.First;p!=self->Objects.Last;++p) if(*p && GameObject_Has_Active_Locomotion_PF(*p)) return;
    if(self->Order.Kind==3) {
        auto* old=static_cast<Object_ZL*>(self->Order.Target); self->Order.Target=nullptr;
        if(old) {
            bool found=false;
            for(auto p=self->Objects.First;p!=self->Objects.Last;++p) if(*p==old) { found=true; break; }
            if(!found) for(auto signal:{0x10,0x1a,1,0x2e}) Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),Signal_ZL(old),self,static_cast<std::uint32_t>(signal));
        }
    }
    Copy_Record_64_JR(&self->Order,order);
    if(self->Order.Kind==3 && self->Order.Target) {
        auto* first=static_cast<Object_ZL*>(self->Order.Target);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),Signal_ZL(first),self,0x10);
        for(auto signal:{0x1a,1,0x2e}) Attach_Signal_If_Present_QP(statics::Signal_Generator(),Signal_ZL(static_cast<Object_ZL*>(self->Order.Target)),self,signal);
        if(static_cast<Object_ZL*>(self->Order.Target)->Flags&2) {
            // Exact 1404f840a..1404f8464 reset; leave the 0x64..0x67 padding unchanged.
            self->Order.Position={0,0,0}; self->Order.Facing={0,0,0};
            self->Order.Offset={std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu)};
            self->Order.Kind=0; self->Order.Target=nullptr; self->Order.Auxiliary=0;
            self->Order.Value=0; self->Order.Direction={0,0,0}; self->Order.Flags=0;
            self->Order.Unknown4c=0x3f; self->Order.Unknown50=0; self->Order.Weight=std::bit_cast<float>(0x5d5e0b6bu);
            self->Order.Unknown58=0; self->Order.Options[0]=0; self->Order.Options[1]=0; self->Order.Options[2]=0; self->Order.Options[3]=0;
            self->Order.Options[4]=1; self->Order.Options[5]=0; self->Order.Options[6]=0; self->Order.Options[7]=1;
        }
    }
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(self->Units.Last-self->Units.First);++i) {
        Pop_Movement_Order_ZL(&static_cast<Unit_Container_ZL*>(self->Units.First[i])->Unit);
        Set_Unit_Order_UU(self->Units.First[i],&self->Order,0);
    }
    if(self->Objects.size()==1 && self->Units.size())
        engine::application::Observe_Hunt_Order(self->Objects.First[0],self->Order.Kind,self->Order.Flags,
                                               &self->Order.Position.X,static_cast<unsigned>(self->Units.size()));
}
REIMPL_REPLACE(0x1404f8200,leaf::Set_Movement_Destination_ZL);

std::uint8_t Eject_Garrison_Object_ZL(void* raw,void* value) {
    auto* self=static_cast<Owner_Behavior_ZL*>(raw); auto* object=static_cast<Object_ZL*>(value);
    if(!self->Owner->GarrisonMembers) return 0;
    // Signature from call site 140444e14: entry rcx and rdx remain defined; AL consumed.
    auto preserve=Slot_ZL<std::uint8_t(*)(void*,void*)>(self,27)(self,object);
    bool result=Remove_And_Reset_Object_UO(self->Owner->GarrisonMembers,self->Owner,object,preserve);
    auto* garrison=static_cast<Garrison_ZL*>(object->Garrison);
    garrison->State=4; garrison->Unknown1c=0; garrison->Scale=1.0f; garrison->Rate=0.2f;
    garrison->Time=::engine::constants::Scalar_One / 0.2f;
    Position_ZL destination,origin;
    if(!Get_Garrison_Exit_Position_PW(self,object,reinterpret_cast<float*>(&destination),reinterpret_cast<float*>(&origin))) Move_Object_And_Children_XN(object,reinterpret_cast<float*>(&destination));
    else {
        if(object->Garrison) static_cast<Garrison_ZL*>(object->Garrison)->Target=-1;
        void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
        if(system) if(auto* coordinator=static_cast<game::MovementCoordinatorClass*>(Create_Movement_Coordinator_UA(system))) {
            Move_Object_And_Children_XN(object,reinterpret_cast<float*>(&origin));
            Remove_Object_From_Coordinators_NM(system,object);
            coordinator->Add_Object(reinterpret_cast<GameObjectClass*>(object),false);
            Order_ZL order=Default_Order_ZL(); order.Position=destination; order.Flags=0x20;
            Set_Movement_Destination_ZL(coordinator,&order);
        }
    }
    auto* players=::players::Primary_Field<void>();
    if(collision::Find_Owner_By_Index(players,object->Owner)) {
        auto* owner=collision::Find_Owner_By_Index(players,object->Owner);
        if(owner==Current_Pointer(players)) {
            auto* current=static_cast<Player_ZL*>(collision::Find_Owner_By_Index(players,object->Owner));
            if(current && current->Type) if(auto* sfx=static_cast<Player_Type_ZL*>(current->Type)->EjectSfx) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sfx,object,0.0f,0);
        }
    }
    if(reimpl::original<bool(*)(void*)>(0x14039b050)(object)) Add_Owner_Counter_TE(self,object,Sum_Object_Value_VN(object));
    return static_cast<std::uint8_t>(result);
}
REIMPL_REPLACE(0x140444dd0,leaf::Eject_Garrison_Object_ZL);

void Eject_Garrison_Objects_ZL(void* self,void* raw) {
    auto* source=static_cast<Object_ZL*>(raw); if(!source || !source->GarrisonMembers) return;
    auto* members=static_cast<Garrison_Members_ZL*>(source->GarrisonMembers);
    game_stl::Vector<std::uint64_t> objects{nullptr,nullptr,nullptr};
    for(std::int32_t i=0;i<members->Count;++i) {
        auto* object=members->Objects[i]; if(object && object->Garrison) {
            auto value=reinterpret_cast<std::uint64_t>(object);
            if(objects.Last==objects.End) Insert_Qword_Vector_TB(&objects,objects.Last,&value);
            else *objects.Last++=value;
        }
    }
    auto count=objects.Last-objects.First;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(count);++i) Eject_Garrison_Object_ZL(self,reinterpret_cast<void*>(objects.First[i]));
    if(objects.First) game_stl::Free_Storage(&objects);
}
REIMPL_REPLACE(0x140444c40,leaf::Eject_Garrison_Objects_ZL);

void Attack_And_Coordinate_ZL(void* raw,void* value,void* group,void* system) {
    struct Event { std::uint8_t Pad[0x48]; std::uint32_t Target; std::int32_t Argument; std::uint8_t Flags[3]; };
    FIELD(Event,Target,0x48); FIELD(Event,Argument,0x4c); FIELD(Event,Flags,0x50);
    auto* event=static_cast<Event*>(raw); auto* object=static_cast<Object_ZL*>(value);
    if(!object || (object->Linked && object->Linked->TeamIndex!=-1)) return;
    Prepare_Movement_ZL(object);
    auto* target=collision::Find_Object_By_Id(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,event->Target);
    const bool accepted=Dispatch_Attack_WB(object,target,event->Argument,1,0,0xffffffff,event->Flags[2])==1;
    engine::application::Observe_Space_Player_Attack_Result(*static_cast<AttackEventClass*>(raw),object,accepted);
    if(!accepted || !group) return;
    auto* coordinator=static_cast<game::MovementCoordinatorClass*>(group);
    if(Can_Move_Object_PU(system,object)) { Remove_Object_From_Coordinators_NM(system,object); coordinator->Add_Object(reinterpret_cast<GameObjectClass*>(object),false); }
    if(object->TeamIndex!=-1) {
        void* team=Interface_ZL(object,0x16);
        auto count=collision::Interface_Member_Count(team);
        for(std::int32_t i=0;i<count;++i) {
            void* member=collision::Interface_Member_At(team,i);
            if(!member) return;
            if(Can_Move_Object_PU(system,member)) { Remove_Object_From_Coordinators_NM(system,member); coordinator->Add_Object(static_cast<GameObjectClass*>(member),false); }
        }
    }
}
REIMPL_REPLACE(0x1403afe60,leaf::Attack_And_Coordinate_ZL);
} // namespace leaf

namespace leaf {
void* Create_Team_From_List_ZL(void* self,void* raw,void* type,std::uint8_t flag,void* extra) {
    struct Vector { void* VTable; Object_ZL** Data; std::int32_t Count; std::uint32_t Capacity; };
    FIELD(Vector,Data,8); FIELD(Vector,Count,0x10); FIELD(Vector,Capacity,0x14);
    // 1402a57b5 resolves to DynamicVectorClass<GameObjectClass*> vtable 140800488.
    Vector objects; engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers); objects.Data=nullptr; objects.Capacity=0;
    std::int32_t count=0; void* result=nullptr;
    auto* list=static_cast<Reference_List_ZL*>(raw);
    if(list) {
        for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
            auto* object=node->Member ? reinterpret_cast<Object_ZL*>(static_cast<std::uint8_t*>(node->Member)-0x18) : nullptr;
            const auto capacity=static_cast<std::int32_t>(objects.Capacity<<1)>>1;
            if(count>=capacity) {
                auto increment=capacity/10; if(increment<10) increment=10;
                auto grown=static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(increment);
                if(!grown) {
                    if(objects.Data) { game_stl::Game_Delete(objects.Data,0); objects.Data=nullptr; objects.Capacity=0; count=0; }
                } else {
                    const auto signedCount=static_cast<std::int64_t>(static_cast<std::int32_t>(grown));
                    auto bytes=signedCount<0 ? UINT64_MAX : static_cast<std::uint64_t>(signedCount)*8;
                    auto* data=reimpl::original<Object_ZL**(*)(std::uint64_t)>(0x140769c9c)(bytes);
                    if(objects.Data) {
                        auto copy=static_cast<std::int32_t>(grown)<capacity ? static_cast<std::int32_t>(grown) : capacity;
                        for(std::int32_t i=0;i<copy;++i) data[i]=objects.Data[i];
                        game_stl::Game_Delete(objects.Data,0);
                        if(count>=static_cast<std::int32_t>(grown)) count=static_cast<std::int32_t>(grown);
                    } else count=0;
                    objects.Data=data; objects.Capacity=grown&0x7fffffff;
                }
            }
            objects.Data[count++]=object;
        }
        objects.Count=count;
        if(count) result=reimpl::original<void*(*)(void*,void*,void*,std::uint8_t,void*,std::uint8_t)>(0x1402a5a60)(self,&objects,type,flag,extra,0);
    }
    if(objects.Data) game_stl::Game_Delete(objects.Data,0);
    return result;
}
REIMPL_REPLACE(0x1402a5790,leaf::Create_Team_From_List_ZL);
}

namespace {
void Construct_References_ZL(Reference_List_ZL& list) {
    gameobject::Construct_Registry_Reference_List(&list);
}
void Destroy_References_ZL(Reference_List_ZL& list) {
    gameobject::Install_Registry_Reference_List_Table(&list);
    while(list.Head.Next!=&list.Head) {
        if(!list.Head.Next->Member || reinterpret_cast<std::uintptr_t>(list.Head.Next->Member)==0x18) break;
        void* out;
        void* entry=leaf::Take_First_Membership(&list,&out);
        if(entry && reinterpret_cast<std::uintptr_t>(entry)!=0x18) {
            auto* object=static_cast<std::uint8_t*>(entry)-0x18;
            // Signature from call sites 1402a81e5, 140595302: rcx object, return unused.
            Slot_ZL<void(*)(void*)>(object,1)(object);
        }
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(&list);
}
void Add_Reference_ZL(Reference_List_ZL& list,Object_ZL* object) {
    void* member=object ? static_cast<MultiLinkedListMember*>(reinterpret_cast<GameObjectClass*>(object)) : nullptr;
    if(leaf::Attach_Intrusive_Membership_BP(&list,member,1)==1) {
        // Signature from call sites 1402a7eb3, 1405950a0: rcx only; return unused.
        Slot_ZL<void(*)(void*)>(object,0)(object);
    }
}
struct Locomotor_State_ZL { std::uint8_t Pad[0x48]; std::int32_t State; }; FIELD(Locomotor_State_ZL,State,0x48);
struct Type_Nearest_ZL { std::uint8_t Pad[0x8d]; std::uint8_t Snap; }; FIELD(Type_Nearest_ZL,Snap,0x8d);
struct Manager_List_ZL { std::uint8_t Pad[0x40]; Reference_List_ZL Objects; };
FIELD(Manager_List_ZL,Objects,0x40);
struct List_Cache_ZL { std::uint8_t Pad[0x48]; Reference_Node_ZL* First; std::uint8_t Pad50[0x18]; std::int32_t Count; std::uint32_t Unknown6c; std::int32_t Index; std::uint32_t Unknown74; Reference_Node_ZL* Cached; };
FIELD(List_Cache_ZL,First,0x48); FIELD(List_Cache_ZL,Count,0x68); FIELD(List_Cache_ZL,Index,0x70); FIELD(List_Cache_ZL,Cached,0x78);
Object_ZL* Cached_Object_ZL(List_Cache_ZL* list,std::int32_t i) {
    if(i==list->Index+1) { ++list->Index; list->Cached=list->Cached->Next; }
    else if(i!=list->Index) {
        list->Cached=list->First; list->Index=0;
        for(std::int32_t n=0;n<i;++n) { list->Cached=list->Cached->Next; list->Index=n+1; }
    }
    return list->Cached->Member ? reinterpret_cast<Object_ZL*>(static_cast<std::uint8_t*>(list->Cached->Member)-0x18) : nullptr;
}
}
namespace leaf {
void Move_Object_List_ZL(void* self,void* raw,const float* point,const void* value,std::uint8_t stop,std::uint8_t skipState) {
    void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
    if(!system) { Place_Formation_VV(self,raw,point,stop,skipState); return; }
    auto* group=static_cast<game::MovementCoordinatorClass*>(Create_Movement_Coordinator_UA(system)); if(!group) return;
    Reference_List_ZL deferred; Construct_References_ZL(deferred);
    auto* list=static_cast<Reference_List_ZL*>(raw);
    for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
        auto* object=node->Member ? reinterpret_cast<Object_ZL*>(static_cast<std::uint8_t*>(node->Member)-0x18) : nullptr;
        void* locomotor=object->LocomotorIndex!=-1 ? Interface_ZL(object,1) : nullptr;
        if(gameobject::Get_Locomotor_Byte_28D(reinterpret_cast<GameObjectClass*>(object))) {
            if(locomotor) {
                // signature from call site 1402a7c93: rcx; rdx is vtable scratch, AL result, slot 34.
                if(Slot_ZL<bool(*)(void*)>(locomotor,34)(locomotor) && object->LocomotorData && static_cast<Locomotor_State_ZL*>(object->LocomotorData)->State!=0) continue;
            }
        }
        // signature from call site 1402a7cbe: rcx only, AL result, slot 86.
        if(locomotor && Slot_ZL<std::uint8_t(*)(void*)>(locomotor,86)(locomotor)==1) continue;
        if(!gameobject::Get_Type_Flag_Byte(reinterpret_cast<GameObjectClass*>(object),true) && GameObject_Can_Move_OT(object)) continue;
        if(Is_Unit_Ability_Enabled_VU(object,5,1)) Clear_Ability_ZL(object,5);
        if(Is_Unit_Ability_Enabled_VU(object,0x22,1)) Clear_Ability_ZL(object,0x22);
        if(Is_Unit_Ability_Enabled_VU(object,0x29,1)) Clear_Ability_ZL(object->Linked ? object->Linked : object,0x29);
        if(stop && Is_Unit_Ability_Enabled_VU(object,6,1)) Clear_Ability_ZL(object,6);
        GameObjectClass_Disconnect_Garrison_PE(object);
        // Locomotor slot 69 is declared in game_interfaces.hpp (14017dc70 / 14013b7d0).
        if(locomotor && static_cast<game::LocomotorInterface*>(locomotor)->VTable->Unknown_Slot_69(static_cast<game::LocomotorInterface*>(locomotor)) && object->Linked) object=object->Linked;
        if(Can_Move_Object_PU(system,object)) { Remove_Object_From_Coordinators_NM(system,object); group->Add_Object(reinterpret_cast<GameObjectClass*>(object),false); }
        else Add_Reference_ZL(deferred,object);
    }
    Order_ZL order; std::memcpy(&order,value,0x64);
    if(order.Kind==1) {
        if(game::Active_Game_Mode()->Get_Sub_Mode_Type()==game::SubGameModeType::Land) {
            auto* cache=static_cast<List_Cache_ZL*>(self); Object_ZL* nearest=nullptr; float distance=-1.0f;
            for(std::int32_t i=0;i<cache->Count;++i) {
                auto* object=Cached_Object_ZL(cache,i);
                if(object && static_cast<Type_Nearest_ZL*>(object->Type)->Snap) {
                    auto* p=static_cast<const Order_ZL*>(value);
                    float dy=p->Position.Y-object->Position.Y, dx=p->Position.X-object->Position.X, dz=p->Position.Z-object->Position.Z;
                    float length=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
                    float radius=GameObject_Get_Bounds_Radius_OV(object);
                    if(!(length>radius) && (distance==-1.0f || distance>length)) { nearest=object; distance=length; }
                }
            }
            order.Position=nearest ? nearest->Position : static_cast<const Order_ZL*>(value)->Position;
        } else order.Position=static_cast<const Order_ZL*>(value)->Position;
    }
    Set_Movement_Destination_ZL(group,&order);
    if(deferred.Count>0) Place_Formation_VV(self,&deferred,point,stop,skipState);
    Destroy_References_ZL(deferred);
}
REIMPL_REPLACE(0x1402a7b80,leaf::Move_Object_List_ZL);

bool Spawn_Unit_Near_Point_ZL(void* raw,void* type,void* owner,const float* from,const float* to,std::uint8_t attach) {
    constexpr float angle_step=0x1.921fb6p+2f / 8.0f; // Exact shipped 2pi / eight directions.
    auto* self=static_cast<Owner_Behavior_ZL*>(raw);
    auto* mode=static_cast<Mode_ZL*>(self->Owner->Mode)->Queries;
    if(!mode) return false;
    Position_ZL facing{to[0]-from[0],to[1]-from[1],to[2]-from[2]}; Normalize_Vector3_Fast_BP(&facing);
    for(float radius=0.0f;radius<1000.0f;radius=radius+200.0f) {
        float angle=0.0f;
        do {
            Position_ZL point{1.0f,0.0f,0.0f};
            float cosine=1.0f,sine=angle;
            if((std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000) cosine=foundation::Cosine(angle);
            if((std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000) sine=foundation::Sine(angle);
            float temp=sine*point.Y;
            point.Y=(point.X*sine+cosine*point.Y)*radius+to[1];
            point.X=(point.X*cosine-temp)*radius+to[0]; point.Z=0;
            // GameModeClass slot 80: Land 1403b5f60 / Space 1404d6fd0 / base 14013b7d0.
            // All read integer EDX player, R8 point, R9 type; xmm1-3 are arithmetic temporaries.
            if(Slot_ZL<bool(*)(void*,std::int32_t,const Position_ZL*,void*,std::uint8_t,std::uint8_t)>(mode,80)(mode,static_cast<Player_ZL*>(owner)->Id,&point,type,1,1)) {
                auto* object=reimpl::original<Object_ZL*(*)(void*,void*,std::int32_t,const Position_ZL*,const Position_ZL*,std::uint8_t,std::uint8_t)>(0x14029f810)(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,type,static_cast<Player_ZL*>(owner)->Id,&point,&facing,1,0);
                if(!object) return false;
                object->Flags2|=2;
                Attach_Signal_If_Present_QP(statics::Signal_Generator(),Signal_ZL(object),static_cast<MultiLinkedListMember*>(reinterpret_cast<GameObjectClass*>(self)),0x28);
                if(object->LocomotorIndex!=-1) if(void* locomotor=Interface_ZL(object,1)) {
                    // Signature from call site 140595985: rcx, dl=1; r8 is vtable scratch, ignored result.
                    Slot_ZL<void(*)(void*,std::uint8_t)>(locomotor,82)(locomotor,1);
                }
                if(attach) Attach_Player_Object_List_NM(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,static_cast<Player_ZL*>(owner)->Id,object);
                if(owner==Current_Pointer(::players::Primary_Field<void>())) {
                    struct Type { std::uint8_t Pad[0x2270]; void* SpawnSfx; }; FIELD(Type,SpawnSfx,0x2270);
                    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),static_cast<Type*>(static_cast<Player_ZL*>(owner)->Type)->SpawnSfx,0.0f,0,0);
                }
                return true;
            }
            if(radius==0.0f) break;
            angle=angle+angle_step;
        } while(angle<(0x1.921fb6p+2f));
    }
    return false;
}
REIMPL_REPLACE(0x140595650,leaf::Spawn_Unit_Near_Point_ZL);
}

namespace {
struct Spawn_Entry_ZL { void* Type; std::int32_t Active,Limit,Remaining; std::uint32_t Padding; };
FIELD(Spawn_Entry_ZL,Type,0); FIELD(Spawn_Entry_ZL,Active,8); FIELD(Spawn_Entry_ZL,Limit,0xc); FIELD(Spawn_Entry_ZL,Remaining,0x10); static_assert(sizeof(Spawn_Entry_ZL)==0x18);
struct Spawn_Settings_ZL {
    std::uint8_t Pad[8]; game_stl::Vector<Spawn_Entry_ZL> Entries;
    game_stl::Vector<void*> Points; game_stl::Vector<std::int32_t> Bones;
    std::uint8_t Pad50[8]; void* Spawned; std::int32_t Owner;
};
FIELD(Spawn_Settings_ZL,Entries,8); FIELD(Spawn_Settings_ZL,Points,0x20); FIELD(Spawn_Settings_ZL,Bones,0x38); FIELD(Spawn_Settings_ZL,Spawned,0x58); FIELD(Spawn_Settings_ZL,Owner,0x60);
struct Spawn_Type_Entry_ZL { void* Unknown; void* Type; }; static_assert(sizeof(Spawn_Type_Entry_ZL)==16);
struct Spawn_Type_ZL {
    std::uint8_t Pad[0x67]; std::uint8_t Group;
    std::uint8_t Pad68[0x8f0]; Spawn_Type_Entry_ZL* Members; std::int32_t MemberCount;
    std::uint8_t Pad964[0x1c]; std::int32_t SpaceMemberCount;
    std::uint8_t Pad984[0x14c0]; std::int32_t MaximumMembers;
};
FIELD(Spawn_Type_ZL,Group,0x67); FIELD(Spawn_Type_ZL,Members,0x958); FIELD(Spawn_Type_ZL,MemberCount,0x960); FIELD(Spawn_Type_ZL,SpaceMemberCount,0x980); FIELD(Spawn_Type_ZL,MaximumMembers,0x1e44);
struct Spawn_Object_ZL { std::uint8_t Pad[0x3cb]; std::uint8_t Enabled; }; FIELD(Spawn_Object_ZL,Enabled,0x3cb);
struct Spawn_Owner_Type_ZL { std::uint8_t Pad[0x27]; std::uint8_t CycleOwner; std::uint8_t Pad28[0xa98]; float* Radii; std::int32_t RadiusCount; }; FIELD(Spawn_Owner_Type_ZL,CycleOwner,0x27); FIELD(Spawn_Owner_Type_ZL,Radii,0xac0); FIELD(Spawn_Owner_Type_ZL,RadiusCount,0xac8);
struct Spawn_Player_ZL { std::uint8_t Pad[0x2e0]; void** Types; std::int32_t Count; }; FIELD(Spawn_Player_ZL,Types,0x2e0); FIELD(Spawn_Player_ZL,Count,0x2e8);
struct Bounds_ZL { Position_ZL Center,Extent; }; FIELD(Bounds_ZL,Extent,0xc);
struct Matrix_ZL { float Row[4][4]; }; static_assert(sizeof(Matrix_ZL)==0x40);
using Create_Object_Fn_ZL=Object_ZL*(*)(void*,void*,std::int32_t,const Position_ZL*,const Position_ZL*,std::uint8_t,std::uint8_t);
Object_ZL* Create_Object_ZL(void* type,Player_ZL* owner,const Position_ZL* position,const Position_ZL* facing) {
    return reimpl::original<Create_Object_Fn_ZL>(0x14029f810)(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,type,owner->Id,position,facing,1,0);
}
void Mark_Spawn_ZL(Object_ZL* object,void* behavior,Spawn_Settings_ZL* settings) {
    object->Flags2|=2;
    // BehaviorClass MultiLinkedListMember subobject is +0x18, as at 140595363.
    auto* listener=static_cast<MultiLinkedListMember*>(reinterpret_cast<GameObjectClass*>(behavior));
    leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),Signal_ZL(object),listener,0x28);
    leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),Signal_ZL(object),listener,10);
    settings->Spawned=object;
}
Order_ZL Spawn_Destination_ZL(Position_ZL position,float heading,float radius) {
    Order_ZL order=Default_Order_ZL(); order.Position=position;
    // 140595152..1405951c0: calculate the radians factor before multiplying heading.
    float angle=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
    angle=angle*heading;
    float sine=angle,cosine=1.0f;
    if((std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000) sine=foundation::Sine(angle);
    if((std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000) cosine=foundation::Cosine(angle);
    order.Flags=0x20;
    order.Position.X=order.Position.X+cosine*radius;
    order.Position.Y=order.Position.Y+sine*radius;
    order.Position.Z=order.Position.Z+radius*0.0f;
    return order;
}
}
namespace leaf {
bool Spawn_Selected_Type_ZL(void* raw,void* input,void* value,std::uint8_t attach) {
    auto* self=static_cast<Owner_Behavior_ZL*>(raw); auto* settings=static_cast<Spawn_Settings_ZL*>(input); auto* type=static_cast<Spawn_Type_ZL*>(value);
    auto* owner=static_cast<Player_ZL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),settings->Owner)); if(!owner) return false;
    auto* mode=game::Active_Game_Mode();
    auto kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=1) {
        mode=game::Active_Game_Mode(); kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(kind!=2) return false;
        auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(settings->Points.Last-settings->Points.First)-1);
        Position_ZL from; Sample_Vec3_By_Index(settings->Points.First[index],&from);
        struct Output { Position_ZL Point; std::uint8_t Storage[0x4c]; } output;
        auto* offset=reimpl::original<const Position_ZL*(*)(void*,void*)>(0x140385730)(settings->Points.First[index],&output);
        Position_ZL to{from.X+offset->X,from.Y+offset->Y,from.Z+offset->Z};
        if(attach) reimpl::original<void(*)(void*,void*)>(0x1402861a0)(owner,type);
        if(type->SpaceMemberCount<1) return Spawn_Unit_Near_Point_ZL(self,type,owner,reinterpret_cast<float*>(&from),reinterpret_cast<float*>(&to),attach);
        return reimpl::original<bool(*)(void*,void*,void*,const Position_ZL*,const Position_ZL*,std::uint8_t)>(0x140595a30)(self,type,owner,&from,&to,attach);
    }
    Position_ZL position=self->Owner->Position, facing=self->Owner->Facing;
    auto* bounds=static_cast<Bounds_ZL*>(GameObject_Get_Bounds_PA(self->Owner));
    float radius=foundation::Square_Root((bounds->Extent.X*bounds->Extent.X+bounds->Extent.Y*bounds->Extent.Y)+bounds->Extent.Z*bounds->Extent.Z);
    if(settings->Bones.Last!=settings->Bones.First) {
        auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(settings->Bones.Last-settings->Bones.First)-1);
        void* model=game::Get_Hierarchy_Model(self->Owner->Model); Matrix_ZL matrix;
        alHModel_Copy_Matrix_NF(model,settings->Bones.First[index],&matrix);
        position={matrix.Row[0][3],matrix.Row[1][3],matrix.Row[2][3]};
        Position_ZL axis{matrix.Row[0][0],matrix.Row[1][0],matrix.Row[2][0]},zero{0,0,0};
        struct Output { Position_ZL Point; std::uint8_t Storage[0x4c]; } output;
        facing=*static_cast<Position_ZL*>(Direction_To_Euler_BV(&output,&zero,&axis));
        auto* ownerType=static_cast<Spawn_Owner_Type_ZL*>(self->Owner->Type);
        if(index<ownerType->RadiusCount) radius=ownerType->Radii[index];
    }
    if(type->MemberCount<1) {
        auto* object=Create_Object_ZL(type,owner,&position,&facing); if(!object) return false;
        Mark_Spawn_ZL(object,self,settings);
        void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
        if(system) if(auto* group=static_cast<game::MovementCoordinatorClass*>(Create_Movement_Coordinator_UA(system))) if(Can_Move_Object_PU(system,object)) {
            Remove_Object_From_Coordinators_NM(system,object); group->Add_Object(reinterpret_cast<GameObjectClass*>(object),false);
            auto order=Spawn_Destination_ZL(position,facing.Z,radius); Set_Movement_Destination_ZL(group,&order);
        }
        return true;
    }
    Reference_List_ZL list; Construct_References_ZL(list);
    for(std::int32_t i=0;i<(type->MemberCount<type->MaximumMembers ? type->MemberCount : type->MaximumMembers);++i) {
        if(void* memberType=type->Members[i].Type) if(auto* object=Create_Object_ZL(memberType,owner,&position,&facing)) { Add_Reference_ZL(list,object); object->Flags2|=2; }
    }
    bool result=true;
    if(static_cast<Spawn_Type_ZL*>(type->Members[0].Type)->Group) {
        auto* object=static_cast<Object_ZL*>(Create_Team_From_List_ZL(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,&list,type,0,nullptr));
        if(!object) result=false;
        else Mark_Spawn_ZL(object,self,settings);
    }
    if(result) {
        auto order=Spawn_Destination_ZL(position,facing.Z,radius);
        Move_Object_List_ZL(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,&list,reinterpret_cast<float*>(&order.Position),&order,0,0);
    }
    Destroy_References_ZL(list); return result;
}
REIMPL_REPLACE(0x140594dc0,leaf::Spawn_Selected_Type_ZL);

bool Select_And_Spawn_Type_ZL(void* raw,void* input) {
    auto* self=static_cast<Owner_Behavior_ZL*>(raw); auto* settings=static_cast<Spawn_Settings_ZL*>(input);
    if(reinterpret_cast<Spawn_Object_ZL*>(self->Owner)->Enabled) {
        auto chosen=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(settings->Entries.Last-settings->Entries.First)-1);
        auto* other=static_cast<Object_ZL*>(Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
        std::int64_t next=chosen;
        for(std::uint32_t attempt=0;static_cast<std::uint64_t>(attempt)<static_cast<std::uint64_t>(settings->Entries.Last-settings->Entries.First);++attempt) {
            std::int32_t selected=0; std::int64_t index=0;
            if(chosen<static_cast<std::int32_t>(settings->Entries.Last-settings->Entries.First)) { selected=chosen; index=next; }
            auto* entry=settings->Entries.First+index;
            if((!other || !Flags_Mask_Test_Or_Call_810(other->Type,entry->Type)) && entry->Active<entry->Limit && entry->Remaining && Spawn_Selected_Type_ZL(self,settings,entry->Type,0)) {
                if(entry->Remaining>0) --entry->Remaining; ++entry->Active;
                if(static_cast<Spawn_Owner_Type_ZL*>(self->Owner->Type)->CycleOwner && Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
                    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Owner->Owner);
                    if(owner) do {
                        ++settings->Owner;
                        auto count=(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3;
                        if(settings->Owner>=static_cast<std::int32_t>(count)) settings->Owner=0;
                        if(Flag_Table_Is_Clear_For_Entry(owner,collision::Find_Owner_By_Index(::players::Primary_Field<void>(),settings->Owner))) break;
                    } while(true);
                }
                return true;
            }
            chosen=selected+1; next=index+1;
        }
    }
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
        auto* mode=game::Active_Game_Mode(); auto kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
        if(kind==2) if(auto* owner=static_cast<Spawn_Player_ZL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),settings->Owner))) if(owner->Count) Spawn_Selected_Type_ZL(self,settings,*owner->Types,1);
    }
    return false;
}
REIMPL_REPLACE(0x140594600,leaf::Select_And_Spawn_Type_ZL);
}

namespace {
struct Attack_Event_ZL {
    std::uint8_t Pad[0x24]; std::int32_t Player; std::uint8_t Pad28[8];
    std::uint8_t Targets[0x18]; std::uint32_t Target; std::int32_t Argument;
    std::uint8_t Flags[4]; std::uint32_t Ids[0x7f]; std::int32_t Count;
};
FIELD(Attack_Event_ZL,Player,0x24); FIELD(Attack_Event_ZL,Targets,0x30); FIELD(Attack_Event_ZL,Target,0x48); FIELD(Attack_Event_ZL,Argument,0x4c); FIELD(Attack_Event_ZL,Flags,0x50); FIELD(Attack_Event_ZL,Ids,0x54); FIELD(Attack_Event_ZL,Count,0x250); static_assert(sizeof(Attack_Event_ZL)==0x254);
// Ability fields in GameObjectClass (constructor and the 3a19/3a38 bodies).
struct Ability_Object_ZL {
    std::uint8_t Pad[0xf0]; void* Combat; std::uint8_t Padf8[8]; void* Special;
    std::uint8_t Pad108[8]; void* Team; std::uint8_t Pad118[0x60]; void* Barrage;
    std::uint8_t Pad180[0x1f8]; std::int8_t RechargeIndex; std::uint8_t Pad379[0x11]; std::int8_t LockIndex;
    std::uint8_t Pad38b[0x1c]; std::uint8_t CheckGarrison;
    std::uint8_t Pad3a8[0x58]; void* Interdict; std::uint8_t Pad408[0x18]; void* BarrageAbility;
    std::uint8_t Pad428[0xb8]; void* BoostAbility;
};
FIELD(Ability_Object_ZL,Combat,0xf0); FIELD(Ability_Object_ZL,Special,0x100); FIELD(Ability_Object_ZL,Team,0x110); FIELD(Ability_Object_ZL,Barrage,0x178); FIELD(Ability_Object_ZL,RechargeIndex,0x378); FIELD(Ability_Object_ZL,LockIndex,0x38a); FIELD(Ability_Object_ZL,CheckGarrison,0x3a7); FIELD(Ability_Object_ZL,Interdict,0x400); FIELD(Ability_Object_ZL,BarrageAbility,0x420); FIELD(Ability_Object_ZL,BoostAbility,0x4e0);
struct Byte28_ZL { std::uint8_t Pad[0x28]; std::uint8_t Active; }; FIELD(Byte28_ZL,Active,0x28);
struct Barrage_ZL { std::uint8_t Pad[8]; std::int32_t Target; std::uint8_t Active; }; FIELD(Barrage_ZL,Target,8); FIELD(Barrage_ZL,Active,0xc);
struct Barrage_Type_ZL { std::uint8_t Pad[0x1b8]; float Offset; }; FIELD(Barrage_Type_ZL,Offset,0x1b8);
struct Dynamic_Pointers_ZL { void* VTable; void** Data; std::int32_t Count; std::uint32_t Capacity; }; FIELD(Dynamic_Pointers_ZL,Data,8); FIELD(Dynamic_Pointers_ZL,Count,0x10); FIELD(Dynamic_Pointers_ZL,Capacity,0x14);
void Free_Dynamic_ZL(Dynamic_Pointers_ZL& vector) {
    if(!vector.Data) return;
    if(vector.Capacity&0x80000000) {
        // Game IAT: GetProcessHeap 1407fd208; HeapFree 1407fd210.
        auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Data);
    } else game_stl::Game_Delete(vector.Data,0);
}
std::int32_t Team_Count_ZL(void* team) { return collision::Interface_Member_Count(team); }
Object_ZL* Team_Member_ZL(void* team,std::int32_t index) { return static_cast<Object_ZL*>(collision::Interface_Member_At(team,index)); }
bool Garrison_Allows_ZL(Object_ZL* object) {
    auto* current=object->GarrisonIndex!=-1 ? object : object->Linked;
    return current && current->GarrisonIndex!=-1 && current->Garrison && static_cast<Garrison_ZL*>(current->Garrison)->State!=0;
}
bool Action_Blocked_ZL(Object_ZL* object,std::int32_t ability) {
    auto* view=reinterpret_cast<Ability_Object_ZL*>(object);
    if(view->Combat && ::leaf::Ratio_104_Below_Limit_Entry(view->Combat)) return true;
    if(view->Combat && ::leaf::Ratio_110_At_Most_Limit_Entry(view->Combat) && engine::ability::Flag2c(engine::ability::Records(),ability)) return true;
    return false;
}
bool Common_Ability_Blocked_ZL(Object_ZL* object,std::int32_t ability) {
    auto* view=reinterpret_cast<Ability_Object_ZL*>(object);
    if(view->CheckGarrison && !Garrison_Allows_ZL(object)) return true;
    if((view->Special && static_cast<Byte28_ZL*>(view->Special)->Active) || view->LockIndex!=-1) return true;
    if(view->RechargeIndex!=-1) if(void* recharge=Interface_ZL(object,0x46)) if(!leaf::Slot_Value_Nonpositive(recharge,ability) && leaf::Slot_Flag_Clear_Or_Value_Ordered(recharge,ability)) return true;
    if(object->TeamIndex!=-1) {
        void* team=Interface_ZL(object,0x16);
        for(std::int32_t i=0;i<Team_Count_ZL(team);++i) if(auto* member=Team_Member_ZL(team,i)) if(!leaf::Can_Perform_Object_Action_VN(member,ability,1,1)) return true;
    }
    if(object->LocomotorIndex!=-1) if(void* locomotor=Interface_ZL(object,1)) {
        // Locomotor slot 86, signature from call sites 1403a1b6b / 1403a3aaa: rcx only, AL result.
        if(Slot_ZL<bool(*)(void*)>(locomotor,86)(locomotor)) return true;
    }
    return false;
}
}
namespace leaf {
void Execute_Attack_Event_ZL(void* raw) {
    auto* event=static_cast<Attack_Event_ZL*>(raw);
    auto* mode=game::Active_Game_Mode();
    if(!mode || !event || event->Count<0 || event->Count>AttackEventClass::kMaxTargets) return;
    auto* registry=reinterpret_cast<Mode_ZL*>(mode)->Objects;
    if(!registry) return;
    auto* target=static_cast<Object_ZL*>(collision::Find_Object_By_Id(registry,event->Target));
    // A scheduled order can outlive its target. Discard it before walking
    // the selection, changing current orders or copying the target position.
    if(!target || (target->Flags&2)) return;
    void* system=mode->Get_Movement_Coordinator_System();
    auto* group=system ? static_cast<game::MovementCoordinatorClass*>(Create_Movement_Coordinator_UA(system)) : nullptr;
    if(event->Count==0) {
        auto* list=reimpl::original<Reference_List_ZL*(*)(void*,std::int32_t)>(0x1402ad080)(registry,event->Player);
        for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
            auto* object=node->Member ? reinterpret_cast<Object_ZL*>(static_cast<std::uint8_t*>(node->Member)-0x18) : nullptr;
            if(!object || (object->Flags&2)) continue;
            void* locomotor=Interface_ZL(object,1);
            // signature from call site 1403af881: rcx, AL result; rdx is vtable scratch.
            if(locomotor && Slot_ZL<std::uint8_t(*)(void*)>(locomotor,86)(locomotor)==1) continue;
            if(gameobject::Get_Locomotor_Byte_28D(reinterpret_cast<GameObjectClass*>(object))) {
                auto order=Default_Order_ZL(); order.Position=target->Position; order.Flags=4;
                Reference_List_ZL one; Construct_References_ZL(one); Add_Reference_ZL(one,object);
                Move_Object_List_ZL(registry,&one,reinterpret_cast<float*>(&target->Position),&order,1,0);
                Destroy_References_ZL(one);
            } else Attack_And_Coordinate_ZL(event,object,group,system);
        }
    } else for(std::int32_t i=0;i<event->Count;++i) {
        auto* object=static_cast<Object_ZL*>(collision::Find_Object_By_Id(registry,event->Ids[i]));
        if(!object || (object->Flags&2)) continue;
        if(!gameobject::Get_Locomotor_Byte_28D(reinterpret_cast<GameObjectClass*>(object))) Attack_And_Coordinate_ZL(event,object,group,system);
        else if(group) {
            if(Can_Move_Object_PU(system,object)) { Remove_Object_From_Coordinators_NM(system,object); group->Add_Object(reinterpret_cast<GameObjectClass*>(object),false); }
            if(object->TeamIndex!=-1) {
                void* team=Interface_ZL(object,0x16); auto count=Team_Count_ZL(team);
                for(std::int32_t j=0;j<count;++j) {
                    auto* member=Team_Member_ZL(team,j); if(!member) return;
                    if(Can_Move_Object_PU(system,member)) {
                        Remove_Object_From_Coordinators_NM(system,member);
                        // signature from call site 1403afc2c: rcx, rdx, r8d=0; r9 vtable scratch. Shared slot 3 takes bool.
                        group->Add_Object(reinterpret_cast<GameObjectClass*>(member),false);
                    }
                }
            }
        }
    }
    if(!group) return;
    if(static_cast<std::int32_t>(reinterpret_cast<Coordinator_ZL*>(group)->Objects.Last-reinterpret_cast<Coordinator_ZL*>(group)->Objects.First)==0) { Remove_Pointer_And_Delete_Entry(system,group); return; }
    void* entry=nullptr; if(target && event->Argument) entry=Find_Listed_Entry_By_Id(target,event->Argument);
    Order_ZL order=Default_Order_ZL(); order.Kind=3;
    order.Target=target ? (gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(target)) ? target->Linked : target) : nullptr;
    order.Auxiliary=reinterpret_cast<std::uint64_t>(entry);
    order.Options[1]=event->Flags[0];
    if(event->Flags[1]) order.Flags=1;
    Set_Movement_Destination_ZL(group,&order);
}
REIMPL_REPLACE(0x1403af790,leaf::Execute_Attack_Event_ZL);

void Activate_Barrage_ZL(void* raw,float* point) {
    auto* self=static_cast<Owner_Behavior_ZL*>(raw); auto* object=self->Owner;
    void* ability=Scan_Records_From_Index_Entry(object,5);
    if(!ability) { Log_Warn_Message_Popup("Object is trying to activate BarrageArea behavior but does not have Barrage unit ability!",0,0); return; }
    auto* data=static_cast<Barrage_ZL*>(reinterpret_cast<Ability_Object_ZL*>(object)->Barrage);
    if(!data || Is_Unit_Ability_Enabled_VU(object,5,0) || data->Active) return;
    float offset=static_cast<Barrage_Type_ZL*>(ability)->Offset;
    point[0]=offset+point[0]; point[1]=offset+point[1]; point[2]=offset+point[2];
    data=static_cast<Barrage_ZL*>(reinterpret_cast<Ability_Object_ZL*>(self->Owner)->Barrage); if(!data) return;
    Position_ZL facing{0,0,0};
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),"Dummy_Barrage_Target"); if(!type) return;
    std::int32_t owner;
    if(!Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>())) {
        Dynamic_Pointers_ZL players{engine::players::Player_Vector_Table(0x1408159c8),nullptr,0,0};
        Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),self->Owner->Owner,&players);
        if(players.Count<1 || !*players.Data) { Free_Dynamic_ZL(players); return; }
        owner=static_cast<Player_ZL*>(*players.Data)->Id; Free_Dynamic_ZL(players);
    } else {
        owner=leaf::Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>());
        if(!Relate_Related_Owner_Pair_Entry(self->Owner,static_cast<std::uint32_t>(owner),0)) {
            owner=Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());
            if(!Relate_Related_Owner_Pair_Entry(self->Owner,static_cast<std::uint32_t>(owner),0)) return;
            owner=Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());
        } else owner=leaf::Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>());
    }
    auto* spawned=reimpl::original<Create_Object_Fn_ZL>(0x14029f810)(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,type,owner,reinterpret_cast<Position_ZL*>(point),&facing,1,0);
    if(!spawned) return;
    data->Target=spawned->Id;
    Dynamic_Pointers_ZL objects{};
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    objects.Data=static_cast<void**>(game_stl::Game_New(0x50)); objects.Capacity=10; objects.Data[0]=self->Owner; objects.Count=1;
    AttackEventClass storage;
    Set_Command_Objects_CI(&storage,spawned->Id,0,1,0,&objects,0);
    Execute_Attack_Event_ZL(&storage);
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers); Free_Dynamic_ZL(objects);
    reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Count_Down();
}
REIMPL_REPLACE(0x1405920b0,leaf::Activate_Barrage_ZL);

bool Set_Barrage_Ability_ZL(void* raw,std::uint8_t active,const float* point) {
    auto* object=static_cast<Object_ZL*>(raw); auto* view=reinterpret_cast<Ability_Object_ZL*>(object);
    if(!engine::ability::Flag2a(engine::ability::Records(),5) && object->TeamIndex!=-1) {
        void* team=Interface_ZL(object,0x16); bool found=false;
        for(std::int32_t i=0;i<Team_Count_ZL(team);++i) if(auto* member=Team_Member_ZL(team,i)) if(Has_Unit_Ability_VO(member,5)) { found=true; break; }
        if(!found) return false;
    } else if(!view->BarrageAbility) return false;
    if((Action_Blocked_ZL(object,5) || Common_Ability_Blocked_ZL(object,5)) && active) return false;
    void* ability;
    if(!engine::ability::Flag2a(engine::ability::Records(),5) && object->TeamIndex!=-1) {
        if(!view->Team) return false;
        ability=Scan_Records_From_Index_Entry(Get_First_Node_Link(view->Team),5);
    } else ability=view->BarrageAbility;
    if(!ability) return false;
    void* behavior=Interface_ZL(object,0x1d); if(!behavior || !view->Barrage) return false;
    if(!active) {
        if(Is_Unit_Ability_Enabled_VU(object,5,0) && view->RechargeIndex!=-1) {
            void* recharge=Interface_ZL(object,0x46); if(!recharge) return true;
            if(!Slot_Flag_Clear_Or_Value_Ordered(recharge,5)) Refresh_Recharge_Preserving_Fraction_VX(recharge,5);
        }
        reimpl::original<void(*)(void*)>(0x140592420)(behavior);
    } else if(!static_cast<Barrage_ZL*>(view->Barrage)->Active) {
        auto* mode=game::Active_Game_Mode(); if(mode && GameModeClass_Grid_Point_OJ(mode,object->Owner,point,1)) return false;
        if(tiny::Dword_Field_Equals<0x3c,0>(behavior)) return false;
        Position_ZL copy{point[0],point[1],point[2]}; Activate_Barrage_ZL(behavior,reinterpret_cast<float*>(&copy)); return true;
    }
    return true;
}
REIMPL_REPLACE(0x1403a1930,leaf::Set_Barrage_Ability_ZL);
}

namespace {
struct Coordinator_System_ZL { std::uint8_t Pad[8]; game_stl::Vector<void*> Groups; }; FIELD(Coordinator_System_ZL,Groups,8);
struct Grid_Type_ZL { std::uint8_t Pad[0xdfc]; float Offset; }; FIELD(Grid_Type_ZL,Offset,0xdfc);
struct Grid_Cell_ZL { std::uint8_t Storage[0x1c]; }; static_assert(sizeof(Grid_Cell_ZL)==0x1c);
struct Movement_Data_ZL { std::uint8_t Pad[0xec]; float Value; }; FIELD(Movement_Data_ZL,Value,0xec);
struct Transform_Type_ZL { std::uint8_t Pad[0x74]; std::uint8_t Transformable; std::uint8_t Pad75[0x1fe3]; game_stl::String Enabled,Disabled; };
FIELD(Transform_Type_ZL,Transformable,0x74); FIELD(Transform_Type_ZL,Enabled,0x2058); FIELD(Transform_Type_ZL,Disabled,0x2078);
struct Boost_Type_ZL { std::uint8_t Pad[0x20]; float Range; std::uint32_t Unknown24; float Recharge; }; FIELD(Boost_Type_ZL,Range,0x20); FIELD(Boost_Type_ZL,Recharge,0x28);
}
namespace leaf {
void Cancel_Movement_For_Objects_ZL(void* system,void* input) {
    auto* objects=static_cast<game_stl::Vector<Object_ZL*>*>(input);
    game_stl::Vector<std::uint64_t> selected{nullptr,nullptr,nullptr};
    bool space=game::Active_Game_Mode()->Get_Sub_Mode_Type()==game::SubGameModeType::Space;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(objects->Last-objects->First);++i) {
        auto* object=objects->First[i]; auto* linked=object->Linked;
        if(space) {
            if(void* locomotor=Interface_ZL(object,1)) {
                // signature from call site 1404262c4: rcx only, AL result; rdx vtable scratch, slot 66.
                if(Slot_ZL<bool(*)(void*)>(locomotor,66)(locomotor)) continue;
            }
        } else if(gameobject::Get_Locomotor_Byte_28D(reinterpret_cast<GameObjectClass*>(object))) {
            float x=object->Position.X,y=object->Position.Y,offset=static_cast<Grid_Type_ZL*>(object->Type)->Offset;
            if(offset!=0) { x=x+offset; y=y+offset; }
            float gridY=(y+engine::modes::Terrain_Grid().Offset_Y)/ engine::modes::Terrain_Grid().Cell_Height;
            float gridX=(x+engine::modes::Terrain_Grid().Offset_X)/ engine::modes::Terrain_Grid().Cell_Width;
            // cvttss2si keeps the original indefinite result on out-of-range / NaN.
            auto index=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(gridY)))* *reinterpret_cast<std::uint32_t*>(&engine::modes::Terrain_Grid())+static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(gridX)));
            auto* cell=reinterpret_cast<Grid_Cell_ZL*>(engine::modes::Terrain_Grid().Cells)+static_cast<std::int32_t>(index);
            std::uint32_t result[2]; result[0]=0;
            if(!Match_Faction_Mask_UB(cell,result,object)) continue;
        }
        if(space && linked) continue;
        auto* groups=static_cast<Coordinator_System_ZL*>(system);
        for(std::uint32_t j=0;static_cast<std::uint64_t>(j)<static_cast<std::uint64_t>(groups->Groups.Last-groups->Groups.First);++j) {
            void* group=groups->Groups.First[j];
            // signature from call site 14042639e: rcx group, rdx object; ignored result, slot 4.
            Slot_ZL<void(*)(void*,void*)>(group,4)(group,object);
        }
        if(space && static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1)))) {
            auto pointer=reinterpret_cast<std::uint64_t>(object);
            if(selected.Last==selected.End) Insert_Qword_Vector_TB(&selected,selected.Last,&pointer); else *selected.Last++=pointer;
            auto order=Default_Order_ZL(); order.Position=object->Position; order.Options[4]=0; order.Options[7]=0;
            Reference_List_ZL list; Construct_References_ZL(list); Add_Reference_ZL(list,object);
            Move_Object_List_ZL(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,&list,reinterpret_cast<float*>(&object->Position),&order,1,0);
            Destroy_References_ZL(list);
        } else {
            void* locomotor=Interface_ZL(object,1); auto* data=static_cast<Movement_Data_ZL*>(object->LocomotorData);
            if(locomotor && data && (data->Value>0.0f || collision::Collision_Last_Ticket(data))) {
                // Signatures from 1404265a5 / 1404265b3: rcx -> EAX; then rcx, edx=EAX; r8 vtable scratch.
                auto state=Slot_ZL<std::uint32_t(*)(void*)>(locomotor,49)(locomotor);
                Slot_ZL<void(*)(void*,std::uint32_t)>(locomotor,39)(locomotor,state);
            }
            if(Is_Type_Or_First_Team_Member_MC(object)==1) Ensure_Movement_Coordinator_UQ(object);
        }
    }
    // Notify_Affected_Groups_TJ forwards r8/r9; rule 9 permits zero for volatile leftovers.
    Notify_Affected_Groups_TJ(system,&selected,0,0);
    if(selected.First) game_stl::Free_Storage(&selected);
}
REIMPL_REPLACE(0x1404261f0,leaf::Cancel_Movement_For_Objects_ZL);

void Change_Locomotor_State_ZL(void* raw,void* system,std::uint8_t active) {
    auto* object=static_cast<Object_ZL*>(raw); auto* type=static_cast<Transform_Type_ZL*>(object->Type);
    if(!type->Transformable) return;
    void* locomotor=Interface_ZL(object,1);
    // signature from call site 1403a9966: rcx only, AL consumed; rdx is vtable scratch, slot 96.
    if(Slot_ZL<std::uint8_t(*)(void*)>(locomotor,96)(locomotor)==active) return;
    const char* name=(active ? type->Enabled : type->Disabled).c_str(); if(!name) return;
    if(!active) {
        auto order=Default_Order_ZL(); order.Position=object->Position;
        if(void* old=Find_Group_For_Object_BX(system,object)) std::memcpy(&order,&static_cast<Coordinator_ZL*>(old)->Order,0x64);
        Remove_Object_From_Coordinators_NM(system,object);
        if(auto* group=static_cast<game::MovementCoordinatorClass*>(Create_Movement_Coordinator_UA(system))) {
            group->Add_Object(reinterpret_cast<GameObjectClass*>(object),false); Set_Movement_Destination_ZL(group,&order);
        }
    }
    game_stl::String text; game_stl::Construct_Empty(&text); Assign_String_TA(&text,name,std::strlen(name));
    void* behavior=Create_Named_Behavior_NL(&text); game_stl::Tidy(&text);
    if(!behavior) return;
    Remove_Object_Attachment_TC(object,locomotor); Attach_Behavior_PU(object,behavior,0);
    Set_Engine_Moving_Audio_BU(object,0); Set_Engine_Idle_Audio_XJ(object,0);
    for(auto id:{9,10,0x2f}) if(void* current=Interface_ZL(object,id)) {
        // Signature from 1403a9d55/74/93 and 1403a9dbe/dd/dfc: rcx only; rdx vtable scratch.
        // Slots 23 (enable) / 24 (disable), result unused.
        if(active) Slot_ZL<void(*)(void*)>(current,23)(current); else Slot_ZL<void(*)(void*)>(current,24)(current);
    }
    if(active) Dispatch_Optional_Signal_UB(statics::Signal_Generator(),Signal_ZL(object),0x29,0);
}
REIMPL_REPLACE(0x1403a9910,leaf::Change_Locomotor_State_ZL);

bool Boost_Move_To_Point_ZL(void* raw,std::uintptr_t unused,const float* point) {
    (void)unused;
    auto* object=static_cast<Object_ZL*>(raw); auto* view=reinterpret_cast<Ability_Object_ZL*>(object);
    if(Action_Blocked_ZL(object,0x11) || Common_Ability_Blocked_ZL(object,0x11)) return false;
    if(!engine::ability::Flag2a(engine::ability::Records(),0x11) && object->TeamIndex!=-1) {
        void* team=Interface_ZL(object,0x16); bool found=false;
        for(std::int32_t i=0;i<Team_Count_ZL(team);++i) if(auto* member=Team_Member_ZL(team,i)) if(Has_Unit_Ability_VO(member,0x11)) { found=true; break; }
        if(!found) return false;
    } else if(!view->BoostAbility) return false;
    float dy=point[1]-object->Position.Y,dx=point[0]-object->Position.X,dz=0.0f-0.0f;
    foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
    float range=static_cast<Boost_Type_ZL*>(view->BoostAbility)->Range;
    if(!(range<0.0f) && !std::isnan(range)) {
        float distance=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
        // comiss/ja lets an unordered distance pass.
        if(distance>static_cast<Boost_Type_ZL*>(view->BoostAbility)->Range) return false;
    }
    if(object->LocomotorIndex!=-1 && static_cast<Transform_Type_ZL*>(object->Type)->Transformable==1) {
        void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System(); if(system) Change_Locomotor_State_ZL(object,system,0);
    }
    auto order=Default_Order_ZL(); order.Position={point[0],point[1],point[2]}; order.Flags=4;
    Reference_List_ZL list; Construct_References_ZL(list); Add_Reference_ZL(list,object);
    Move_Object_List_ZL(reinterpret_cast<Mode_ZL*>(game::Active_Game_Mode())->Objects,&list,point,&order,1,0);
    void* ability;
    if(!engine::ability::Flag2a(engine::ability::Records(),0x11) && object->TeamIndex!=-1) ability=view->Team ? Scan_Records_From_Index_Entry(Get_First_Node_Link(view->Team),0x11) : nullptr;
    else ability=view->BoostAbility;
    float recharge=static_cast<Boost_Type_ZL*>(ability)->Recharge;
    if(view->RechargeIndex!=-1) if(void* timer=Interface_ZL(object,0x46)) {
        if(recharge==0.0f) Arm_Modified_Recharge_VV(timer,0x11);
        else reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(timer,0x11);
    }
    Destroy_References_ZL(list); return true;
}
REIMPL_REPLACE(0x1403a38d0,leaf::Boost_Move_To_Point_ZL);
}

namespace {
// GameObjectClass Interdict fields, from 1403a22b3 and 1403a25cb.
struct Interdict_Object_ZL { std::uint8_t Pad[0x200]; void* Effect; std::uint8_t Pad208[0x1c2]; std::uint8_t Disabled; };
FIELD(Interdict_Object_ZL,Effect,0x200); FIELD(Interdict_Object_ZL,Disabled,0x3ca);
struct Effect_Handle_ZL { std::uint8_t Pad[0x10]; void* Entry; }; FIELD(Effect_Handle_ZL,Entry,0x10);
struct Interdict_Type_ZL { std::uint8_t Pad[0x10c]; std::uint8_t StopsMovement; }; FIELD(Interdict_Type_ZL,StopsMovement,0x10c);
struct Named_Type_ZL { std::uint8_t Pad[0x120]; game_stl::String Name; }; FIELD(Named_Type_ZL,Name,0x120);
struct Effect_Key_ZL { std::uint32_t Id,Padding; void* Type; std::uint64_t Name; std::int32_t Ability; std::uint32_t Padding1c; };
FIELD(Effect_Key_ZL,Id,0); FIELD(Effect_Key_ZL,Type,8); FIELD(Effect_Key_ZL,Name,0x10); FIELD(Effect_Key_ZL,Ability,0x18); static_assert(sizeof(Effect_Key_ZL)==0x20);
struct Effect_Node_ZL { Effect_Node_ZL* Next; Effect_Node_ZL* Previous; std::uint8_t Active; std::uint8_t Pad11[3]; std::int32_t Time; std::uint32_t Name,Pad1c; Effect_Key_ZL Key; };
FIELD(Effect_Node_ZL,Next,0); FIELD(Effect_Node_ZL,Previous,8); FIELD(Effect_Node_ZL,Active,0x10); FIELD(Effect_Node_ZL,Time,0x14); FIELD(Effect_Node_ZL,Name,0x18); FIELD(Effect_Node_ZL,Key,0x20); static_assert(sizeof(Effect_Node_ZL)==0x40);
struct Effect_List_ZL { Effect_Node_ZL* Head; std::uint64_t Size; };
struct Player_Effects_ZL { std::uint8_t Pad[0x180]; Effect_List_ZL Effects; }; FIELD(Player_Effects_ZL,Effects,0x180);
struct Mode_Effects_ZL { std::uint8_t Pad[0x30]; void* Session; }; FIELD(Mode_Effects_ZL,Session,0x30);
}
namespace leaf {
bool Set_Interdict_Ability_ZL(void* raw,std::uint8_t active,std::int32_t player) {
    auto* object=static_cast<Object_ZL*>(raw); auto* view=reinterpret_cast<Ability_Object_ZL*>(object);
    Dynamic_Pointers_ZL players{engine::players::Player_Vector_Table(0x1408159c8),nullptr,0,0};
    Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),player==-1 ? object->Owner : player,&players);
    auto finish=[&](bool result) { players.VTable=engine::players::Player_Vector_Table(0x1408159c8); Free_Dynamic_ZL(players); return result; };
    if(reinterpret_cast<Interdict_Object_ZL*>(object)->Disabled) return finish(false);
    if(!engine::ability::Flag2a(engine::ability::Records(),3) && object->TeamIndex!=-1) {
        void* team=Interface_ZL(object,0x16); bool found=false;
        for(std::int32_t i=0;i<Team_Count_ZL(team);++i) if(auto* member=Team_Member_ZL(team,i)) if(Has_Unit_Ability_VO(member,3)) { found=true; break; }
        if(!found) return finish(false);
    } else if(!view->Interdict) return finish(false);
    bool allowed=Can_Perform_Object_Action_VN(object,3,1,1);
    if(active) {
        if(!allowed) return finish(false);
        game_stl::Vector<std::uint64_t> objects{nullptr,nullptr,nullptr}; auto pointer=reinterpret_cast<std::uint64_t>(object);
        Insert_Qword_Vector_TB(&objects,nullptr,&pointer);
        void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
        if(system) Cancel_Movement_For_Objects_ZL(system,&objects);
        if(objects.First) game_stl::Free_Storage(&objects);
        if(!system) return finish(false);
    }
    bool refresh=!active;
    if(static_cast<Interdict_Type_ZL*>(view->Interdict)->StopsMovement) {
        if(active || Is_Unit_Ability_Enabled_VU(object,3,1)) {
            // Cross callee 1403a8e50 reads rcx and dl only; no meaningful return is consumed.
            reimpl::original<void(*)(void*,std::uint8_t)>(0x1403a8e50)(object,active);
        } else refresh=true;
    }
    if(active && !refresh) ::leaf::Refresh_Object_Ability_WI(object,3,active);
    else if(view->RechargeIndex!=-1) {
        void* timer=Interface_ZL(object,0x46); if(!timer) return finish(true);
        if(!Slot_Flag_Clear_Or_Value_Ordered(timer,3)) Refresh_Recharge_Preserving_Fraction_VX(timer,3);
    }
    if(object->Model) Set_Visibility_State_VS(object->Model,3,active);
    if(players.Count<1) return finish(true);
    bool enabled=Is_Unit_Ability_Enabled_VU(object,3,1);
    if(!active && enabled) {
        auto* handle=static_cast<Effect_Handle_ZL*>(reinterpret_cast<Interdict_Object_ZL*>(object)->Effect);
        if(handle && handle->Entry) Remove_Radar_Entry_OE(engine::graphics::Radar_Field<void,0x0>(),handle->Entry);
    } else if(active && !enabled) {
        game_stl::String name; game_stl::Construct_Empty(&name); Assign_String_TA(&name,"Interdict_Activated",19);
        Register_Named_Object_Effect_BT(engine::graphics::Radar_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name),object); game_stl::Tidy(&name);
    }
    auto* mode=game::Active_Game_Mode();
    if(!mode || !mode->Is_Tactical() || mode->Get_Sub_Mode_Type()!=game::SubGameModeType::Space) return finish(false);
    game_stl::String abilityName;
    reimpl::original<void*(*)(void*,game_stl::String*,std::uint32_t)>(0x14043ec10)(engine::ability::Table_As<void>(),&abilityName,3);
    auto hash=crc32_bytes_Entry(abilityName.c_str(),static_cast<std::uint32_t>(abilityName.Size),0);
    Effect_Key_ZL key; Key_Init_From_Source(&key,object,hash,3);
    bool result=true;
    if(active) {
        void* session=reinterpret_cast<Mode_Effects_ZL*>(mode)->Session;
        // signature from call site 1403a2683: rcx only, AL result, slot 6.
        if(!session || !Slot_ZL<bool(*)(void*)>(session,6)(session)) result=false;
        else for(std::int32_t i=0;i<players.Count;++i) {
            // GameModeClass slot 68, signature from call site 1403a26b2: rcx mode, edx player id -> pointer.
            auto* record=static_cast<Player_Effects_ZL*>(mode->Get_Player_Record(static_cast<Player_ZL*>(players.Data[i])->Id));
            if(!record) continue;
            game_stl::String name; leaf::Copy_String_Construct(&name,&static_cast<Named_Type_ZL*>(object->Type)->Name);
            auto time=Scale_Round_Plus_Base_Entry(&record->Effects,(-0x1p+0f));
            Effect_Key_ZL copy; Copy_Object_Key_Record_Entry(&copy,&key);
            const char* text=name.c_str(); auto nameHash=text ? crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0) : 0;
            auto* head=record->Effects.Head;
            if(record->Effects.Size==0x3ffffffffffffffULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<char>(0x1408182b0));
            auto* node=reimpl::original<Effect_Node_ZL*(*)(std::uint64_t)>(0x140769c58)(0x40);
            node->Active=1; node->Time=time; node->Name=nameHash; Copy_Object_Key_Record_Entry(&node->Key,&copy);
            ++record->Effects.Size; node->Previous=head->Previous; node->Next=head; head->Previous=node; node->Previous->Next=node;
            Clear_Object_Key_Record(&copy); game_stl::Tidy(&name);
        }
    } else for(std::int32_t i=0;i<players.Count;++i) {
        // GameModeClass slot 68, same call-site signature at 1403a2832.
        auto* record=static_cast<Player_Effects_ZL*>(mode->Get_Player_Record(static_cast<Player_ZL*>(players.Data[i])->Id));
        if(!record) continue;
        for(auto* node=record->Effects.Head->Next;node!=record->Effects.Head;) {
            bool equal=leaf_h::Record_Key_Equal(reinterpret_cast<const leaf_h::RecordKey*>(&node->Key),reinterpret_cast<const leaf_h::RecordKey*>(&key));
            auto* next=node->Next;
            if(equal) { node->Previous->Next=next; next->Previous=node->Previous; --record->Effects.Size; Clear_Object_Key_Record(&node->Key); game_stl::Game_Delete(node,0x40); }
            node=next;
        }
    }
    Clear_Object_Key_Record(&key); game_stl::Tidy(&abilityName); return finish(result);
}
REIMPL_REPLACE(0x1403a2240,leaf::Set_Interdict_Ability_ZL);
}
