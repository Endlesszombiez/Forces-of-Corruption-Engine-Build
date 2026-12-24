#include "game/application/space_restore_trace.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/leaf/leaf_fm/leaf_api_fm.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_dh/leaf_api_dh.hpp"
#include "game/behaviors/simple_j/planetary_behavior.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_dx/leaf_api_dx.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ai/the_ai.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_track_definitions.hpp"
// Original names unknown; local layouts follow the assigned disassembly.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstring>
namespace {
#define AAF_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Mode_AAF { std::uint8_t Pad[0x18]; void* Objects; }; AAF_FIELD(Mode_AAF,Objects,0x18);
struct Loop_Ability_AAF { std::uint8_t Pad[0x1a0]; void* Sound; }; AAF_FIELD(Loop_Ability_AAF,Sound,0x1a0);
struct Construction_Event_AAF { std::uint8_t Pad[0x48]; std::uint32_t Object,Type,Owner; };
AAF_FIELD(Construction_Event_AAF,Object,0x48); AAF_FIELD(Construction_Event_AAF,Type,0x4c); AAF_FIELD(Construction_Event_AAF,Owner,0x50);
struct Light_State_AAF { std::uint8_t Pad[8]; std::int32_t State; std::uint8_t Pad0c[0x18]; float Time; std::uint32_t Position[3]; float Angles[3]; std::uint8_t Pad40[0x10]; std::uint32_t Object; };
AAF_FIELD(Light_State_AAF,State,8); AAF_FIELD(Light_State_AAF,Time,0x24); AAF_FIELD(Light_State_AAF,Position,0x28); AAF_FIELD(Light_State_AAF,Angles,0x34); AAF_FIELD(Light_State_AAF,Object,0x50);
struct Light_Object_AAF { std::uint8_t Pad[0x78]; std::uint32_t Position[3]; float Angles[3]; std::uint8_t Pad90[0xd0]; Light_State_AAF* Light; };
AAF_FIELD(Light_Object_AAF,Position,0x78); AAF_FIELD(Light_Object_AAF,Angles,0x84); AAF_FIELD(Light_Object_AAF,Light,0x160);
struct Projectile_Behavior_AAF {std::uint8_t Pad[0x188]; void* Projectile; std::uint8_t Pad190[8]; game_stl::String Bone;};
AAF_FIELD(Projectile_Behavior_AAF,Projectile,0x188); AAF_FIELD(Projectile_Behavior_AAF,Bone,0x198);
struct Projectile_Object_AAF {std::uint8_t Pad[0x2a0]; void* Model; std::uint8_t Pad2a8[0x9b]; std::uint8_t Team;};
AAF_FIELD(Projectile_Object_AAF,Model,0x2a0); AAF_FIELD(Projectile_Object_AAF,Team,0x343);
// 0x50-byte constructor output, rsp+0x20 through rsp+0x6f.
struct Projectile_Record_AAF {void* Source; std::uint8_t Unwritten[0x10]; std::int32_t Bone; std::uint32_t BoneHigh; void* Target; std::uint8_t Pad28[0x10]; void* Projectile; std::uint8_t Tail[0x10];};
AAF_FIELD(Projectile_Record_AAF,Source,0); AAF_FIELD(Projectile_Record_AAF,Bone,0x18); AAF_FIELD(Projectile_Record_AAF,Target,0x20); AAF_FIELD(Projectile_Record_AAF,Projectile,0x38); static_assert(sizeof(Projectile_Record_AAF)==0x50);
struct Ability_Object_AAF {std::uint8_t Pad[0x100]; void* Abilities;}; AAF_FIELD(Ability_Object_AAF,Abilities,0x100);
struct Ability_Behavior_AAF {std::uint8_t Pad[0xa0]; Ability_Object_AAF* Object; void* Target; game_stl::Vector<void*> Objects; game_stl::String Name;};
AAF_FIELD(Ability_Behavior_AAF,Object,0xa0); AAF_FIELD(Ability_Behavior_AAF,Target,0xa8); AAF_FIELD(Ability_Behavior_AAF,Objects,0xb0); AAF_FIELD(Ability_Behavior_AAF,Name,0xc8);
struct Ability_List_AAF {std::uint8_t Pad[8]; std::uint8_t List;}; AAF_FIELD(Ability_List_AAF,List,8);
}
namespace leaf {
std::uint32_t Forward_Activation_AAF(std::uintptr_t action) {return Handle_Activation_ZX(action);}
REIMPL_REPLACE(0x14013ef50,leaf::Forward_Activation_AAF);
void Ensure_Contrast_Definitions_AAF() {
 if(!*engine::ai::Contrast_Field<std::uint64_t,0x140b396c0>())Load_Contrast_Definitions_ZW(engine::ai::Contrast_Field<std::uint64_t,0x140b396a0>(),engine::ai::Contrast_Field<std::uint64_t,0x140b396a8>(),engine::ai::Contrast_Field<void,0x140b396b0>());
}
REIMPL_REPLACE(0x1405f2b50,leaf::Ensure_Contrast_Definitions_AAF);
bool Remove_Ability_And_Loop_Audio_AAF(void* self,void* object,void* target) {
 if(!Named_List_Contains_Object_UB(self,object,target))return false;
 Remove_Named_Ability_Effect_ZS(self,object,target);
 (+[](void*, void*, void*) -> bool { return ::folded::Return_False(); })(self,object,target);
 auto* ability=static_cast<Loop_Ability_AAF*>(Scan_Records_From_Index_Entry(object,0x1f));
 if(ability&&ability->Sound){Set_Object_Loop_Audio_BU(object,0,ability->Sound);if(target)Set_Object_Loop_Audio_BU(target,0,ability->Sound);}return true;
}
REIMPL_REPLACE(0x1406f9dc0,leaf::Remove_Ability_And_Loop_Audio_AAF);
void Start_Event_Construction_AAF(void* self) {
 auto* e=static_cast<Construction_Event_AAF*>(self);
 collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<std::int32_t>(e->Owner));
 void* type=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::int32_t>(e->Type));if(!type)return;
 void* object=::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,e->Object);if(!object)return;
 // Signature from call site 0x1405d78fe: rcx receiver, edx interface 0x29; full RAX tested. R8 is vtable scratch.
 using Query=void*(*)(void*,std::uint32_t);void* construction=(*reinterpret_cast<Query**>(object))[2](object,0x29);
 if(construction)Start_Tactical_Construction_ZY(construction,object,type,static_cast<std::int32_t>(e->Owner),1,1);
}
REIMPL_REPLACE(0x1405d78a0,leaf::Start_Event_Construction_AAF);
void End_Light_Effect_AAF(void*,void* object) {
 if(!object)return;auto* o=static_cast<Light_Object_AAF*>(object);auto* s=o->Light;if(!s||!s->State)return;
 if(s->State!=3){s->State=3;s->Time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
 for(int i=0;i<3;++i)s->Position[i]=o->Position[i];for(int i=0;i<3;++i)s->Angles[i]=o->Angles[i];
 s->Angles[0]=Wrap_Degrees_To_0_360(s->Angles[0]);s->Angles[1]=Wrap_Degrees_To_0_360(s->Angles[1]);s->Angles[2]=Wrap_Degrees_To_0_360(s->Angles[2]);}
 if(s->Object!=0x3fffff){void* effect=::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,s->Object);if(effect)Destroy_Object_ZI(effect,1);s->Object=0x3fffff;}
}
REIMPL_REPLACE(0x14063ee80,leaf::End_Light_Effect_AAF);
bool Spawn_Named_Projectile_AAF(void* self,void* source,void* target) {
 if(!source||!target)return false;auto* s=static_cast<Projectile_Behavior_AAF*>(self);void* projectile=s->Projectile;if(!projectile)return false;
 auto* object=static_cast<Projectile_Object_AAF*>(source);std::int32_t bone=-1;
 if(object->Model&&s->Bone.Size)bone=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(object->Model),s->Bone.c_str());
 Projectile_Record_AAF record;Construct_Object_Scale_Record_WS(&record,nullptr);record.Bone=bone;record.Source=source;record.Projectile=projectile;record.Target=target;
 bool result=Spawn_Projectile_ZU(&record)!=nullptr;if(result)Set_Interface_46_Value(static_cast<GameObjectClass*>(source),0x40);
 if(static_cast<Projectile_Object_AAF*>(target)->Team!=0xff)Destroy_Object_ZI(target,1);return result;
}
REIMPL_REPLACE(0x14071a200,leaf::Spawn_Named_Projectile_AAF);
std::uint32_t Execute_Ability_With_Objects_AAF(void* self,void* object,void* target,const void* objects) {
 if(!object)return 0;auto* s=static_cast<Ability_Behavior_AAF*>(self);s->Object=static_cast<Ability_Object_AAF*>(object);s->Target=target;
 auto* input=static_cast<const game_stl::Vector<void*>*>(objects);
 if(&s->Objects!=input){const auto bytes=reinterpret_cast<std::uintptr_t>(input->Last)-reinterpret_cast<std::uintptr_t>(input->First);if((bytes>>3)>s->Objects.capacity())Reset_Qword_Capacity_SW(&s->Objects,bytes>>3);std::memmove(s->Objects.First,input->First,bytes);s->Objects.Last=s->Objects.First+(bytes>>3);}
 auto* abilities=static_cast<Ability_List_AAF*>(s->Object->Abilities);if(!abilities)return 0;
 return Execute_Named_Ability_ZX(&abilities->List,s->Name.c_str(),target,0);
}
REIMPL_REPLACE(0x14071f2e0,leaf::Execute_Ability_With_Objects_AAF);
}

