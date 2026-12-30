#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/leaf/leaf_ba/count_kind.hpp"
#include "game/ai/conflict_evaluation.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/players/control_source_query.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ability/callbacks.hpp"
#include "game/ability/sabotage_notice.hpp"
#include "game/ai/the_ai.hpp"
#include "game/render/radar_database.hpp"
#include "game/application/startup_settings.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/particle_constants.hpp"
#include "game/render/particle_curves.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
// Original names unknown; layouts and signatures recovered from the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include <intrin.h>
#include <immintrin.h>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include <cstring>
#include <cmath>

namespace {
using U8=std::uint8_t; using U32=std::uint32_t; using I32=std::int32_t; using U64=std::uint64_t;
struct Point {float X,Y,Z;};
static_assert(sizeof(Point)==12);
struct Curve {U32 Kind; float Values[8]; U8 Flag24; U8 Pad25[3]; float Range28; U8 Flag2c; U8 Pad2d[3]; float Range30; float Value34; Point Maximum; U8 Flag44; U8 Pad45[3];};
static_assert(sizeof(Curve)==0x48);
static_assert(offsetof(Curve,Kind)==0); static_assert(offsetof(Curve,Values)==4);
static_assert(offsetof(Curve,Flag24)==0x24); static_assert(offsetof(Curve,Range28)==0x28);
static_assert(offsetof(Curve,Flag2c)==0x2c); static_assert(offsetof(Curve,Range30)==0x30);
static_assert(offsetof(Curve,Value34)==0x34); static_assert(offsetof(Curve,Maximum)==0x38);
static_assert(offsetof(Curve,Flag44)==0x44);
struct ByteCurve {U8 Pad00[0x18]; U8 Value; U8 Pad19[0x13]; U8 Samples[0x20]; U8 Pad4c[4];};
static_assert(sizeof(ByteCurve)==0x50); static_assert(offsetof(ByteCurve,Value)==0x18); static_assert(offsetof(ByteCurve,Samples)==0x2c);
struct Key {float Value; U32 Other;};
static_assert(sizeof(Key)==8); static_assert(offsetof(Key,Value)==0);
struct ScalarCurve {game_stl::Vector<Key> Keys; float Minimum; U32 Other1c; float Maximum;};
static_assert(offsetof(ScalarCurve,Keys)==0); static_assert(offsetof(ScalarCurve,Minimum)==0x18); static_assert(offsetof(ScalarCurve,Maximum)==0x20);
struct ParticleDefinition {
 U8 Pad000[0x410]; I32 Id; U8 Pad414[8]; Curve Position; Curve Velocity; Curve Size;
 U8 Pad4f4[4]; ByteCurve Red,Green,Blue; U8 Pad5e8[0x50]; ScalarCurve Lifetime;
 U8 Pad660[0x200]; float SizeVariation; U8 Pad864[0x14]; float SizeValue; U8 Pad87c[3]; U8 Refresh;
 U8 Pad880[0x48]; void* Texture; char TextureName[0x100]; U8 Pad9d0[0x718]; Point Extent;
 U8 Pad10f4[8]; float Scale10fc; float Scale1100; U8 Pad1104[3]; U8 HasMaster;
 ParticleDefinition* Spawn1; ParticleDefinition* Spawn2;
};
static_assert(offsetof(ParticleDefinition,Id)==0x410);
static_assert(offsetof(ParticleDefinition,Position)==0x41c);
static_assert(offsetof(ParticleDefinition,Velocity)==0x464);
static_assert(offsetof(ParticleDefinition,Size)==0x4ac);
static_assert(offsetof(ParticleDefinition,Red)==0x4f8);
static_assert(offsetof(ParticleDefinition,Green)==0x548);
static_assert(offsetof(ParticleDefinition,Blue)==0x598);
static_assert(offsetof(ParticleDefinition,Lifetime)==0x638);
static_assert(offsetof(ParticleDefinition,SizeVariation)==0x860);
static_assert(offsetof(ParticleDefinition,SizeValue)==0x878);
static_assert(offsetof(ParticleDefinition,Refresh)==0x87f);
static_assert(offsetof(ParticleDefinition,Texture)==0x8c8);
static_assert(offsetof(ParticleDefinition,TextureName)==0x8d0);
static_assert(offsetof(ParticleDefinition,Extent)==0x10e8);
static_assert(offsetof(ParticleDefinition,Scale10fc)==0x10fc);
static_assert(offsetof(ParticleDefinition,Scale1100)==0x1100);
static_assert(offsetof(ParticleDefinition,HasMaster)==0x1107);
static_assert(offsetof(ParticleDefinition,Spawn1)==0x1108);
static_assert(offsetof(ParticleDefinition,Spawn2)==0x1110);
struct Particle {
 U8 Pad000[0x100]; void* Context; U8 Pad108[0x10]; ParticleDefinition* Definition;
 U8 Pad120[0x108]; U8 SavedMaster; U8 SavedLinkedMaster; U8 Pad22a[6]; Particle* SavedLinked;
 ParticleDefinition* SavedLinked1; ParticleDefinition* SavedLinked2; ParticleDefinition* Saved2; ParticleDefinition* Saved1;
 U8 Pad258[0x10]; U8 Refresh;
};
static_assert(offsetof(Particle,Context)==0x100);
static_assert(offsetof(Particle,Definition)==0x118);
static_assert(offsetof(Particle,SavedMaster)==0x228);
static_assert(offsetof(Particle,SavedLinkedMaster)==0x229);
static_assert(offsetof(Particle,SavedLinked)==0x230);
static_assert(offsetof(Particle,SavedLinked1)==0x238);
static_assert(offsetof(Particle,SavedLinked2)==0x240);
static_assert(offsetof(Particle,Saved2)==0x248);
static_assert(offsetof(Particle,Saved1)==0x250);
static_assert(offsetof(Particle,Refresh)==0x268);
template<class F> F Slot_YR(void* p,std::size_t slot) {return reinterpret_cast<F>((*static_cast<void***>(p))[slot]);}
// Reference-count calls: signature from call site, only rcx is defined (the
// vtable register is scratch). 0x140161c72 / 0x140161c91; 0x140134762 / 0x140134777.
void Replace_Reference_YR(void*& old,void* value) {
 if(old==value)return;
 if(old)Slot_YR<void(*)(void*)>(old,1)(old);
 old=value;
 if(value)Slot_YR<void(*)(void*)>(value,0)(value);
}
I32* Thread_Epoch_YR() {
 auto** blocks=reinterpret_cast<U8**>(__readgsqword(0x58));
 struct Epoch {U8 Pad[0xd4]; I32 Value;}; static_assert(offsetof(Epoch,Value)==0xd4);
 return &reinterpret_cast<Epoch*>(blocks[*reimpl::at<U32>(0x140b3b9a0)])->Value;
}
void Scale_Curve_YR(Curve& c,float scale) {
 for(float& v:c.Values)v=v*scale;
 c.Maximum.X=scale*c.Maximum.X; c.Maximum.Y=scale*c.Maximum.Y; c.Maximum.Z=scale*c.Maximum.Z;
 c.Range30=scale*c.Range30; c.Range28=scale*c.Range28;
 // Original stack copy leaves only record padding unwritten.
 Curve copy;
 copy.Kind=c.Kind; for(int i=0;i<8;++i)copy.Values[i]=c.Values[i];
 copy.Flag24=c.Flag24; copy.Range28=c.Range28; copy.Flag2c=c.Flag2c;
 copy.Range30=c.Range30; copy.Value34=c.Value34; copy.Maximum=c.Maximum; copy.Flag44=c.Flag44;
 reimpl::original<void(*)(void*)>(0x1401a4ec0)(&copy);
}
}
namespace leaf {
void Clear_Locomotor_YR(void* self,I32 force) { Clear_Locomotor_And_Animate_YN(self,force); }
REIMPL_REPLACE(0x14062c970,leaf::Clear_Locomotor_YR);
U32 Upload_Mesh_YR(void* self) {return Upload_Mesh_Storage_YN(self);}
REIMPL_REPLACE(0x140189d60,leaf::Upload_Mesh_YR);
std::uintptr_t Scale_Particle_YR(void* self,float scale,U32 flags) {
 auto* p=static_cast<Particle*>(self); Release_Record_Buffers(self);
 if(flags&1) {auto& c=p->Definition->Lifetime; c.Minimum=scale*c.Minimum; c.Maximum=scale*c.Maximum;
  for(U32 i=0;i<static_cast<U64>(c.Keys.Last-c.Keys.First);++i)c.Keys.First[i].Value=scale*c.Keys.First[i].Value;}
 if(flags&2)Scale_Curve_YR(p->Definition->Position,scale);
 if(flags&8)Scale_Curve_YR(p->Definition->Velocity,scale);
 if(flags&16) {p->Definition->SizeValue=scale*p->Definition->SizeValue; Scale_Curve_YR(p->Definition->Size,scale);}
 if(flags&32)p->Definition->Scale10fc=scale*p->Definition->Scale10fc;
 if(flags&64)p->Definition->Scale1100=scale*p->Definition->Scale1100;
 if(flags&4) {auto& v=p->Definition->Extent; const float x=scale*v.X,y=scale*v.Y,z=scale*v.Z; v={x,y,z};}
 return Refresh_Particles_YI(self,1);
}
REIMPL_REPLACE(0x14015e8b0,leaf::Scale_Particle_YR);
std::uintptr_t Set_Particle_Size_YR(void* self,float size) {
 auto* p=static_cast<Particle*>(self); p->Definition->SizeValue=size;
 p->Definition->Size.Maximum={size,size,size};
 auto* d=p->Definition; const float factor=d->SizeVariation,s=d->SizeValue;
 const float product=factor*s; const float high=(factor+(1.0f))*s;
 const float difference=s-product; Point low={difference>0.0f?difference:0.0f,0,0},upper={high,0,0};
 engine::render::Min_Max_Of_Two_Points(&d->Size,&low,&upper);
 if(p->Refresh||p->Definition->Refresh)return Refresh_Particles_YI(self,1);
 return reinterpret_cast<std::uintptr_t>(p->Definition);
}
REIMPL_REPLACE(0x140161b50,leaf::Set_Particle_Size_YR);
std::uintptr_t Set_Particle_Color_YR(void* self,U32 color) {
 auto* p=static_cast<Particle*>(self);
 auto* c=&p->Definition->Red; c->Value=static_cast<U8>(color); Sample_Byte_Curve_KV(c,c->Samples,32);
 c=&p->Definition->Green; c->Value=static_cast<U8>(color>>8); Sample_Byte_Curve_KV(c,c->Samples,32);
 c=&p->Definition->Blue; c->Value=static_cast<U8>(color>>16); Sample_Byte_Curve_KV(c,c->Samples,32);
 if(p->Refresh||p->Definition->Refresh)return Refresh_Particles_YI(self,1);
 return reinterpret_cast<std::uintptr_t>(p->Definition);
}
REIMPL_REPLACE(0x1401622a0,leaf::Set_Particle_Color_YR);
bool Set_Particle_Texture_YR(void* self,const char* name) {
 if(!name)return false;
 auto* p=static_cast<Particle*>(self);
 void* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),name,1,1,0);
 Replace_Reference_YR(p->Definition->Texture,texture);
 if(!p->Definition->Texture)return false;
 Lowercase_Base_Name_CK(p->Definition->TextureName,name); return true;
}
REIMPL_REPLACE(0x140161c30,leaf::Set_Particle_Texture_YR);
// Spawn dependencies: 0x140173f60 receives the definition in rdx, left
// from the load at 0x140161242; it is not a one-argument lookup.
bool Set_Spawn_Dependency_YR(void* self,void* definition,I32 which) {
 auto* p=static_cast<Particle*>(self); auto* target=static_cast<ParticleDefinition*>(definition);
 const char* error=nullptr;
 if(target&&target->HasMaster)error=reimpl::at<const char>(0x140819aa8);
 else {
  auto* d=p->Definition; p->SavedMaster=d->HasMaster;
  if(p->SavedMaster) {
   auto* linked=static_cast<Particle*>(Find_Particle_Linked_Definition_CN(p->Context,d)); p->SavedLinked=linked;
   if(!linked) {p->SavedMaster=0;p->Definition->HasMaster=0;}
   else {p->SavedLinkedMaster=linked->Definition->HasMaster;p->SavedLinked1=linked->Definition->Spawn1;p->SavedLinked2=linked->Definition->Spawn2;}
  }
  d=p->Definition;p->Saved2=d->Spawn2;p->Saved1=d->Spawn1; ParticleDefinition* old=nullptr;
  if(which==1) {if(d->Spawn1){d->Spawn1->HasMaster=0;d=p->Definition;old=d->Spawn1;}d->Spawn1=target;}
  else if(which==2) {if(d->Spawn2){d->Spawn2->HasMaster=0;d=p->Definition;old=d->Spawn2;}d->Spawn2=target;}
  if(which==1||which==2) {if(target)target->HasMaster=1;}
  if(!target) {void* found=Find_Holder_Index_By_Id(p->Context,old->Id,nullptr);if(found)Refresh_Particles_YI(found,1);return true;}
  void* found=Find_Holder_Index_By_Id(p->Context,target->Id,nullptr);
  if(found&&static_cast<U8>(Release_Linked_Values_TG(p->Context))) {Refresh_Particles_YI(found,1);return true;}
  p->Definition->HasMaster=p->SavedMaster;
  if(p->SavedMaster) {p->SavedLinked->Definition->HasMaster=p->SavedLinkedMaster;p->SavedLinked->Definition->Spawn1=p->SavedLinked1;p->SavedLinked->Definition->Spawn2=p->SavedLinked2;}
  p->Definition->Spawn2=p->Saved2;p->Definition->Spawn1=p->Saved1;
  error=reimpl::at<const char>(0x140819ae0);
 }
 (*reimpl::at<I32(*)(void*,const char*,const char*,U32)>(reimpl::Import::USER32_MessageBoxA))(nullptr,error,reimpl::at<const char>(0x140819a88),0x40);return false;
}
REIMPL_REPLACE(0x140161210,leaf::Set_Spawn_Dependency_YR);
}

