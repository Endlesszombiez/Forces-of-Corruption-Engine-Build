#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/production/construction_record.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_as/leaf_api_as.hpp"
#include "game/behaviors/simple_h/shield_behavior.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/tooltip.hpp"
#include "game/config/game_constants.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
// Original names unknown except the RTTI classes noted below. Fields are
// established by the assigned routines' loads/stores.
struct Vec3_ZH { float X, Y, Z; };
static_assert(sizeof(Vec3_ZH)==12);
struct Ability_ZH { std::uint8_t Pad00[0x88]; std::int32_t Id; };
static_assert(offsetof(Ability_ZH,Id)==0x88);
struct Type_ZH {
    std::uint8_t Pad00[0x45]; std::uint8_t Can_Damage_Shield;
    std::uint8_t Pad46[0xa5-0x46]; std::uint8_t Shield_Requires_Movement;
    std::uint8_t PadA6[0x1290-0xa6]; void* Shield_Down_Sound;
    std::uint8_t Pad1298[8]; void* Shield_Up_Sound;
    std::uint8_t Pad12A8[0x1a98-0x12a8]; void** Abilities_First; void** Abilities_Last;
    std::uint8_t Pad1AA8[0x23c0-0x1aa8]; game_stl::String Shield_Bone;
    std::uint8_t Pad23E0[12]; float Death_Damage;
};
#define ZH_OFFSET(T,F,O) static_assert(offsetof(T,F)==O)
ZH_OFFSET(Type_ZH,Can_Damage_Shield,0x45); ZH_OFFSET(Type_ZH,Shield_Requires_Movement,0xa5);
ZH_OFFSET(Type_ZH,Shield_Down_Sound,0x1290); ZH_OFFSET(Type_ZH,Shield_Up_Sound,0x12a0);
ZH_OFFSET(Type_ZH,Abilities_First,0x1a98); ZH_OFFSET(Type_ZH,Abilities_Last,0x1aa0);
ZH_OFFSET(Type_ZH,Shield_Bone,0x23c0); ZH_OFFSET(Type_ZH,Death_Damage,0x23ec);
struct Combat_ZH { std::uint8_t Pad00[0xfc]; float Shield; std::uint32_t Pad100; std::int32_t Disabled_Frame; std::int32_t Shield_Frame; };
ZH_OFFSET(Combat_ZH,Shield,0xfc); ZH_OFFSET(Combat_ZH,Shield_Frame,0x108);
struct Locomotor_ZH { std::uint8_t Pad00[0x1f0]; void* Coordinator; };
ZH_OFFSET(Locomotor_ZH,Coordinator,0x1f0);
struct Special_ZH { std::uint8_t Pad00[8]; std::uint8_t Ability_Mode[0x20]; std::uint8_t Blocked; };
ZH_OFFSET(Special_ZH,Ability_Mode,8); ZH_OFFSET(Special_ZH,Blocked,0x28);
struct Count_ZH { std::uint8_t Pad00[8]; std::int32_t Count; };
ZH_OFFSET(Count_ZH,Count,8);
// GameObjectClass: interface table and ability records confirmed by 0x14038a350.
struct Object_ZH {
    void** Vtable; std::uint8_t Pad08[0x38-8]; std::uint8_t Signal[0x18];
    std::int32_t Id; std::uint32_t Pad54; std::int32_t Owner; float Health;
    std::uint8_t Pad60[0x18]; Vec3_ZH Position;
    std::uint8_t Pad84[0xa8-0x84]; Locomotor_ZH* Locomotor;
    std::uint8_t PadB0[0xf0-0xb0]; Combat_ZH* Combat;
    void* Flagship; Special_ZH* Special; void* AI; void* Team;
    std::uint8_t Pad118[0x210-0x118]; Count_ZH* Garrison;
    std::uint8_t Pad218[0x278-0x218]; void** Behaviors;
    std::uint64_t Pad280; std::int8_t Behavior_Count; std::uint8_t Pad289[15];
    Type_ZH* Type; void* Model; void* Pad2A8; Object_ZH* Link; void* Mode;
    std::uint8_t Pad2C0[0x20]; Object_ZH* Death_Link;
    std::uint8_t Pad2E8[0x330-0x2e8]; std::int8_t Interfaces[0x6c];
    std::uint32_t Pad39C; std::uint8_t Flags; std::uint8_t Pad3A1[6]; std::uint8_t Dead;
    std::int32_t Order_Locks; std::uint8_t Pad3AC[0x3d0-0x3ac];
    struct Slot { Ability_ZH* Ability; std::uint8_t Flags; std::uint8_t Padding[7]; } Slots[77];
};
ZH_OFFSET(Object_ZH,Signal,0x38); ZH_OFFSET(Object_ZH,Id,0x50); ZH_OFFSET(Object_ZH,Owner,0x58);
ZH_OFFSET(Object_ZH,Health,0x5c); ZH_OFFSET(Object_ZH,Position,0x78); ZH_OFFSET(Object_ZH,Locomotor,0xa8);
ZH_OFFSET(Object_ZH,Combat,0xf0); ZH_OFFSET(Object_ZH,Special,0x100); ZH_OFFSET(Object_ZH,Team,0x110);
ZH_OFFSET(Object_ZH,Garrison,0x210); ZH_OFFSET(Object_ZH,Behaviors,0x278); ZH_OFFSET(Object_ZH,Behavior_Count,0x288);
ZH_OFFSET(Object_ZH,Type,0x298); ZH_OFFSET(Object_ZH,Model,0x2a0); ZH_OFFSET(Object_ZH,Link,0x2b0);
ZH_OFFSET(Object_ZH,Mode,0x2b8); ZH_OFFSET(Object_ZH,Death_Link,0x2e0); ZH_OFFSET(Object_ZH,Interfaces,0x330);
ZH_OFFSET(Object_ZH,Flags,0x3a0); ZH_OFFSET(Object_ZH,Dead,0x3a7); ZH_OFFSET(Object_ZH,Order_Locks,0x3a8);
ZH_OFFSET(Object_ZH,Slots,0x3d0); ZH_OFFSET(Object_ZH,Flagship,0xf8);
struct Shield_Behavior_ZH { std::uint8_t Pad00[0x40]; std::int32_t State; };
ZH_OFFSET(Shield_Behavior_ZH,State,0x40);
struct Bone_ZH { std::uint8_t Pad00[0x30]; std::uint8_t Flags; };
ZH_OFFSET(Bone_ZH,Flags,0x30);
struct Formation_ZH {
    std::uint8_t Pad00[0x10]; game_stl::Vector<Object_ZH*> Objects;
    std::uint8_t Pad28[0x1d0-0x28]; std::int32_t State;
    std::uint8_t Pad1D4[0x220-0x1d4]; void* Manager;
    std::int32_t Movement; std::uint8_t Pad22C[0x288-0x22c]; std::int32_t Id;
};
ZH_OFFSET(Formation_ZH,Objects,0x10); ZH_OFFSET(Formation_ZH,State,0x1d0);
ZH_OFFSET(Formation_ZH,Manager,0x220); ZH_OFFSET(Formation_ZH,Movement,0x228); ZH_OFFSET(Formation_ZH,Id,0x288);
struct Ability_Context_ZH { void* A; void* B; std::uint8_t Flags[3]; std::uint8_t Pad13[5]; };
static_assert(sizeof(Ability_Context_ZH)==0x18);
ZH_OFFSET(Ability_Context_ZH,B,8); ZH_OFFSET(Ability_Context_ZH,Flags,0x10);
struct Ability_Owner_ZH { std::uint8_t Pad00[0x10]; void* Object; Type_ZH* Type; std::uint8_t Disabled; };
ZH_OFFSET(Ability_Owner_ZH,Object,0x10); ZH_OFFSET(Ability_Owner_ZH,Type,0x18); ZH_OFFSET(Ability_Owner_ZH,Disabled,0x20);
struct Ability_Id_ZH { void** Vtable; std::uint8_t Pad08[0x30]; std::int32_t Id; };
ZH_OFFSET(Ability_Id_ZH,Id,0x38);
template<class Fn> Fn Slot_ZH(void* object,std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
// GameObjectClass/IRootClass slot 2, implementation 0x140395ac0.
void* Interface_ZH(void* object,std::int32_t id) { return Slot_ZH<void*(*)(void*,std::int32_t)>(object,2)(object,id); }
float Min_ZH(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max_ZH(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
void Light_Damage_ZH(void* object) {
    gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(object),1);
    gameobject::Set_Light_Effect_Chunk1(reinterpret_cast<GameObjectClass*>(object),engine::config::Game_Constants_Field<const std::int32_t,0x1568>());
    gameobject::Set_Light_Effect_Float_24(reinterpret_cast<GameObjectClass*>(object),*engine::config::Game_Constants_Field<float,0x1574>());
    leaf::Ensure_Holder_And_Set_Ratio_Entry(object);
}
}
namespace leaf {
void Set_Shield_Amount_ZH(void* self,void* object,float amount) {
    auto* o=static_cast<Object_ZH*>(object); if(!o)return;
    float maximum=o->Type?Modified_Player_Value_RH(o->Type,o):0.0f;
    float value=0.0f>amount?0.0f:Min_ZH(maximum,amount);
    auto* combat=o->Combat; if(!combat)return;
    std::int32_t state=1;
    if(0.0f>=value) {
        if(!Ratio_108_Below_Limit(combat)) {
            combat->Shield_Frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
            if(Is_Unit_Ability_Enabled_VU(o,1,1)) { Vec3_ZH zero{}; Perform_Ability_ZH(o,1,0,&zero,-1,0x3fffff); }
        }
        if(0.0f>=value)state=2;
    }
    if(state==1) {
        if(Ratio_108_Below_Limit(combat))state=2; else combat->Shield_Frame=-1;
    }
    auto* shield=static_cast<Shield_Behavior_ZH*>(self);
    const auto previous=shield->State; combat->Shield=value; shield->State=state;
    if(o->Id==*engine::ui::Tooltip_Field<std::int32_t>())o->Flags|=1;
    if(previous==state)return;
    behaviors::Refresh_Shield_Record(self,reinterpret_cast<GameObjectClass*>(o));
    auto* type=o->Type; void* sound=state==1?type->Shield_Up_Sound:type->Shield_Down_Sound;
    if(sound) { Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,o,0.0f,0); type=o->Type; }
    if(type->Shield_Bone.Size && o->Model) {
        void* model=game::Get_Hierarchy_Model(o->Model);
        if(model) {
            const auto index=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,o->Type->Shield_Bone.c_str()));
            if(index>=0) { auto* bone=static_cast<Bone_ZH*>(Pair16_Value_At(model,index)); if(bone) { if(state==1)bone->Flags&=0xfe; else bone->Flags|=1; } }
        }
    }
}
REIMPL_REPLACE(0x140549810,leaf::Set_Shield_Amount_ZH);
float Apply_Shield_Damage_ZH(void* self,void* object,std::uint32_t /*kind*/,float damage,void* attacker) {
    auto* o=static_cast<Object_ZH*>(object); if(!o)return 0.0f;
    if(o->Type->Shield_Requires_Movement && Byte_D1_Of_Ptr_298_Or_Zero(o) && !GameObject_Can_Move_OT(o))return 0.0f;
    auto* combat=o->Combat; if(!combat)return 0.0f;
    auto* source=static_cast<Object_ZH*>(attacker);
    if(source && source->Interfaces[0xa]!=-1 && (!source->Type || !source->Type->Can_Damage_Shield))return 0.0f;
    if(Ratio_100_Below_Limit(combat)) {
        Light_Damage_ZH(o);
        if(Is_Unit_Ability_Enabled_VU(o,1,1)) { Vec3_ZH zero{}; Perform_Ability_ZH(o,1,0,&zero,-1,0x3fffff); }
        return 0.0f;
    }
    if(Ratio_108_Below_Limit(combat)) {
        if(damage>0.0f) {
            const auto delta=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())* *engine::config::Game_Constants_Field<float,0x11838>()));
            if(delta>0) { auto frame=static_cast<std::int32_t>(static_cast<std::uint32_t>(combat->Shield_Frame)+static_cast<std::uint32_t>(delta)); const auto limit=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(); combat->Shield_Frame=frame<0?0:(frame>limit?limit:frame); }
        }
        return 0.0f;
    }
    const float old=combat->Shield; const float residual=old-damage;
    const float value=0.0f>residual?0.0f:Min_ZH(old,residual);
    const float consumed=old-value;
    Set_Shield_Amount_ZH(self,o,value);
    if(consumed>0.0f)Light_Damage_ZH(o);
    return consumed;
}
REIMPL_REPLACE(0x140549ac0,leaf::Apply_Shield_Damage_ZH);
std::uint32_t Execute_Ability_By_Id_ZH(void* self,std::int32_t id,void* target,std::uint8_t flag,void* value) {
    auto* owner=static_cast<Ability_Owner_ZH*>(self); if(!id)return 0;
    void* ability=nullptr;
    for(auto** p=owner->Type->Abilities_First;p!=owner->Type->Abilities_Last;++p)if(*p && static_cast<Ability_Id_ZH*>(*p)->Id==id){ability=*p;break;}
    if(!ability || !(Check_Mode_Filter_PN(self,ability,nullptr)&0xff) || static_cast<std::uint32_t>(Query_Event_State_UB(self,ability))!=1)return 0;
    Ability_Context_ZH context;
    reimpl::original<Ability_Context_ZH*(*)(Ability_Context_ZH*)>(0x14048c760)(&context);
    context.B=value; context.Flags[1]=flag;
    std::uint8_t result=0;
    if(owner->Object && owner->Type && owner->Disabled!=1) {
        std::uint8_t enabled=0;
        result=static_cast<std::uint8_t>(Execute_Special_Ability_NY(ability,owner->Object,target,&context,&enabled));
        if(enabled==1) {
            // signature from call site 0x14037b9a3: RCX only, XMM0 consumed.
            float recharge=Slot_ZH<float(*)(void*)>(ability,12)(ability);
            reimpl::original<void(*)(void*,void*,float,std::uint8_t)>(0x14048eb10)(owner->Object,nullptr,recharge,1);
            reimpl::original<void(*)(void*)>(0x14048cf20)(owner->Object);
        }
    }
    reimpl::original<void(*)(Ability_Context_ZH*)>(0x14048c8b0)(&context);
    return result;
}
REIMPL_REPLACE(0x14037b8a0,leaf::Execute_Ability_By_Id_ZH);
void Add_Formation_Object_ZH(void* self,void* object,std::uint8_t stop) {
    auto* o=static_cast<Object_ZH*>(object); if(!o)return;
    // signature from call site 0x14040e11d: RCX object, EDX=1; R8B is an entry parameter.
    if(!Slot_ZH<void*(*)(void*,std::uint32_t,std::uint8_t)>(o,2)(o,1,stop))return;
    auto* f=static_cast<Formation_ZH*>(self);
    for(auto** p=f->Objects.First;p!=f->Objects.Last;++p)if(*p==o)return;
    if(f->Objects.Last!=f->Objects.End)*f->Objects.Last++=o;
    else { auto value=reinterpret_cast<std::uint64_t>(o); Insert_Qword_Vector_TB(&f->Objects,f->Objects.Last,&value); }
    if(engine::application::space_trace::hardpoints)
        engine::application::space_trace::Observe_Formation(self,"join",-1,engine::application::space_trace::Id(o));
    if(f->State)f->State=2;
    if(stop) {
        if(o->Interfaces[0xb]!=-1) { void* movement=Interface_ZH(o,9);
            // signature from call site 0x14040e1ac: RCX receiver, DL=1, R8 is vtable scratch.
            Slot_ZH<void(*)(void*,std::uint8_t)>(movement,27)(movement,1);
        }
        if(o->Link && o->Link->Interfaces[0x18]!=-1) { void* team=Interface_ZH(o->Link,0x16); if(team)Group_Set_Target_RP(team,nullptr,-1); }
        if(Is_Unit_Ability_Enabled_VU(o,5,1)) { Vec3_ZH zero{}; Perform_Ability_ZH(o,5,0,&zero,-1,0x3fffff); }
    }
    if(o->Locomotor)o->Locomotor->Coordinator=self;
}
REIMPL_REPLACE(0x14040e0f0,leaf::Add_Formation_Object_ZH);
void Move_Object_To_New_Formation_ZH(void* self,void* object,void* source) {
    auto* o=static_cast<Object_ZH*>(object); if(!o || !source)return;
    auto* f=static_cast<Formation_ZH*>(Create_Indexed_Formation_CC(self));
    auto movement=::tiny::Get_Dword_Field<0x228>(source);
    tiny::Set_Dword_Field<0x228>(f,movement);
    void* locomotor=Interface_ZH(o,1);
    bool group=false;
    if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(o))) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call site 0x1404f8566: RCX only; EAX consumed.
        const auto kind=mode?Slot_ZH<std::uint32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::uint32_t,0x1c>();
        if(kind!=2) {
            // signature from call site 0x1404f857b: RCX only, AL tested.
            group=!Slot_ZH<bool(*)(void*)>(locomotor,69)(locomotor);
        }
    }
    if(group) {
        void* team=Interface_ZH(o->Link,0x16); if(!team)return;
        for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            auto* member=static_cast<Object_ZH*>(collision::Interface_Member_At(team,i));
            if(member && !(member->Flags&2) && member->Locomotor->Coordinator==source) { Remove_Path_Object_UQ(source,member); Add_Formation_Object_ZH(f,member,0); }
        }
    } else { Remove_Path_Object_UQ(source,o); Add_Formation_Object_ZH(f,o,0); }
    leaf_f::Log_Masked_Formatted(0x10,"Split_From_Formation, FID: %u, OFID: %u, OID: %d\n",f->Id,static_cast<Formation_ZH*>(source)->Id,o->Id);
    Copy_Formation_Movement_TT(f,source);
}
REIMPL_REPLACE(0x1404f84e0,leaf::Move_Object_To_New_Formation_ZH);
void Remove_Object_From_Formation_ZH(void* self,void* object) {
    auto* o=static_cast<Object_ZH*>(object); if(!o)return;
    auto* f=static_cast<Formation_ZH*>(self);
    if(f->Manager && o->Locomotor && o->Locomotor->Coordinator==self)Move_Object_To_New_Formation_ZH(f->Manager,o,self);
}
REIMPL_REPLACE(0x140424850,leaf::Remove_Object_From_Formation_ZH);
std::int32_t Lock_Current_Orders_ZH(void* self,std::uint8_t lock) {
    auto* o=static_cast<Object_ZH*>(self); auto count=o->Order_Locks;
    if(lock) {
        if(!count) {
            void* mode=*engine::modes::Manager_Field<void*,0x38>();
            // GameModeClass slot 69: Land 0x1403b8070 and Space 0x1404d77d0 read only RCX.
            void* manager=Slot_ZH<void*(*)(void*)>(mode,69)(mode);
            void* formation=gameobject::Locomotor_Formation(manager,o);
            if(formation)Remove_Object_From_Formation_ZH(formation,o);
            Ensure_Movement_Coordinator_UQ(o); count=o->Order_Locks;
        }
        count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)+1);
    } else { count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1); if(count<0)count=0; }
    o->Order_Locks=count; return count;
}
REIMPL_REPLACE(0x1403a8e50,leaf::Lock_Current_Orders_ZH);
float Set_Object_Shield_ZH(void* self,float amount) {
    auto* o=static_cast<Object_ZH*>(self);
    if(0.0f>amount)return o->Interfaces[0x12]!=-1 && o->Combat?o->Combat->Shield:0.0f;
    // signature from call site 0x1403a923b: RCX, EDX=0x10 and XMM1 is also defined.
    // GameObjectClass slot 2 is the known Get_Interface(int32), 0x140395ac0.
    void* shield=Interface_ZH(o,0x10); if(!shield)return 0.0f;
    Set_Shield_Amount_ZH(shield,o,amount);
    const float result=Get_Object_Shield_Amount_AS(shield,o);
    if(0.0f>=result && Is_Unit_Ability_Enabled_VU(o,1,1)) { Vec3_ZH zero{}; Perform_Ability_ZH(o,1,0,&zero,-1,0x3fffff); }
    return result;
}
REIMPL_REPLACE(0x1403a91e0,leaf::Set_Object_Shield_ZH);
}
namespace {
std::int32_t Team_Count_ZH(void* team) { return collision::Interface_Member_Count(team); }
Object_ZH* Team_Item_ZH(void* team,std::int32_t i) { return static_cast<Object_ZH*>(collision::Interface_Member_At(team,i)); }
// Common eligibility sequence in 0x1403a1fb0 and the switch in 0x14038a350.
bool Ability_Preamble_ZH(Object_ZH* o,std::int32_t id) {
    if(!o->Special)return false;
    if(o->Combat && ::leaf::Ratio_104_Below_Limit_Entry(o->Combat))return false;
    if(o->Combat && ::leaf::Ratio_110_At_Most_Limit_Entry(o->Combat) && engine::ability::Flag2c(engine::ability::Records(),id))return false;
    if(o->Dead) {
        auto* g=o->Garrison;
        if(o->Interfaces[0x53]==-1) { if(!o->Link || o->Link->Interfaces[0x53]==-1)return false; g=o->Link->Garrison; }
        if(!g || !g->Count)return false;
    }
    if((o->Special && o->Special->Blocked) || o->Interfaces[0x5a]!=-1)return false;
    if(o->Interfaces[0x48]!=-1) {
        void* countdown=Interface_ZH(o,0x46);
        if(countdown && !leaf::Slot_Value_Nonpositive(countdown,id) && leaf::Slot_Flag_Clear_Or_Value_Ordered(countdown,id))return false;
    }
    if(o->Interfaces[0x18]!=-1) {
        void* team=Interface_ZH(o,0x16);
        for(std::int32_t i=0;i<Team_Count_ZH(team);++i) { auto* item=Team_Item_ZH(team,i); if(item && !leaf::Can_Perform_Object_Action_VN(item,id,1,1))return false; }
    }
    if(o->Interfaces[3]!=-1) {
        void* loco=Interface_ZH(o,1);
        // signature from call sites 0x1403a2161 and 0x14038b60c etc.: RCX only; RDX vtable scratch, AL tested.
        if(loco && Slot_ZH<bool(*)(void*)>(loco,86)(loco))return false;
    }
    return true;
}
// If team dispatch is selected, finding an eligible member deliberately
// bypasses the null test on the owner's ability record (as in the original).
Ability_ZH* Select_Ability_ZH(Object_ZH* o,std::int32_t id,bool& found) {
    if(!engine::ability::Flag2a(engine::ability::Records(),id) && o->Interfaces[0x18]!=-1) {
        void* team=Interface_ZH(o,0x16);
        for(std::int32_t i=0;i<Team_Count_ZH(team);++i)if(auto* item=Team_Item_ZH(team,i); item && leaf::Has_Unit_Ability_VO(item,id)){found=true;return o->Slots[id].Ability;}
        found=false; return nullptr;
    }
    auto* a=o->Slots[id].Ability; found=a!=nullptr; return a;
}
}
namespace leaf {
std::uint32_t Execute_Ability_14_ZH(void* self) {
    auto* o=static_cast<Object_ZH*>(self); if(!Ability_Preamble_ZH(o,14))return 0;
    bool found; auto* a=Select_Ability_ZH(o,14,found); if(!found)return 0;
    return Execute_Ability_By_Id_ZH(o->Special->Ability_Mode,a->Id,nullptr,1,nullptr);
}
REIMPL_REPLACE(0x1403a1fb0,leaf::Execute_Ability_14_ZH);
}
namespace {
struct List_Link_ZH { List_Link_ZH* Prev; List_Link_ZH* Next; void* Pad10; void* Member; };
ZH_OFFSET(List_Link_ZH,Next,8); ZH_OFFSET(List_Link_ZH,Member,0x18);
struct Object_List_ZH { std::uint8_t Pad00[0x40]; List_Link_ZH Head; };
ZH_OFFSET(Object_List_ZH,Head,0x40);
struct Mode_ZH { void** Vtable; std::uint8_t Pad08[0x10]; Object_List_ZH* Objects; };
ZH_OFFSET(Mode_ZH,Objects,0x18);
struct Player_ZH { std::uint8_t Pad00[0x4c]; std::int32_t Index; };
ZH_OFFSET(Player_ZH,Index,0x4c);
void Take_Damage_Native_ZH(void* o,std::uint32_t kind,float damage,void* source) {
    leaf::Take_Damage_ZT(o,kind,damage,source,nullptr,nullptr,nullptr,0,0,0xffffffffu,0,nullptr,0,nullptr);
}
}
namespace leaf {
std::uint32_t Destroy_Player_Death_Objects_ZH(void* self,void* source) {
    auto* player=static_cast<Player_ZH*>(self); auto* mode=*engine::modes::Manager_Field<Mode_ZH*,0x38>();
    auto* head=&mode->Objects->Head; std::uint32_t result=0;
    for(auto* link=head->Next;link!=head;link=link->Next) {
        auto* o=link->Member?reinterpret_cast<Object_ZH*>(static_cast<std::uint8_t*>(link->Member)-0x18):nullptr;
        if(!o || (o->Flags&0xc2) || !(o->Type->Death_Damage>0.0f) || o->Owner!=player->Index)continue;
        auto* death=o->Death_Link;
        if(death) {
            if(death->Dead)continue;
            if(death->Owner==player->Index) {
                const float damage=o->Type->Death_Damage;
                Take_Damage_Native_ZH(death,1,damage,source);
                if(death->Link) { void* team=Interface_ZH(death->Link,0x16); if(team)for(std::int32_t i=0;i<Team_Count_ZH(team);++i) { auto* item=Team_Item_ZH(team,i); if(item && item!=death)Take_Damage_Native_ZH(item,0x15,damage,source); } }
            }
        }
        game_stl::String name; name.Pointer=nullptr; name.Size=5; name.Capacity=15;
        std::memcpy(name.Buffer,"DEATH",5); name.Buffer[5]=0;
        void* behavior=reimpl::original<void*(*)(game_stl::String*)>(0x1404c3520)(&name); game_stl::Tidy(&name);
        if(behavior)reimpl::original<bool(*)(void*,void*,std::uint8_t)>(0x14038c570)(o,behavior,0);
        else reimpl::original<void(*)(void*,std::uint8_t)>(0x140391310)(o,1);
        void* explosion=Interface_ZH(o,8);
        if(explosion) {
            reimpl::original<void(*)(void*,void*,const Vec3_ZH*,void*,void*)>(0x1404c7f70)(explosion,o,&o->Position,nullptr,nullptr);
            reimpl::original<void(*)(void*,std::uint8_t)>(0x140391310)(o,1);
        }
        result=1;
    }
    return result;
}
REIMPL_REPLACE(0x140280ec0,leaf::Destroy_Player_Death_Objects_ZH);
}
namespace {
struct Retreat_Behavior_ZH { std::uint8_t Padding[0x28]; Object_ZH* Owner; };
ZH_OFFSET(Retreat_Behavior_ZH,Owner,0x28);
struct Bounds_ZH { Vec3_ZH Center; float Half_Width,Half_Height,Half_Depth; };
static_assert(sizeof(Bounds_ZH)==0x18);
ZH_OFFSET(Bounds_ZH,Center,0); ZH_OFFSET(Bounds_ZH,Half_Width,0xc); ZH_OFFSET(Bounds_ZH,Half_Height,0x10);
struct Region_ZH { std::uint8_t Padding[0x90]; std::uint8_t Query[1]; };
ZH_OFFSET(Region_ZH,Query,0x90);
#pragma pack(push,1)
struct Move_Order_ZH {
    Vec3_ZH Position; std::uint32_t Zero0C; std::uint32_t Defaults[4];
    std::uint32_t Sentinel20; std::uint32_t Kind; void* Target;
    std::uint64_t Zero30,Zero38,Zero40; std::uint32_t Zero48;
    std::uint64_t Mask,Sentinel54; std::uint32_t Zero5C,Flags; std::uint32_t Padding;
};
#pragma pack(pop)
ZH_OFFSET(Move_Order_ZH,Kind,0x24); ZH_OFFSET(Move_Order_ZH,Target,0x28);
ZH_OFFSET(Move_Order_ZH,Mask,0x4c); ZH_OFFSET(Move_Order_ZH,Flags,0x60);
static_assert(sizeof(Move_Order_ZH)==0x68);
ZH_OFFSET(Move_Order_ZH,Position,0); ZH_OFFSET(Move_Order_ZH,Zero0C,0xc); ZH_OFFSET(Move_Order_ZH,Defaults,0x10);
ZH_OFFSET(Move_Order_ZH,Sentinel20,0x20); ZH_OFFSET(Move_Order_ZH,Zero30,0x30); ZH_OFFSET(Move_Order_ZH,Zero38,0x38);
ZH_OFFSET(Move_Order_ZH,Zero40,0x40); ZH_OFFSET(Move_Order_ZH,Zero48,0x48); ZH_OFFSET(Move_Order_ZH,Sentinel54,0x54); ZH_OFFSET(Move_Order_ZH,Zero5C,0x5c);
std::uint32_t Mode_Kind_ZH() {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call sites 0x14058d96d / 0x14038e8b2: RCX only; EAX consumed.
    return mode?Slot_ZH<std::uint32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::uint32_t,0x1c>();
}
void* Movement_Manager_ZH() {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 69: base 0x14017d070, Land 0x1403b8070,
    // Space 0x1404d77d0; all read only RCX and return a pointer.
    return Slot_ZH<void*(*)(void*)>(mode,69)(mode);
}
}
namespace leaf {
void Redirect_Away_From_Attacker_ZH(void* self,void* attacker) {
    if(!attacker)return;
    auto* behavior=static_cast<Retreat_Behavior_ZH*>(self);
    auto* source=static_cast<Object_ZH*>(attacker);
    auto kind=Mode_Kind_ZH(); auto* owner=behavior->Owner; auto* selected=owner;
    if(kind==1 && owner->Interfaces[0x18]!=-1)selected=reimpl::original<Object_ZH*(*)(void*)>(0x1404ec820)(owner->Team);
    if(reimpl::original<bool(*)(void*)>(0x14039ade0)(selected))return;
    Bounds_ZH bounds;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 65, implementation 0x14035e390 writes six floats.
    Slot_ZH<void*(*)(void*,Bounds_ZH*)>(mode,65)(mode,&bounds);
    owner=behavior->Owner;
    Vec3_ZH direction{(owner->Position.X-source->Position.X)+(bounds.Center.X-owner->Position.X),
        (bounds.Center.Y-owner->Position.Y)+(owner->Position.Y-source->Position.Y),
        (bounds.Center.Z-owner->Position.Z)+(owner->Position.Z-source->Position.Z)};
    leaf::Normalize_Vector3_Fast_BP(&direction);
    float radius=::leaf::Get_Object_Scale_WI(source->Type,source);
    Vec3_ZH destination{direction.X*radius+source->Position.X,direction.Y*radius+source->Position.Y,direction.Z*radius+source->Position.Z};
    const float left=bounds.Center.X-bounds.Half_Width;
    destination.X=left>destination.X?left:Min_ZH(bounds.Center.X+bounds.Half_Width,destination.X);
    const float bottom=bounds.Center.Y-bounds.Half_Height;
    destination.Y=bottom>destination.Y?bottom:Min_ZH(bounds.Center.Y+bounds.Half_Height,destination.Y);
    if(*engine::modes::Tactical_Perception_Grid_Field<void*>()) {
        if(Mode_Kind_ZH()==1) {
            mode=*engine::modes::Manager_Field<void*,0x38>();
            // LandModeClass slot 48, 0x1403b7f50: position pointer in RDX.
            auto* region=Slot_ZH<Region_ZH*(*)(void*,const Vec3_ZH*)>(mode,48)(mode,&destination);
            if(region) {
                void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),behavior->Owner->Owner);
                destination=*reimpl::original<Vec3_ZH*(*)(void*,Vec3_ZH*,void*,std::uintptr_t,void*)>(0x1406552a0)(*engine::modes::Tactical_Perception_Grid_Field<void*>(),&direction,region->Query,~std::uintptr_t{},player);
            }
        } else {
            const float size=*engine::config::Game_Constants_Field<float,0x10d0>();
            float rectangle[4]{destination.X-size/ *reimpl::at<float>(0x1408007d4),destination.Y-size/ *reimpl::at<float>(0x1408007d4),size,size};
            void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),behavior->Owner->Owner);
            destination=*reimpl::original<Vec3_ZH*(*)(void*,Vec3_ZH*,const float*,std::uintptr_t,void*)>(0x140655070)(*engine::modes::Tactical_Perception_Grid_Field<void*>(),&direction,rectangle,~std::uintptr_t{},player);
        }
    }
    Move_Order_ZH order;
    order.Position=destination; order.Zero0C=0; std::memcpy(order.Defaults,reimpl::at<void>(0x140800850),16);
    order.Sentinel20=0x5d5e0b6b; order.Kind=1; order.Target=nullptr;
    order.Zero30=order.Zero38=order.Zero40=0; order.Zero48=0;
    order.Mask=0x3f; order.Sentinel54=0x5d5e0b6b; order.Zero5C=0; order.Flags=0x1000001;
    void* manager=Movement_Manager_ZH(); if(!manager)return;
    kind=Mode_Kind_ZH(); owner=behavior->Owner;
    if(kind==1 && owner->Interfaces[0x18]!=-1) {
        selected=reimpl::original<Object_ZH*(*)(void*)>(0x1404ec820)(owner->Team);
        void* formation=gameobject::Locomotor_Formation(manager,selected);
        if(!formation)return;
        Remove_Object_From_Formation_ZH(formation,selected);
    } else {
        void* formation=gameobject::Locomotor_Formation(manager,owner);
        if(!formation)return;
        Remove_Object_From_Formation_ZH(formation,behavior->Owner); selected=behavior->Owner;
    }
    void* formation=gameobject::Locomotor_Formation(manager,selected);
    if(formation)reimpl::original<void(*)(void*,const Move_Order_ZH*)>(0x14041fd30)(formation,&order);
}
REIMPL_REPLACE(0x14058d930,leaf::Redirect_Away_From_Attacker_ZH);
}
namespace {
// ObjectOwnerChangedDataClass, RTTI at 0x140866170.
using Owner_Event_ZH=engine::production::Object_Owner_Change;
ZH_OFFSET(Owner_Event_ZH,Old_Player,8); ZH_OFFSET(Owner_Event_ZH,New_Player,16);
struct Owner_Mode_ZH { std::uint8_t Pad00[0x20]; void* Rules; std::uint8_t Pad28[0x2a0-0x28]; void* Team_Manager; std::uint8_t Pad2A8[0x63c-0x2a8]; std::uint8_t Notify; };
ZH_OFFSET(Owner_Mode_ZH,Rules,0x20); ZH_OFFSET(Owner_Mode_ZH,Team_Manager,0x2a0); ZH_OFFSET(Owner_Mode_ZH,Notify,0x63c);
struct Owner_Type_ZH { std::uint8_t Pad00[0x2120]; std::int32_t Refresh_Allies; };
ZH_OFFSET(Owner_Type_ZH,Refresh_Allies,0x2120);
struct Owner_Player_ZH { std::uint8_t Pad00[0x360]; void* Controller; };
ZH_OFFSET(Owner_Player_ZH,Controller,0x360);
struct Controller_Entry_ZH { std::uint8_t Pad00[0x50]; struct Receiver { std::uint8_t Pad00[0x38]; void* Object; }* Value; };
ZH_OFFSET(Controller_Entry_ZH,Value,0x50); ZH_OFFSET(Controller_Entry_ZH::Receiver,Object,0x38);
struct Hardpoint_Type_ZH { std::uint8_t Pad00[0x48]; std::uint32_t Kind; };
ZH_OFFSET(Hardpoint_Type_ZH,Kind,0x48);
struct Hardpoint_ZH { std::uint8_t Pad00[0x20]; Hardpoint_Type_ZH* Type; };
ZH_OFFSET(Hardpoint_ZH,Type,0x20);
struct Hardpoints_ZH { void* Vtable; Hardpoint_ZH** Items; std::int32_t Count; };
ZH_OFFSET(Hardpoints_ZH,Items,8); ZH_OFFSET(Hardpoints_ZH,Count,0x10);
struct Owner_Object_ZH { std::uint8_t Pad00[0x2d0]; Hardpoints_ZH* Hardpoints; };
ZH_OFFSET(Owner_Object_ZH,Hardpoints,0x2d0);
struct Team_Data_ZH { std::uint8_t Pad00[0x10]; Object_ZH** Items; std::int32_t Count; };
ZH_OFFSET(Team_Data_ZH,Items,0x10); ZH_OFFSET(Team_Data_ZH,Count,0x18);
void* Player_At_ZH(void* table,std::int32_t index) { return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(table,index); }
}
namespace leaf {
void Change_Object_Owner_ZH(void* self,std::int32_t new_owner,void* table_argument) {
    auto* o=static_cast<Object_ZH*>(self); if(o->Owner==new_owner)return;
    void* table=table_argument?table_argument:players::Primary_Field<void>();
    void* old_player=Player_At_ZH(table,o->Owner);
    if(old_player)Remove_Object_Ids_KQ(old_player,o);
    const float health_ratio=Get_Speed_Fraction_RN(o);
    const float shield_ratio=Clamped_Ratio_Of_Child_Value_Entry(o);
    Detach_Player_Membership_RH(o->Mode,o,o->Owner,1);
    Move_Object_Owner_Lists_PN(o->Mode,o,new_owner);
    const bool special=o->Interfaces[0x31]!=-1 || o->Interfaces[0x39]!=-1;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(special && mode)reimpl::original<void(*)(void*,void*)>(0x140362bb0)(mode,o);
    if(!table_argument && o->Interfaces[0x14]!=-1)if(void* p=Interface_ZH(o,0x12))::leaf::Clear_UnitAI_Grid_Entries_OV(p);
    const auto previous=o->Owner; o->Owner=new_owner;
    mode=*engine::modes::Manager_Field<void*,0x38>();
    if(special && mode)reimpl::original<void(*)(void*,void*)>(0x14035c520)(mode,o);
    for(std::int32_t i=0;i<o->Behavior_Count;++i)if(void* b=o->Behaviors[static_cast<std::int8_t>(i)]) {
        // signature from call site 0x14038e6f0: RCX behavior, RDX object, R8D old, R9D new; return ignored.
        Slot_ZH<void(*)(void*,void*,std::int32_t,std::int32_t)>(b,18)(b,o,previous,new_owner);
    }
    void* new_player=Player_At_ZH(::players::Primary_Field<void>(),new_owner);
    Owner_Event_ZH event{engine::production::Object_Owner_Change_Table(),Player_At_ZH(table,previous),new_player};
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher,o->Signal,0x1a,reinterpret_cast<std::uintptr_t>(&event));
    float maximum=Get_Modified_Speed_RJ(o->Type,o);
    const float previous_health=o->Health;
    o->Health=Min_ZH(maximum,Max_ZH(0.0f,maximum*health_ratio));
    if(previous_health!=o->Health && o->Id==*engine::ui::Tooltip_Field<std::int32_t>())o->Flags|=1;
    if(o->Interfaces[0x18]!=-1) {
        if(void* team=Interface_ZH(o,0x16))Mean_Aggregate_Value_CA(team);
    } else {
        maximum=Get_Modified_Speed_RJ(o->Type,o);
        o->Health=Min_ZH(o->Health,maximum);
    }
    const float shield_amount=Modified_Player_Value_RH(o->Type,o)*shield_ratio;
    if(!(0.0f>shield_amount))if(void* shield=Interface_ZH(o,0x10)) {
        Set_Shield_Amount_ZH(shield,o,shield_amount);
        const float result=Get_Object_Shield_Amount_AS(shield,o);
        if(0.0f>=result && Is_Unit_Ability_Enabled_VU(o,1,1)) { Vec3_ZH zero{}; Perform_Ability_ZH(o,1,0,&zero,-1,0x3fffff); }
    }
    if(new_player &&  ::players::Control_Source_Present<bool, void*>(new_player)) {
        void* controller=static_cast<Owner_Player_ZH*>(new_player)->Controller;
        auto kind=Mode_Kind_ZH();
        auto* entry=reimpl::original<Controller_Entry_ZH*(*)(void*,std::uint32_t)>(0x1404b06d0)(controller,kind);
        if(entry)if(void* receiver=entry->Value->Object) {
            // signature from call site 0x14038e8da: RCX receiver, RDX object; return ignored.
            Slot_ZH<void(*)(void*,void*)>(receiver,19)(receiver,o);
        }
    }
    Refresh_Owner_Color_SZ(o);
    if(static_cast<Owner_Mode_ZH*>(o->Mode)->Notify)reimpl::original<void(*)(void*,std::uint8_t,void*,void*)>(0x1403935b0)(o,1,nullptr,nullptr);
    auto* current_mode=*engine::modes::Manager_Field<Owner_Mode_ZH*,0x38>();
    if(previous!=new_owner && current_mode && current_mode->Team_Manager)reimpl::original<void(*)(void*,void*,std::int32_t,std::int32_t)>(0x1404ec620)(current_mode->Team_Manager,o,previous,new_owner);
    if(o->Interfaces[0xb]!=-1) {
        if(void* movement=Interface_ZH(o,9)) {
            // signature from call site 0x14038e95f: RCX receiver, DL=1; R8 is vtable scratch.
            Slot_ZH<void(*)(void*,std::uint8_t)>(movement,27)(movement,1);
        }
        auto* hardpoints=reinterpret_cast<Owner_Object_ZH*>(o)->Hardpoints;
        if(hardpoints) {
            const std::int64_t count=hardpoints->Count;
            for(std::int64_t i=0;i<count;++i) {
                auto* hardpoint=reinterpret_cast<Owner_Object_ZH*>(o)->Hardpoints->Items[i];
                if(hardpoint->Type->Kind-5u<=5u)reimpl::original<void(*)(void*,void*,void*)>(0x140387b70)(hardpoint,nullptr,nullptr);
            }
        }
    }
    void* rules=static_cast<Owner_Mode_ZH*>(o->Mode)->Rules;
    // signature from call site 0x14038e9c7: RCX rules only, AL tested.
    if(rules && Slot_ZH<bool(*)(void*)>(rules,30)(rules) && reinterpret_cast<Owner_Type_ZH*>(o->Type)->Refresh_Allies>0) {
        auto player_count=[] { return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); };
        for(std::int32_t i=0;i<player_count();++i)if(void* player=Player_At_ZH(::players::Primary_Field<void>(),i)) {
            if(event.Old_Player && reimpl::original<bool(*)(void*,void*)>(0x1402823e0)(event.Old_Player,player))reimpl::original<void(*)(void*)>(0x140289010)(player);
            if(event.New_Player && reimpl::original<bool(*)(void*,void*)>(0x1402823e0)(event.New_Player,player))reimpl::original<void(*)(void*)>(0x140289010)(player);
        }
    }
    if(o->Interfaces[0x18]!=-1) {
        auto* team=static_cast<Team_Data_ZH*>(o->Team);
        if(team) {
            auto count=team->Count;
            for(std::int32_t i=0;i<count;++i)if(Object_ZH* member=team->Items[i]) { Change_Object_Owner_ZH(member,new_owner,table_argument); count=team->Count; }
        }
    } else if(o->Link && o->Link->Interfaces[0x18]!=-1)Change_Object_Owner_ZH(o->Link,new_owner,table_argument);
}
REIMPL_REPLACE(0x14038e5a0,leaf::Change_Object_Owner_ZH);
}
namespace {
struct Ability_Details_ZH {
    std::uint8_t Pad00[0xc]; std::uint8_t Flag0C; std::uint8_t Pad0D[0x24-0xd]; float Duration;
    std::uint8_t Pad28[0x10c-0x28]; std::uint8_t Lock_Orders;
    std::uint8_t Pad10D[0x224-0x10d]; float Health_Cost;
};
ZH_OFFSET(Ability_Details_ZH,Flag0C,0xc); ZH_OFFSET(Ability_Details_ZH,Duration,0x24);
ZH_OFFSET(Ability_Details_ZH,Lock_Orders,0x10c); ZH_OFFSET(Ability_Details_ZH,Health_Cost,0x224);
struct Dispatch_Object_ZH {
    std::uint8_t Pad00[0x118]; void* Pack;
    std::uint8_t Pad120[0x178-0x120]; Ability_Details_ZH* Movement_Ability;
    std::uint8_t Pad180[0x324-0x180]; std::int32_t Alternate_Mode;
};
ZH_OFFSET(Dispatch_Object_ZH,Pack,0x118); ZH_OFFSET(Dispatch_Object_ZH,Movement_Ability,0x178); ZH_OFFSET(Dispatch_Object_ZH,Alternate_Mode,0x324);
struct Dispatch_Type_ZH {
    std::uint8_t Pad00[0xd1]; std::uint8_t Mobile;
    std::uint8_t PadD2[0xc48-0xd2]; std::int32_t Alternate_Modes;
};
ZH_OFFSET(Dispatch_Type_ZH,Mobile,0xd1); ZH_OFFSET(Dispatch_Type_ZH,Alternate_Modes,0xc48);
struct Dispatch_Loco_ZH { std::uint8_t Pad00[0x2b3]; std::uint8_t Moving; };
ZH_OFFSET(Dispatch_Loco_ZH,Moving,0x2b3);
struct Flagship_ZH { std::uint8_t Pad00[0x20]; void** Items; std::int32_t Count; };
ZH_OFFSET(Flagship_ZH,Items,0x20); ZH_OFFSET(Flagship_ZH,Count,0x28);
struct Dispatch_Pack_ZH { std::uint8_t Pad00[0x50]; std::uint32_t State; std::uint8_t Pad54[0x10]; std::int32_t Frame; };
ZH_OFFSET(Dispatch_Pack_ZH,State,0x50); ZH_OFFSET(Dispatch_Pack_ZH,Frame,0x64);
struct Mode_Frame_ZH { std::uint8_t Pad00[0x10]; std::int32_t Frame; };
ZH_OFFSET(Mode_Frame_ZH,Frame,0x10);
void* Countdown_ZH(Object_ZH* o) { return o->Interfaces[0x48]!=-1?Interface_ZH(o,0x46):nullptr; }
void Update_Ability_State_ZH(Object_ZH* o,std::int32_t id,std::uint8_t enable) { ::leaf::Refresh_Object_Ability_WI(o,id,enable); }
void Reset_Countdown_ZH(void* countdown,std::int32_t id) { ::leaf::Refresh_Recharge_Preserving_Fraction_VX(countdown,id); }
void Activate_Countdown_ZH(void* countdown,std::int32_t id) { ::leaf::Arm_Modified_Recharge_VV(countdown,id); }
void Model_Ability_ZH(Object_ZH* o,std::int32_t group,std::uint8_t enable) { if(o->Model)::leaf::Set_Visibility_State_VS(o->Model,group,enable); }
std::uint8_t Execute_Selected_ZH(Object_ZH* o,std::int32_t id) {
    bool found; auto* ability=Select_Ability_ZH(o,id,found); if(!found)return 0;
    return static_cast<std::uint8_t>(leaf::Execute_Ability_By_Id_ZH(o->Special->Ability_Mode,ability->Id,nullptr,1,nullptr));
}
}
namespace leaf {
std::uintptr_t Perform_Ability_ZH(void* self,std::int32_t id,std::uint8_t enable,const void* position,std::int32_t player,std::int32_t target) {
    auto* o=static_cast<Object_ZH*>(self);
    if(static_cast<std::uint32_t>(id)-1u>0x4bu || !Has_Unit_Ability_VO(o,id))return 0;
    if(enable) {
        if(!Can_Perform_Object_Action_VN(o,id,0,1))return 0;
        if(Is_Unit_Ability_Enabled_VU(o,id,1)) {
            auto* movement=reinterpret_cast<Dispatch_Object_ZH*>(o)->Movement_Ability;
            if(id!=5 || !movement || !movement->Flag0C || (o->Slots[5].Ability && o->Slots[5].Flags))return 0;
        }
    }
    if(!engine::ability::Flag2a(engine::ability::Records(),id) && o->Interfaces[0x18]!=-1) {
        void* team=Interface_ZH(o,0x16); std::uint8_t any=0;
        for(std::int32_t i=0;i<Team_Count_ZH(team);++i)if(auto* member=Team_Item_ZH(team,i);member && Has_Unit_Ability_VO(member,id)) {
            Vec3_ZH copy=*static_cast<const Vec3_ZH*>(position); any=1;
            if(!(Perform_Ability_ZH(member,id,enable,&copy,player,0x3fffff)&0xff))return 0;
        }
        if(!Has_Unit_Ability_VO(o,id) || !o->Slots[id].Ability || id!=7)return any;
    }
    if(!Has_Unit_Ability_VO(o,id))return 0;
    if(!::leaf::Scan_Records_From_Index_Entry(o,id))return 0;
    std::uint8_t result=0;
    // Original two-stage switch table: 0x14038c520 byte indices into 0x14038c47c RVAs.
    switch(id) {
    case 1: case 9: case 0x1d: case 0x2b: case 0x3a:
        result=::leaf::Set_Object_Action_Visibility_YK(o,id,enable); break;
    case 2: result=::leaf::Activate_Object_Action_VW(o,enable); break;
    case 3: result=::leaf::Set_Interdict_Ability_ZL(o,enable,player); break;
    case 5: {
        auto* movement=reinterpret_cast<Dispatch_Object_ZH*>(o)->Movement_Ability; if(!movement)return 0;
        Vec3_ZH copy=*static_cast<const Vec3_ZH*>(position);
        result=::leaf::Set_Barrage_Ability_ZL(o,enable,&copy.X);
        if(enable && !movement->Flag0C)return result;
        break;
    }
    case 6: case 0xa: case 0xc: case 0x26: case 0x27:
        result=::leaf::Toggle_Unit_Ability_WH(o,id,enable); break;
    case 7: result=::leaf::Set_Children_Cloaked_YL(o,enable); break;
    case 0xb: result=::leaf::Set_Object_Ability_11_WJ(o,enable); break;
    case 0xe: result=static_cast<std::uint8_t>(Execute_Ability_14_ZH(o)); break;
    case 0x11: {
        Vec3_ZH copy=*static_cast<const Vec3_ZH*>(position);
        result=::leaf::Boost_Move_To_Point_ZL(o,enable,&copy.X); break;
    }
    case 0x13: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1c: case 0x2a: case 0x23: case 0x24: {
        Vec3_ZH copy;
        if(id==0x17 || id==0x18 || id==0x19)copy={0,0,0};
        else if(id==0x23 || id==0x24) { if(!Can_Perform_Object_Action_VN(o,id,1,1))return 0; copy=o->Position; }
        else copy=*static_cast<const Vec3_ZH*>(position);
        result=::leaf::Spawn_Ability_Object_ZI(o,id,id==0x2a?1:enable,&copy.X,id==0x13?target:0x3fffff); break;
    }
    case 0x2c: result=::leaf::Recreate_Team_ZJ(o,enable); break;
    case 0x16: case 0x1e: case 0x1f: case 0x22: case 0x25: case 0x29: case 0x2d: case 0x37: result=1; break;
    case 0x3c:
        if(reinterpret_cast<Dispatch_Type_ZH*>(o->Type)->Alternate_Modes>1) { auto& alternate=reinterpret_cast<Dispatch_Object_ZH*>(o)->Alternate_Mode; alternate=alternate==0; }
        result=1; break;
    case 0x41: {
        void* owner=Player_At_ZH(::players::Primary_Field<void>(),o->Owner); if(!owner)return 0;
        result=static_cast<std::uint8_t>(Destroy_Player_Death_Objects_ZH(owner,o)); break;
    }
    case 0x48:
        if(!o->Special || !Can_Perform_Object_Action_VN(o,id,1,1) || !Has_Unit_Ability_VO(o,id))return 0;
        result=static_cast<std::uint8_t>(Execute_Ability_By_Id_ZH(o->Special->Ability_Mode,o->Slots[id].Ability->Id,nullptr,1,nullptr)); break;
    case 0x39: case 0x3d: case 0x46:
        if(!o->Special || !Can_Perform_Object_Action_VN(o,id,1,1))return 0;
        result=Execute_Selected_ZH(o,id); break;
    case 0x31: case 0x38: case 0x45: case 0x34:
        if(!Ability_Preamble_ZH(o,id))return 0;
        if(id==0x34 && o->Special && ::leaf::Any_Special_Ability_Accepts_MC(o->Special->Ability_Mode))return 0;
        result=Execute_Selected_ZH(o,id); break;
    case 0x30: case 0x36: case 0x3f:
        if(enable) {
            Update_Ability_State_ZH(o,id,enable);
            if(Ability_Preamble_ZH(o,id))Execute_Selected_ZH(o,id);
        } else if(void* countdown=Countdown_ZH(o);countdown && !Slot_Flag_Clear_Or_Value_Ordered(countdown,id)) {
            Reset_Countdown_ZH(countdown,id);
            if(id!=0x3f)reimpl::original<void(*)(void*,float)>(0x140592d00)(o,(0x1.333334p-2f));
            else {
                void* ability=reimpl::original<void*(*)(void*,std::int32_t)>(0x14037bd50)(o->Special->Ability_Mode,o->Slots[0x3f].Ability->Id);
                if(ability) {
                    // signature from call site 0x14038b06c: RCX ability, RDX object, R8D=3; R9 vtable scratch.
                    Slot_ZH<void(*)(void*,void*,std::uint32_t)>(ability,15)(ability,o,3);
                }
            }
        }
        result=1; break;
    case 0x3e:
        if(enable)Update_Ability_State_ZH(o,id,enable);
        else if(void* countdown=Countdown_ZH(o);countdown && !Slot_Flag_Clear_Or_Value_Ordered(countdown,id))Reset_Countdown_ZH(countdown,id);
        Model_Ability_ZH(o,5,enable); result=1; break;
    case 0x12: case 0x2e:
        if(enable) { if(void* countdown=Countdown_ZH(o))Activate_Countdown_ZH(countdown,id); }
        else {
            if(id==0x12 && Is_Unit_Ability_Enabled_VU(o,id,1))if(void* countdown=Countdown_ZH(o))Activate_Countdown_ZH(countdown,id);
            if(Is_Unit_Ability_Enabled_VU(o,0x2e,1)) {
                auto* flagship=static_cast<Flagship_ZH*>(o->Flagship); if(!flagship || flagship->Count<1)return 0;
                void* first=flagship->Items[0];
                if(!(o->Flags&0x40))Take_Damage_Native_ZH(o,0xd,(0x1.e848p+19f),first);
                reimpl::original<void(*)(void*,std::int32_t)>(0x1403a9840)(first,0x12);
            }
        }
        result=1; break;
    case 0x21:
        if(Can_Perform_Object_Action_VN(o,id,1,1))if(o->Interfaces[0x48]!=-1) {
            void* countdown=Interface_ZH(o,0x46);
            if(enable) { if(countdown)reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(countdown,id); }
            else { if(!countdown)return 1; if(!Slot_Flag_Clear_Or_Value_Ordered(countdown,id))Reset_Countdown_ZH(countdown,id); }
        }
        Model_Ability_ZH(o,6,enable); result=1; break;
    case 0x28: case 0x44:
        if(id==0x44 && enable) {
            float fraction=reinterpret_cast<Ability_Details_ZH*>(o->Slots[id].Ability)->Health_Cost;
            float maximum=Get_Modified_Speed_RJ(o->Type,o);
            Take_Damage_Native_ZH(o,1,maximum*fraction,o);
        }
        if(Can_Perform_Object_Action_VN(o,id,1,1)) {
            auto* mover=o->Link?o->Link:o;
            if(!mover->Locomotor || !mover->Locomotor->Coordinator)return 0;
            reimpl::original<void(*)(void*)>(0x140422040)(mover->Locomotor->Coordinator);
            if(enable)Update_Ability_State_ZH(o,id,enable);
            else if(o->Interfaces[0x48]!=-1) { void* countdown=Interface_ZH(o,0x46); if(!countdown)return 1; if(!Slot_Flag_Clear_Or_Value_Ordered(countdown,id))Reset_Countdown_ZH(countdown,id); }
        }
        Model_Ability_ZH(o,4,enable); result=1; break;
    case 0x20: {
        bool eligible=Can_Perform_Object_Action_VN(o,id,1,1);
        if(eligible && enable) {
            game_stl::Vector<Object_ZH*> objects{}; const auto value=reinterpret_cast<std::uint64_t>(o);
            Insert_Qword_Vector_TB(&objects,nullptr,&value);
            void* manager=Movement_Manager_ZH();
            if(!manager) { game_stl::Free_Storage(&objects); return 0; }
            reimpl::original<void(*)(void*,game_stl::Vector<Object_ZH*>*)>(0x1404261f0)(manager,&objects);
            if(o->Type && reinterpret_cast<Dispatch_Type_ZH*>(o->Type)->Mobile && o->Interfaces[3]!=-1 && (!o->Locomotor || !reinterpret_cast<Dispatch_Loco_ZH*>(o->Locomotor)->Moving))if(void* movement=Interface_ZH(o,1)) {
                // signature from call site 0x14038a914: RCX, DL=1; R8 vtable scratch.
                Slot_ZH<void(*)(void*,std::uint8_t)>(movement,35)(movement,1);
            }
            if(reinterpret_cast<Ability_Details_ZH*>(o->Slots[id].Ability)->Lock_Orders)Lock_Current_Orders_ZH(o,1);
            Update_Ability_State_ZH(o,id,enable); game_stl::Free_Storage(&objects);
        } else if(!eligible || Is_Unit_Ability_Enabled_VU(o,id,1)) {
            if(reinterpret_cast<Ability_Details_ZH*>(o->Slots[id].Ability)->Lock_Orders)Lock_Current_Orders_ZH(o,0);
            if(o->Type && reinterpret_cast<Dispatch_Type_ZH*>(o->Type)->Mobile)reimpl::original<void(*)(void*,float)>(0x1403ac100)(o,0.0f);
            if(eligible && o->Interfaces[0x48]!=-1) {
                void* countdown=Interface_ZH(o,0x46); if(!countdown)return 1;
                if(!Slot_Flag_Clear_Or_Value_Ordered(countdown,id))Reset_Countdown_ZH(countdown,id);
            }
        }
        Model_Ability_ZH(o,7,enable); result=1; break;
    }
    case 0x4b: {
        void* behavior=Interface_ZH(o,0x1a); if(!behavior)return 0;
        void* pack=reinterpret_cast<Dispatch_Object_ZH*>(o)->Pack; if(!pack)return 0;
        reimpl::original<void(*)(void*,void*)>(0x140594600)(behavior,pack);
        static_cast<Dispatch_Pack_ZH*>(reinterpret_cast<Dispatch_Object_ZH*>(o)->Pack)->State=0;
        auto* mode=*engine::modes::Manager_Field<Mode_Frame_ZH*,0x38>(); const auto frame=mode?mode->Frame:0;
        Ability_ZH* ability=nullptr;
        if(!engine::ability::Flag2a(engine::ability::Records(),id) && o->Interfaces[0x18]!=-1) {
            if(o->Team) { void* first=reimpl::original<void*(*)(void*)>(0x1404ec820)(o->Team); ability=static_cast<Ability_ZH*>(::leaf::Scan_Records_From_Index_Entry(first,id)); }
        } else ability=o->Slots[id].Ability;
        if(!ability)return 0;
        float duration=reinterpret_cast<Ability_Details_ZH*>(ability)->Duration-(1.0f);
        float end=duration*static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())+static_cast<float>(frame);
        static_cast<Dispatch_Pack_ZH*>(reinterpret_cast<Dispatch_Object_ZH*>(o)->Pack)->Frame=_mm_cvtt_ss2si(_mm_set_ss(end));
        if(void* countdown=Countdown_ZH(o))Activate_Countdown_ZH(countdown,id);
        result=1; break;
    }
    default: return 0;
    }
    if(result && engine::ability::Flag20(engine::ability::Records(),id))o->Slots[id].Flags=enable;
    return result;
}
REIMPL_REPLACE(0x14038a350,leaf::Perform_Ability_ZH);
}