#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
namespace {
template<class Fn> Fn Slot_AAF(void* object,std::size_t slot){return (*reinterpret_cast<Fn**>(object))[slot];}
struct Pair_Type_AAF {std::uint8_t Pad[0x90];void* First;std::uint8_t Pad98[0x18];void* Second;};
AAF_FIELD(Pair_Type_AAF,First,0x90);AAF_FIELD(Pair_Type_AAF,Second,0xb0);
struct Pair_Object_AAF {void** Vtable;std::uint8_t Pad08[0x50];std::int32_t Owner;std::uint32_t OriginalOwner;std::uint8_t Pad60[0x238];void* Type;std::uint8_t Pad2a0[0x9b];std::uint8_t Interface9;std::uint8_t Pad33c[0x78];std::uint8_t Busy;};
AAF_FIELD(Pair_Object_AAF,Owner,0x58);AAF_FIELD(Pair_Object_AAF,OriginalOwner,0x5c);AAF_FIELD(Pair_Object_AAF,Type,0x298);AAF_FIELD(Pair_Object_AAF,Interface9,0x33b);AAF_FIELD(Pair_Object_AAF,Busy,0x3b4);
struct Pair_Behavior_AAF {void* Vtable;void* Callback;Pair_Type_AAF* Type;Pair_Object_AAF* First;Pair_Object_AAF* Second;void* FirstType;void* SecondType;std::uint32_t FirstOwner;std::uint32_t SecondOwner;};
AAF_FIELD(Pair_Behavior_AAF,Callback,8);AAF_FIELD(Pair_Behavior_AAF,Type,0x10);AAF_FIELD(Pair_Behavior_AAF,First,0x18);AAF_FIELD(Pair_Behavior_AAF,Second,0x20);AAF_FIELD(Pair_Behavior_AAF,FirstType,0x28);AAF_FIELD(Pair_Behavior_AAF,SecondType,0x30);AAF_FIELD(Pair_Behavior_AAF,FirstOwner,0x38);AAF_FIELD(Pair_Behavior_AAF,SecondOwner,0x3c);
struct Position_Object_AAF {std::uint8_t Pad[0x78];float Position[3];};AAF_FIELD(Position_Object_AAF,Position,0x78);
struct Move_Behavior_AAF {std::uint8_t Pad[0xa0];void* Source;void* Target;game_stl::Vector<void*> Objects;std::int32_t Mode;float Speed;std::uint8_t Padd0[0x14];std::uint8_t ChangeState,Resume,FlagE6,Done,WasActive,Tracking;std::uint8_t Padea[2];float Distance;std::int32_t Retries;};
AAF_FIELD(Move_Behavior_AAF,Source,0xa0);AAF_FIELD(Move_Behavior_AAF,Target,0xa8);AAF_FIELD(Move_Behavior_AAF,Objects,0xb0);AAF_FIELD(Move_Behavior_AAF,Mode,0xc8);AAF_FIELD(Move_Behavior_AAF,Speed,0xcc);AAF_FIELD(Move_Behavior_AAF,ChangeState,0xe4);AAF_FIELD(Move_Behavior_AAF,Resume,0xe5);AAF_FIELD(Move_Behavior_AAF,FlagE6,0xe6);AAF_FIELD(Move_Behavior_AAF,Done,0xe7);AAF_FIELD(Move_Behavior_AAF,WasActive,0xe8);AAF_FIELD(Move_Behavior_AAF,Tracking,0xe9);AAF_FIELD(Move_Behavior_AAF,Distance,0xec);AAF_FIELD(Move_Behavior_AAF,Retries,0xf0);
void Copy_Objects_AAF(game_stl::Vector<void*>& out,const game_stl::Vector<void*>* input){if(&out==input)return;const auto bytes=reinterpret_cast<std::uintptr_t>(input->Last)-reinterpret_cast<std::uintptr_t>(input->First);if((bytes>>3)>out.capacity())leaf::Reset_Qword_Capacity_SW(&out,bytes>>3);std::memmove(out.First,input->First,bytes);out.Last=out.First+(bytes>>3);}
}
namespace leaf {
bool Begin_Object_Pair_AAF(void* self,const void* objects){
 auto* s=static_cast<Pair_Behavior_AAF*>(self);if(!s->Type)return false;auto* v=static_cast<const game_stl::Vector<Pair_Object_AAF*>*>(objects);Pair_Object_AAF* first=nullptr;Pair_Object_AAF* second=nullptr;
 for(auto* it=v->First;it!=v->Last;++it){auto* object=*it;if(object->Type==s->Type->First)first=object;else if(object->Type==s->Type->Second)second=object;}
 if(!first||!second||!::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(first))||!::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(second))||first->Owner==second->Owner)return false;
 if(!collision::Find_Owner_By_Index(::players::Primary_Field<void>(),first->Owner))return false;
 void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),first->Owner);
 if(!leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(player),second->Owner))return false;
 // Signatures from call sites 0x1406ac871/89c: RCX object, EDX=9; RAX interface. 0x1406ac87a/8a5: RCX interface only (R8/RDX are slot-address scratch).
 auto stop=[](Pair_Object_AAF* o){if(o->Interface9!=0xff){void* i=Slot_AAF<void*(*)(void*,std::uint32_t)>(o,2)(o,9);Slot_AAF<void(*)(void*)>(i,24)(i);}o->Busy=1;};stop(first);stop(second);
 s->First=first;s->Second=second;s->FirstType=first->Type;s->SecondType=second->Type;s->FirstOwner=first->OriginalOwner;s->SecondOwner=second->OriginalOwner;Separate_Object_Pair_ZT(self);
 // Signature from call site 0x1406ac8ee: RCX callback, RDX self; no result read, slot 0.
 Slot_AAF<void(*)(void*,void*)>(s->Callback,0)(s->Callback,self);return true;
}
REIMPL_REPLACE(0x1406ac780,leaf::Begin_Object_Pair_AAF);
void Update_Move_Progress_AAF(void* self){
 auto* s=static_cast<Move_Behavior_AAF*>(self);if(!s->Source||!s->Target||s->Done==1)return;
 // Signatures from call sites 0x1405eaaf0/b23: RCX and R8 source, EDX=1; RAX interface. At 0x1405eab00/bba RCX interface, EDX=0; AL tested (R8 scratch at first call).
 if(s->Mode!=1&&s->Mode!=2)return;
 void* locomotor=Slot_AAF<void*(*)(void*,std::uint32_t,void*)>(s->Source,2)(s->Source,1,s->Source);if(!locomotor){s->Done=1;return;}
 if(s->Mode==2){if(!Slot_AAF<bool(*)(void*,std::uint32_t)>(locomotor,56)(locomotor,0))s->Done=1;return;}
 float point[4];
 if(s->Tracking==1){if(reimpl::original<std::uint8_t(*)(void*)>(0x14039ae20)(s->Target)==1){Direction_To_Euler_BV(point,static_cast<Position_Object_AAF*>(s->Source)->Position,static_cast<Position_Object_AAF*>(s->Target)->Position);point[0]=0;point[1]=0;Set_Object_Position_Pair(s->Source,point);return;}
 s->Tracking=0;if(!Find_Candidate_Point_KT(self,point)||!Issue_Move_Command_ZV(self,point))s->Done=1;return;}
 if(!Slot_AAF<bool(*)(void*,std::uint32_t)>(locomotor,56)(locomotor,0)){s->Done=1;return;}
 auto* a=static_cast<Position_Object_AAF*>(s->Source);auto* b=static_cast<Position_Object_AAF*>(s->Target);float y=b->Position[1]-a->Position[1],x=b->Position[0]-a->Position[0],z=b->Position[2]-a->Position[2];float distance=x*x+y*y+z*z;
 // COMISS/JBE includes unordered, so NaN also takes this store path.
 if(!(distance>s->Distance+10.0f)){s->Distance=distance;return;}if(s->Retries>=3){s->Done=1;return;}
 s->Distance=0;Lock_Current_Orders_ZH(s->Source,0);if(s->Resume==1)reimpl::original<void(*)(void*)>(0x14038f8d0)(s->Source);if(s->Speed>0)reimpl::original<void(*)(void*)>(0x14038f8b0)(s->Source);Update_Flag_E9(self);++s->Retries;
}
REIMPL_REPLACE(0x1405eaab0,leaf::Update_Move_Progress_AAF);
bool Begin_Move_Command_AAF(void* self,void* source,void* target,const void* objects){
 if(!source)return false;auto* s=static_cast<Move_Behavior_AAF*>(self);s->Source=source;s->Target=target;Copy_Objects_AAF(s->Objects,static_cast<const game_stl::Vector<void*>*>(objects));if(GameObject_Has_Active_Locomotion_PF(s->Source)==1)return false;
 // Signatures from call sites 0x1405e9d9c/e6a/e95: RCX source, EDX=1. Slots 66 (0x1405e9daa/ea6) return AL; slots 64/65 (0x1405e9e78/eb6) consume only RCX, RDX is vtable scratch.
 auto query=[&](){return Slot_AAF<void*(*)(void*,std::uint32_t)>(s->Source,2)(s->Source,1);};
 void* locomotor=query();if(locomotor)s->WasActive=Slot_AAF<std::uint8_t(*)(void*)>(locomotor,66)(locomotor);
 // Signature from call sites 0x1405e9dc9/e35: RCX game mode only, full RAX used, slot 69.
 auto system=[](){void* mode=*engine::modes::Manager_Field<void*,0x38>();return Slot_AAF<void*(*)(void*)>(mode,69)(mode);};
 if(s->ChangeState==1){if(void* sys=system())Change_Locomotor_State_ZL(s->Source,sys,0);}
 float point[4];bool success=false;if(s->Mode==1)success=Update_Flag_E9(self)!=0;else if(s->Mode==2&&Find_Random_Clear_Position_MU(self,point))success=Issue_Move_Command_ZV(self,point);
 if(success){locomotor=query();if(locomotor&&Slot_AAF<std::uint8_t(*)(void*)>(locomotor,66)(locomotor)==1)Slot_AAF<void(*)(void*)>(locomotor,65)(locomotor);return true;}
 if(s->ChangeState==1){if(void* sys=system()){Change_Locomotor_State_ZL(s->Source,sys,1);if(s->WasActive==1){locomotor=query();if(locomotor)Slot_AAF<void(*)(void*)>(locomotor,64)(locomotor);}}}return false;
}
REIMPL_REPLACE(0x1405e9ce0,leaf::Begin_Move_Command_AAF);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/statics/singletons.hpp"
#include <bit>
namespace {
struct Dynamic_Pointers_AAF {void* Vtable;void** Data;std::int32_t Count;std::uint32_t Capacity;};AAF_FIELD(Dynamic_Pointers_AAF,Data,8);AAF_FIELD(Dynamic_Pointers_AAF,Count,0x10);AAF_FIELD(Dynamic_Pointers_AAF,Capacity,0x14);
struct Notify_Type_AAF {std::uint8_t Pad[0x1a00];float Radius;};AAF_FIELD(Notify_Type_AAF,Radius,0x1a00);
struct Notify_Object_AAF {std::uint8_t Pad[0x38];std::uint8_t Signals;std::uint8_t Pad39[0x3f];float Position[3];std::uint8_t Pad84[0x214];Notify_Type_AAF* Type;std::uint8_t Pad2a0[0x90];std::uint8_t Category;std::uint8_t Pad331[0x6f];std::uint8_t Flags;};
AAF_FIELD(Notify_Object_AAF,Signals,0x38);AAF_FIELD(Notify_Object_AAF,Position,0x78);AAF_FIELD(Notify_Object_AAF,Type,0x298);AAF_FIELD(Notify_Object_AAF,Category,0x330);AAF_FIELD(Notify_Object_AAF,Flags,0x3a0);
struct Signal_Interface_AAF {std::uint8_t Pad[0x18];std::uint8_t Listener;};AAF_FIELD(Signal_Interface_AAF,Listener,0x18);
struct Formation_Owner_AAF {void* Vtable;game_stl::Vector<void*> Formations;};AAF_FIELD(Formation_Owner_AAF,Formations,8);
struct Radial_Behavior_AAF {std::uint8_t Pad[0x148];void* Effect;std::uint8_t Pad150[0x28];float Duration;std::uint8_t Pad17c[0xc];void* Projectile;std::int32_t Count;};
AAF_FIELD(Radial_Behavior_AAF,Effect,0x148);AAF_FIELD(Radial_Behavior_AAF,Duration,0x178);AAF_FIELD(Radial_Behavior_AAF,Projectile,0x188);AAF_FIELD(Radial_Behavior_AAF,Count,0x190);
struct Deployment_AAF {std::uint8_t Pad[8];std::int32_t State;std::uint8_t Pad0c[0xc];void** Units;std::int32_t UnitCount;std::uint32_t UnitCapacity;std::uint8_t Pad28[8];void** Other;std::int32_t OtherCount;std::uint32_t OtherCapacity;std::int32_t Count;};
AAF_FIELD(Deployment_AAF,State,8);AAF_FIELD(Deployment_AAF,Units,0x18);AAF_FIELD(Deployment_AAF,UnitCount,0x20);AAF_FIELD(Deployment_AAF,UnitCapacity,0x24);AAF_FIELD(Deployment_AAF,Other,0x30);AAF_FIELD(Deployment_AAF,OtherCount,0x38);AAF_FIELD(Deployment_AAF,OtherCapacity,0x3c);AAF_FIELD(Deployment_AAF,Count,0x40);
struct Deployment_Object_AAF {std::uint8_t Pad[0x1f0];Deployment_AAF* Deployment;};AAF_FIELD(Deployment_Object_AAF,Deployment,0x1f0);
struct Path_Node_AAF {void* Vtable;std::uint8_t Pad08[8];void* Graph;std::uint8_t Pad18[0x18];float Position[3];};AAF_FIELD(Path_Node_AAF,Graph,0x10);AAF_FIELD(Path_Node_AAF,Position,0x30);
struct Path_Behavior_AAF {std::uint8_t Pad[0x40];std::uint8_t Failed;std::uint8_t Pad41[7];void* Target;float Radius;std::uint8_t Pad54;std::uint8_t Pending;std::uint8_t Pad56[0x12];float Position[3];std::uint8_t Pad74[4];Path_Node_AAF* Start;Path_Node_AAF* End;};
AAF_FIELD(Path_Behavior_AAF,Failed,0x40);AAF_FIELD(Path_Behavior_AAF,Target,0x48);AAF_FIELD(Path_Behavior_AAF,Radius,0x50);AAF_FIELD(Path_Behavior_AAF,Pending,0x55);AAF_FIELD(Path_Behavior_AAF,Position,0x68);AAF_FIELD(Path_Behavior_AAF,Start,0x78);AAF_FIELD(Path_Behavior_AAF,End,0x80);
struct Path_Mode_AAF {std::uint8_t Pad[0xf0];void* Map;};AAF_FIELD(Path_Mode_AAF,Map,0xf0);
// Stack record rsp+0x40..0x97; ctor writes through +0x50.
struct Path_Request_AAF {void* Graph;void* Start;void* End;std::uint8_t Pad18[0x30];float Radius;float Weight;std::uint32_t Mask;std::uint32_t Padding;};
AAF_FIELD(Path_Request_AAF,Graph,0);AAF_FIELD(Path_Request_AAF,Start,8);AAF_FIELD(Path_Request_AAF,End,0x10);AAF_FIELD(Path_Request_AAF,Radius,0x48);AAF_FIELD(Path_Request_AAF,Weight,0x4c);AAF_FIELD(Path_Request_AAF,Mask,0x50);static_assert(sizeof(Path_Request_AAF)==0x58);
void Release_Path_Node_AAF(Path_Node_AAF*& node){if(node){
 // Signature from call sites 0x14073bc83/bc99/be10/be26/beb6: RCX node only; slot 1, result ignored.
 Slot_AAF<void(*)(void*)>(node,1)(node);node=nullptr;}}
}
namespace leaf {
bool Remove_Contained_Unit_AAF(void*,void* object,void* members,void* source,std::int32_t category){
 if(!object)return false;auto* list=static_cast<Dynamic_Pointers_AAF*>(members);void* notification=nullptr;
 // Signature from call site 0x1404bb4da: RCX source, EDX=3, R8 members and R9 source are untouched entry arguments; full RAX used.
 if(source)notification=Slot_AAF<void*(*)(void*,std::uint32_t,void*,void*)>(source,2)(source,3,members,source);
 std::int32_t index=0;for(;index<list->Count;++index)if(list->Data[index]&&list->Data[index]==object)break;if(index==list->Count)return false;
 auto* o=static_cast<Notify_Object_AAF*>(object);float radius=o->Type->Radius;
 if(!(0.0f<radius)){if(notification)static_cast<PlanetaryBehaviorClass*>(notification)->PlanetaryBehaviorClass::Detach_Listed_Sender(object);}
 else if(source){auto* found=static_cast<Dynamic_Pointers_AAF*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,3,-1,-1,static_cast<Notify_Object_AAF*>(source)->Position,radius,0x7fffffff,-1));if(found)for(std::int32_t i=0;i<found->Count;++i){void* unit=found->Data[i];if(!unit)continue;
 // Signature from call site 0x1404bb5f7: RCX unit, EDX=3; full RAX used, remaining volatile arguments unspecified.
 void* receiver=Slot_AAF<void*(*)(void*,std::uint32_t)>(unit,2)(unit,3);if(receiver)reimpl::original<void(*)(void*,void*)>(0x1403fd9e0)(receiver,object);}}
 if(category!=-1){o->Category=static_cast<std::uint8_t>(category);Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&o->Signals,0x25,0);}
 bool result=Erase_Pointer_Vector_BP(list,index);if(notification)Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),&o->Signals,&static_cast<Signal_Interface_AAF*>(notification)->Listener,0x28);
 if(!(o->Flags&2))Destroy_Object_ZI(object,1);return result;
}
REIMPL_REPLACE(0x1404bb4a0,leaf::Remove_Contained_Unit_AAF);
void Update_Formations_AAF(void* self){
 auto* s=static_cast<Formation_Owner_AAF*>(self);game_stl::Vector<void*> expired{};std::uint32_t next=1;std::uint64_t index=0;
 while(index<s->Formations.size()){void* formation=s->Formations.First[index];
 // Signature from call site 0x140426f25: RCX formation, EDX index; no result read, slot 5. 0x140426f5e: RCX formation, RDX peer; no result read, slot 9.
 Slot_AAF<void(*)(void*,std::uint32_t)>(formation,5)(formation,static_cast<std::uint32_t>(index));for(std::int32_t j=static_cast<std::int32_t>(next);j<static_cast<std::int32_t>(s->Formations.size());++j)Slot_AAF<void(*)(void*,void*)>(formation,9)(formation,s->Formations.First[j]);
 if(leaf_dx::All_Items10_Satisfy_Predicate(formation)){if(expired.Last!=expired.End)*expired.Last++=formation;else Insert_Qword_SV(&expired,expired.Last,&formation);}else Erase_Idle_Formations_UR(formation);index=next++;}
 const auto count=expired.size();for(std::uint32_t i=0;i<count;++i){void* formation=expired.First[i];if(!formation)continue;Clear_Formation_Orders_ZV(formation);
 // Signature from call site 0x14042701c: RCX formation, EDX flags=1, deleting destructor slot 0.
 Slot_AAF<void*(*)(void*,std::uint32_t)>(formation,0)(formation,1);
 for(auto* it=s->Formations.First;it!=s->Formations.Last;++it)if(*it==formation){std::memmove(it,it+1,static_cast<std::size_t>(s->Formations.Last-(it+1))*8);--s->Formations.Last;break;}}
 if(expired.First)game_stl::Free_Storage(&expired);
}
REIMPL_REPLACE(0x140426eb0,leaf::Update_Formations_AAF);
bool Spawn_Radial_Projectiles_AAF(void* self,void* object){
 auto* s=static_cast<Radial_Behavior_AAF*>(self);void* projectile=s->Projectile;float step=360.0f/static_cast<float>(s->Count);Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x3d);
 if(s->Effect)reimpl::original<bool(*)(void*,void*,void*)>(0x14048e810)(self,object,s->Effect);
 const float radians=(3.1415927410125732f*2.0f)/360.0f;
 for(std::int32_t i=0;i<s->Count;++i){float angle=(static_cast<float>(i)*step)*radians;bool small=(std::bit_cast<std::uint32_t>(angle)&0x7f800000)<=0x1d000000;float sine=small?angle:foundation::Sine(angle);float cosine=small?1.0f:foundation::Cosine(angle);
 float zero=0.0f;float x=(((cosine*zero-sine)*zero+(sine*zero+cosine))+zero*zero)*200.0f+static_cast<Position_Object_AAF*>(object)->Position[0];float y=(((cosine-sine*zero)*zero+(cosine*zero+sine))+zero*zero)*200.0f+static_cast<Position_Object_AAF*>(object)->Position[1];float z=(((cosine*zero-sine*zero)*zero+(cosine*zero+sine*zero))+zero)*200.0f+static_cast<Position_Object_AAF*>(object)->Position[2];
 Projectile_Record_AAF record;Construct_Object_Scale_Record_WS(&record,nullptr);record.Source=object;float point[3]{x,y,z};std::memcpy(&record.Pad28,point,sizeof point);record.Projectile=projectile;void* spawned=Spawn_Projectile_ZU(&record);if(!spawned)return false;
 // Signature from call site 0x140718d35: RCX spawned object, EDX=0x34; R8 is vtable scratch; full RAX used.
 void* animation=Slot_AAF<void*(*)(void*,std::uint32_t)>(spawned,2)(spawned,0x34);if(!animation)return false;Schedule_Animation_YM(animation,spawned,0x3fffff,s->Duration,1,0.0f);}
 return true;
}
REIMPL_REPLACE(0x140718ad0,leaf::Spawn_Radial_Projectiles_AAF);
bool Clear_Deployment_AAF(void* self,void* object){
 float zero[3]{0,0,0};Perform_Ability_ZH(object,0x26,0,zero,-1,0x3fffff);auto* d=static_cast<Deployment_Object_AAF*>(object)->Deployment;bool active;
 if(!d){Perform_Ability_ZH(object,0x26,0,zero,-1,0x3fffff);active=Has_Positive_Count_SB(self);}else{
 if(GameObject_Can_Move_OT(object)&&d->Count>0){for(std::int32_t i=0;i<d->UnitCount;++i){void* unit=d->Units[i];void* signals=unit?&static_cast<Notify_Object_AAF*>(unit)->Signals:nullptr;void* listener=self?&static_cast<Signal_Interface_AAF*>(self)->Listener:nullptr;Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,listener,0x28);Take_Damage_ZT(unit,1,(0x1.e848p+19f),nullptr,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);}
 auto free=[](void**& data,std::int32_t& count,std::uint32_t& capacity){if(!data)return;if(capacity&0x80000000){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,data);}else reimpl::call<void>(0x140769c94,data,std::uint64_t{0});capacity&=0x80000000;data=nullptr;count=0;};
 free(d->Units,d->UnitCount,d->UnitCapacity);Regroup_Deployment_ZW(self,object);free(d->Units,d->UnitCount,d->UnitCapacity);free(d->Other,d->OtherCount,d->OtherCapacity);d->Count=0;}
 Perform_Ability_ZH(object,0x26,0,zero,-1,0x3fffff);d->State=0;active=Has_Positive_Count_SB(self);}
 // Signature from call site 0x14058fb5f: RCX self only, slot 24, no result read.
 if(!active)Slot_AAF<void(*)(void*)>(self,24)(self);return false;
}
REIMPL_REPLACE(0x14058f890,leaf::Clear_Deployment_AAF);
void Recompute_Group_Path_AAF(void* self,std::uint8_t refresh){
 auto* s=static_cast<Path_Behavior_AAF*>(self);s->Pending=0;
 auto move=[&](std::uint8_t flag){if(s->Target)Issue_Attack_Order_To_Members_ZY(self,s->Target,flag);else Move_Group_To_Position_ZX(self,s->Position,flag);};
 if(s->Start==s->End){Release_Path_Node_AAF(s->Start);Release_Path_Node_AAF(s->End);move(0);return;}
 void* mode=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self));Path_Request_AAF request;reimpl::original<void*(*)(void*)>(0x1405a6700)(&request);request.Graph=reimpl::original<void*(*)(void*)>(0x1405f7020)(static_cast<Path_Mode_AAF*>(mode)->Map);
 // Signatures from call sites 0x14073bcf7/bd09: RCX path node, slot 8; RDX vtable scratch; full RAX used. 0x14073bd3e: RCX mode, slot 48; EAX used.
 request.Start=Slot_AAF<void*(*)(void*)>(s->Start,8)(s->Start);request.End=Slot_AAF<void*(*)(void*)>(s->End,8)(s->End);request.Radius=s->Radius*2.0f;request.Weight=1.0f;request.Mask=Slot_AAF<std::uint32_t(*)(void*)>(mode,48)(mode);
 game_stl::Vector<Path_Node_AAF*> path{};
 void* finder=engine::modes::Land_Region_Pathfinder();
 if(!Find_Graph_Path_WJ(finder,&request,&path))s->Failed=1;else{const auto count=path.size();if(static_cast<std::uint32_t>(count)==2){Release_Path_Node_AAF(s->Start);Release_Path_Node_AAF(s->End);move(refresh);}else{auto* next=count>1?path.First[1]:nullptr;Move_Group_To_Position_ZX(self,&next->Position[0],refresh);void* graph=s->Start->Graph;next=path.size()>1?path.First[1]:nullptr;
 // Signature from call site 0x14073be9f: RCX graph, RDX next node; full RAX used, slot 10. 0x14073bec8: RCX new node only, add-reference slot 0, no result read.
 auto* node=static_cast<Path_Node_AAF*>(Slot_AAF<void*(*)(void*,void*)>(graph,10)(graph,next));if(s->Start!=node){Release_Path_Node_AAF(s->Start);s->Start=node;if(node)Slot_AAF<void(*)(void*)>(node,0)(node);}}}
 if(path.First)game_stl::Free_Storage(&path);Clear_Record_Vectors_LS_Entry(&request);
}
REIMPL_REPLACE(0x14073bc50,leaf::Recompute_Group_Path_AAF);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
namespace {
struct Ribbon_Definition_AAF {std::uint8_t Pad[0x60];game_stl::String Name;std::uint8_t Tail[0x88];};AAF_FIELD(Ribbon_Definition_AAF,Name,0x60);static_assert(sizeof(Ribbon_Definition_AAF)==0x108);
struct Ribbon_Behavior_AAF {std::uint8_t Pad[8];std::int32_t State;std::uint8_t Pad0c[4];Ribbon_Definition_AAF* Definitions;};AAF_FIELD(Ribbon_Behavior_AAF,State,8);AAF_FIELD(Ribbon_Behavior_AAF,Definitions,0x10);
struct Ribbon_Track_AAF {std::uint8_t Pad[0x58];std::uint8_t Removed;};AAF_FIELD(Ribbon_Track_AAF,Removed,0x58);
struct Ribbon_AAF {std::uint8_t Pad[0x80];Ribbon_Track_AAF* Track;};AAF_FIELD(Ribbon_AAF,Track,0x80);
struct Modal_State_AAF {std::uint8_t Pad[2];std::uint8_t Active;std::uint8_t Pad03[0xb];std::uint16_t Flags0e;std::uint8_t Flag10;std::uint8_t Pad11[0xb];std::uint32_t Value1c;std::uint16_t Flags20;std::uint8_t Flag22;std::uint8_t Pad23[5];void* Owner;void* Object;void* Render38;void* Render40;void* Render48;std::uint8_t Pad50[8];std::uint8_t Camera,Counted,ReloadA,ReloadB;std::uint8_t Pad5c[0xd];std::uint8_t Flag69;std::uint8_t Pad6a[2];std::int32_t Index;void* Value70;void* Value78;std::uint8_t Flags80[4];};
AAF_FIELD(Modal_State_AAF,Active,2);AAF_FIELD(Modal_State_AAF,Flags0e,0xe);AAF_FIELD(Modal_State_AAF,Flag10,0x10);AAF_FIELD(Modal_State_AAF,Value1c,0x1c);AAF_FIELD(Modal_State_AAF,Flags20,0x20);AAF_FIELD(Modal_State_AAF,Flag22,0x22);AAF_FIELD(Modal_State_AAF,Owner,0x28);AAF_FIELD(Modal_State_AAF,Object,0x30);AAF_FIELD(Modal_State_AAF,Render38,0x38);AAF_FIELD(Modal_State_AAF,Render40,0x40);AAF_FIELD(Modal_State_AAF,Render48,0x48);AAF_FIELD(Modal_State_AAF,Camera,0x58);AAF_FIELD(Modal_State_AAF,Counted,0x59);AAF_FIELD(Modal_State_AAF,ReloadA,0x5a);AAF_FIELD(Modal_State_AAF,ReloadB,0x5b);AAF_FIELD(Modal_State_AAF,Flag69,0x69);AAF_FIELD(Modal_State_AAF,Index,0x6c);AAF_FIELD(Modal_State_AAF,Value70,0x70);AAF_FIELD(Modal_State_AAF,Value78,0x78);AAF_FIELD(Modal_State_AAF,Flags80,0x80);
struct Camera_Mode_AAF {std::uint8_t Pad[0x18];void* Registry;std::uint8_t Pad20[0x70];void* Camera;std::uint8_t Pad98[0x160];std::int32_t Follow;std::uint8_t Pad1fc[0x134];void* Transition;};
AAF_FIELD(Camera_Mode_AAF,Registry,0x18);AAF_FIELD(Camera_Mode_AAF,Camera,0x90);AAF_FIELD(Camera_Mode_AAF,Follow,0x1f8);AAF_FIELD(Camera_Mode_AAF,Transition,0x330);
struct Camera_Node_AAF {std::uint8_t Pad[8];Camera_Node_AAF* Next;std::uint8_t Pad10[8];std::uint8_t* ObjectLink;};AAF_FIELD(Camera_Node_AAF,Next,8);AAF_FIELD(Camera_Node_AAF,ObjectLink,0x18);
struct Camera_List_AAF {std::uint8_t Pad[0x10];Camera_Node_AAF* First;std::uint8_t Pad18[0x18];std::int32_t Count;std::uint8_t Pad34[4];std::int32_t Index;std::uint8_t Pad3c[4];Camera_Node_AAF* Current;};AAF_FIELD(Camera_List_AAF,First,0x10);AAF_FIELD(Camera_List_AAF,Count,0x30);AAF_FIELD(Camera_List_AAF,Index,0x38);AAF_FIELD(Camera_List_AAF,Current,0x40);
struct Id_Object_AAF {std::uint8_t Pad[0x50];std::uint32_t Id;};AAF_FIELD(Id_Object_AAF,Id,0x50);
}
namespace leaf {
void Update_State_Ribbon_AAF(void* self,void** ribbon,const float* point,std::int32_t state,void* terrain){
 if(!ribbon)return;auto* s=static_cast<Ribbon_Behavior_AAF*>(self);auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());std::uint8_t blocked=static_cast<std::uint8_t>(GameModeClass_Grid_Point_OJ(*engine::modes::Manager_Field<void*,0x38>(),player,point,0))& engine::visibility::Fog_Of_War_Enabled();
 if(*ribbon){if(!blocked&&s->State==state){Append_Holder_Ribbon_Point_YD(*ribbon,point);if(*ribbon)return;}else{Append_Holder_Ribbon_Point_YD(*ribbon,point);auto* old=static_cast<Ribbon_AAF*>(*ribbon);if(old->Track){old->Track->Removed=1;old=static_cast<Ribbon_AAF*>(*ribbon);}if(old){Destroy_Named_Reference_NL(old);reimpl::call<void>(0x140769c94,old,std::uint64_t{0x88});}*ribbon=nullptr;}}
 if(!blocked){*ribbon=Find_Terrain_Track_ZP(&engine::graphics::Track_Effects(),&s->Definitions[state].Name);if(*ribbon){auto* r=static_cast<Ribbon_AAF*>(*ribbon);if(r->Track&&terrain)Attach_Terrain_Track_MM(terrain,r->Track);Append_Holder_Ribbon_Point_YD(*ribbon,point);}}
}
REIMPL_REPLACE(0x1405f03a0,leaf::Update_State_Ribbon_AAF);
void Clear_Modal_State_AAF(void* self){
 auto* s=static_cast<Modal_State_AAF*>(self);if(s->Object){if(s->Counted){s->Counted=0;auto value=static_cast<std::int32_t>(*engine::ui::Input_Disable_Count_Field<std::uint32_t>()-1);*engine::ui::Input_Disable_Count_Field<std::int32_t>()=value<0?0:value;}
 if(s->Camera){s->Camera=0;*engine::ui::Command_Bar_Field<std::uint8_t,0x269b>()=0;*engine::ui::Command_Bar_Field<std::uint8_t,0x2699>()=0;Refresh_Tactical_Viewport_ZN(engine::ui::Command_Bar_At<void,0x140b27f60>(),1);reimpl::original<void(*)(void*,std::uint8_t)>(0x14001fa90)(engine::ui::Command_Bar_At<void,0x140b27f60>(),1);}
 if(s->ReloadA){s->ReloadA=0;*engine::ui::Command_Bar_Field<std::uint8_t,0xe03>()=1;}if(s->ReloadB){s->ReloadB=0;*engine::ui::Command_Bar_Field<std::uint8_t,0xe00>()=1;}}
 s->Flags80[1]=0;s->Flags80[2]=0;
 void* ai=engine::ai::Get_The_AI();
 Set_Indexed_Byte_RW(ai,static_cast<std::uint8_t>(!s->Flags80[2]),3);s->Object=nullptr;Remove_From_Six_Render_Lists_CE(s->Owner,s->Render38);Remove_From_Six_Render_Lists_CE(s->Owner,s->Render40);Remove_From_Six_Render_Lists_CE(s->Owner,s->Render48);
 s->Flags20=0;s->Camera=0;s->Counted=0;s->ReloadA=0;s->ReloadB=0;s->Flags0e=0;s->Flag69=0;s->Index=-1;s->Value70=nullptr;s->Value78=nullptr;s->Flags80[0]=0;s->Active=0;s->Flag22=0;s->Flag10=0;s->Flags80[3]=0;s->Value1c=0;
}
REIMPL_REPLACE(0x14044b130,leaf::Clear_Modal_State_AAF);
void Update_Mode_Camera_AAF(void* self,float delta){
 auto* s=static_cast<Camera_Mode_AAF*>(self);if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())){Set_Transition_State2_UB(s->Transition,1);Update_Camera_Transition_ZX(s->Transition,delta);Apply_Tactical_Camera_RP(s->Transition,s->Camera);Sample_And_Apply_Camera_ZN(engine::camera::Motion_Field<void,0x0>(),s->Camera);Update_Modal_Effects_XN(engine::ui::Modal_State(),delta);}
 else{if(s->Follow!=-1){void* object=::collision::Find_Object_By_Id(s->Registry,static_cast<std::uint32_t>(s->Follow));bool found=false;if(object){auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());auto* list=reinterpret_cast<Camera_List_AAF*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects),player));if(list&&list->Count>0){if(list->Index==-1){list->Index=0;list->Current=list->Current->Next;}else if(list->Index){list->Current=list->First;list->Index=0;}auto* link=list->Current->ObjectLink;auto* head=link?reinterpret_cast<Id_Object_AAF*>(link-0x18):nullptr;if(head&&head->Id==static_cast<std::uint32_t>(s->Follow)){float pair[2]{static_cast<Position_Object_AAF*>(object)->Position[0],static_cast<Position_Object_AAF*>(object)->Position[1]};reimpl::original<void(*)(void*,const float*)>(0x1402d03d0)(s->Transition,pair);found=true;}}}if(!found){*engine::camera::Motion_Field<std::uint8_t,0x349>()=0;s->Follow=-1;}}
 Update_Modal_Effects_XN(engine::ui::Modal_State(),delta);Update_Camera_Transition_ZX(s->Transition,delta);Apply_Tactical_Camera_RP(s->Transition,s->Camera);}
 Accumulate_Grid_Selection_TC(engine::modes::fighter_cells::Get());Update_Mode_Components_YF(self,delta);
}
REIMPL_REPLACE(0x1404d9110,leaf::Update_Mode_Camera_AAF);
}