namespace {
struct TextureHolder {U8 Pad00[0x88]; void* Texture; game_stl::String Name;};
static_assert(offsetof(TextureHolder,Texture)==0x88); static_assert(offsetof(TextureHolder,Name)==0x90);
struct ParticleContext {U8 Pad00[0xd0]; game_stl::Vector<void*> Particles; U8 PadE8[0x1d4]; float Detail; U8 Pad2c0[0x5c]; U8 Flags;};
static_assert(offsetof(ParticleContext,Particles)==0xd0);static_assert(offsetof(ParticleContext,Detail)==0x2bc);static_assert(offsetof(ParticleContext,Flags)==0x31c);
struct Behavior {void** Vtable; U8 Pad08[0x20]; void* Object;};
static_assert(offsetof(Behavior,Vtable)==0);static_assert(offsetof(Behavior,Object)==0x28);
struct Mode {void** Vtable; U8 Pad08[0x30]; void* Bombers; void* Planets; U8 Pad48[0x1a8]; void* Visibility;};
static_assert(offsetof(Mode,Vtable)==0);static_assert(offsetof(Mode,Bombers)==0x38);static_assert(offsetof(Mode,Planets)==0x40);static_assert(offsetof(Mode,Visibility)==0x1f0);
// Renderable mesh: source pointer holder at f0, source kind at f8.
struct Mesh {void** Vtable;U8 Pad08[0xe8];void** Source;I32 Kind;};
static_assert(offsetof(Mesh,Vtable)==0);static_assert(offsetof(Mesh,Source)==0xf0);static_assert(offsetof(Mesh,Kind)==0xf8);
struct Transform {float Values[12];}; static_assert(sizeof(Transform)==0x30);
struct Triple {U32 Values[3];}; static_assert(sizeof(Triple)==12);
struct Pair {U32 Values[2];}; static_assert(sizeof(Pair)==8);
struct LitVertex {Triple Position,Normal;U32 Color;Pair UV;};
static_assert(sizeof(LitVertex)==0x24);static_assert(offsetof(LitVertex,Position)==0);static_assert(offsetof(LitVertex,Normal)==0xc);static_assert(offsetof(LitVertex,Color)==0x18);static_assert(offsetof(LitVertex,UV)==0x1c);
struct Geometry {U8 Pad00[0x2c];U8 Visible;U8 Pad2d[0xcf];U32 Color;U8 Pad100[0xa0];game_stl::Vector<Triple> Positions;Triple* Normals;U8 Pad1c0[0x28];Pair* UVs;U8 Pad1f0[0x10];game_stl::Vector<std::uint16_t> Indices;U8 Pad218[4];I32 Kind;};
static_assert(offsetof(Geometry,Visible)==0x2c);static_assert(offsetof(Geometry,Color)==0xfc);static_assert(offsetof(Geometry,Positions)==0x1a0);static_assert(offsetof(Geometry,Normals)==0x1b8);static_assert(offsetof(Geometry,UVs)==0x1e8);static_assert(offsetof(Geometry,Indices)==0x200);static_assert(offsetof(Geometry,Kind)==0x21c);
struct Terrain {U8 Pad00[0x130];Geometry** Entries;U32 Count;};
static_assert(offsetof(Terrain,Entries)==0x130);static_assert(offsetof(Terrain,Count)==0x138);
struct TerrainOwner {U8 Pad00[8];Terrain* Data;};static_assert(offsetof(TerrainOwner,Data)==8);
}
namespace leaf {
void Set_Texture_Holder_YR(void* self,void* texture,const void* name) {
 auto* p=static_cast<TextureHolder*>(self);
 if(!texture) {
  void* value=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),engine::graphics::Flat_Bump_Texture_Name(),1,1,0);
  Replace_Reference_YR(p->Texture,value);p->Name.Size=0;
  if(p->Name.Capacity>=16)p->Name.Pointer[0]=0;else p->Name.Buffer[0]=0;
 }else {
  Replace_Reference_YR(p->Texture,texture);
  if(&p->Name!=name){auto* s=static_cast<const game_stl::String*>(name);Assign_String_TA(&p->Name,s->c_str(),s->Size);}
 }
}
REIMPL_REPLACE(0x140134710,leaf::Set_Texture_Holder_YR);
void Team_Locomotor_Reset_YR(void* self,I32 force) {
 Clear_Locomotor_And_Animate_YN(self,force);
 // TeamLocomotorBehaviorClass slot 46, signature from call site 0x14062faf1: rcx, edx; al tested.
 if(!Slot_YR<bool(*)(void*,I32)>(self,46)(self,force))return;
 void* object=static_cast<Behavior*>(self)->Object;
 // signature from call site 0x14062fb12: rcx receiver and edx=0x16, rax consumed.
 void* team=Slot_YR<void*(*)(void*,U32)>(object,2)(object,0x16);
 if(!team)return;
 for(I32 i=0;i<collision::Interface_Member_Count(team);++i) {
  void* member=collision::Interface_Member_At(team,i);if(!member)continue;
  // signature from call site 0x14062fb46: rcx, edx=1; r8 is vtable scratch.
  void* locomotor=Slot_YR<void*(*)(void*,U32)>(member,2)(member,1);if(!locomotor)continue;
  // signature from call sites 0x14062fb57 and 0x14062fb6f: rcx; then rcx, edx=0.
  if(Slot_YR<bool(*)(void*)>(locomotor,68)(locomotor))Slot_YR<void(*)(void*,U32)>(locomotor,40)(locomotor,0);
 }
}
REIMPL_REPLACE(0x14062fad0,leaf::Team_Locomotor_Reset_YR);
void Initialize_Mode_Managers_YR(void* self) {
 auto* p=static_cast<Mode*>(self);
 if(p->Bombers&&!*engine::modes::Manager_Field<U8,0xb0>())Initialize_Bomber_Manager_PX(p->Bombers,self);
 if(p->Planets&&!*engine::modes::Manager_Field<U8,0xb0>())Initialize_Planet_Schedule_XO(p->Planets,self);
 void* registry=engine::ai::Get_The_AI();
 leaf_gf::Notify_Registry_Entries_Field_360(registry,self);
 void* dispatcher=engine::signals::Get_Dispatcher();
 Dispatch_Optional_Signal_UB(dispatcher,engine::modes::Manager_Field<void,0x0>(),0x23,reinterpret_cast<std::uintptr_t>(self));
 // GameModeClass slot 28, signature from call site 0x14035ccf7: rcx; eax compared.
 if(p->Visibility&&Slot_YR<I32(*)(void*)>(self,28)(self)==1)Initialize_Mode_Visibility_YL(p->Visibility);
}
REIMPL_REPLACE(0x14035cc10,leaf::Initialize_Mode_Managers_YR);
void* Merge_Mesh_List_YR(void* objects,void* height,U8 flag) {
 auto* input=static_cast<game_stl::Vector<Mesh*>*>(objects);game_stl::Vector<Transform> transforms{};game_stl::Vector<void*> sources{};
 const I32 count=static_cast<I32>(input->Last-input->First);
 for(I32 i=0;i<count;++i) {
  auto* mesh=input->First[i];
  // signature from call site 0x14014d5dd: rcx, rax points at a 0x30-byte transform.
  Transform copy=*Slot_YR<const Transform*(*)(void*)>(mesh,12)(mesh);
  if(mesh->Kind==1) {
   void* source=*mesh->Source;
   if(transforms.Last==transforms.End)Insert_Plain48_Vector_SO(&transforms,transforms.Last,&copy);else *transforms.Last++=copy;
   if(sources.Last==sources.End)Insert_Qword_SX(&sources,sources.Last,&source);else *sources.Last++=source;
  }
 }
 void* merged=Merge_Transformed_Meshes_YU(&transforms,&sources,height,flag);void* result=nullptr;
 if(merged) {
  void* memory=game_stl::Game_New(0x120);if(memory)result=Copy_Renderable_Mesh_TH(memory,*input->First);
  Transform identity;std::memcpy(&identity,engine::math::Identity_Affine_Data<0>(),sizeof(identity));
  // signature from call site 0x14014d798: rcx=result, rdx=&identity; return unused.
  Slot_YR<void(*)(void*,const Transform*)>(result,11)(result,&identity);
  Replace_Reference_YR(*static_cast<Mesh*>(result)->Source,merged);Aggregate_Renderable_Bounds_CN(result);
 }
 if(sources.First)game_stl::Free_Storage(&sources);
 if(transforms.First)game_stl::Deallocate_Bytes(transforms.First,static_cast<U64>(transforms.End-transforms.First)*sizeof(Transform));
 return result;
}
REIMPL_REPLACE(0x14014d570,leaf::Merge_Mesh_List_YR);
void Draw_Particle_Geometry_YR(void* self) {
 auto* p=static_cast<Geometry*>(self);
 if(p->Kind==12&&engine::graphics::Shader_Quality()<=0)return;
 if(!p->Visible||p->Positions.Last==p->Positions.First)return;
 void* vertices;std::uint16_t* indices;
 reimpl::original<U8(*)(I32,U64,U64,U64)>(0x14013d5a0)(static_cast<I32>(p->Positions.Last-p->Positions.First),reinterpret_cast<U64>(&vertices),static_cast<U64>(p->Indices.Last-p->Indices.First),reinterpret_cast<U64>(&indices));
 for(U32 i=0;i<static_cast<U64>(p->Indices.Last-p->Indices.First);++i)indices[i]=p->Indices.First[i];
 for(U32 i=0;i<static_cast<U64>(p->Positions.Last-p->Positions.First);++i) {
  auto* out=static_cast<LitVertex*>(vertices)+i;const U32 color=p->Color;auto* position=p->Positions.First;auto* normal=p->Normals;auto* uv=p->UVs;
  out->Position=position[i];out->Normal=normal[i];out->Color=color;out->UV=uv[i];
 }
 void* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),engine::graphics::Particle_Texture_Name,1,1,0);
 reimpl::original<void(*)(I32,void*,U8,U8)>(0x14013d400)(0,texture,0,0);
 reimpl::original<U8(*)(U64,U64,U64,U64)>(0x14013d5e0)(0,7,0,0);
}
REIMPL_REPLACE(0x14014fd40,leaf::Draw_Particle_Geometry_YR);
void Draw_Terrain_Batches_YR(void* self) {
 auto* owner=static_cast<TerrainOwner*>(self);Update_Terrain_Decals_MC(owner->Data);const U32 count=owner->Data->Count;
 auto* groups=reimpl::at<game_stl::Vector<Geometry*>>(0x140a6fef0);
 if(*reimpl::at<I32>(0x140a70040)>*Thread_Epoch_YR()) {
  reimpl::call<void>(0x14076a054,reimpl::at<I32>(0x140a70040));
  if(*reimpl::at<I32>(0x140a70040)==-1) {std::memset(groups,0,14*sizeof(*groups));reimpl::call<I32>(0x140769ee4,reimpl::at<void>(0x1407ebb90));reimpl::call<void>(0x140769ff4,reimpl::at<I32>(0x140a70040));}
 }
 for(U32 i=0;i<count;++i) {
  Geometry* object=owner->Data->Entries[static_cast<I32>(i)];Set_Shadow_Source_UA(object,owner->Data);
  auto& group=groups[object->Kind];
  if(group.Last==group.End)Insert_Qword_Vector_TB(&group,group.Last,reinterpret_cast<const U64*>(&object));else *group.Last++=object;
 }
 for(I32 kind=0;kind<14;++kind) {
  auto& group=groups[kind];const U32 n=static_cast<U32>(group.Last-group.First);U32 vertices=0,indices=0,start=0;
  for(U32 i=0;i<n;++i) {
   Update_Geometry_Fade_KV(group.First[i],&vertices,&indices);
   if(i==n-1||static_cast<I32>(vertices)>10000) {
    if(static_cast<I32>(vertices)>0&&static_cast<I32>(indices)>0) {
     void* vertexBuffer;std::uint16_t* indexBuffer;
     reimpl::original<U8(*)(I32,U64,U64,U64)>(0x14013d5a0)(static_cast<I32>(vertices),reinterpret_cast<U64>(&vertexBuffer),indices,reinterpret_cast<U64>(&indexBuffer));
     U32 base=0;for(;start<=i;++start)Emit_Lit_Geometry_KV(group.First[start],&vertexBuffer,&indexBuffer,&base);
     start=i+1;
     void* texture=Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),reimpl::at<const char>(0x14081b7d0),1,1,0);
     reimpl::original<void(*)(I32,void*,U8,U8)>(0x14013d400)(0,texture,0,0);
     reimpl::original<U8(*)(U64,U64,U64,U64)>(0x14013d5e0)(0,static_cast<U32>(kind),0,0);
    }
    vertices=0;indices=0;
   }
  }
 }
 // Last pointers range from 0x140a6fef8 up to (excluding) 0x140a70048.
 for(int i=0;i<14;++i)if(groups[i].Last!=groups[i].First)groups[i].Last=groups[i].First;
}
REIMPL_REPLACE(0x140192a00,leaf::Draw_Terrain_Batches_YR);
}