#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
struct Fleet_Data_AAF {void* Vtable;Dynamic_Pointers_AAF Members;};AAF_FIELD(Fleet_Data_AAF,Members,8);
struct Fleet_Object_AAF {std::uint8_t Pad[0xc0];Fleet_Data_AAF* Fleet;std::uint8_t Padc8[0x1e8];Fleet_Object_AAF* Parent;std::uint8_t Pad2b8[0x7e];std::uint8_t FleetInterface;};
AAF_FIELD(Fleet_Object_AAF,Fleet,0xc0);AAF_FIELD(Fleet_Object_AAF,Parent,0x2b0);AAF_FIELD(Fleet_Object_AAF,FleetInterface,0x336);
struct Effect_Entry_AAF {std::uint8_t Pad[0x10];std::uint32_t Object;};AAF_FIELD(Effect_Entry_AAF,Object,0x10);
struct Effect_List_AAF {Effect_Entry_AAF** First;std::uint64_t Size;};AAF_FIELD(Effect_List_AAF,First,0);AAF_FIELD(Effect_List_AAF,Size,8);
struct Removal_Effect_AAF {std::uint8_t Pad[0x18];game_stl::String Name;std::uint8_t Pad38[0x190];void* Type;};AAF_FIELD(Removal_Effect_AAF,Name,0x18);AAF_FIELD(Removal_Effect_AAF,Type,0x1c8);
struct Effect_Owner_AAF {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[4];std::int32_t Owner;std::uint8_t Pad5c[0xa4];void* Effects;std::uint8_t Pad108[0x294];std::uint32_t Spawned;std::uint8_t Pad3a0[0x14];std::uint32_t Time;};
AAF_FIELD(Effect_Owner_AAF,Id,0x50);AAF_FIELD(Effect_Owner_AAF,Owner,0x58);AAF_FIELD(Effect_Owner_AAF,Effects,0x100);AAF_FIELD(Effect_Owner_AAF,Spawned,0x39c);AAF_FIELD(Effect_Owner_AAF,Time,0x3b4);
struct Projectile_Type_AAF {std::uint8_t Pad[0x440];std::uint32_t Scale;};AAF_FIELD(Projectile_Type_AAF,Scale,0x440);
struct Projectile_Data_AAF {std::uint8_t Pad[0x58];std::uint32_t SourceId;std::uint8_t Pad5c[0xc];std::uint32_t Scale;};AAF_FIELD(Projectile_Data_AAF,SourceId,0x58);AAF_FIELD(Projectile_Data_AAF,Scale,0x68);
struct Spawned_Projectile_AAF {std::uint8_t Pad[0xe8];Projectile_Data_AAF* Data;};AAF_FIELD(Spawned_Projectile_AAF,Data,0xe8);
}
namespace leaf {
void Remove_Fleet_Contained_Object_AAF(void* self,void* source,void* object){
 auto* owner=static_cast<Fleet_Object_AAF*>(source);auto* fleet=owner->Fleet;auto& members=fleet->Members;if(!members.Data)return;std::int32_t index=0;for(;index<members.Count;++index)if(members.Data[index]==object)break;if(index==members.Count||!Erase_Pointer_Vector_BP(&members,index))return;
 // Remove every remaining duplicate exactly as the original's inline Delete loop.
 if(members.Data)for(std::int32_t i=0;i<members.Count;){if(members.Data[i]!=object){++i;continue;}if(members.Capacity&0x80000000)std::memmove(members.Data+i,members.Data+i+1,static_cast<std::size_t>(members.Count-i-1)*8);else for(std::int32_t j=i;j<members.Count-1;++j)members.Data[j]=members.Data[j+1];--members.Count;}
 void* signals=object?&static_cast<Notify_Object_AAF*>(object)->Signals:nullptr;void* listener=self?&static_cast<Signal_Interface_AAF*>(self)->Listener:nullptr;Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,listener,0x28);(+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(object,nullptr);
 auto* root=owner;for(auto* parent=owner->Parent;parent&&parent->FleetInterface!=0xff;parent=parent->Parent)root=parent;
 Update_Recursive_Planet_Score_WR(self,source,object,fleet,root->Fleet);
 if(members.Count==0){Destroy_Object_ZI(source,1);return;}
 auto count=[](){return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);};for(std::int32_t i=0;i<count();++i){void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);if(player)Notify_Owner_Visibility_VR(source,player);}
}
REIMPL_REPLACE(0x140434d30,leaf::Remove_Fleet_Contained_Object_AAF);
void Remove_Spawned_Effect_AAF(void* self,void* source,void* target){
 if(!source||!target)return;auto* s=static_cast<Removal_Effect_AAF*>(self);auto* a=static_cast<Effect_Owner_AAF*>(source);auto* b=static_cast<Effect_Owner_AAF*>(target);void* original=nullptr;const auto id=b->Spawned;
 auto lookup=[](std::uint32_t key){return ::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,key);};
 if(a->Effects){auto* list=static_cast<Effect_List_AAF*>(Find_Crc_Keyed_Entry(a->Effects,*reinterpret_cast<const std::string*>(&s->Name)));if(list->Size)original=lookup((*list->First)->Object);}
 if(id!=0x3fffff){void* object=lookup(id);if(object){if(s->Type){float orientation[3]{0,0,0};float position[4];void* result= ::gameobject::Position_With_Type_Offset<void*, void*>(object,position);auto* spawned=static_cast<Spawned_Projectile_AAF*>(Create_Object_ZI((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,s->Type,a->Owner,result,orientation,1,0));if(spawned&&spawned->Data){spawned->Data->SourceId=static_cast<Effect_Owner_AAF*>(object)->Id;spawned->Data->Scale=static_cast<Projectile_Type_AAF*>(s->Type)->Scale;}}
 Take_Damage_ZT(object,9,(0x1.3878p+13f),nullptr,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);}
 b->Spawned=0x3fffff;auto* mode=*engine::modes::Manager_Field<Mode_AAF*,0x38>();struct Time_Mode{std::uint8_t Pad[0x10];std::uint32_t Time;};static_assert(offsetof(Time_Mode,Time)==0x10);b->Time=mode?reinterpret_cast<Time_Mode*>(mode)->Time:0;}
 Remove_Named_Object_Effect(self,source,original,0);
}
REIMPL_REPLACE(0x14071dff0,leaf::Remove_Spawned_Effect_AAF);
}

#include "game/behaviors/behavior.hpp"
#include "game/datapack/dp_a/ai_data_pack.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
namespace {
struct Bool_Vector_AAF {void* Vtable;std::uint8_t* Data;std::int32_t Count;std::uint32_t Capacity;};AAF_FIELD(Bool_Vector_AAF,Data,8);AAF_FIELD(Bool_Vector_AAF,Count,0x10);
struct Perception_State_AAF {std::uint8_t Pad[0x18];std::int32_t Initialized;std::uint8_t Pad1c[4];std::uint32_t NextUpdate;std::uint8_t Pad24[0x14];std::uint8_t Pursue;std::uint8_t Pad39[0x17];Bool_Vector_AAF Visibility;float Matrix[12];};
AAF_FIELD(Perception_State_AAF,Initialized,0x18);AAF_FIELD(Perception_State_AAF,NextUpdate,0x20);AAF_FIELD(Perception_State_AAF,Pursue,0x38);AAF_FIELD(Perception_State_AAF,Visibility,0x50);AAF_FIELD(Perception_State_AAF,Matrix,0x68);
struct Perception_Object_AAF {std::uint8_t Pad[0x108];Perception_State_AAF* State;std::uint8_t Pad110[0x138];float Matrix[12];std::uint8_t Pad278[0xbb];std::uint8_t PursuitInterface;std::uint8_t Pad334[0x14];std::uint8_t VisibilityInterface;std::uint8_t Pad349[2];std::uint8_t ObstacleInterface;};
AAF_FIELD(Perception_Object_AAF,State,0x108);AAF_FIELD(Perception_Object_AAF,Matrix,0x248);AAF_FIELD(Perception_Object_AAF,PursuitInterface,0x333);AAF_FIELD(Perception_Object_AAF,VisibilityInterface,0x348);AAF_FIELD(Perception_Object_AAF,ObstacleInterface,0x34b);
struct Object_Behavior_AAF {std::uint8_t Pad[0x28];Perception_Object_AAF* Object;};AAF_FIELD(Object_Behavior_AAF,Object,0x28);
struct Perception_Type_AAF {std::uint8_t Pad[0x6a];std::uint8_t Pursuit;};AAF_FIELD(Perception_Type_AAF,Pursuit,0x6a);
struct Frame_Mode_AAF {std::uint8_t Pad[0x10];std::int32_t Frame;};AAF_FIELD(Frame_Mode_AAF,Frame,0x10);
struct Player_Id_AAF {std::uint8_t Pad[0x4c];std::int32_t Id;};AAF_FIELD(Player_Id_AAF,Id,0x4c);
}
namespace leaf {
std::uint32_t Update_Perception_Grid_AAF(void* self,void* object,std::int32_t frame){
 static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
 auto* s=static_cast<Object_Behavior_AAF*>(self);auto* state=s->Object->State;void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x1404f6099: RCX mode, slot 30; AL tested.
 if(!Slot_AAF<bool(*)(void*)>(mode,30)(mode))return 0x650000;
 auto playerCount=[](){return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);};
 mode=*engine::modes::Manager_Field<void*,0x38>();const auto now=mode?static_cast<Frame_Mode_AAF*>(mode)->Frame:0;void* grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();
 if(now>=static_cast<std::int32_t>(state->NextUpdate)&&grid){auto* current=s->Object->State;if(current&&!current->Initialized){Attach_Object_To_Perception_Grid_UJ(grid,s->Object,0,0);Recompute_Directional_Firepower_XR(self);Resize_Bool_Vector_PO(&current->Visibility,playerCount(),1,1);for(std::int32_t i=0;i<current->Visibility.Count;++i)current->Visibility.Data[i]=0;grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();}
 auto* input=static_cast<Perception_Object_AAF*>(object);
 auto* pack=reinterpret_cast<AIDataPackClass*>(state);
 if(pack->Firepower_Cache_Matches(input->Matrix))state->NextUpdate+=300;
 else{
  AIDataPackClass::FirepowerRefresh refresh(*pack);
  if(refresh){Refresh_Object_Threats_XB(grid,object);state->NextUpdate+=300;refresh.Commit(input->Matrix);}
 }}
 if(s->Object->PursuitInterface!=0xff&&(state->Pursue||static_cast<Perception_Type_AAF*>(GameObject_Get_Effective_Type_OV(s->Object))->Pursuit))Update_Pursuit_Formation_ZW(self);
 mode=*engine::modes::Manager_Field<void*,0x38>();auto* owner=s->Object;state=owner->State;
 if(engine::visibility::Fog_Of_War_Enabled()&&(owner->ObstacleInterface!=0xff||owner->VisibilityInterface!=0xff)){
 for(std::int32_t i=0;i<state->Visibility.Count;++i){if(i>=playerCount())break;auto* player=static_cast<Player_Id_AAF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(!player)continue;const bool hidden=Check_Mode_Grid_Points_PC(mode,player->Id,s->Object,0);auto* data=state->Visibility.Data;if(hidden){if(!data[i]&&*engine::modes::Tactical_Perception_Grid_Field<void*>()){Copy_Player_Record_Defaults_MT(*engine::modes::Tactical_Perception_Grid_Field<void*>(),s->Object,player);data=state->Visibility.Data;}data[i]=1;}else{if(data[i]&&*engine::modes::Tactical_Perception_Grid_Field<void*>()){Detach_Obstacle_From_Grid_MU(*engine::modes::Tactical_Perception_Grid_Field<void*>(),s->Object,player);data=state->Visibility.Data;}data[i]=0;}}}
 else for(std::int32_t i=0;i<state->Visibility.Count;++i)state->Visibility.Data[i]=0;
 return 0x650000;
}
REIMPL_REPLACE(0x1404f6070,leaf::Update_Perception_Grid_AAF);
}
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
namespace {
struct Movement_Data_AAF {std::uint8_t Pad[0x14];float Velocity[3];std::uint8_t Pad20[0xcc];float Step;};AAF_FIELD(Movement_Data_AAF,Velocity,0x14);AAF_FIELD(Movement_Data_AAF,Step,0xec);
struct Movement_Object_AAF {std::uint8_t Pad[0x78];float Position[3],Angles[3];std::uint8_t Pad90[0x18];Movement_Data_AAF* Locomotor;std::uint8_t Padb0[0x1e8];void* Type;};AAF_FIELD(Movement_Object_AAF,Position,0x78);AAF_FIELD(Movement_Object_AAF,Angles,0x84);AAF_FIELD(Movement_Object_AAF,Locomotor,0xa8);AAF_FIELD(Movement_Object_AAF,Type,0x298);
struct Movement_Behavior_AAF {std::uint8_t Pad[0x28];Movement_Object_AAF* Object;};AAF_FIELD(Movement_Behavior_AAF,Object,0x28);
struct Movement_Record_AAF {float Position[3];std::uint8_t Pad0c[0x24];float Time;};AAF_FIELD(Movement_Record_AAF,Position,0);AAF_FIELD(Movement_Record_AAF,Time,0x30);static_assert(sizeof(Movement_Record_AAF)==0x34);
struct Movement_Path_AAF {std::uint8_t Pad[0x18];game_stl::Vector<Movement_Record_AAF> Points;};AAF_FIELD(Movement_Path_AAF,Points,0x18);
struct Movement_Bounds_AAF {std::uint8_t Pad[0x10];float X,Y;std::uint8_t Tail[8];};AAF_FIELD(Movement_Bounds_AAF,X,0x10);AAF_FIELD(Movement_Bounds_AAF,Y,0x14);
}
namespace leaf {
bool Update_Path_Movement_AAF(void* self){
 auto* s=static_cast<Movement_Behavior_AAF*>(self);auto* loco=s->Object->Locomotor;if(!loco||!s->Object->Type)return true;
 auto getPath=[](void* data){return static_cast<Movement_Path_AAF*>(collision::Collision_Last_Ticket(data));};auto setState=[](void* data,std::uint32_t state){tiny::Set_Dword_Field<0x48>(data,state);};
 auto* path=getPath(loco);if(!path){setState(loco,0x16);return false;}float oldPos[3],oldAngles[3],newPos[3],newAngles[3];for(int i=0;i<3;++i){oldPos[i]=newPos[i]=s->Object->Position[i];oldAngles[i]=newAngles[i]=s->Object->Angles[i];}auto* active=s->Object->Locomotor;auto* activePath=getPath(active);float step=active->Step;const auto frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
 // Signature from call site 0x14064221b: RCX self, RDX path, R8D frame, R9 old position; five stack arguments; slot 59, no result read.
 Slot_AAF<void(*)(void*,void*,std::int32_t,const float*,const float*,float,float*,float*,float*)>(self,59)(self,activePath,frame,oldPos,oldAngles,step,newPos,newAngles,&step);
 Raise_Predicted_Path_Height_PW(self,frame,newPos,newAngles,step);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Object),newPos,0);Set_Object_Position_Pair(s->Object,newAngles);
 // Signature from call site 0x140642266: RCX self, RDX 16-byte output area, slot 61; full RAX passed to 0x1403a84f0.
 float direction[4];void* result=Slot_AAF<void*(*)(void*,void*)>(self,61)(self,direction);leaf::Set_Secondary_Orientation_AA(s->Object,result);active->Step=step;
 auto equal=[](const float* a,const float* b){return a[0]==b[0]&&a[1]==b[1]&&a[2]==b[2];};if(!equal(oldPos,newPos)){active->Velocity[2]=newPos[2]-oldPos[2];active->Velocity[1]=newPos[1]-oldPos[1];active->Velocity[0]=newPos[0]-oldPos[0];}if(equal(oldPos,newPos)&&equal(oldAngles,newAngles))setState(loco,0x16);
 if(leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))){setState(loco,0x14);reinterpret_cast<LocomotorDataPackClass*>(loco)->Pop_Last_Queued_Element(s->Object);return false;}
 if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object))==0x32)return true;
 auto last=[](Movement_Path_AAF* p){return reinterpret_cast<Movement_Record_AAF*>(reinterpret_cast<LocomotorSubObject*>(&p->Points)->Key_Or_Default(static_cast<std::uint32_t>(static_cast<std::uint32_t>(p->Points.Last-p->Points.First)-1)));};auto* point=last(path);const float delta=point->Time-static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());if(!(*reimpl::at<float>(0x140a44334)>=delta))return true;
 if(s->Object->Locomotor){auto* current=getPath(s->Object->Locomotor);const float* candidate=current?last(current)->Position:s->Object->Position;for(int i=0;i<3;++i)newAngles[i]=candidate[i];if(Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),s->Object,newAngles,0)){
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x14064246d: RCX game mode, slot 71; full RAX used.
 void* system=Slot_AAF<void*(*)(void*)>(mode,71)(mode);bool blocked=false;if(system){Movement_Bounds_AAF bounds;Construct_Rotated_Bounds_KR(s->Object,&bounds);bounds.X=newAngles[0];bounds.Y=newAngles[1];blocked=static_cast<std::uint32_t>(Dispatch_Land_Entry_MC(system,reinterpret_cast<std::uint64_t>(&bounds),0x3fffff,0x3fffff))!=0;}if(!blocked){Change_Object_Animation_YF(s->Object,0x32,0xffff,0,(0.03333f*3.0f),1.f,0,0,0,0);Set_Engine_Moving_Audio_BU(s->Object,0);return true;}}}
 Find_And_Queue_Ring_Position_ZT(self);return true;
}
REIMPL_REPLACE(0x1406420e0,leaf::Update_Path_Movement_AAF);
}

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
namespace {
struct Deflection_Target_AAF {void* Object;std::uint8_t Pad08[0xa];std::uint8_t Disabled;};AAF_FIELD(Deflection_Target_AAF,Object,0);AAF_FIELD(Deflection_Target_AAF,Disabled,0x12);
struct Deflection_Behavior_AAF {std::uint8_t Pad[0x170];Deflection_Target_AAF* Target;float ReflectChance,DeflectChance,Arc,Spread;std::uint8_t Turn;};AAF_FIELD(Deflection_Behavior_AAF,Target,0x170);AAF_FIELD(Deflection_Behavior_AAF,ReflectChance,0x178);AAF_FIELD(Deflection_Behavior_AAF,DeflectChance,0x17c);AAF_FIELD(Deflection_Behavior_AAF,Arc,0x180);AAF_FIELD(Deflection_Behavior_AAF,Spread,0x184);AAF_FIELD(Deflection_Behavior_AAF,Turn,0x188);
struct Deflection_Type_AAF {std::uint8_t Pad[0x4f4];float DeflectChance,ReflectChance;std::uint8_t Pad4fc[0x1aec];std::uint32_t Category;};AAF_FIELD(Deflection_Type_AAF,DeflectChance,0x4f4);AAF_FIELD(Deflection_Type_AAF,ReflectChance,0x4f8);AAF_FIELD(Deflection_Type_AAF,Category,0x1fe8);
struct Deflection_Object_AAF {std::uint8_t Pad[0x8c];float Angle;std::uint8_t Pad90[0x208];Deflection_Type_AAF* Type;};AAF_FIELD(Deflection_Object_AAF,Angle,0x8c);AAF_FIELD(Deflection_Object_AAF,Type,0x298);
}
namespace leaf {
bool Deflect_Projectile_AAF(void* self,void* source,void* target){
 // Signature from call site 0x140709cc4: slot 5, RCX self and untouched own parameters RDX source/R8 target; AL tested.
 if(!Slot_AAF<bool(*)(void*,void*,void*)>(self,5)(self,source,target))return false;
 // Signatures from 0x140709cda/9df1: GameObject slot 2, RCX object, EDX interface ID, full RAX used.
 void* projectile=Slot_AAF<void*(*)(void*,std::int32_t)>(target,2)(target,8);auto* s=static_cast<Deflection_Behavior_AAF*>(self);if(!projectile||!s->Target||!s->Target->Object)return false;void* candidate=s->Target->Object;if(!leaf_h::Test_Object_Against_Owner(reinterpret_cast<leaf_h::PairFieldsOwner*>(self),candidate))return false;
 auto* type=static_cast<Deflection_Object_AAF*>(target)->Type;auto category=type->Category;if((category<=8&&((0x15aU>>category)&1))||s->Target->Disabled||category==2||category==9)return false;
 auto wrap=[](float value){return ::Wrap_Degrees_180(value);};const float targetAngle=wrap(static_cast<Deflection_Object_AAF*>(target)->Angle);float sourceAngle=wrap(static_cast<Deflection_Object_AAF*>(source)->Angle);const float difference=wrap(sourceAngle-targetAngle);const float half=(360.f-s->Arc)/2.f;
 auto animation=[](void* p){return ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(p));};auto turning=[](std::int32_t n){return reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(n);};
 if(difference>-half&&half>difference){if(s->Turn!=1||!turning(animation(source)))return false;void* mover=Slot_AAF<void*(*)(void*,std::int32_t)>(source,2)(source,1);if(!mover)return false;float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(difference)));const float amount=(half-absolute)*1.0099999904632568f;sourceAngle=difference>0.f?amount+sourceAngle:sourceAngle-amount;const float radians=((3.1415927410125732f*2.f)/360.f)*sourceAngle;std::uint32_t bits;std::memcpy(&bits,&radians,4);float direction[3];direction[1]=(bits&0x7f800000U)>0x1d000000U?foundation::Sine(radians):radians;direction[0]=(bits&0x7f800000U)>0x1d000000U?foundation::Cosine(radians):1.f;direction[2]=0;
 // Signature from call site 0x140709ed3: mover slot 67, RCX mover, RDX direction; rule 14, XMM values were stored into direction before call.
 Slot_AAF<void(*)(void*,const float*)>(mover,67)(mover,direction);return false;}
 const float reflect=type->ReflectChance*s->ReflectChance;const float roll=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0.f,1.f);bool reflected=false;if(reflect>roll)reflected=Spawn_Projectile_Copy_ZX(projectile,target,source,candidate,0.f)==1;
 bool animate=false;if(reflected){if(animation(source)==2)return false;if(turning(animation(source))&&!gameobject::Model_Flag_108(source))animate=true;}
 else{const float chance=static_cast<Deflection_Object_AAF*>(target)->Type->DeflectChance*s->DeflectChance;const float next=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0.f,1.f);if(!(chance>next)||Spawn_Projectile_Copy_ZX(projectile,target,source,nullptr,s->Spread)!=1)return false;if(animation(source)==2)return false;animate=turning(animation(source));}
 if(!animate)animate=animation(source)==0x1e&& ::gameobject::Object_Animation_State(source)==2;if(animate)Change_Object_Animation_YF(source,0x1e,0xffff,0,0.1f,2.f,0,0,0,0);Apply_Effect_To_Two_Objects_CG(self,source,target);return true;
}
REIMPL_REPLACE(0x140709c90,leaf::Deflect_Projectile_AAF);
}