namespace {
struct LobbySession {U64 Zero0,Zero8;game_stl::String Names[5];U64 TailB0,TailB8,TailC0;I32 TailC8;U8 FlagCC;U8 Padding[3];};
static_assert(sizeof(LobbySession)==0xd0);static_assert(offsetof(LobbySession,Names)==0x10);static_assert(offsetof(LobbySession,TailB0)==0xb0);static_assert(offsetof(LobbySession,TailB8)==0xb8);static_assert(offsetof(LobbySession,TailC0)==0xc0);static_assert(offsetof(LobbySession,TailC8)==0xc8);static_assert(offsetof(LobbySession,FlagCC)==0xcc);
struct Snapshot {U32 Values[9];};static_assert(sizeof(Snapshot)==0x24);
struct CallResult {U8 Pad00[0x10];U64 Handle;void* Object;void* Callback;};
static_assert(offsetof(CallResult,Handle)==0x10);static_assert(offsetof(CallResult,Object)==0x18);static_assert(offsetof(CallResult,Callback)==0x20);
struct Lobby {
 U8 Pad00[0xe8];CallResult Result;U8 Pad110[0x50];LobbySession Session;Snapshot Settings;I32 State;U8 Pad258[0x20];game_stl::String FallbackName;U8 Pad298[0xac];std::uint16_t Enabled;
};
static_assert(offsetof(Lobby,Result)==0xe8);static_assert(offsetof(Lobby,Session)==0x160);static_assert(offsetof(Lobby,Settings)==0x230);static_assert(offsetof(Lobby,State)==0x254);static_assert(offsetof(Lobby,FallbackName)==0x278);static_assert(offsetof(Lobby,Enabled)==0x344);
// The requested mode, global option and password-present byte lie inside
// the descriptor's tail rather than in its five strings.
struct LobbyTailView {U8 Pad00[0x210];I32 Mode;U8 Pad214[4];I32 GlobalOption;U8 Pad21c[0x10];U8 HasPassword;};
static_assert(offsetof(LobbyTailView,Mode)==0x210);static_assert(offsetof(LobbyTailView,GlobalOption)==0x218);static_assert(offsetof(LobbyTailView,HasPassword)==0x22c);
struct SteamContext {U8 Pad00[0x20];void* Matchmaking;};static_assert(offsetof(SteamContext,Matchmaking)==0x20);
struct OwnerComponent {U8 Pad00[0x108];U8 Flag;};static_assert(offsetof(OwnerComponent,Flag)==0x108);
struct Owner {U8 Pad00[0x68];OwnerComponent* Component;};static_assert(offsetof(Owner,Component)==0x68);
struct ChangeType {U8 Pad00[0x1778];game_stl::String Effect;};static_assert(offsetof(ChangeType,Effect)==0x1778);
struct ChangeObject {U8 Pad00[0x298];ChangeType* Type;};static_assert(offsetof(ChangeObject,Type)==0x298);
struct ChangeBehavior {U8 Pad00[0x28];ChangeObject* Object;};static_assert(offsetof(ChangeBehavior,Object)==0x28);
struct StoryMode {U8 Pad00[0xa0];U8 Events[1];};static_assert(offsetof(StoryMode,Events)==0xa0);
struct StarbaseType {U8 Pad00[0x140];game_stl::WString Display;U8 Pad160[0x740];U32 Level;U8 Pad8a4[0xc];StarbaseType* Previous;};
static_assert(offsetof(StarbaseType,Display)==0x140);static_assert(offsetof(StarbaseType,Level)==0x8a0);static_assert(offsetof(StarbaseType,Previous)==0x8b0);
struct SabotageObject {void** Vtable;U8 Pad08[0x20];void* Object;U8 Pad30[0x28];I32 OwnerId;U8 Pad5c[0x23c];StarbaseType* Type;U8 Pad2a0[0x90];U8 Saboteur;};
static_assert(offsetof(SabotageObject,Vtable)==0);static_assert(offsetof(SabotageObject,Object)==0x28);static_assert(offsetof(SabotageObject,OwnerId)==0x58);static_assert(offsetof(SabotageObject,Type)==0x298);static_assert(offsetof(SabotageObject,Saboteur)==0x330);
struct CachedOwner {U8 Pad00[4];I32 Id;};static_assert(offsetof(CachedOwner,Id)==4);
}
namespace leaf {
void Begin_Lobby_Request_YR(void* self,const void* name,I32 mode,const void* password) {
 auto* p=static_cast<Lobby*>(self);if(p->State!=1){Reset_Lobby_Connection_YJ(self);return;}
 p->Enabled=1;
 LobbySession empty;empty.Zero0=0;empty.Zero8=0;
 for(auto& text:empty.Names){text.Pointer=nullptr;text.Size=0;text.Capacity=15;}
 empty.TailB0=0;empty.TailB8=0;empty.TailC0=9;empty.TailC8=-1;empty.FlagCC=0;
 Move_Lobby_Session_Descriptor_CW(&p->Session,&empty);Clear_Five_Strings_LH(&empty);
 Snapshot snapshot;p->Settings=*static_cast<Snapshot*>(Snapshot_Render_Selection_BX(&snapshot));Apply_Global_Option_Overrides_CC(&p->Settings,mode,0);
 auto* tail=static_cast<LobbyTailView*>(self);tail->Mode=mode;
 game_stl::String temporary;
 Construct_Utf8_From_Wide_BV(&temporary,static_cast<const game_stl::WString*>(name)->c_str());Move_Assign_String_KX_Entry(&p->Session.Names[0],&temporary);
 if(temporary.Capacity>=16)game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity+1);
 Construct_Utf8_From_Wide_BV(&temporary,static_cast<const game_stl::WString*>(password)->c_str());Move_Assign_String_KX_Entry(&p->Session.Names[1],&temporary);
 if(temporary.Capacity>=16)game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity+1);
 tail->HasPassword=p->Session.Names[1].Size!=0;tail->GlobalOption=*engine::application::Startup_Field<I32>(&engine::application::Startup().XML_Checksum);
 if(p->Session.Names[0].Size==0)Assign_String_TA(&p->Session.Names[0],p->FallbackName.c_str(),p->FallbackName.Size);
 auto* context=engine::steam::Context_Call<SteamContext*(*)(void*)>();
 void* matchmaking=context->Matchmaking;
 // ISteamMatchmaking slot 13: signature from call site 0x140070ef0,
 // rcx=interface, edx=2, r8d=18, rax is the API call handle.
 U64 handle=Slot_YR<U64(*)(void*,U32,U32)>(matchmaking,13)(matchmaking,2,18);
 if(handle) {
  if(p->Result.Handle)engine::steam::Callbacks().Unregister_Result(&p->Result,p->Result.Handle);
  p->Result.Handle=handle;p->Result.Callback=reimpl::at<void>(0x140072b60);p->Result.Object=self;
  engine::steam::Callbacks().Register_Result(&p->Result,handle);
 }
 p->State=3;
}
REIMPL_REPLACE(0x140070cc0,leaf::Begin_Lobby_Request_YR);
void Notify_Owner_Change_YR(void* self,void* oldOwner,void* newOwner) {
 auto* p=static_cast<ChangeBehavior*>(self);auto* old=static_cast<Owner*>(oldOwner);auto* next=static_cast<Owner*>(newOwner);
 U32 animation=Find_Named_Id_Case_Insensitive_BZ(p->Object->Type,reinterpret_cast<const std::string*>(next->Component));
 Change_Object_Animation_YF(p->Object,0,animation,1,0.0f,::engine::constants::Scalar_One,0,0,0,0);
 auto* mode=*engine::modes::Manager_Field<StoryMode*,0x38>();
 if(mode){Update_Ability_Availability_YK(mode,p->Object,oldOwner,newOwner);mode=*engine::modes::Manager_Field<StoryMode*,0x38>();}
 // Original deliberately forms +0xa0 even when mode is null.
 reimpl::original<U64(*)(void*,void*,void*)>(0x14032e7a0)(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(mode)+0xa0),p->Object,newOwner);
 auto* local=static_cast<Owner*>(Current_Pointer(::players::Primary_Field<void>()));
 if(!Flag_Table_Is_Clear_For_Entry(local,oldOwner)&&!Flag_Table_Is_Clear_For_Entry(local,newOwner))return;
 if(p->Object->Type->Effect.Size)Register_Named_Object_Effect_BT(engine::graphics::Radar_Field<void,0x0>(),reinterpret_cast<const std::string*>(&p->Object->Type->Effect),p->Object);
 void* sound=nullptr;
 if(Flag_Table_Is_Clear_For_Entry(local,oldOwner))sound=reimpl::original<void*(*)(void*,const void*)>(0x14033e8b0)(local->Component,p->Object->Type);
 else if(Flag_Table_Is_Clear_For_Entry(local,newOwner))sound=reimpl::original<void*(*)(void*,const void*)>(0x14033e7d0)(local->Component,p->Object->Type);
 if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
 sound=nullptr;
 if((!old->Component||!old->Component->Flag)&&collision::Owners_Related(local,oldOwner))sound=reimpl::original<void*(*)(void*,const void*)>(0x14033e840)(local->Component,p->Object->Type);
 else if((!next->Component||!next->Component->Flag)&&collision::Owners_Related(local,newOwner))sound=reimpl::original<void*(*)(void*,const void*)>(0x14033e760)(local->Component,p->Object->Type);
 if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
}
REIMPL_REPLACE(0x140500e30,leaf::Notify_Owner_Change_YR);
bool Sabotage_Starbase_YR(void* self,void* attacker,void* planet) {
 if(!attacker||!planet)return false;
 // signature from call site 0x1405b3ba9: rcx=planet, edx=3;
 // r8 still holds planet and is therefore also forwarded.
 void* production=Slot_YR<void*(*)(void*,U32,void*)>(planet,2)(planet,3,planet);if(!production)return false;
 auto* object=static_cast<SabotageObject*>(production);
 auto* type=static_cast<StarbaseType*>(tiny::Planetary_Type_Through_Object(production,object->Object));if(!type)return false;
 Recharge_Starbase_YN(self,planet,type);
 auto* hero=static_cast<SabotageObject*>(attacker);auto* target=static_cast<SabotageObject*>(planet);
 target->Saboteur=static_cast<U8>(hero->OwnerId);type=type->Previous;
 Update_Production_Owner_VX(production,planet,type?type->Level:0,type);
 const bool friendly=hero->OwnerId==Current_Pointer_Field_4C(::players::Primary_Field<void>());
 if(!friendly){auto* owner=static_cast<CachedOwner*>(Get_Cached_Owner_Value_KR(planet));if(owner->Id!=Current_Pointer_Field_4C(::players::Primary_Field<void>()))return true;}
 const auto* planetName=target->Type->Display.c_str();
 const auto* heroName=hero->Type->Display.c_str();
 if(type) engine::abilities::Notify_Sabotage(
     friendly ? L"%ls reduced the starbase on %ls to level %u."
              : L"Enemy agent %ls reduced your starbase on %ls to level %u.",
     heroName, planetName, type->Level);
 else engine::abilities::Notify_Sabotage(
     friendly ? L"%ls destroyed the starbase on %ls."
              : L"Enemy agent %ls destroyed your starbase on %ls.",
     heroName, planetName);
 return true;
}
REIMPL_REPLACE(0x1405b3b60,leaf::Sabotage_Starbase_YR);
}