#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
namespace {
struct Consume_State_AAF {std::uint8_t Pad[0x21c];std::uint8_t Active;std::uint8_t Pad21d[3];void* Target;std::uint8_t Attached,Enabled;std::uint8_t Pad22a[2];std::int32_t State;};AAF_FIELD(Consume_State_AAF,Active,0x21c);AAF_FIELD(Consume_State_AAF,Target,0x220);AAF_FIELD(Consume_State_AAF,Attached,0x228);AAF_FIELD(Consume_State_AAF,Enabled,0x229);AAF_FIELD(Consume_State_AAF,State,0x22c);
struct Consume_Behavior_AAF {std::uint8_t Pad[0x18];game_stl::String Name;std::uint8_t Pad38[0x154];std::int32_t Cause,Animation;float Speed;std::uint8_t Names[0x30];std::int32_t AttachFrame,KillFrame,TargetAnimation;std::uint8_t Pad1d4[0x24];float Heal;};AAF_FIELD(Consume_Behavior_AAF,Name,0x18);AAF_FIELD(Consume_Behavior_AAF,Cause,0x18c);AAF_FIELD(Consume_Behavior_AAF,Animation,0x190);AAF_FIELD(Consume_Behavior_AAF,Speed,0x194);AAF_FIELD(Consume_Behavior_AAF,Names,0x198);AAF_FIELD(Consume_Behavior_AAF,AttachFrame,0x1c8);AAF_FIELD(Consume_Behavior_AAF,KillFrame,0x1cc);AAF_FIELD(Consume_Behavior_AAF,TargetAnimation,0x1d0);AAF_FIELD(Consume_Behavior_AAF,Heal,0x1f8);
struct Consume_Object_AAF {std::uint8_t Pad[0x5c];float Health;std::uint8_t Pad60[0xa0];Consume_State_AAF* Effects;std::uint8_t Pad108[0x190];void* Type;void* Model;std::uint8_t Pad2a8[0x93];std::uint8_t SelectionInterface;};AAF_FIELD(Consume_Object_AAF,Health,0x5c);AAF_FIELD(Consume_Object_AAF,Effects,0x100);AAF_FIELD(Consume_Object_AAF,Type,0x298);AAF_FIELD(Consume_Object_AAF,Model,0x2a0);AAF_FIELD(Consume_Object_AAF,SelectionInterface,0x33b);
struct Consume_Type_AAF {std::uint8_t Pad[0x30];std::uint8_t AnimationMode;};AAF_FIELD(Consume_Type_AAF,AnimationMode,0x30);
struct Consume_Bounds_AAF {std::uint8_t Pad[0x14];float Height;};AAF_FIELD(Consume_Bounds_AAF,Height,0x14);static_assert(sizeof(Consume_Bounds_AAF)==0x18);
}
namespace leaf {
void Update_Consume_Ability_AAF(void* self,void* object){
 if(!object)return;void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x1406f8296: mode slot 28, RCX mode and own RDX object untouched; EAX tested.
 auto kind=mode?Slot_AAF<std::int32_t(*)(void*,void*)>(mode,28)(mode,object):*engine::modes::Manager_Field<std::int32_t,0x1c>();if(kind!=1)return;auto* owner=static_cast<Consume_Object_AAF*>(object);auto* state=owner->Effects;if(!state)return;state->Active=1;if(!state->Enabled)return;auto* s=static_cast<Consume_Behavior_AAF*>(self);auto current=state->State;
 auto query=[](void* p,std::int32_t id){return Slot_AAF<void*(*)(void*,std::int32_t)>(p,2)(p,id);}; // GameObject slot 2, call sites 0x1406f83e6/84d5/8842, RCX object, EDX ID; RAX used.
 auto idle=[&](float duration){void* type=owner->Type;auto group=Get_Dominant_Relation_WC(object);Change_Object_Animation_YF(object,group,0,static_cast<Consume_Type_AAF*>(type)->AnimationMode,duration,1.f,0,0,0,0);};
 for(;;){switch(current){case 1:{if(!state->Target){idle(2.f);state->State=0;return;}void* aim=query(object,0xb);if(aim){if(!Check_Ability_Target_MC(self,object,state->Target)){Remove_Named_Object_Effect(self,object,state->Target,0);state->Target=nullptr;state->State=current=4;continue;}if(!Set_Aiming_Target_Object_PY(aim,state->Target))return;}state->State=current=2;continue;}
 case 2:Change_Object_Animation_YF(object,s->Animation,0xffff,0,0.2f,s->Speed,0,0,0,0);Apply_Effect_To_Two_Objects_CG(self,object,state->Target);state->State=current=3;continue;
 case 3:{auto animation=::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object));if(animation!=s->Animation|| ::gameobject::Object_Animation_State(object)==2||Is_Animation_At_End_ST(object)){state->State=current=4;continue;}
 if(!state->Attached&&::gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object))>=static_cast<float>(s->AttachFrame)){auto* target=static_cast<Consume_Object_AAF*>(state->Target);if(target){Count_Selected_Behaviors_PU(target,1,1);if(target->SelectionInterface!=0xff){void* selection=query(target,9);
 // Signature from call site 0x1406f84e0: interface slot 27, RCX interface, DL 1; R9 vtable scratch, no result read.
 Slot_AAF<void(*)(void*,std::uint8_t)>(selection,27)(selection,1);}
 if(!Change_Object_Animation_YF(target,s->TargetAnimation,0xffff,1,0.f,1.f,0,0,0,0))Change_Object_Animation_YF(target,0,0,1,0.f,1.f,0,0,0,0);
 if(reimpl::original<bool(*)(void*)>(0x14039b090)(target))::leaf::Notify_Child_If_Flag_38_Entry(target,Current_Pointer_Field_4C(::players::Primary_Field<void>()));
 game_stl::String name;Select_Hierarchy_Name_ST(self,&name,object,&s->Names);if(name.Size&&owner->Model){void* model=game::Get_Hierarchy_Model(owner->Model);if(model){auto bone=Find_Owner_String_Index_RW(model,name.c_str());Consume_Bounds_AAF bounds;
 // Signature from call site 0x1406f85ea: model slot 11, RCX model, RDX 0x18-byte bounds; R8 vtable scratch, no result read.
 Slot_AAF<void(*)(void*,void*)>(target->Model,11)(target->Model,&bounds);float z=-bounds.Height;float transform[12]{1.f,0.f,0.f,z*0.f+(0.f*0.f+0.f)+0.f,0.f,1.f,0.f,z*0.f+(0.f*0.f+0.f)+0.f,0.f,0.f,1.f,(0.f*0.f+0.f*0.f)+z+0.f};void* renderer=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(target->Model));Set_Parent_Transform_RO(renderer,transform);float zero[3]{0,0,0};Attach_To_Parent_XN(target,object,static_cast<std::uint32_t>(bone),zero);}}state->Attached=1;game_stl::Tidy(&name);}}
 if(!state->Target)return;if(!(::gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object))>=static_cast<float>(s->KillFrame)))return;if(state->Target)Take_Damage_ZT(state->Target,s->Cause,(0x1.e847ep+19f),object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);state->Target=nullptr;if(s->Heal>0.f)Set_Object_Health_Clamped(object,owner->Health+s->Heal);return;}
 case 4:{idle(0.f);Count_Selected_Behaviors_PU(object,0,1);state->Attached=0;state->Enabled=0;state->State=0;void* aim=query(object,0xb);if(aim)reimpl::original<std::uint32_t(*)(void*,std::uint8_t)>(0x1406319d0)(aim,1);Dispatch_Attack_WB(object,nullptr,0,0,0,0xffffffff,0);
 // Signatures from call sites 0x1406f88a1/88f6: behavior slot 31, RCX self, RDX owner, R8 target; no result read.
 if(state->Target&&Named_List_Contains_Object_UB(self,object,state->Target)==1)Slot_AAF<void(*)(void*,void*,void*)>(self,31)(self,object,state->Target);void* result=nullptr;auto* effects=owner->Effects;if(effects){auto* list=static_cast<Effect_List_AAF*>(Find_Crc_Keyed_Entry(effects,*reinterpret_cast<const std::string*>(&s->Name)));if(list->Size)result=::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,(*list->First)->Object);else result=effects->Target;}Slot_AAF<void(*)(void*,void*,void*)>(self,31)(self,object,result);return;}
 default:return;}}
}
REIMPL_REPLACE(0x1406f8260,leaf::Update_Consume_Ability_AAF);
}

#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
namespace {
struct State_Effect_Definition_AAF {std::uint8_t Pad[0xc0];float AttackA,AttackB,MovementA,MovementB;game_stl::String Name;float Modifier,Damage,Period;std::uint8_t Tail[0xc];};
AAF_FIELD(State_Effect_Definition_AAF,AttackA,0xc0);AAF_FIELD(State_Effect_Definition_AAF,AttackB,0xc4);AAF_FIELD(State_Effect_Definition_AAF,MovementA,0xc8);AAF_FIELD(State_Effect_Definition_AAF,MovementB,0xcc);AAF_FIELD(State_Effect_Definition_AAF,Name,0xd0);AAF_FIELD(State_Effect_Definition_AAF,Modifier,0xf0);AAF_FIELD(State_Effect_Definition_AAF,Damage,0xf4);AAF_FIELD(State_Effect_Definition_AAF,Period,0xf8);static_assert(sizeof(State_Effect_Definition_AAF)==0x108);
struct State_Effect_Definitions_AAF {State_Effect_Definition_AAF States[18];std::uint32_t KeyMode;};AAF_FIELD(State_Effect_Definitions_AAF,States,0);AAF_FIELD(State_Effect_Definitions_AAF,KeyMode,0x1290);
struct State_Effect_Behavior_AAF {std::uint8_t Pad[0xc];std::uint32_t State;State_Effect_Definitions_AAF* Definitions;};AAF_FIELD(State_Effect_Behavior_AAF,State,0xc);AAF_FIELD(State_Effect_Behavior_AAF,Definitions,0x10);
struct Effect_Map_AAF {std::uint8_t Storage[0x20];};
struct Effect_Maps_AAF {Effect_Map_AAF AttackA,AttackB;std::uint8_t Pad40[0x60];Effect_Map_AAF Modifier;std::uint8_t Padc0[0x20];Effect_Map_AAF MovementA,MovementB;};AAF_FIELD(Effect_Maps_AAF,AttackA,0);AAF_FIELD(Effect_Maps_AAF,AttackB,0x20);AAF_FIELD(Effect_Maps_AAF,Modifier,0xa0);AAF_FIELD(Effect_Maps_AAF,MovementA,0xe0);AAF_FIELD(Effect_Maps_AAF,MovementB,0x100);
struct State_Effect_Data_AAF {std::uint8_t Pad[0x138];Effect_Maps_AAF* Maps;std::uint8_t Pad140[0x28];game_stl::String Name;float Damage;std::uint32_t NextDamage;float Period;};AAF_FIELD(State_Effect_Data_AAF,Maps,0x138);AAF_FIELD(State_Effect_Data_AAF,Name,0x168);AAF_FIELD(State_Effect_Data_AAF,Damage,0x188);AAF_FIELD(State_Effect_Data_AAF,NextDamage,0x18c);AAF_FIELD(State_Effect_Data_AAF,Period,0x190);
struct Light_Mode_AAF {std::uint8_t Pad[8];std::int32_t State;};AAF_FIELD(Light_Mode_AAF,State,8);
struct State_Effect_Object_AAF {std::uint8_t Pad[0xf0];State_Effect_Data_AAF* Data;std::uint8_t Padf8[0xb0];Light_Mode_AAF* Light;std::uint8_t Pad1b0[0x1f2];std::uint8_t Flags;};AAF_FIELD(State_Effect_Object_AAF,Data,0xf0);AAF_FIELD(State_Effect_Object_AAF,Light,0x1a8);AAF_FIELD(State_Effect_Object_AAF,Flags,0x3a2);
struct State_Modifier_AAF {float Value;std::uint32_t Expiry,Crc;std::uint8_t Padding[4];leaf_h::RecordKey Key;};AAF_FIELD(State_Modifier_AAF,Value,0);AAF_FIELD(State_Modifier_AAF,Expiry,4);AAF_FIELD(State_Modifier_AAF,Crc,8);AAF_FIELD(State_Modifier_AAF,Key,0x10);static_assert(sizeof(State_Modifier_AAF)==0x30);
}
namespace leaf {
void Update_State_Effects_AAF(void* self,void* object,std::uint32_t desired){
 if(!object)return;auto* s=static_cast<State_Effect_Behavior_AAF*>(self);auto* owner=static_cast<State_Effect_Object_AAF*>(object);auto* data=owner->Data;bool clear=!(desired<16&&((0xf150U>>desired)&1));
 auto color=[&](std::uintptr_t address){float value[4];Copy_Float4(value,engine::config::Game_Constants_Offset<float>(address));Set_Light_Effect_Triple_JN(self,object,value);};
 auto eraseName=[&](){Assign_String_TA(&data->Name,"",0);};auto clearLight=[&](){if(clear&&owner->Light&&owner->Light->State==5)gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(object),0);};
 auto key=[&](leaf_h::RecordKey& value){Construct_Persistent_Surface_Key_TZ(self,&value,object,static_cast<std::int32_t>(s->Definitions->KeyMode));};
 auto append=[&](Effect_Map_AAF* map,const leaf_h::RecordKey& source,float amount){std::int32_t zero=0;auto* vector=static_cast<game_stl::Vector<State_Modifier_AAF>*>(Tree_Vector_Value_TA(map,&zero));if(static_cast<std::uint64_t>(vector->End-vector->First)<16)Rebuild_Key_Vector_KQ(vector,16);State_Modifier_AAF record;record.Value=amount;
 // The image constant at 0x140891814 is -1: the original expiry branch chooses UINT_MAX without calling either time helper.
 record.Expiry=0xffffffff;Copy_Object_Key_Record_Entry(&record.Key,&source);record.Crc=crc32_bytes_Entry("",0,0);auto* end=vector->Last;if(end==vector->End)Insert_Key_Triple_TE(vector,end,&record);else{end->Value=record.Value;end->Expiry=record.Expiry;end->Crc=record.Crc;Copy_Object_Key_Record_Entry(&end->Key,&record.Key);++vector->Last;}Clear_Object_Key_Record(&record.Key);};
 if(s->State==desired){if((s->State==15||s->State==8)&&data&&data->Damage>0.f&&static_cast<Frame_Mode_AAF*>(*engine::modes::Manager_Field<void*,0x38>())->Frame>=static_cast<std::int32_t>(data->NextDamage)){data->NextDamage+=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*data->Period)));Take_Damage_ZT(object,0x13,data->Damage,nullptr,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);}if(owner->Light&&owner->Light->State)return;auto& def=s->Definitions->States[static_cast<std::int32_t>(desired)];switch(s->State){case 12:if(def.AttackB==0.f&&def.AttackA==0.f)return;color(0x115c);return;case 13:if(def.MovementA==0.f&&def.MovementB==0.f)return;color(0x117c);return;case 14:case 4:if(def.Modifier==0.f)return;color(0x118c);return;case 15:case 8:if(def.Damage==0.f)return;color(0x119c);return;case 16:if(!def.Name.Size)return;color(0x11ac);return;default:return;}}
 if(s->State==12){if(data){leaf_h::RecordKey value;key(value);Erase_Matching_Key_Records_TX(&data->Maps->AttackA,&value);Erase_Matching_Key_Records_TX(&data->Maps->AttackB,&value);if(clear)eraseName();Clear_Object_Key_Record(&value);}clearLight();}
 else if(desired==12&&!(owner->Flags&4)&&data){leaf_h::RecordKey value;key(value);auto* defs=s->Definitions;if(defs->States[12].AttackB!=0.f){append(&data->Maps->AttackA,value,defs->States[12].AttackB);defs=s->Definitions;}if(defs->States[12].AttackA!=0.f){append(&data->Maps->AttackB,value,defs->States[12].AttackA);defs=s->Definitions;}if(defs->States[12].AttackB!=0.f||defs->States[12].AttackA!=0.f){Assign_String_UA(&data->Name,&defs->States[12].Name);color(0x115c);}Clear_Object_Key_Record(&value);}
 if(s->State==13){if(data){leaf_h::RecordKey value;key(value);Erase_Matching_Key_Records_TX(&data->Maps->MovementA,&value);Erase_Matching_Key_Records_TX(&data->Maps->MovementB,&value);if(clear)eraseName();Clear_Object_Key_Record(&value);}clearLight();}
 else if(desired==13&&!(owner->Flags&4)&&data){leaf_h::RecordKey value;key(value);auto* defs=s->Definitions;if(defs->States[13].MovementA!=0.f){append(&data->Maps->MovementA,value,defs->States[13].MovementA);defs=s->Definitions;}if(defs->States[13].MovementB!=0.f){append(&data->Maps->MovementB,value,defs->States[13].MovementB);defs=s->Definitions;}if(defs->States[13].MovementA!=0.f||defs->States[13].MovementB!=0.f){Assign_String_UA(&data->Name,&defs->States[13].Name);color(0x117c);}Clear_Object_Key_Record(&value);}
 if(s->State==14||s->State==4){if(data){leaf_h::RecordKey value;key(value);Erase_Matching_Key_Records_TX(&data->Maps->Modifier,&value);if(clear)eraseName();Clear_Object_Key_Record(&value);}clearLight();}
 else if((desired==14||desired==4)&&data){leaf_h::RecordKey value;key(value);const float amount=s->Definitions->States[static_cast<std::int32_t>(desired)].Modifier;if(amount!=0.f){append(&data->Maps->Modifier,value,amount);Assign_String_UA(&data->Name,&s->Definitions->States[static_cast<std::int32_t>(desired)].Name);color(0x118c);}Clear_Object_Key_Record(&value);}
 if(s->State==15||s->State==8){if(data){leaf_h::RecordKey value;key(value);Erase_Matching_Key_Records_TX(&data->Maps->Modifier,&value);if(clear){eraseName();data->Damage=0.f;data->NextDamage=0;data->Period=0.f;}Clear_Object_Key_Record(&value);}clearLight();}
 else if((desired==15||desired==8)&&data){auto* defs=s->Definitions;auto& def=defs->States[static_cast<std::int32_t>(desired)];const float damage=def.Damage,period=def.Period;if(damage>0.f){Assign_String_UA(&data->Name,&def.Name);data->Damage=damage;data->NextDamage=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*period)))+static_cast<std::uint32_t>(static_cast<Frame_Mode_AAF*>(*engine::modes::Manager_Field<void*,0x38>())->Frame);data->Period=period;color(0x119c);}}
 if(s->State==16){if(!clear)return;if(data)eraseName();clearLight();return;}if(desired!=16||!data||!s->Definitions->States[16].Name.Size)return;Assign_String_UA(&data->Name,&s->Definitions->States[16].Name);color(0x11ac);
}
REIMPL_REPLACE(0x1405ee820,leaf::Update_State_Effects_AAF);
}