namespace {
struct ConflictRecord {U8 Pad00[0x204];U8 Simple,Complex,Pair;};
static_assert(offsetof(ConflictRecord,Simple)==0x204);static_assert(offsetof(ConflictRecord,Complex)==0x205);static_assert(offsetof(ConflictRecord,Pair)==0x206);
struct ContextLink {U8 Pad00[0x28];ContextLink* Next;};static_assert(offsetof(ContextLink,Next)==0x28);
struct ConflictEvaluator {U8 Pad00[0x28];ContextLink* Context;U8 Pad30[0xa0];void** Entries;U8 PadD8[0x10];I32 Best,Second;};
static_assert(offsetof(ConflictEvaluator,Context)==0x28);static_assert(offsetof(ConflictEvaluator,Entries)==0xd0);static_assert(offsetof(ConflictEvaluator,Best)==0xe8);static_assert(offsetof(ConflictEvaluator,Second)==0xec);
void* Conflict_Registry_YR() {
 return engine::modes::Get_Galactic_Pathfinder();
}
void Clear_Conflict_References_YR(game_stl::Vector<void*>& v) {
 void** first=v.First;void** last=v.Last;
 if(first!=last){for(void** it=first;it!=last;++it)if(*it)Slot_YR<void(*)(void*)>(*it,1)(*it);v.Last=first;}
}
struct Conflict_Scratch_YR {
 game_stl::Vector<void*> Output{},Pair{};
 ~Conflict_Scratch_YR(){Clear_Conflict_References_YR(Pair);if(Pair.First)game_stl::Free_Storage(&Pair);if(Output.First)game_stl::Free_Storage(&Output);}
};
Conflict_Scratch_YR& Conflict_Scratch(){static Conflict_Scratch_YR scratch;return scratch;}
void Mark_Conflicts_YR(ConflictEvaluator* self,game_stl::Vector<void*>& output,int flag,void* initialR8=nullptr) {
 for(U32 i=0;i<static_cast<U64>(output.Last-output.First);++i) {
  void* object=output.First[i];
  // signature from call sites 0x1404e49ec / 0x1404e4b5c / 0x1404e4d9c:
  // rcx, edx=3; r9 is the vector base on the first two. At 0x1404e4b5c
  // r8 is candidates.Last on the first iteration; volatile positions pass zero.
  void* planet=Slot_YR<void*(*)(void*,U32,void*,void*)>(object,2)(object,3,i==0?initialR8:nullptr,flag<2?output.First:nullptr);
  I32 index=gameobject::Planetary_Index(planet);
  void* entry=self->Entries[index];
  // signature from call sites 0x1404e4a08 / 0x1404e4b78 / 0x1404e4db8: rcx; rax consumed.
  auto* record=Slot_YR<ConflictRecord*(*)(void*)>(entry,7)(entry);
  if(flag==0)record->Simple=1;else if(flag==1)record->Complex=1;else record->Pair=1;
 }
}
}
namespace leaf {
void Evaluate_Force_Conflicts_YR(void* self) {
 auto* p=static_cast<ConflictEvaluator*>(self);
 auto& output=Conflict_Scratch().Output;if(output.Last!=output.First)output.Last=output.First;
 p->Best=-1;p->Second=-1;
 auto* candidates=static_cast<game_stl::Vector<void*>*>(Collect_Planet_Cache_Representatives_YK(self));
 if(static_cast<U64>(candidates->Last-candidates->First)>1) {
  for(U32 i=0;i<static_cast<U64>(candidates->Last-candidates->First);++i)Find_Perception_Connection_WU(Conflict_Registry_YR(),p->Context->Next->Next,candidates,i,&output,1);
  Mark_Conflicts_YR(p,output,0);if(output.Last!=output.First)output.Last=output.First;
  for(U32 i=0;i<static_cast<U64>(candidates->Last-candidates->First);++i)Find_Perception_Connection_WU(Conflict_Registry_YR(),p->Context->Next->Next,candidates,i,&output,0);
  Mark_Conflicts_YR(p,output,1,candidates->Last);
  I32 best=-1,second=-1;
  for(U32 i=0;i<static_cast<U64>(candidates->Last-candidates->First);++i) {
   void* item=candidates->First[i];
   // signature from call site 0x1404e4bc7: rcx, rdx=candidates.First;
   // r8=count on the first iteration and volatile thereafter; rax consumed.
   void* data=Slot_YR<void*(*)(void*,void*,U64)>(item,7)(item,candidates->First,i==0?static_cast<U64>(candidates->Last-candidates->First):0);
   I32 score=static_cast<I32>(engine::ai::Conflict_Element_Count(data,1));
   if(score) {if(p->Best<score){p->Second=p->Best;p->Best=score;second=best;best=static_cast<I32>(i);}else if(p->Second<score){p->Second=score;second=static_cast<I32>(i);}}
  }
  if(best!=-1&&second!=-1) {
   if(output.Last!=output.First)output.Last=output.First;
   auto& pair=Conflict_Scratch().Pair;
   // Reference slots: signature from 0x1404e4c9c/0x1404e4e10 (release)
   // and 0x1404e4cd6/0x1404e4d26 (add reference); rcx and r8=source; second append also has rdx=pair.Last.
   Clear_Conflict_References_YR(pair);
   auto append=[&](I32 index){void** source=candidates->First+index;if(pair.Last==pair.End)Insert_Reference_SV(&pair,pair.Last,source);else{*pair.Last=*source;if(*source)Slot_YR<void(*)(void*,void*,void*)>(*source,0)(*source,index==second?pair.Last:nullptr,source);++pair.Last;}};
   append(best);append(second);
   ContextLink* context=p->Context->Next;
   void* registry=engine::modes::Get_Galactic_Pathfinder();Find_Perception_Connection_WU(registry,context->Next,&pair,0,&output,1);
   Mark_Conflicts_YR(p,output,2);Clear_Conflict_References_YR(pair);
  }
 }
 Resize_Reference_Vector_TX(candidates,0,0,0);
}
REIMPL_REPLACE(0x1404e4850,leaf::Evaluate_Force_Conflicts_YR);
}