#include "game/core/debug.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
namespace {
struct Bombard_Record_AAF {std::uint8_t Enabled,Available;std::uint8_t Pad02[2];std::uint32_t ReadyTime,Delay;std::int32_t SpawnTime;std::uint8_t Pad10[0x10];std::uint8_t Firing;std::uint8_t Pad21[3];std::uint32_t NextShot;std::int32_t Shot,Stage;float Position[3];std::int32_t Sector;std::uint8_t IgnoreAvailability;std::uint8_t Tail[7];};
AAF_FIELD(Bombard_Record_AAF,Enabled,0);AAF_FIELD(Bombard_Record_AAF,Available,1);AAF_FIELD(Bombard_Record_AAF,ReadyTime,4);AAF_FIELD(Bombard_Record_AAF,Delay,8);AAF_FIELD(Bombard_Record_AAF,SpawnTime,0xc);AAF_FIELD(Bombard_Record_AAF,Firing,0x20);AAF_FIELD(Bombard_Record_AAF,NextShot,0x24);AAF_FIELD(Bombard_Record_AAF,Shot,0x28);AAF_FIELD(Bombard_Record_AAF,Stage,0x2c);AAF_FIELD(Bombard_Record_AAF,Position,0x30);AAF_FIELD(Bombard_Record_AAF,Sector,0x3c);AAF_FIELD(Bombard_Record_AAF,IgnoreAvailability,0x40);static_assert(sizeof(Bombard_Record_AAF)==0x48);
struct Bombard_Light_AAF {std::int32_t Frames;float Position[3],Color[3],Radius;std::uint32_t Zero20;float Scale[3];std::uint32_t Zero30,Zero34;float Alpha;};AAF_FIELD(Bombard_Light_AAF,Frames,0);AAF_FIELD(Bombard_Light_AAF,Position,4);AAF_FIELD(Bombard_Light_AAF,Color,0x10);AAF_FIELD(Bombard_Light_AAF,Radius,0x1c);AAF_FIELD(Bombard_Light_AAF,Zero20,0x20);AAF_FIELD(Bombard_Light_AAF,Scale,0x24);AAF_FIELD(Bombard_Light_AAF,Zero30,0x30);AAF_FIELD(Bombard_Light_AAF,Zero34,0x34);AAF_FIELD(Bombard_Light_AAF,Alpha,0x38);static_assert(sizeof(Bombard_Light_AAF)==0x3c);
struct Bombard_Type_AAF {game_stl::String Name;std::uint8_t Pad20[0x2000];void* OwnSound;std::uint8_t Pad2028[8];void* AllySound;std::uint8_t Pad2038[8];void* EnemySound;std::uint8_t Pad2048[0x6d8];float Radius;std::uint8_t Pad2724[0x6c];void** Projectiles;std::int32_t ProjectileCount;std::uint8_t Pad279c[0xc];void** Objects;std::int32_t ObjectCount;std::uint8_t Pad27b4[4];std::int32_t Stages,Shots;float ShotDelay,StageDelay;std::uint8_t Pad27c8[0x10];float (*Colors)[3];std::int32_t ColorCount;std::uint8_t Pad27e4[0xc];float* Radii;std::int32_t RadiusCount;std::uint8_t Pad27fc[0xc];float* Durations;std::int32_t DurationCount;std::uint32_t DurationCapacity;};
AAF_FIELD(Bombard_Type_AAF,Name,0);AAF_FIELD(Bombard_Type_AAF,OwnSound,0x2020);AAF_FIELD(Bombard_Type_AAF,AllySound,0x2030);AAF_FIELD(Bombard_Type_AAF,EnemySound,0x2040);AAF_FIELD(Bombard_Type_AAF,Radius,0x2720);AAF_FIELD(Bombard_Type_AAF,Projectiles,0x2790);AAF_FIELD(Bombard_Type_AAF,ProjectileCount,0x2798);AAF_FIELD(Bombard_Type_AAF,Objects,0x27a8);AAF_FIELD(Bombard_Type_AAF,ObjectCount,0x27b0);AAF_FIELD(Bombard_Type_AAF,Stages,0x27b8);AAF_FIELD(Bombard_Type_AAF,Shots,0x27bc);AAF_FIELD(Bombard_Type_AAF,ShotDelay,0x27c0);AAF_FIELD(Bombard_Type_AAF,StageDelay,0x27c4);AAF_FIELD(Bombard_Type_AAF,Colors,0x27d8);AAF_FIELD(Bombard_Type_AAF,ColorCount,0x27e0);AAF_FIELD(Bombard_Type_AAF,Radii,0x27f0);AAF_FIELD(Bombard_Type_AAF,RadiusCount,0x27f8);AAF_FIELD(Bombard_Type_AAF,Durations,0x2808);AAF_FIELD(Bombard_Type_AAF,DurationCount,0x2810);AAF_FIELD(Bombard_Type_AAF,DurationCapacity,0x2814);
struct Bombard_Player_AAF {std::uint8_t Pad[0x68];Bombard_Type_AAF* Type;};AAF_FIELD(Bombard_Player_AAF,Type,0x68);
struct Bombard_Manager_AAF {std::uint8_t Enabled;std::uint8_t Pad01[7];void* Mode;std::uint8_t Pad10[0x10];Bombard_Record_AAF* Records;std::int32_t Count;std::uint8_t Pad2c[4];Dynamic_Pointers_AAF Lights;Bombard_Type_AAF* TypeOverride;};AAF_FIELD(Bombard_Manager_AAF,Enabled,0);AAF_FIELD(Bombard_Manager_AAF,Mode,8);AAF_FIELD(Bombard_Manager_AAF,Records,0x20);AAF_FIELD(Bombard_Manager_AAF,Count,0x28);AAF_FIELD(Bombard_Manager_AAF,Lights,0x30);AAF_FIELD(Bombard_Manager_AAF,TypeOverride,0x48);
struct Bombard_Projectile_AAF {void* Source;float Position[3];std::int32_t Owner,Bone;std::uint32_t BonePadding;void* Target;float End[3];std::uint32_t EndPadding;void* Type;std::uint8_t Tail[0x10];};AAF_FIELD(Bombard_Projectile_AAF,Source,0);AAF_FIELD(Bombard_Projectile_AAF,Position,8);AAF_FIELD(Bombard_Projectile_AAF,Owner,0x14);AAF_FIELD(Bombard_Projectile_AAF,Bone,0x18);AAF_FIELD(Bombard_Projectile_AAF,End,0x28);AAF_FIELD(Bombard_Projectile_AAF,Type,0x38);static_assert(sizeof(Bombard_Projectile_AAF)==0x50);
struct Bombard_Projectile_Type_AAF {std::uint8_t Pad[0x480];float Radius;};AAF_FIELD(Bombard_Projectile_Type_AAF,Radius,0x480);
}
namespace leaf {
void Update_Planetary_Bombardment_AAF(void* self,std::uint32_t time){
 auto* s=static_cast<Bombard_Manager_AAF*>(self);if(!s->Enabled)return;Update_Light_Pulses_NO(self);void* current=Current_Pointer(::players::Primary_Field<void>());bool played=false;
 auto spawn=[&](void* type,std::int32_t player,const float* point){float zero[3]{0,0,0};void* result=Create_Object_ZI((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,type,player,point,zero,0,0);Attach_Object_Render_Model_UQ(result);};
 auto frameCount=[](){return static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());};auto toInt=[](float n){return _mm_cvttss_si32(_mm_set_ss(n));};
 for(std::int32_t i=0;i<s->Count;++i){auto* records=s->Records;auto* player=static_cast<Bombard_Player_AAF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));auto* type=player->Type;if(s->TypeOverride)type=s->TypeOverride;auto& record=records[i];if(!type->ProjectileCount||!record.Enabled)continue;
 if(!record.Firing){const auto old=record.Available;
 // Signature from call site 0x14052a8fb: mode slot 68, RCX mode, EDX player index; full RAX used.
 void* object=Slot_AAF<void*(*)(void*,std::int32_t)>(s->Mode,68)(s->Mode,i);if(record.IgnoreAvailability)record.Available=record.ReadyTime<=time;else if(object){if(!reimpl::original<bool(*)(void*)>(0x1405275a0)(object))record.Available=0;else if(reimpl::original<bool(*)(void*)>(0x14028af80)(engine::modes::Manager_Field<void,0x0>())||leaf_f::Has_Kind3_Pointer_Not_Kind1(engine::modes::Manager_Field<leaf_f::KindOwner,0x0>()))record.Available=1;else record.Available=record.ReadyTime<=time;}
 if(old||record.Available!=1||played||!Flag_Table_Entry_Permits_Entry(self,i))continue;player=static_cast<Bombard_Player_AAF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(!player)continue;Debug_Printf("PlanetaryBombardManagerClass: Planetary bombardment now available for player %s\012",player->Type->Name.c_str());if(static_cast<std::int32_t>(time)<=0)continue;void* sound;if(player==current)sound=player->Type->OwnSound;else if(Flag_Table_Is_Clear_For_Entry(current,player)==1)sound=player->Type->AllySound;else if(collision::Owners_Related(current,player)==1)sound=player->Type->EnemySound;else continue;if(sound){Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.f,0,0);played=true;}continue;}
 if(record.SpawnTime!=-1&&record.SpawnTime<static_cast<std::int32_t>(time)){if(record.Stage<type->ObjectCount)spawn(type->Objects[record.Stage],i,record.Position);record.SpawnTime=-1;}if(static_cast<std::int32_t>(record.NextShot)>=static_cast<std::int32_t>(time))continue;
 void* projectile=type->Projectiles[record.Stage<type->ProjectileCount?record.Stage:type->ProjectileCount-1];float position[3]{record.Position[0],record.Position[1],record.Position[2]};if(type->Shots>1&&(record.Shot||record.Stage)&&*engine::config::Game_Constants_Field<std::int32_t,0x11eb0>()>0){auto sector=record.Sector;if(sector>=*engine::config::Game_Constants_Field<std::int32_t,0x11eb0>())sector=0;record.Sector=sector+1;auto quadrant=(*engine::config::Game_Constants_Field<std::int32_t*,0x11ea8>())[sector];float angle=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),static_cast<float>(quadrant)*90.f,static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(quadrant)+1))*90.f-1.f);angle=((3.1415927410125732f*2.f)/360.f)*angle;std::uint32_t bits;std::memcpy(&bits,&angle,4);float cosine=(bits&0x7f800000)>0x1d000000?foundation::Cosine(angle):1.f;float sine=(bits&0x7f800000)>0x1d000000?foundation::Sine(angle):angle;float radius=static_cast<Bombard_Projectile_Type_AAF*>(projectile)->Radius;const float minimum=1.f>radius?1.f:radius;const float maximum=type->Radius-minimum;const float x=cosine-sine*0.f,y=cosine*0.f+sine;float distance=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),minimum,maximum);position[0]+=x*distance;position[1]+=y*distance;position[2]+=distance*0.f;}
 float start[3]{*engine::config::Game_Constants_Field<float,0x11e94>()+position[0],*engine::config::Game_Constants_Field<float,0x11e98>()+position[1],*engine::config::Game_Constants_Field<float,0x11e9c>()+position[2]};Bombard_Projectile_AAF shot;Construct_Object_Scale_Record_WS(&shot,nullptr);shot.Bone=-1;shot.Source=nullptr;for(int j=0;j<3;++j){shot.Position[j]=start[j];shot.End[j]=position[j];}shot.Owner=i;shot.Type=projectile;Spawn_Projectile_ZU(&shot);
 const auto capacity=type->DurationCapacity;const auto count=static_cast<std::int32_t>(capacity<<1)>>1;float* durations=nullptr;std::int32_t durationCount=0;if(count){if(capacity&0x80000000U){HANDLE heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();durations=static_cast<float*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,static_cast<SIZE_T>(static_cast<std::int64_t>(count))*4));}else durations=reimpl::call<float*>(0x140769c9c,static_cast<std::uint64_t>(static_cast<std::int64_t>(count))*4);durationCount=type->DurationCount;for(std::int32_t j=0;j<type->DurationCount;++j){durations[j]=type->Durations[j];durationCount=type->DurationCount;}}
 const auto stage=record.Stage;float color[3]{0,0,0},radius=0;if(stage<type->ColorCount)for(int j=0;j<3;++j)color[j]=type->Colors[stage][j];if(stage<type->RadiusCount)radius=type->Radii[stage];if(stage<durationCount&&durations[stage]>0.f){auto frames=toInt(frameCount()*durations[stage]);auto* light=reimpl::call<Bombard_Light_AAF*>(0x140769c58,std::uint64_t{0x3c});if(light){for(int j=0;j<3;++j){light->Position[j]=position[j];light->Color[j]=color[j];light->Scale[j]=1.f;}light->Radius=radius;light->Frames=frames;light->Zero20=0;light->Zero34=0;light->Zero30=0;light->Alpha=1.f;}
 auto size=s->Lights.Count;const auto cap=static_cast<std::int32_t>(s->Lights.Capacity<<1)>>1;if(size>=cap){auto increment=cap/10;if(increment<10)increment=10;Resize_Pointer_Vector_BV(&s->Lights,static_cast<std::uint32_t>(cap+increment),0,1);size=s->Lights.Count;}s->Lights.Data[size]=light;++s->Lights.Count;}
 ++record.Shot;if(record.Shot<type->Shots)record.NextShot+=static_cast<std::uint32_t>(toInt(frameCount()*type->ShotDelay));else{const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(record.Stage)+1);record.Stage=next;if(next<type->Stages){record.Shot=0;record.NextShot+=static_cast<std::uint32_t>(toInt(frameCount()*type->StageDelay));if(next<type->ObjectCount)spawn(type->Objects[next],i,record.Position);}else{record.ReadyTime=time+record.Delay;record.Firing=0;float zero[3]{0,0,0};auto* objects=static_cast<Dynamic_Pointers_AAF*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_AAF*,0x38>())->Objects,0x69,i,-1,zero,0.f,0x7fffffff,-1));if(objects)for(std::int32_t j=0;j<objects->Count;++j)if(objects->Data[j])Destroy_Object_ZI(objects->Data[j],1);}}
 if(durations){if(capacity&0x80000000U){HANDLE heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,durations);}else reimpl::call<void>(0x140769c94,durations,std::uint64_t{0});}
 }
}
REIMPL_REPLACE(0x14052a110,leaf::Update_Planetary_Bombardment_AAF);
}

#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
namespace {
struct Firing_Type_AAF {std::uint8_t Pad[0xa4];std::uint8_t AttackTimed;std::uint8_t Pada5[0x53];game_stl::String Name;std::uint8_t Pad118[0x328];std::uint32_t Checksum;std::uint8_t Pad444[0x30];float Power;std::uint8_t Pad478[0x44];float Range;std::uint8_t Pad4c0[0xd80];void* Sound;std::uint8_t Pad1248[0x400];std::uint64_t Mask;std::uint8_t Pad1650[0x998];std::uint32_t Category;};
AAF_FIELD(Firing_Type_AAF,AttackTimed,0xa4);AAF_FIELD(Firing_Type_AAF,Name,0xf8);AAF_FIELD(Firing_Type_AAF,Checksum,0x440);AAF_FIELD(Firing_Type_AAF,Power,0x474);AAF_FIELD(Firing_Type_AAF,Range,0x4bc);AAF_FIELD(Firing_Type_AAF,Sound,0x1240);AAF_FIELD(Firing_Type_AAF,Mask,0x1648);AAF_FIELD(Firing_Type_AAF,Category,0x1fe8);
struct Firing_Definition_AAF {std::uint8_t Pad[0x48];std::uint32_t Kind;std::uint8_t Pad4c[2];std::uint8_t CheckArc,RandomOrigin;std::uint8_t Pad50[0x1b0];float Arc;std::uint8_t Pad204[0xc];Firing_Type_AAF* Projectile;std::uint8_t Pad218[8];Firing_Type_AAF* SpecialProjectile;float MinDelay,MaxDelay;std::uint32_t Burst;float BurstDelay;std::uint8_t Pad238[4];float MinimumRange;void* Sound;std::uint8_t Pad248[8];float AbilityFactors[77];std::uint8_t Pad384[0xf4];float Power;std::uint8_t Pad47c[0x28];std::int32_t SpawnDelay;};
AAF_FIELD(Firing_Definition_AAF,Kind,0x48);AAF_FIELD(Firing_Definition_AAF,CheckArc,0x4e);AAF_FIELD(Firing_Definition_AAF,RandomOrigin,0x4f);AAF_FIELD(Firing_Definition_AAF,Arc,0x200);AAF_FIELD(Firing_Definition_AAF,Projectile,0x210);AAF_FIELD(Firing_Definition_AAF,SpecialProjectile,0x220);AAF_FIELD(Firing_Definition_AAF,MinDelay,0x228);AAF_FIELD(Firing_Definition_AAF,MaxDelay,0x22c);AAF_FIELD(Firing_Definition_AAF,Burst,0x230);AAF_FIELD(Firing_Definition_AAF,BurstDelay,0x234);AAF_FIELD(Firing_Definition_AAF,MinimumRange,0x23c);AAF_FIELD(Firing_Definition_AAF,Sound,0x240);AAF_FIELD(Firing_Definition_AAF,AbilityFactors,0x250);AAF_FIELD(Firing_Definition_AAF,Power,0x478);AAF_FIELD(Firing_Definition_AAF,SpawnDelay,0x4a4);
struct Firing_Effects_AAF {std::uint8_t Pad[0x394];std::int32_t Ammo;};AAF_FIELD(Firing_Effects_AAF,Ammo,0x394);
struct Fired_Data_AAF {std::uint8_t Pad[8];void* Target;std::uint32_t Hardpoint;std::uint8_t Pad14[4];void* StickyTarget;std::uint32_t StickyHardpoint;float Direction[3];std::uint8_t Pad30[0xc];float Destination[3];std::uint8_t Pad48[0x10];std::uint32_t SourceId,Zero,SpawnFrame;float Power;std::uint32_t Checksum;float Range;std::uint8_t Pad70[4];float InitialAngles[3],InitialPosition[3];std::uint32_t InitialFrame;float Speed;std::uint8_t Pad94[0x1c];void* Sound;};
AAF_FIELD(Fired_Data_AAF,Target,8);AAF_FIELD(Fired_Data_AAF,Hardpoint,0x10);AAF_FIELD(Fired_Data_AAF,StickyTarget,0x18);AAF_FIELD(Fired_Data_AAF,StickyHardpoint,0x20);AAF_FIELD(Fired_Data_AAF,Direction,0x24);AAF_FIELD(Fired_Data_AAF,Destination,0x3c);AAF_FIELD(Fired_Data_AAF,SourceId,0x58);AAF_FIELD(Fired_Data_AAF,Zero,0x5c);AAF_FIELD(Fired_Data_AAF,SpawnFrame,0x60);AAF_FIELD(Fired_Data_AAF,Power,0x64);AAF_FIELD(Fired_Data_AAF,Checksum,0x68);AAF_FIELD(Fired_Data_AAF,Range,0x6c);AAF_FIELD(Fired_Data_AAF,InitialAngles,0x74);AAF_FIELD(Fired_Data_AAF,InitialPosition,0x80);AAF_FIELD(Fired_Data_AAF,InitialFrame,0x8c);AAF_FIELD(Fired_Data_AAF,Speed,0x90);AAF_FIELD(Fired_Data_AAF,Sound,0xb0);
struct Firing_Object_AAF {std::uint8_t Pad[0x38];std::uint8_t Signals[0x18];std::uint32_t Id;std::uint8_t Pad54[4];std::int32_t Owner;std::uint8_t Pad5c[0x1c];float Position[3],Angles[3];std::uint8_t Pad90[0x58];Fired_Data_AAF* Projectile;std::uint8_t Padf0[0x10];Firing_Effects_AAF* Effects;std::uint8_t Pad108[0x140];float Matrix[12];std::uint8_t Pad278[0x20];Firing_Type_AAF* Type;std::uint8_t Pad2a0[0x10];Firing_Object_AAF* Parent;void* Mode;std::uint8_t Pad2c0[0x88];std::uint8_t TargetInterface;std::uint8_t Pad349[0x57];std::uint8_t Flags;std::uint8_t Pad3a1[0x13];std::uint8_t Clash;};
AAF_FIELD(Firing_Object_AAF,Signals,0x38);AAF_FIELD(Firing_Object_AAF,Id,0x50);AAF_FIELD(Firing_Object_AAF,Owner,0x58);AAF_FIELD(Firing_Object_AAF,Position,0x78);AAF_FIELD(Firing_Object_AAF,Angles,0x84);AAF_FIELD(Firing_Object_AAF,Projectile,0xe8);AAF_FIELD(Firing_Object_AAF,Effects,0x100);AAF_FIELD(Firing_Object_AAF,Matrix,0x248);AAF_FIELD(Firing_Object_AAF,Type,0x298);AAF_FIELD(Firing_Object_AAF,Parent,0x2b0);AAF_FIELD(Firing_Object_AAF,Mode,0x2b8);AAF_FIELD(Firing_Object_AAF,TargetInterface,0x348);AAF_FIELD(Firing_Object_AAF,Flags,0x3a0);AAF_FIELD(Firing_Object_AAF,Clash,0x3b4);
struct Firing_Weapon_AAF {std::uint8_t Pad[0x10];Firing_Object_AAF* Source;std::uint8_t Pad18[8];Firing_Definition_AAF* Definition;std::uint8_t Pad28[0x14];std::int32_t Origin;std::uint8_t Pad40[0x18];std::uint32_t Delay,Burst;std::uint8_t Pad60[8];std::uint32_t Frame;std::uint8_t Pad6c[0x28];std::int32_t Bone;std::uint8_t Pad98[0x10];void* Target;std::uint8_t Padb0[0x18];std::int32_t Owner;};AAF_FIELD(Firing_Weapon_AAF,Source,0x10);AAF_FIELD(Firing_Weapon_AAF,Definition,0x20);AAF_FIELD(Firing_Weapon_AAF,Origin,0x3c);AAF_FIELD(Firing_Weapon_AAF,Delay,0x58);AAF_FIELD(Firing_Weapon_AAF,Burst,0x5c);AAF_FIELD(Firing_Weapon_AAF,Frame,0x68);AAF_FIELD(Firing_Weapon_AAF,Bone,0x94);AAF_FIELD(Firing_Weapon_AAF,Target,0xa8);AAF_FIELD(Firing_Weapon_AAF,Owner,0xc8);
struct Firing_Hardpoint_AAF {std::uint8_t Pad[0x10];void* Object;std::int32_t Index;};AAF_FIELD(Firing_Hardpoint_AAF,Object,0x10);AAF_FIELD(Firing_Hardpoint_AAF,Index,0x18);
struct Firing_Power_AAF {std::uint8_t Pad[0x17c];float Factor;};AAF_FIELD(Firing_Power_AAF,Factor,0x17c);
struct Firing_Listener_AAF {std::uint8_t Pad[0x18];std::uint8_t Listener;};AAF_FIELD(Firing_Listener_AAF,Listener,0x18);
struct Firing_Mode_AAF {std::uint8_t Pad[0x20];Frame_Mode_AAF* Time;};AAF_FIELD(Firing_Mode_AAF,Time,0x20);
struct Firing_Tree_AAF {std::uint8_t Data[0x20];};struct Firing_Settings_AAF {Firing_Tree_AAF Trees[11];};AAF_FIELD(Firing_Settings_AAF,Trees,0);static_assert(sizeof(Firing_Settings_AAF)==0x160);
}
namespace leaf {
bool Fire_Weapon_At_Object_AAF(void* self,void* object,void* hardpoint){
 auto* s=static_cast<Firing_Weapon_AAF*>(self);auto* target=static_cast<Firing_Object_AAF*>(object);auto* part=static_cast<Firing_Hardpoint_AAF*>(hardpoint);if(!s->Source||!target||(part&&part->Object!=target)||(target->Flags&0x40))return false;
 // Signatures from call sites 0x140382637/82924/82f41: GameObject slot 2, RCX receiver, EDX interface ID; first site also passes own untouched R8 hardpoint; RAX tested or used.
 auto query=[](void* p,std::int32_t id){return Slot_AAF<void*(*)(void*,std::int32_t)>(p,2)(p,id);};if(Slot_AAF<void*(*)(void*,std::int32_t,void*)>(target,2)(target,0x11,hardpoint))return false;if(leaf::Timeout_Check_Field_2BC_Entry(target)&&!s->Source->Type->AttackTimed)return false;auto* effects=s->Source->Effects;if(effects&&(effects->Ammo>0||(effects->Ammo<0&&s->Definition->Kind!=10)))return false;
 if(leaf::Object_Category_Mask_Check_X(s->Definition,target)==1||Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),s->Source->Owner,target,1)==1)return false;if((s->Source->Clash==1||target->Clash==1)&&!GameObject_Shares_Hero_Clash_OT(s->Source,target))return false;
 float temporary[3];if(!part){void* position= ::gameobject::Position_With_Type_Offset<void*, void*>(s->Source,temporary);part=static_cast<Firing_Hardpoint_AAF*>(Nearest_Hardpoint_CL(target,static_cast<const float*>(position),0,0));}
 float first[12],second[12];if(s->Definition->CheckArc==1){void* model=Resolve_Named_Model_KR(self);if(!model||s->Bone<0||!alHModel_Copy_Matrix_NF(model,s->Bone,second))return false;float forward[3]{second[0],second[4],second[8]};normalize_constraint_vector(forward);float delta[3]{target->Position[0]-second[3],target->Position[1]-second[7],target->Position[2]-second[11]};normalize_constraint_vector(delta);float dot=(forward[1]*delta[1]+forward[0]*delta[0])+forward[2]*delta[2];float radians=((3.1415927410125732f*2.f)/360.f)*s->Definition->Arc;std::uint32_t bits;std::memcpy(&bits,&radians,4);float cosine=(bits&0x7f800000)>0x1d000000?foundation::Cosine(radians):1.f;if(cosine>dot)return false;}
 auto* projectile=s->Definition->Projectile;if(s->Definition->SpecialProjectile&&effects&&effects->Ammo<0)projectile=s->Definition->SpecialProjectile;void* selected=Find_Ability_Target_Value_VX(s->Source,target,part?part->Index:-1);if(selected)projectile=static_cast<Firing_Type_AAF*>(selected);else{if(s->Source->Parent&&(Is_Unit_Ability_Enabled_VU(s->Source->Parent,0x29,1)||Is_Unit_Ability_Enabled_VU(s->Source->Parent,0x22,1)))return false;if(!projectile)return false;}
 float point[3];if(!part){ ::gameobject::Position_With_Type_Offset<void*, void*>(target,temporary);std::uint8_t found=0;if(target->TargetInterface!=0xff){target=static_cast<Firing_Object_AAF*>(reimpl::original<void*(*)(void*)>(0x140405870)(query(target,0x16)));if(!target)return false;}float* result=Find_Reachable_Target_Point_UM(self,temporary,target,&found);for(int i=0;i<3;++i)point[i]=result[i];if(!found)return false;}else{auto* result=static_cast<float*>(Sample_Vec3_By_Index(part,temporary));for(int i=0;i<3;++i)point[i]=result[i];}
 const float identity[12]{1,0,0,0,0,1,0,0,0,0,1,0};std::memcpy(first,identity,sizeof(first));std::memcpy(second,identity,sizeof(second));temporary[0]=0;temporary[1]=0;if(!Get_Attachment_Matrices_TM(self,temporary,first,second))return false;float dy=temporary[1]-point[1],dx=temporary[0]-point[0];float distance=foundation::Square_Root(dy*dy+dx*dx);float range=Modified_Object_Value_RH(self);range+=GameObject_Get_Bounds_Radius_OV(target);if(distance>range||s->Definition->MinimumRange>distance)return false;
 if(engine::application::space_trace::hardpoints){
  auto* mode=*engine::modes::Manager_Field<Frame_Mode_AAF*,0x38>();
  std::fprintf(stderr,"Fork ion attachment: frame=%d actor=%u slot=%d target=%u part=%d random=%u source=%.9g,%.9g,%.9g angles=%.9g,%.9g,%.9g first=%.9g,%.9g,%.9g second=%.9g,%.9g,%.9g point=%.9g,%.9g,%.9g\n",
    mode?mode->Frame:-1,unsigned(s->Source->Id),static_cast<Firing_Hardpoint_AAF*>(self)->Index,unsigned(target->Id),part?part->Index:-1,
    unsigned(s->Definition->RandomOrigin),s->Source->Position[0],s->Source->Position[1],s->Source->Position[2],
    s->Source->Angles[0],s->Source->Angles[1],s->Source->Angles[2],first[3],first[7],first[11],second[3],second[7],second[11],point[0],point[1],point[2]);
 }
 float origin[3];if(s->Definition->RandomOrigin==1){for(int i=0;i<3;++i){const auto index=i*4+3;const float a=first[index],b=second[index];const float minimum=a<b?a:b,maximum=a>b?a:b;origin[i]=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),minimum,maximum);}}
 else{bool useFirst=s->Origin<0||leaf::Roll_Percent_Below_FM(engine::simulation::Random_State_Field<std::uint32_t>(),0x32);for(int i=0;i<3;++i)origin[i]=(useFirst?first:second)[i*4+3];}
 for(int i=0;i<3;++i)temporary[i]=origin[i];float velocity=collision::Collision_Type_Speed(projectile,nullptr);float intercept[3];auto* solved=Solve_Curved_Motion_Intercept_RT(s->Source,intercept,target,point,temporary,velocity);float initial[3]{solved[0],solved[1],solved[2]};for(int i=0;i<3;++i)point[i]=initial[i];if((initial[1]*initial[1]+initial[0]*initial[0])+initial[2]*initial[2]==0.f||!Within_Attachment_Angles_UC(self,point))return false;
 auto* targetType=target->Type;if(!targetType->Mask){auto* effective=static_cast<Firing_Type_AAF*>(GameObject_Get_Effective_Type_OV(target));Debug_Printf("Error: Object type %s has no XML category mask assigned to it.\012",effective->Name.c_str());targetType=target->Type;}for(int i=0;i<3;++i)temporary[i]=point[i];auto* scattered=Scatter_Hardpoint_Target_WF(self,intercept,distance,temporary,targetType->Mask,projectile->Category);for(int i=0;i<3;++i)point[i]=scattered[i];float angle[3];Direction_To_Euler_BV(angle,origin,point);float orientation[3]{angle[0],angle[1],angle[2]};auto* player=static_cast<Player_Id_AAF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Source->Owner));auto* fired=static_cast<Firing_Object_AAF*>(Create_Object_ZI(s->Source->Mode,projectile,player->Id,origin,orientation,1,0));
 void* sound=nullptr;if(!*audio::Audio_Constants_Field<std::uint8_t,0x1d8>()){sound=s->Definition->Sound;if(!sound)sound=s->Source->Type->Sound;if(sound&&s->Definition->SpawnDelay<=0)Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,fired->Position,s->Source,0.f,0);}
 auto* data=fired->Projectile;data->SourceId=s->Source->Id;data->Zero=0;float power=s->Definition->Power;if(!(power>0.f))power=projectile->Power;data->Power=power;if(effects&&effects->Ammo<0){++effects->Ammo;auto* ability=reimpl::original<Firing_Power_AAF*(*)(void*,std::int32_t)>(0x1403952a0)(s->Source,0x46);if(ability)data->Power=ability->Factor*data->Power;}
 auto checksum=leaf_dh::Update_Name_Checksum(s->Definition);data->Checksum=checksum?leaf_dh::Update_Name_Checksum(s->Definition):projectile->Checksum;range=Modified_Object_Value_RH(self);if(!(range>0.f))range=projectile->Range;data->Range=range;data->Range=GameObject_Get_Bounds_Radius_OV(target)+data->Range;if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(target))&&!Is_Below_Global_Threshold_RX(s->Source->Type))data->Range=GameObject_Get_Bounds_Radius_OV(target->Parent)+data->Range;data->Target=target;float height=point[2]-origin[2];std::uint32_t heightBits;std::memcpy(&heightBits,&height,4);heightBits&=0x7fffffff;std::memcpy(&height,&heightBits,4);data->Range=height+data->Range;
 if(s->Definition->SpawnDelay>0){auto* mode=*engine::modes::Manager_Field<Frame_Mode_AAF*,0x38>();data->SpawnFrame=static_cast<std::uint32_t>(mode?mode->Frame:0)+static_cast<std::uint32_t>(s->Definition->SpawnDelay);Disable_And_Remove_Model_RZ(fired);data->Sound=sound;}
 auto* iface=static_cast<Firing_Listener_AAF*>(query(fired,8));void* listener=iface?&iface->Listener:nullptr;Attach_Signal_If_Present_QP(statics::Signal_Generator(),&target->Signals,listener,0x28);data->Zero=0;data->Hardpoint=part?static_cast<std::uint32_t>(part->Index):0xffffffff;
 if(projectile->Category==1){data->StickyTarget=data->Target;data->StickyHardpoint=data->Hardpoint;float delta[3]{point[0]-initial[0],point[1]-initial[1],point[2]-initial[2]};if(data->Target){std::memcpy(first,static_cast<Firing_Object_AAF*>(data->Target)->Matrix,sizeof(first));Invert_Uniform_Scale_Transform_BW(first,second);for(int row=0;row<3;++row)data->Direction[row]=(second[row*4]*delta[0]+second[row*4+1]*delta[1])+second[row*4+2]*delta[2];}}
 else{for(int i=0;i<3;++i){data->InitialAngles[i]=fired->Angles[i];data->InitialPosition[i]=fired->Position[i];}data->InitialFrame=static_cast<Firing_Mode_AAF*>(fired->Mode)->Time->Frame;data->Speed=collision::Collision_Type_Speed(projectile,nullptr);data->StickyTarget=nullptr;data->StickyHardpoint=0xffffffff;for(int i=0;i<3;++i)data->Destination[i]=point[i];}
 Notify_Object_Target_Event_ZU(s->Source,target,fired);
 // Hardpoint weapons create their actual registered projectile above rather
 // than through the direct-weapon Spawn_Projectile path. Observe only after
 // source/target metadata is initialized and native notification returns.
 engine::application::Observe_Space_Player_Projectile(s->Source,target,fired);
 auto burst=s->Burst;if(burst){--burst;s->Burst=burst;}
 auto toInt=[](float value){return _mm_cvttss_si32(_mm_set_ss(value));};auto toInt64=[](float value){return _mm_cvttss_si64(_mm_set_ss(value));};
 auto factor=[&](){auto ability=collision::Type_Behavior_Index(s->Source->Type,0);float value=1.f;if(Is_Unit_Ability_Enabled_VU(s->Source,static_cast<std::int32_t>(ability),1))value=s->Definition->AbilityFactors[static_cast<std::int32_t>(ability)];value*=collision::Object_Behavior_Factor(s->Source,1);ability=collision::Type_Behavior_Index(s->Source->Type,1);if(Is_Unit_Ability_Enabled_VU(s->Source,static_cast<std::int32_t>(ability),1))value*=s->Definition->AbilityFactors[static_cast<std::int32_t>(ability)];return value;};
 Firing_Settings_AAF settings;float modifier;
 if(!burst){auto* definition=s->Definition;auto delay=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),toInt(definition->MinDelay*100.f),toInt(definition->MaxDelay*100.f));s->Delay=static_cast<std::uint32_t>(toInt64(static_cast<float>(delay)*static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())))/100;auto* mode=*engine::modes::Manager_Field<Frame_Mode_AAF*,0x38>();s->Frame=mode?static_cast<std::uint32_t>(mode->Frame):0;if(s->Owner!=-1){void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner);if(owner){reimpl::original<void(*)(void*,void*)>(0x140285d70)(owner,self);s->Owner=-1;}}float multiplier=factor();if(multiplier<1.f)s->Delay=static_cast<std::uint32_t>(toInt(static_cast<float>(s->Delay)*multiplier+0.5f));modifier=collision::Object_Behavior_Factor(s->Source,9);Construct_Eleven_Tree_Settings_LA(&settings);Merge_Object_Parameters_MC(s->Source,&settings);}
 else{s->Delay=static_cast<std::uint32_t>(toInt64(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*s->Definition->BurstDelay));float multiplier=factor();s->Delay=static_cast<std::uint32_t>(toInt(static_cast<float>(s->Delay)*multiplier+0.5f));modifier=collision::Object_Behavior_Factor(s->Source,9);Construct_Eleven_Tree_Settings_LA(&settings);Merge_Object_Parameters_MC(s->Source,&settings);}
 // The LEA rbp+0xd0 is the seventh 0x20-byte tree in settings at rbp+0x10, not an independent uninitialized local.
 void* compare;void* combine;compare=engine::modifiers::Float_Greater_Table();combine=engine::modifiers::Float_Plus_Table();modifier*=Reduce_Float_Modifiers_OV(&settings.Trees[6],&combine,&compare)+1.f;
 if(!burst){if(modifier>0.f&&modifier<1.f)s->Delay=static_cast<std::uint32_t>(toInt(static_cast<float>(s->Delay)/modifier+0.5f));const float clamped=modifier>0.f?modifier:0.f;s->Burst=static_cast<std::uint32_t>(toInt(static_cast<float>(s->Definition->Burst)*clamped+0.5f));}else{std::int32_t delay=0;if(modifier>0.f)delay=toInt(static_cast<float>(s->Delay)/modifier+0.5f);else s->Burst=0;s->Delay=static_cast<std::uint32_t>(delay);}
 engine::application::Observe_Power_Shot(s->Source,target,fired,self,data->SourceId,data->Checksum,burst,s->Delay);
 Destroy_Eleven_Trees_QQ(&settings);if(s->Target!=target){if(s->Target)leaf::Clear_Weapon_Reference_AK(self,&s->Target);Set_Slot_Notify_On_Change_Entry(self,target,&s->Target);}return true;
}
REIMPL_REPLACE(0x1403825b0,leaf::Fire_Weapon_At_Object_AAF);
}