namespace {
struct VictoryType {U8 Pad00[0x61];U8 Special61,Special62;U8 Pad63[0x95];game_stl::String Name;};
static_assert(offsetof(VictoryType,Special61)==0x61);static_assert(offsetof(VictoryType,Special62)==0x62);static_assert(offsetof(VictoryType,Name)==0xf8);
struct TypeReference {U8 Pad00[8];VictoryType* Type;};static_assert(offsetof(TypeReference,Type)==8);
struct StrategicObject {U8 Pad00[0x958];TypeReference* Reference;};static_assert(offsetof(StrategicObject,Reference)==0x958);
struct VictoryFaction {
 game_stl::String Name;U8 Pad20[0xe8];U8 Flag108;U8 Pad109[0x2cf];VictoryFaction* Linked;
 U8 Pad3e0[0x1cc8];U8 Active;U8 Pad20a9[0xa0f];void* LinkedType;U8 Pad2ac0[0x18];StrategicObject* Strategic;
};
static_assert(offsetof(VictoryFaction,Name)==0);static_assert(offsetof(VictoryFaction,Flag108)==0x108);static_assert(offsetof(VictoryFaction,Linked)==0x3d8);static_assert(offsetof(VictoryFaction,Active)==0x20a8);static_assert(offsetof(VictoryFaction,LinkedType)==0x2ab8);static_assert(offsetof(VictoryFaction,Strategic)==0x2ad8);
struct VictoryPlayer {U8 Pad00[0x4c];I32 Id;U8 Pad50[0x12];U8 Human;U8 Pad63[5];VictoryFaction* Faction;float Resources;};
static_assert(offsetof(VictoryPlayer,Id)==0x4c);static_assert(offsetof(VictoryPlayer,Human)==0x62);static_assert(offsetof(VictoryPlayer,Faction)==0x68);static_assert(offsetof(VictoryPlayer,Resources)==0x70);
struct VictoryObject {void** Vtable;U8 Pad08[0x50];I32 Owner;U8 Pad5c[0x23c];VictoryType* Type;U8 Pad2a0[0x90];std::int8_t Claimant;U8 Pad331[0x6f];U8 Flags;};
static_assert(offsetof(VictoryObject,Vtable)==0);static_assert(offsetof(VictoryObject,Owner)==0x58);static_assert(offsetof(VictoryObject,Type)==0x298);static_assert(offsetof(VictoryObject,Claimant)==0x330);static_assert(offsetof(VictoryObject,Flags)==0x3a0);
struct ObjectList {void* Vtable;VictoryObject** Data;I32 Count;U32 Capacity;};
static_assert(offsetof(ObjectList,Vtable)==0);static_assert(offsetof(ObjectList,Data)==8);static_assert(offsetof(ObjectList,Count)==0x10);static_assert(offsetof(ObjectList,Capacity)==0x14);
struct CachedVictoryOwner {U8 Pad00[4];I32 Owner;U8 Pad08[4];I32 Claimant;};
static_assert(offsetof(CachedVictoryOwner,Owner)==4);static_assert(offsetof(CachedVictoryOwner,Claimant)==0xc);
struct SessionOwner {U8 Pad00[0x1c];I32 Owner;};static_assert(offsetof(SessionOwner,Owner)==0x1c);
struct VictoryMode {void** Vtable;U8 Pad08[0x10];void* Objects;U8 Pad20[0x10];SessionOwner* Session;U8 Pad38[0x338];I32 Counter;};
static_assert(offsetof(VictoryMode,Vtable)==0);static_assert(offsetof(VictoryMode,Objects)==0x18);static_assert(offsetof(VictoryMode,Session)==0x30);static_assert(offsetof(VictoryMode,Counter)==0x370);
struct VictoryEvaluator {VictoryMode* Mode;U8 Pad08[0x18];U8 HasResult;U8 Pad21[7];I32 Kind,Player;U8 Pad30[0x2c];I32 Pending;};
static_assert(offsetof(VictoryEvaluator,Mode)==0);static_assert(offsetof(VictoryEvaluator,HasResult)==0x20);static_assert(offsetof(VictoryEvaluator,Kind)==0x28);static_assert(offsetof(VictoryEvaluator,Player)==0x2c);static_assert(offsetof(VictoryEvaluator,Pending)==0x5c);
struct VictoryCondition {I32 Kind,Player,Value8,ValueC;float Threshold;U8 Completed,Flag;U8 Pad16[2];game_stl::Vector<game_stl::String> Names;};
static_assert(sizeof(VictoryCondition)==0x30);static_assert(offsetof(VictoryCondition,Kind)==0);static_assert(offsetof(VictoryCondition,Player)==4);static_assert(offsetof(VictoryCondition,Value8)==8);static_assert(offsetof(VictoryCondition,ValueC)==0xc);static_assert(offsetof(VictoryCondition,Threshold)==0x10);static_assert(offsetof(VictoryCondition,Completed)==0x14);static_assert(offsetof(VictoryCondition,Flag)==0x15);static_assert(offsetof(VictoryCondition,Names)==0x18);
VictoryPlayer* Victory_Player_YR(I32 index){return static_cast<VictoryPlayer*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index));}
I32 Victory_Player_Count_YR(){auto* players=::players::Primary_Field<game_stl::Vector<void*>>();return static_cast<I32>(players->Last-players->First);}
VictoryMode* Active_Victory_Mode_YR(){return *engine::modes::Manager_Field<VictoryMode*,0x38>();}
I32 Victory_Mode_Kind_YR(){auto* mode=Active_Victory_Mode_YR();
 // signature from call sites 0x140345e57 and 0x140345f4f: rcx, eax compared.
 return mode?Slot_YR<I32(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<I32,0x1c>();}
I32 Tactical_Player_YR(){return leaf::Get_Child_Value_4_Or_Minus_One_O(engine::modes::Manager_Field<void,0x0>());}
I32 Other_Tactical_Player_YR(){return leaf::Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());}
bool Mode_Flag_YR(VictoryObject* object){return leaf::Type_Mode_Flag_O(object->Type,-1)!=0;}
ObjectList* Filter_Victory_Objects_YR(void* manager,I32 category,I32 index,I32 excluded,Point& point){
 return static_cast<ObjectList*>(leaf::Filter_Objects_KX(manager,category,index,excluded,&point.X,0.0f,INT32_MAX,-1));
}
ObjectList* Objects_Of_Type_YR(void* type){return static_cast<ObjectList*>(leaf::Collect_Objects_Of_Type_BQ(Active_Victory_Mode_YR()->Objects,type,nullptr));}
bool Has_Connection_YR(void* data,StrategicObject* target,I32* claimant=nullptr){
 return reimpl::original<bool(*)(void*,U64,I32*,I32*,I32*)>(0x1403fa300)(data,reinterpret_cast<U64>(target),nullptr,nullptr,claimant);
}
void* Query_Planet_YR(VictoryObject* object){
 // signature from call sites 0x140344fc5 / 0x1403451f5 / 0x1403454b5:
 // rcx=object, edx=3; rax consumed. Other argument registers are volatile.
 return Slot_YR<void*(*)(void*,U32)>(object,2)(object,3);
}
bool Matches_Condition_Name_YR(VictoryCondition& condition,const game_stl::String& name){
 auto& names=condition.Names;if(names.First==names.Last)return true;
 for(U32 i=0;i<static_cast<U64>(names.Last-names.First);++i)if(foundation::Compare_Case_Insensitive(names.First[i].c_str(),name.c_str())==0)return true;
 return false;
}
void Copy_Victory_Condition_YR(VictoryCondition& out,const VictoryCondition& in){
 out.Kind=in.Kind;out.Player=in.Player;out.Value8=in.Value8;out.ValueC=in.ValueC;out.Threshold=in.Threshold;out.Completed=in.Completed;out.Flag=in.Flag;
 if(&out.Names!=&in.Names)leaf::Assign_String_Range_TZ(&out.Names,in.Names.First,in.Names.Last);
}
void Free_Dynamic_Objects_YR(ObjectList& list){
 if(!list.Data)return;
 if(list.Capacity&0x80000000u){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<I32(*)(void*,U32,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,list.Data);}
 else game_stl::Game_Delete(list.Data,0);
}
I32 Dynamic_Capacity_YR(U32 bits){return static_cast<I32>(bits<<1)>>1;}
VictoryObject** Allocate_Dynamic_Objects_YR(U32 flags,I32 capacity){
 const U64 count=static_cast<U64>(static_cast<std::int64_t>(capacity));
 if(flags&0x80000000u){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();return static_cast<VictoryObject**>((*reimpl::at<void*(*)(void*,U32,U64)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,count*8));}
 const U64 bytes=count>UINT64_MAX/8?UINT64_MAX:count*8;
 return reimpl::original<VictoryObject**(*)(U64)>(0x140769c9c)(bytes);
}
void Append_Dynamic_Object_YR(ObjectList& list,VictoryObject* object){
 I32 oldCapacity=Dynamic_Capacity_YR(list.Capacity);
 if(list.Count>=oldCapacity){
  const I32 growth=oldCapacity/10<10?10:oldCapacity/10;const I32 capacity=static_cast<I32>(static_cast<U32>(oldCapacity)+static_cast<U32>(growth));
  if(capacity==0){if(list.Data){Free_Dynamic_Objects_YR(list);list.Data=nullptr;list.Capacity&=0x80000000u;list.Count=0;}}
  else if(!list.Data){list.Data=Allocate_Dynamic_Objects_YR(list.Capacity,capacity);list.Capacity=(list.Capacity&0x80000000u)|(static_cast<U32>(capacity)&0x7fffffffu);list.Count=0;}
  else {
   if(list.Capacity&0x80000000u){void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();list.Data=static_cast<VictoryObject**>((*reimpl::at<void*(*)(void*,U32,void*,U64)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,list.Data,static_cast<U64>(static_cast<std::int64_t>(capacity))*8));}
   else {auto** data=Allocate_Dynamic_Objects_YR(list.Capacity,capacity);const I32 n=capacity<oldCapacity?capacity:oldCapacity;for(I32 i=0;i<n;++i)data[i]=list.Data[i];game_stl::Game_Delete(list.Data,0);list.Data=data;}
   list.Capacity=(list.Capacity&0x80000000u)|(static_cast<U32>(capacity)&0x7fffffffu);if(list.Count>=capacity)list.Count=capacity;
  }
 }
 list.Data[list.Count++]=object;
}
void Show_Control_Percentage_YR(float ratio,float threshold){
 auto* format=static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_GALACTIC_PERCENTAGE_CONTROL"));
 wchar_t buffer[1024];leaf::Format_Wide_Counted_IY(buffer,1024,format->c_str(),static_cast<double>(ratio*100.0f),static_cast<double>(threshold*100.0f));
 game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;U64 length=0;while(buffer[length])++length;leaf::Assign_Wide_Text_TC(&text,buffer,length);
 float color[4];engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,0x6d,0xf7,0xff,0xff);
 leaf::Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),&text,color,1,nullptr);
 if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
}
namespace leaf {
// Jump table 0x1403463f8 decoded as 23 image-relative dwords. Cases 15 and
// 22 share a target; 3, 6 and 7 are the default no-match path.
bool Evaluate_Victory_YR(void* self,void* conditions,I32 kind,I32 player) {
 auto* p=static_cast<VictoryEvaluator*>(self);auto* input=static_cast<game_stl::Vector<VictoryCondition>*>(conditions);
 if(p->Pending>0){Add_Unique_Pair_BZ(self,kind,player);return false;}
 if(p->HasResult==1)return p->Kind==kind&&p->Player==player;
 const U64 count=static_cast<U64>(input->Last-input->First);if(static_cast<U32>(count)==0||*engine::tutorial::Field<U8>(0x71))return false;
 VictoryCondition selected;selected.Kind=-1;selected.Player=-1;selected.Value8=0;selected.ValueC=0;selected.Threshold=0;selected.Completed=0;selected.Flag=0;selected.Names={nullptr,nullptr,nullptr};
 VictoryPlayer* owner=Victory_Player_YR(player);
 // Cleanup can deliver a final signal after the player registry was cleared.
 // Unowned conditions cannot establish a new result.
 if(!owner)return false;
 if(!owner->Human&&leaf::Count_Is_1_2_Or_4_BA(p->Mode)){
  // signature from call site 0x140344859: mode slot 28, rcx only; eax tested.
  if(Slot_YR<I32(*)(void*)>(p->Mode,28)(p->Mode)==0)return false;
 }
 bool found=false;
 for(U32 index=0;index<static_cast<U32>(count);++index) {
  auto& c=input->First[index];if(c.Player!=player||c.Kind!=kind)continue;
  if(c.Completed){Copy_Victory_Condition_YR(selected,c);found=true;break;}
  bool passed=false;bool clearCompleted=false;
  switch(kind) {
  case 0: {
   if(!owner->Faction->Active)break;Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(p->Mode->Objects,3,-1,-1,origin);
   const I32 n=objects->Count;if(n<1)break;
   void* cached=Get_Cached_Owner_Value_KR(objects->Data[0]);if(leaf::Entry_Absent_Or_Sub_Flag_Set_W(cached))break;
   if(!Child_Id_Lookup_Then_Flag_Clear(objects->Data[0],owner,0))break;
   passed=true;for(I32 i=0;i<n;++i)if(!Child_Id_Lookup_Then_Flag_Clear(objects->Data[i],owner,0)){passed=false;break;}
   break;
  }
  case 1: {
   if(!owner->Faction->Active)break;Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(p->Mode->Objects,3,-1,-1,origin);const I32 n=objects->Count;if(n<1)break;
   passed=true;
   for(I32 i=0;i<n;++i){auto* cache=static_cast<CachedVictoryOwner*>(Get_Cached_Owner_Value_KR(objects->Data[i]));if(cache->Owner==-1)continue;
    VictoryPlayer* other=Victory_Player_YR(cache->Owner);if(!other)continue;
    if( ::players::Control_Source_Present<bool, void*>(owner)&&!owner->Human&& ::players::Control_Source_Present<bool, void*>(other)&&!other->Human)continue;
    if(leaf::Count_Is_1_2_Or_4_BA(p->Mode)&&!other->Human&&Slot_YR<I32(*)(void*)>(p->Mode,28)(p->Mode)==0)continue;
    if(!Matches_Condition_Name_YR(input->First[index],other->Faction->Name))continue;
    if(collision::Owners_Related(owner,other)&&other->Faction->Active){passed=false;break;}
   }break;
  }
  case 2: passed=owner->Faction->Active&&_mm_cvttss_si32(_mm_set_ss(owner->Resources))>=c.ValueC;clearCompleted=true;break;
  case 3:case 6:case 7:break;
  case 4: {
   if(!owner->Faction->Active)break;Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(p->Mode->Objects,3,-1,-1,origin);const I32 n=objects->Count;if(n<1)break;
   I32 controlled=0;for(I32 i=0;i<n;++i)if(objects->Data[i]){auto* cached=static_cast<CachedVictoryOwner*>(Get_Cached_Owner_Value_KR(objects->Data[i]));if(cached->Claimant==player)++controlled;}
   const float ratio=static_cast<float>(controlled)/static_cast<float>(n);
   // COMISS/JAE: unordered is a failure, including a NaN threshold.
   if(ratio>=input->First[index].Threshold)passed=true;
   else if(*engine::simulation::Auto_Resolve_Field<void*,0x10>()&&Current_Pointer_Field_4C(::players::Primary_Field<void>())==player)Show_Control_Percentage_YR(ratio,input->First[index].Threshold);
   break;
  }
  case 5: {
   auto* faction=owner->Faction;if(!faction->Active||!faction||!faction->Linked)break;
   auto* linked=faction->Linked;auto* strategic=linked->Strategic;if(!linked->LinkedType||!strategic)break;
   auto* objects=Objects_Of_Type_YR(linked->LinkedType);if(!objects||objects->Count==0||!objects->Data[0])break;
   auto* cached=static_cast<CachedVictoryOwner*>(Get_Cached_Owner_Value_KR(objects->Data[0]));if(cached->Claimant!=player)break;
   Point origin={0,0,0};auto* planets=Filter_Victory_Objects_YR(Active_Victory_Mode_YR()->Objects,3,-1,-1,origin);
   if(planets)for(I32 i=0;i<planets->Count;++i){auto* planet=planets->Data[i];if(planet){void* data=Query_Planet_YR(planet);if(data&&Has_Connection_YR(data,strategic)){passed=true;break;}}}
   break;
  }
  case 8: {
   if(!owner->Faction->Active)break;Point origin={0,0,0};auto* mode=static_cast<VictoryMode*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));auto* planets=Filter_Victory_Objects_YR(mode->Objects,3,-1,-1,origin);if(!planets)break;
   for(I32 i=0;i<Victory_Player_Count_YR();++i){auto* other=Victory_Player_YR(i);if(!other||!collision::Owners_Related(owner,other))continue;
    auto* strategic=other->Faction->Strategic;if(!strategic)continue;auto* type=strategic->Reference->Type;if(!type)continue;
    if(!Matches_Condition_Name_YR(input->First[index],type->Name))continue;
    for(I32 j=0;j<planets->Count;++j){auto* planet=planets->Data[j];if(!planet)continue;void* data=Query_Planet_YR(planet);if(!data)continue;I32 claimant=-1;
     if(Has_Connection_YR(data,strategic,&claimant)&&owner->Id==claimant){passed=true;break;}}
    if(passed)break;
    auto* list=Objects_Of_Type_YR(type);if(list->Count>0&&(list->Data[0]->Flags&0x46)&&static_cast<I32>(list->Data[0]->Claimant)==owner->Id){passed=true;break;}
   }break;
  }
  case 9: {
   // signature from call site 0x14034558d: slot 31 gets rcx; al tested.
   if(!p->Mode||!Slot_YR<bool(*)(void*)>(p->Mode,31)(p->Mode))break;
   passed=true;for(U32 i=0;i<static_cast<U64>(input->First[index].Names.Last-input->First[index].Names.First);++i){
    void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(input->First[index].Names.First+i));if(!type)continue;
    auto* objects=Objects_Of_Type_YR(type);const I32 n=objects->Count;
    for(I32 j=0;j<n;++j)if(objects->Data[j]->Owner!=owner->Id){passed=false;break;}
    if(!passed)break;
   }break;
  }
  case 10:
   // signature from call site 0x14034552e: slot 31 gets rcx; al tested.
   passed=p->Mode&&Slot_YR<bool(*)(void*)>(p->Mode,31)(p->Mode)&&p->Mode->Counter>input->First[index].ValueC;break;
  case 11:case 18:case 19:case 20: {
   if(kind==11&&player!=Tactical_Player_YR()&&player!=Other_Tactical_Player_YR())break;
   bool tactical=false;if(kind==18){const bool first=Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());const bool second=reimpl::original<bool(*)(void*)>(0x14028b060)(engine::modes::Manager_Field<void,0x0>());tactical=first||second;}
   Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(Active_Victory_Mode_YR()->Objects,kind==19?0x62:kind==20?0x5f:-1,-1,player,origin);
   passed=true;for(I32 i=0;i<objects->Count;++i){auto* object=objects->Data[i];
    if(kind==11||kind==18){if(!Mode_Flag_YR(object)||(object->Flags&0x42)||!Relate_Related_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<U32>(player)),0))continue;
     if(kind==18&&tactical){auto* other=Victory_Player_YR(object->Owner);if(other&&!other->Human&&! ::players::Control_Source_Present<bool, void*>(other))continue;}
    }else {if(!object||!Relate_Related_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<U32>(player)),0))continue;
     if(kind==19&&!Mode_Flag_YR(object))continue;
     if(kind==20&&!object->Type->Special61)continue;
     if(object->Flags&0x42)continue;
    }
    // Record the actual first surviving opponent, after all standard
    // eligibility checks. No extra filtering or game state changes.
    if(kind==11){
     static const bool trace=engine::development::Background()&&
         engine::development::Environment("EAW_FORK_BATTLE_FINISH")=="1";
     if(trace){
      static unsigned last[128]{};
      unsigned id=0;
      std::memcpy(&id,reinterpret_cast<const char*>(object)+0x50,sizeof id);
      if(static_cast<unsigned>(player)<128&&last[player]!=id){
       last[player]=id;
       std::fprintf(stderr,"Fork victory pending: player=%d opponent=%d id=%u type=%s flags=%u\n",
          player,object->Owner,id,object->Type->Name.c_str(),unsigned(object->Flags));
      }
     }
    }
    passed=false;break;
   }break;
  }
  case 12: {
   auto* session=p->Mode->Session;if(!session||!reimpl::original<bool(*)(void*)>(0x14033fe20)(session))break;
   const I32 id=p->Mode->Session->Owner;if(id==-1)break;auto* other=Victory_Player_YR(id);
   passed=owner->Id!=other->Id&&collision::Owners_Related(other,owner);break;
  }
  case 13: {
   if(Victory_Mode_Kind_YR()!=1)break;const I32 id=Other_Tactical_Player_YR();if(id==-1||id==player)break;
   auto* other=Victory_Player_YR(id);if(other->Faction->Active||other->Faction->Flag108)break;
   Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(Active_Victory_Mode_YR()->Objects,0x62,other->Id,-1,origin);
   passed=objects->Count==0||(objects->Count==1&&(objects->Data[0]->Flags&0x40));break;
  }
  case 14: {
   Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(Active_Victory_Mode_YR()->Objects,0x62,-1,player,origin);
   passed=objects->Count==0||(objects->Count==1&&(objects->Data[0]->Flags&0x42));break;
  }
  case 15:case 22: {
   if(Victory_Mode_Kind_YR()!=2)break;Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(Active_Victory_Mode_YR()->Objects,0x5c,-1,player,origin);
   // A scheduled station replacement can enter this query during removal.
   // Keep an independent list across nested lookups, with the native ABI table.
   ObjectList copy{};
   engine::modes::Install_Vector_Table(&copy,engine::modes::Vector_Kind::Object_Pointers);
   copy.Capacity=objects->Capacity;
   const I32 candidates=objects->Count;
   const I32 capacity=Dynamic_Capacity_YR(copy.Capacity);
   if(capacity!=0){copy.Data=Allocate_Dynamic_Objects_YR(copy.Capacity,capacity);copy.Count=objects->Count;
    copy.Capacity=(copy.Capacity&0x80000000u)|(static_cast<U32>(capacity)&0x7fffffffu);
    for(I32 i=0;i<objects->Count;++i){copy.Data[i]=objects->Data[i];copy.Count=objects->Count;}}
   I32 i=0;while(i<copy.Count){auto* object=copy.Data[i];bool keep=false;
    if(object&&!(object->Flags&0x40)&&!(object->Flags&0x80)&&Mode_Flag_YR(object)){auto* other=Victory_Player_YR(object->Owner);keep=other&&other->Faction&&other->Faction->Active;}
    if(keep)++i;else Erase_Pointer_Vector_BP(&copy,i);
   }
   if(copy.Count<1)passed=true;
   else if(!owner->Human){passed=true;
    for(I32 j=0;j<Victory_Player_Count_YR()&&passed;++j){auto* other=Victory_Player_YR(j);if(other&&other->Human)for(I32 k=0;k<copy.Count;++k)if(copy.Data[k]&&Child_Id_Lookup_Then_Flag_Clear(copy.Data[k],other,0)){passed=false;break;}}
   }
   const I32 survivors=copy.Count;
   Free_Dynamic_Objects_YR(copy);
   if(engine::development::Background() && engine::simulation::Peek_Synchronizer())
    std::fprintf(stderr,"Fork space victory query sync=%u kind=%d player=%d candidates=%d survivors=%d passed=%u\n",
                 *engine::simulation::Synchronizer_Field<U32>(),kind,player,candidates,survivors,unsigned(passed));
   break;
  }
  case 16:passed=true;clearCompleted=true;break;
  case 17: {
   if(!Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0)||!owner->Faction->Active||!owner->Faction)break;
   I32 id=Other_Tactical_Player_YR();if(id==owner->Id)id=Tactical_Player_YR();else{if(Tactical_Player_YR()!=owner->Id)break;id=Other_Tactical_Player_YR();}
   auto* other=Victory_Player_YR(id);if(!other||!other->Faction)break;auto* strategic=other->Faction->Strategic;if(!strategic)break;auto* type=strategic->Reference->Type;if(!type)break;
   if(!Matches_Condition_Name_YR(input->First[index],type->Name))break;
   Point origin={0,0,0};auto* mode=static_cast<VictoryMode*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));auto* planets=Filter_Victory_Objects_YR(mode->Objects,3,-1,-1,origin);if(!planets)break;
   for(I32 j=0;j<planets->Count;++j){auto* planet=planets->Data[j];if(planet){void* data=Query_Planet_YR(planet);if(data&&Has_Connection_YR(data,strategic)){passed=true;break;}}}
   if(!passed){auto* list=Objects_Of_Type_YR(type);passed=list->Count>0&&(list->Data[0]->Flags&0x46);}
   break;
  }
  case 21: {
   if(!owner->Faction->Active)break;Point origin={0,0,0};auto* objects=Filter_Victory_Objects_YR(Active_Victory_Mode_YR()->Objects,0x3d,-1,-1,origin);if(!objects)break;
   // Inline temporary pointer buffer, initially HeapAlloc-owned. No vptr is
   // used by the original in this case (only the pointer/count/flags locals).
   ObjectList copy;copy.Data=nullptr;copy.Count=0;copy.Capacity=0x80000000u;
   for(I32 i=0;i<objects->Count;++i){auto* object=objects->Data[i];if(object&&object->Type->Special62)Append_Dynamic_Object_YR(copy,object);}
   if(copy.Count>0){passed=true;for(I32 i=0;i<copy.Count;++i)if(copy.Data[i]&&!Child_Id_Lookup_Then_Flag_Clear(copy.Data[i],owner,0)){passed=false;break;}}
   Free_Dynamic_Objects_YR(copy);break;
  }
  default:break;
  }
  if(passed){Copy_Victory_Condition_YR(selected,input->First[index]);if(clearCompleted)selected.Completed=0;found=true;input->First[index].Completed=1;break;}
 }
 if(found)Begin_Victory_YN(self,&selected);
 if(selected.Names.First){for(auto* it=selected.Names.First;it!=selected.Names.Last;++it)game_stl::Tidy(it);game_stl::Free_Storage(&selected.Names);}
 return found;
}
REIMPL_REPLACE(0x140344710,leaf::Evaluate_Victory_YR);
}
