#include "game/ai/instantiated_goal.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/video/playback.hpp"
#include "game/ui/notifications.hpp"
#include "game/maps/catalog.hpp"
#include "game/render/weather_system.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/render/line_sub.hpp"
#include "game/ui/render_pointer_vectors.hpp"
#include "game/ui/checkbox.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/leaf/leaf_a/float4.hpp"
// Original names unknown unless identified by RTTI. Fields follow assigned disassembly.
#include "game/players/registry_access.hpp"
#include "leaf_api_rh.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include <cstddef>
#include <cstring>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p,std::size_t n) { return (*static_cast<F**>(p))[n]; }
void Delete(void* p,std::uint64_t bytes) { game_stl::Game_Delete(p,bytes); }
void Color(float* p,int a,int b,int c,int d) { engine::graphics::Color_Constructor<float*(*)(float*,int,int,int,int)>(p,a,b,c,d); }

struct Matrix { std::uint32_t Component[12]; };
FIELD(Matrix,Component,0); static_assert(sizeof(Matrix)==0x30);
struct Camera { Matrix Transform; float Near,Far; std::uint8_t Pad38[0xc]; std::uint32_t Orthographic; std::uint8_t Pad48[8]; float Left,Right,Bottom,Top; std::uint8_t Pad60[0x24]; Matrix Inverse; std::uint8_t FrustumStorage[0x304-0xb4]; };
FIELD(Camera,Transform,0); FIELD(Camera,Near,0x30); FIELD(Camera,Far,0x34); FIELD(Camera,Orthographic,0x44);
FIELD(Camera,Left,0x50); FIELD(Camera,Right,0x54); FIELD(Camera,Bottom,0x58); FIELD(Camera,Top,0x5c); FIELD(Camera,Inverse,0x84);
struct Scene { std::uint8_t Pad0[0xc]; std::uint32_t Colors[19]; void* Zero58; std::uint32_t* Colors60; std::uint8_t Pad68[0x5c]; float ColorC4[4],ColorD4[4]; std::uint8_t PadE4[0x54]; void* Renderer; std::uint8_t Pad140[0x10]; Camera View; };
FIELD(Scene,Colors,0xc); FIELD(Scene,Zero58,0x58); FIELD(Scene,Colors60,0x60); FIELD(Scene,ColorC4,0xc4); FIELD(Scene,ColorD4,0xd4); FIELD(Scene,Renderer,0x138); FIELD(Scene,View,0x150);
struct SceneFlags { std::uint8_t Pad0[0x4b8]; void* Zero4b8; std::uint8_t Pad4c0[0x2d]; std::uint8_t Flag4ed; };
FIELD(SceneFlags,Zero4b8,0x4b8); FIELD(SceneFlags,Flag4ed,0x4ed);
struct Node { Node* Next; Node* Prev; std::uint64_t Key; void* Object; };
FIELD(Node,Next,0); FIELD(Node,Prev,8); FIELD(Node,Key,0x10); FIELD(Node,Object,0x18);
struct Bucket { Node* First; Node* Last; }; FIELD(Bucket,First,0); FIELD(Bucket,Last,8);
struct RefMap { std::uint8_t Pad0[8]; Node* Head; std::uint64_t Count; Bucket* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; std::uint64_t BucketCount; };
FIELD(RefMap,Head,8); FIELD(RefMap,Count,0x10); FIELD(RefMap,Buckets,0x18); FIELD(RefMap,Mask,0x30); static_assert(sizeof(RefMap)==0x40);
// AILearningSystemClass (vtable 1408a2490), five hash maps at the disassembled offsets.
struct RefMaps { std::uint8_t Pad0[0x10]; RefMap A; std::uint8_t Pad50[0x40]; RefMap B; std::uint8_t PadD0[0x40]; RefMap C,D,E; };
FIELD(RefMaps,A,0x10); FIELD(RefMaps,B,0x90); FIELD(RefMaps,C,0x110); FIELD(RefMaps,D,0x150); FIELD(RefMaps,E,0x190);
struct OwnerId { std::uint8_t Pad0[0x18]; std::int32_t Id; }; FIELD(OwnerId,Id,0x18);
void Remove_References(RefMap& map,std::int32_t id,bool composite) {
 for(Node* n=map.Head->Next;n!=map.Head;) {
  // signature from call site 14058a1e0/2a0/370/440/510: RCX=object, EAX tested; slot 9.
  // Other registers are volatile on the loop backedges.
  if(!n->Object||Slot<std::int32_t(*)(void*)>(n->Object,9)(n->Object)!=id) { n=n->Next; continue; }
  auto hash=(reinterpret_cast<std::uintptr_t>(n->Object)^0xdeadbeefULL)+(n->Key^0xdeadbeefULL);
  auto& b=map.Buckets[hash&map.Mask];
  if(b.Last==n) { if(b.First==n) b.First=b.Last=map.Head; else b.Last=n->Prev; } else if(b.First==n) b.First=n->Next;
  Node* dead=n; n=n->Next; --map.Count; dead->Prev->Next=n; n->Prev=dead->Prev;
  if(composite) leaf::Destroy_Reference_Record_RB(&dead->Key);
  // signature from call site 14058a25d/329: RCX=object only; slot 1 release.
  else if(dead->Object) Slot<void(*)(void*)>(dead->Object,1)(dead->Object);
  Delete(dead,composite?0x38:0x28);
 }
}
// GUIGadgetCheckboxClass, RTTI vtable 140850920.
struct Checkbox { void* Vtable; std::uint8_t Pad8[0x90]; std::uint8_t Active; std::uint8_t Pad99[7]; std::uint8_t Texture[0x90]; std::uint8_t Text[0xe8]; };
FIELD(Checkbox,Active,0x98); FIELD(Checkbox,Texture,0xa0); FIELD(Checkbox,Text,0x130);
struct StringSettings { std::uint8_t Pad0[0x360]; game_stl::Vector<game_stl::String> Strings; }; FIELD(StringSettings,Strings,0x360);
struct PointerInsert { std::int32_t Key; std::uint32_t Padding; std::uint64_t Value; }; FIELD(PointerInsert,Key,0); FIELD(PointerInsert,Value,8);
struct InsertResult { void* Node; std::uint8_t Inserted; std::uint8_t Pad9[7]; }; FIELD(InsertResult,Node,0); FIELD(InsertResult,Inserted,8); static_assert(sizeof(InsertResult)==0x10);
struct MapOwner { std::uint8_t Pad0[0x40]; void* Map; }; FIELD(MapOwner,Map,0x40);
struct TextRecord { game_stl::String Name; game_stl::WString Text[4]; std::uint8_t PadA0[0x28]; DynamicVectorClass<void*> Items; void* Allocation; };
FIELD(TextRecord,Name,0); FIELD(TextRecord,Text,0x20); FIELD(TextRecord,Items,0xc8); FIELD(TextRecord,Allocation,0xe0);
struct LabelOwner { std::uint8_t Pad0[0xb8]; std::uint32_t Color[4]; }; FIELD(LabelOwner,Color,0xb8);
struct ValueType { std::uint8_t Pad0[0x238]; float Value; }; FIELD(ValueType,Value,0x238);
struct ValueObject { std::uint8_t Pad0[0x3a7]; std::uint8_t Enabled; }; FIELD(ValueObject,Enabled,0x3a7);
struct ValueOwner { std::uint8_t Pad0[0x10]; ValueObject* Object; std::uint8_t Pad18[8]; ValueType* Type; }; FIELD(ValueOwner,Object,0x10); FIELD(ValueOwner,Type,0x20);
struct SettingsTree { void* Head; std::uint64_t Count; float Value,Extra; std::uint8_t Flags[2]; std::uint8_t Pad1a[6]; };
FIELD(SettingsTree,Head,0); FIELD(SettingsTree,Value,0x10); static_assert(sizeof(SettingsTree)==0x20);
// Original rsp+20..+180: constructor writes through +159 (eleven 0x20-byte trees).
struct Settings { SettingsTree Trees[11]; }; static_assert(sizeof(Settings)==0x160);
float Reduce(Settings& s,std::size_t index) { return engine::modifiers::Sum_Maxima(&s.Trees[index]); }
struct SteamContext { std::uint8_t Pad0[0x20]; void* Interface; }; FIELD(SteamContext,Interface,0x20);
struct EnabledType { std::uint8_t Pad0[0x13]; std::uint8_t Enabled; }; FIELD(EnabledType,Enabled,0x13);
struct RenderRecord { void* Object; std::uint8_t Pad8[0xe8]; void* Renderer; std::uint8_t Tail[0x90]; }; FIELD(RenderRecord,Object,0); FIELD(RenderRecord,Renderer,0xf0); static_assert(sizeof(RenderRecord)==0x188);
struct RenderOwner { std::uint8_t Pad0[0xde0]; RenderRecord* Records; std::int32_t Count; }; FIELD(RenderOwner,Records,0xde0); FIELD(RenderOwner,Count,0xde8);
struct Player { std::uint8_t Pad0[0x58]; std::int32_t Id; }; FIELD(Player,Id,0x58);
struct PlayerType { std::uint8_t Pad0[0x360]; void* Adjustment; }; FIELD(PlayerType,Adjustment,0x360);
struct Adjustment { std::uint8_t Pad0[0x54]; float Multiplier; }; FIELD(Adjustment,Multiplier,0x54);
struct PlayerValue { std::uint8_t Pad0[0xdd4]; float Value; }; FIELD(PlayerValue,Value,0xdd4);
struct RenderPair { void* First; std::uint8_t Pad8[0x10]; void* Second; std::uint8_t Tail[0x20]; }; FIELD(RenderPair,First,0); FIELD(RenderPair,Second,0x18); static_assert(sizeof(RenderPair)==0x40);
struct RenderPairs { std::uint8_t Pad0[0x28]; void* Raster; std::uint8_t Pad30[8]; RenderPair* Records; std::int32_t Count; std::uint8_t Pad44[0x16]; std::uint8_t ResetGlobal; };
FIELD(RenderPairs,Raster,0x28); FIELD(RenderPairs,Records,0x38); FIELD(RenderPairs,Count,0x40); FIELD(RenderPairs,ResetGlobal,0x5a);
struct RefRecord { std::uint8_t Pad0[0x40]; void* Reference; std::uint8_t Tail[8]; }; FIELD(RefRecord,Reference,0x40); static_assert(sizeof(RefRecord)==0x50);
struct MaskNode { MaskNode* Next; MaskNode* Prev; std::uint64_t Mask; float Value; std::uint32_t Padding; }; FIELD(MaskNode,Next,0); FIELD(MaskNode,Mask,0x10); FIELD(MaskNode,Value,0x18);
struct MaskOwner { std::uint8_t Pad0[0x508]; MaskNode* Head; }; FIELD(MaskOwner,Head,0x508);
struct TypeMaskOwner { std::uint8_t Pad0[0x3e0]; MaskNode* Head; }; FIELD(TypeMaskOwner,Head,0x3e0);
float Blend_Factor(std::uint64_t mask,std::uint32_t key,void* object) {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 140374804/14053ff79: RCX=mode; RDX,R8,R9 hold incoming mask/key/object. EAX compared; slot 28.
 auto state=mode?Slot<std::int32_t(*)(void*,std::uint64_t,std::uint32_t,void*)>(mode,28)(mode,mask,key,object):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 float factor=1.0f; // 0x1407ffaf8
 if(state==1) factor-=leaf::Category_Setting_Float_QK(static_cast<void*>(&engine::graphics::Weather_System()),key,object); return factor;
}
// LineSubClass, RTTI vtables 140865c98/140865d30/140865d40.
struct Line { void* Vtable; std::uint8_t Pad8[8]; void* Vtable10; std::uint8_t Pad18[8]; void* Vtable20; std::uint8_t Pad28[0xfc]; float Color[4]; std::uint8_t Pad134[4]; void* Texture138; void* Texture140; std::uint8_t Pad148[0x808]; game_stl::Vector<std::uint8_t> Records; std::uint8_t Pad968[8]; void* Reference; void* Allocation978; void* Allocation980; };
FIELD(Line,Vtable,0); FIELD(Line,Vtable10,0x10); FIELD(Line,Vtable20,0x20); FIELD(Line,Color,0x124); FIELD(Line,Texture138,0x138); FIELD(Line,Texture140,0x140); FIELD(Line,Records,0x950); FIELD(Line,Reference,0x970); FIELD(Line,Allocation978,0x978); FIELD(Line,Allocation980,0x980);
struct Membership { std::uint8_t Pad0[0x48]; }; static_assert(sizeof(Membership)==0x48);
struct MembershipOwner { std::uint8_t Pad0[0x1c0]; Membership* Records; }; FIELD(MembershipOwner,Records,0x1c0);
struct MemberObject { std::uint8_t Pad0[0x18]; std::uint8_t MembershipBase[0x20]; std::uint8_t SignalBase[0x18]; std::int32_t Key; std::int32_t Pad54; std::int32_t Owner; };
FIELD(MemberObject,MembershipBase,0x18); FIELD(MemberObject,SignalBase,0x38); FIELD(MemberObject,Key,0x50); FIELD(MemberObject,Owner,0x58);
struct GlobalObjects { void** Items; std::int32_t Count; std::uint32_t CapacityFlags; }; FIELD(GlobalObjects,Items,0); FIELD(GlobalObjects,Count,8); FIELD(GlobalObjects,CapacityFlags,0xc);
struct RenderManager { std::uint8_t Pad0[0xa0]; void* Owner; }; FIELD(RenderManager,Owner,0xa0);
struct TrackedNode { TrackedNode* Next; TrackedNode* Prev; std::int32_t Key; std::uint32_t Pad14; std::uint64_t Zero; void* Value; std::uint32_t Count; };
FIELD(TrackedNode,Prev,8); FIELD(TrackedNode,Key,0x10); FIELD(TrackedNode,Zero,0x18); FIELD(TrackedNode,Value,0x20); FIELD(TrackedNode,Count,0x28);
struct TrackedBucket { TrackedNode* First; TrackedNode* Last; }; FIELD(TrackedBucket,First,0); FIELD(TrackedBucket,Last,8);
struct TrackedOwner { std::uint8_t Pad0[0x28]; std::uint8_t Listener[0xc0]; TrackedNode* Head; std::uint8_t PadF0[8]; TrackedBucket* Buckets; std::uint8_t Pad100[0x10]; std::uint64_t Mask; };
FIELD(TrackedOwner,Listener,0x28); FIELD(TrackedOwner,Head,0xe8); FIELD(TrackedOwner,Buckets,0xf8); FIELD(TrackedOwner,Mask,0x110);
struct TimeNode { void* Next; void* Prev; std::uint32_t Key; float Time; }; FIELD(TimeNode,Time,0x14);
struct TimeData { std::uint8_t Pad0[8]; float Time; std::uint8_t PadC[4]; std::uint8_t Map[0x40]; std::uint32_t Frame; }; FIELD(TimeData,Time,8); FIELD(TimeData,Map,0x10); FIELD(TimeData,Frame,0x50);
struct TimeHolder { std::uint8_t Pad0[0x1a0]; TimeData* Data; }; FIELD(TimeHolder,Data,0x1a0);
struct TimeOwner { std::uint8_t Pad0[0x18]; std::uint8_t Listener[0x10]; TimeHolder* Holder; }; FIELD(TimeOwner,Listener,0x18); FIELD(TimeOwner,Holder,0x28);
struct TimeFlags { std::uint8_t Pad0[0x41]; std::uint8_t Flag41; std::uint8_t Pad42[0x29]; std::uint8_t Flag6b; }; FIELD(TimeFlags,Flag41,0x41); FIELD(TimeFlags,Flag6b,0x6b);
struct TimeObject { std::uint8_t Pad0[0x38]; std::uint8_t Signal[0x18]; std::uint32_t Key; std::uint8_t Pad54[0x244]; TimeFlags* Flags; std::uint8_t Pad2a0[0x10]; TimeObject* Linked; }; FIELD(TimeObject,Signal,0x38); FIELD(TimeObject,Key,0x50); FIELD(TimeObject,Flags,0x298); FIELD(TimeObject,Linked,0x2b0);
struct FrameCounter { std::uint8_t Pad0[0x10]; std::uint32_t Frame; }; FIELD(FrameCounter,Frame,0x10);
// InstantiatedGoalClass, RTTI vtables 1408b6cd8/1408b6d00/1408b6d20.
struct Goal { void* Vtable; std::uint32_t RefCount; std::uint32_t PadC; void* ListenerVtable; void* Zero18; std::uint8_t Diagnostics[0x28]; void* Goal48; void* Zero50; void* Source; std::uint64_t Zero60,Zero68,Frame70,Zero78,Zero80,Zero88; void* Owner; };
FIELD(Goal,Vtable,0); FIELD(Goal,RefCount,8); FIELD(Goal,ListenerVtable,0x10); FIELD(Goal,Zero18,0x18); FIELD(Goal,Diagnostics,0x20); FIELD(Goal,Goal48,0x48); FIELD(Goal,Zero50,0x50); FIELD(Goal,Source,0x58); FIELD(Goal,Zero60,0x60); FIELD(Goal,Zero68,0x68); FIELD(Goal,Frame70,0x70); FIELD(Goal,Zero78,0x78); FIELD(Goal,Zero80,0x80); FIELD(Goal,Zero88,0x88); FIELD(Goal,Owner,0x90);
struct SignalObject { std::uint8_t Pad0[0x38]; std::uint8_t Signal[0x10]; }; FIELD(SignalObject,Signal,0x38);
struct Event { void* Vtable; std::uint8_t Pad8[8]; Event* Next; Event* Prev; std::uint8_t Pad20[8]; std::uint32_t Frame; }; FIELD(Event,Next,0x10); FIELD(Event,Prev,0x18); FIELD(Event,Frame,0x28);
struct Queue { std::uint8_t Pad0[8]; Event* First; Event* Last; std::int32_t Count; }; FIELD(Queue,First,8); FIELD(Queue,Last,0x10); FIELD(Queue,Count,0x18);
struct ModeFlag { std::uint8_t Pad0[0x98]; std::uint8_t Enabled; }; FIELD(ModeFlag,Enabled,0x98);
#undef FIELD
}
namespace leaf {
std::uintptr_t Initialize_Scene_RH(void* self,std::uint8_t reuse) {
 auto* s=static_cast<Scene*>(self); auto* flags=static_cast<SceneFlags*>(self);
 if(!reuse) {
  s->Colors60=static_cast<std::uint32_t*>(game_stl::Game_New(0x120));
  std::memset(s->Colors60,0,0x120); // default palette has eight additional owned words
  void* storage=game_stl::Game_New(0x288);
  try{s->Renderer=alSimpleScene_Construct_OJ(storage);}catch(...){game_stl::Game_Delete(storage,0x288);throw;}
 }
 float color[4]; // rsp+30 through rsp+40
 Color(color,128,128,250,255); std::memcpy(s->ColorC4,color,16);
 Color(color,98,98,150,255); std::memcpy(s->ColorD4,color,16);
 for(auto& c:s->Colors) c=0xff000000;
 if(s->Colors60) for(int i=0;i<64;++i) s->Colors60[i]=0xff000000;
 s->Zero58=nullptr; flags->Flag4ed=0;
 float* m=reinterpret_cast<float*>(s->View.Transform.Component);
 for(int i=0;i<12;++i) m[i]=0.0f;
 m[0]=m[5]=m[10]=1.0f; m[11]=10.0f; // 0x140805898
 Invert_Affine_Matrix_RC(&s->View.Transform,&s->View.Inverse); Update_Camera_Frusta_QP(&s->View);
 s->View.Orthographic=1; s->View.Left=-1; s->View.Right=1; s->View.Bottom=-1; s->View.Top=1;
 Dispatch_Box_Layout_By_Mode(&s->View); Update_Camera_Frusta_QP(&s->View);
 s->View.Near=0.5f; s->View.Far=105.0f;
 Dispatch_Box_Layout_By_Mode(&s->View); Update_Camera_Frusta_QP(&s->View);
 // signature from call site 14035679b: RCX=renderer,RDX=camera; slot 18. RAX passes through (rule 5).
 auto result=Slot<std::uintptr_t(*)(void*,void*)>(s->Renderer,18)(s->Renderer,&s->View);
 flags->Zero4b8=nullptr; return result;
}
REIMPL_REPLACE(0x1403564e0,leaf::Initialize_Scene_RH);
void Remove_Owner_References_RH(void* self,void* owner) {
 // Preserve the original null-owner access to absolute 0x50 (not an image VA).
 auto id=owner?static_cast<OwnerId*>(owner)->Id:*reinterpret_cast<volatile std::int32_t*>(0x50);
 auto* s=static_cast<RefMaps*>(self); Remove_References(s->A,id,false); Remove_References(s->B,id,false);
 Remove_References(s->C,id,true); Remove_References(s->D,id,true); Remove_References(s->E,id,true);
}
REIMPL_REPLACE(0x14058a180,leaf::Remove_Owner_References_RH);
std::uint32_t Set_Camera_Transform_RH(void* self,const void* matrix) {
 auto* c=static_cast<Camera*>(self); const auto* source=static_cast<const Matrix*>(matrix);
 for(int i=0;i<12;++i) c->Transform.Component[i]=source->Component[i];
 Invert_Affine_Matrix_RC(&c->Transform,&c->Inverse); return Update_Camera_Frusta_QP(c);
}
REIMPL_REPLACE(0x140261c20,leaf::Set_Camera_Transform_RH);
void* GUIGadgetCheckboxClass_Delete_RH(void* self,std::uint32_t flags){return engine::ui::Delete_Checkbox(self,flags);}
REIMPL_REPLACE(0x1401f0640,leaf::GUIGadgetCheckboxClass_Delete_RH);
void* Clear_String_Settings_RH(void* self) {
 auto& v=static_cast<StringSettings*>(self)->Strings;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(v.Last-v.First);++i) { v.First[i].Size=0; const_cast<char*>(v.First[i].c_str())[0]=0; }
 statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(v.First),reinterpret_cast<std::uint8_t*>(v.Last)); v.Last=v.First; return v.First;
}
REIMPL_REPLACE(0x1404674c0,leaf::Clear_String_Settings_RH);
bool Retry_Variant_Query_RH(void*,void* receiver,void* key,void* variant) {
 (*reimpl::at<void(*)(void*)>(reimpl::Import::OLEAUT32_VariantInit))(variant); // VariantInit import
 int tries=10; std::int32_t result;
 do {
  // signature from call site 14022548d: RCX=receiver,RDX=key,R8=variant; EAX tested. Slot 7.
  result=Slot<std::int32_t(*)(void*,void*,void*)>(receiver,7)(receiver,key,variant);
  if(result!=static_cast<std::int32_t>(0x80040212u)||!tries) break;
  --tries; (*reimpl::at<void(*)(std::uint32_t)>(reimpl::Import::KERNEL32_Sleep))(100); // Sleep import
 } while(tries>0);
 return result==0;
}
REIMPL_REPLACE(0x140225450,leaf::Retry_Variant_Query_RH);
std::uint32_t Insert_Resolved_Pointer_RH(void* self,std::int32_t key,void* name) {
 std::int32_t index=-1; void* service=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
 // signature from call site 1405b425c: RCX=service,RDX=name,R8=&index,R9=name; AL tested. Slot 4.
 if(!Slot<bool(*)(void*,void*,std::int32_t*,void*)>(service,4)(service,name,&index,name)||key==-1||index==-1) return 0;
 auto value=engine::ai::Lookup_Perception_Value(static_cast<MapOwner*>(self)->Map,static_cast<std::uint32_t>(index));
 if(!value) return 0;
 PointerInsert input{key,0,value}; InsertResult result; Insert_Integer_Pointer_QJ(self,&result,&input); return result.Inserted;
}
REIMPL_REPLACE(0x1405b4230,leaf::Insert_Resolved_Pointer_RH);
void Destroy_Text_Record_RH(void* self) {
    engine::maps::Destroy(*static_cast<engine::maps::Record*>(self));
}
REIMPL_REPLACE(0x1400ccae0,leaf::Destroy_Text_Record_RH);
void Apply_Planet_Label_Color_RH(void* self,void* label,std::uint8_t white) {
 // Rule 7: callers 14002f65d/14002f80a/1404e2827/1404e47b7 ignore RAX.
 auto* owner=static_cast<LabelOwner*>(Find_Object_Owner_Target(self,label));
 if(white) { float color[4]; Color(color,255,255,255,255); auto* selected=Select_Field_By_Current(owner,0); Set_Planet_Label_Color_LX(label,reinterpret_cast<std::uintptr_t>(selected),reinterpret_cast<const std::uint32_t*>(color));  }
 else { auto* selected=Select_Field_By_Current(owner,0); Set_Planet_Label_Color_LX(label,reinterpret_cast<std::uintptr_t>(selected),owner->Color); }
}
REIMPL_REPLACE(0x1403fd890,leaf::Apply_Planet_Label_Color_RH);
float Modified_Object_Value_RH(void* self) {
 auto* s=static_cast<ValueOwner*>(self); if(!s->Type||!s->Object) return 0;
 float value=s->Type->Value; Settings settings; Construct_Eleven_Tree_Settings_LA(&settings);
 if(static_cast<std::uint8_t>(Merge_Object_Parameters_MC(s->Object,&settings))==1) value=value*(Reduce(settings,8)+1.0f);
 if(s->Object->Enabled==1) value=value* *engine::config::Game_Constants_Field<float,0x120ac>();
 Destroy_Eleven_Trees_QQ(&settings); return value;
}
REIMPL_REPLACE(0x1403857d0,leaf::Modified_Object_Value_RH);
void Set_Steam_Wide_Attribute_RH(void*,void* key,const void* name,const void* value) {
 game_stl::String narrow; Construct_Utf8_From_Wide_BV(&narrow,static_cast<const game_stl::WString*>(value)->c_str());
 auto* context=engine::steam::Context_Call<SteamContext*(*)(void*)>();
 void* receiver=context->Interface;
 // signature from call site 14006d75c: RCX=Steam interface,RDX=key,R8=name,R9=narrow; no result read. Slot 20.
 Slot<void(*)(void*,void*,const char*,const char*)>(receiver,20)(receiver,key,static_cast<const game_stl::String*>(name)->c_str(),narrow.c_str());
 if(narrow.Capacity>=16) game_stl::Deallocate_Bytes(narrow.Pointer,narrow.Capacity+1);
}
REIMPL_REPLACE(0x14006d700,leaf::Set_Steam_Wide_Attribute_RH);
std::uintptr_t Enable_Matching_Render_Record_RH(void* self,void* object,void* type) {
 if(!object||!type) return 0; // incoming RAX on the no-call paths is unspecified (rule 5).
 auto* found=static_cast<EnabledType*>(Tail_To_1403973b0_If_Nonnull(self,type)); if(!found||!found->Enabled) return reinterpret_cast<std::uintptr_t>(found);
 auto* s=static_cast<RenderOwner*>(self); const auto count=s->Count;
 if(count<=0) return static_cast<std::uintptr_t>(static_cast<std::int64_t>(count));
 for(std::int32_t i=0;i<count;++i) if(s->Records[i].Object==object) {
  void* renderer=s->Records[i].Renderer;
  // signature from call site 1403d249f: RCX=renderer,EDX=1,R8D=0,R9B=1; slot 34.
  return Slot<std::uintptr_t(*)(void*,std::uint32_t,std::uint32_t,std::uint8_t)>(renderer,34)(renderer,1,0,1); // rule 5: preserve RAX through the epilogue.
 }
 return reinterpret_cast<std::uintptr_t>(s->Records+count);
}
REIMPL_REPLACE(0x1403d2410,leaf::Enable_Matching_Render_Record_RH);
float Modified_Player_Value_RH(void* self,void* player) {
 float value=static_cast<PlayerValue*>(self)->Value; if(!player) return value;
 auto* p=static_cast<Player*>(player);
 auto lookup=[&]() { return static_cast<PlayerType*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),p->Id)); };
 if(lookup()&&lookup()->Adjustment) value=value*static_cast<Adjustment*>(Get_Adjustment_KZ(lookup()->Adjustment))->Multiplier;
 Settings settings; Construct_Eleven_Tree_Settings_LA(&settings);
 if(static_cast<std::uint8_t>(Merge_Object_Parameters_MC(player,&settings))!=0) value=(Reduce(settings,3)+1.0f)*value;
 Destroy_Eleven_Trees_QQ(&settings); return value;
}
REIMPL_REPLACE(0x1403725f0,leaf::Modified_Player_Value_RH);
void* Clear_Render_Records_RH(void* self) {
    return engine::ui::Reset_Notifications(*static_cast<engine::ui::Notification_Owner*>(self));
}
REIMPL_REPLACE(0x140049290,leaf::Clear_Render_Records_RH);
std::uintptr_t Tidy_Reference_Records_RH(void* self) {
 auto* v=static_cast<game_stl::Vector<RefRecord>*>(self); if(!v->First) return 0; auto* end=v->Last;
 for(auto* r=v->First;r!=end;++r) {
  // signature from call site 1402daa23: RCX=reference only, slot 1 release.
  if(r->Reference) Slot<void(*)(void*)>(r->Reference,1)(r->Reference);
 }
 game_stl::Free_Storage(v); return 0;
}
REIMPL_REPLACE(0x1402da9f0,leaf::Tidy_Reference_Records_RH);
float Blended_Mask_Value_RH(void* self,std::uint64_t mask,std::uint32_t key,void* object) {
 float factor=Blend_Factor(mask,key,object); auto* head=static_cast<MaskOwner*>(self)->Head;
 for(auto* n=head->Next;n!=head;n=n->Next) if(n->Mask&mask) return n->Value*factor+n->Value; return 0;
}
REIMPL_REPLACE(0x1403747c0,leaf::Blended_Mask_Value_RH);
float Blended_Type_Value_RH(void* self,std::uint64_t mask,std::uint32_t key,void* object) {
 if(!mask) return 0; float factor=Blend_Factor(mask,key,object); auto* head=static_cast<TypeMaskOwner*>(self)->Head;
 for(auto* n=head->Next;n!=head;n=n->Next) if(n->Mask&mask) return n->Value*factor+n->Value; return 0;
}
REIMPL_REPLACE(0x14053ff30,leaf::Blended_Type_Value_RH);
void* LineSubClass_Delete_RH(void* self,std::uint32_t flags) {
 auto* s=static_cast<Line*>(self);
 engine::graphics::Install_Line_Sub_Tables(self);
 if(s->Allocation978) { Delete(s->Allocation978,12); s->Allocation978=nullptr; }
 if(s->Allocation980) { Delete(s->Allocation980,8); s->Allocation980=nullptr; }
 auto release=[](void*& reference){if(reference){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(reference));reference=nullptr;}};
 release(s->Reference);
 Tidy_Line_Record_Vector_IK(&s->Records);
 release(s->Texture140);release(s->Texture138);
 // Complete derived cleanup before the terminal native base destructor.
 Destroy_Al_Renderable_LK(s); if(flags&1) Delete(s,0x990); return self;
}
REIMPL_REPLACE(0x14037e560,leaf::LineSubClass_Delete_RH);
void Detach_Player_Membership_RH(void* self,void* object,std::int32_t index,std::uint8_t notify) {
 // Rule 7: all callers ignore RAX: 1402e5553,14033fd1f,14037af61,
 // 14037b0ae,14038e633,1403a3207,14058065d,1405806f1.
 auto* member=static_cast<MemberObject*>(object); void* base=member?member->MembershipBase:nullptr;
 auto* record=static_cast<MembershipOwner*>(self)->Records+index;
 if(Value_List_Contains(record,base)) {
  if(Detach_Intrusive_Membership_BP(record,base)) {
   // signature from call site 1402a649b: RCX=object only; slot 1 release.
   Slot<void(*)(void*)>(object,1)(object);
  }
  ::leaf::Notify_Child_If_Flag_38_Entry(object,index);
 }
 if(notify==1) {
  auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  if(current==index&&current==member->Owner) {
   auto callback=::players::Current_Selection_Callback();
   // signature from call site 1402a64d2: RCX=object, remaining registers volatile.
   if(callback) callback(object);
  }
 }
}
REIMPL_REPLACE(0x1402a6430,leaf::Detach_Player_Membership_RH);
void Clear_Global_Render_Objects_RH() {
 auto* objects=reinterpret_cast<GlobalObjects*>(&engine::ui::Timed_Text_Vector().Vector);
 for(std::int32_t i=0;i<objects->Count;++i) {
  auto* manager=*engine::video::Field<RenderManager*,0x140b306d0>();
  if(manager->Owner) reimpl::original<void(*)(void*,void*)>(0x1405dabf0)(manager->Owner,objects->Items[i]);
  Remove_From_Six_Render_Lists_CE(engine::ui::Movie_UI_Scene<void*>(),objects->Items[i]);
  void* p=objects->Items[i];
  // signature from call site 14044e472: RCX=object,EDX=1,R8=object; slot 0 deleting destructor.
  if(p) Slot<void*(*)(void*,std::uint32_t,void*)>(p,0)(p,1,p);
  if(i<objects->Count && objects->Items[i]==p)objects->Items[i]=nullptr;
 }
 if(objects->Items) {
  if(objects->CapacityFlags&0x80000000) {
   auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); // GetProcessHeap import
   (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,objects->Items); // HeapFree import
  } else Delete(objects->Items,0);
  objects->CapacityFlags&=0x80000000; objects->Items=nullptr; objects->Count=0;
 }
 auto& raster=*engine::video::Field<void*,0x140b306b0>();
 if(raster) { Release_Cached_Raster_QJ(engine::text::Font_Manager(),raster); raster=nullptr; }
 *reimpl::at<std::int32_t>(0x140a28c98)=-1; *reimpl::at<std::int32_t>(0x140a28c9c)=120; *engine::video::Field<std::uint8_t,0x140b30699>()=0;
}
REIMPL_REPLACE(0x14044e400,leaf::Clear_Global_Render_Objects_RH);
std::uintptr_t Reset_Tracked_Object_RH(void* self,void* object,void* value) {
 if(!object) return 0;
 auto* s=static_cast<TrackedOwner*>(self); auto* o=static_cast<MemberObject*>(object);
 auto key=static_cast<std::uint32_t>(o->Key); auto mixed=(key^0xdeadbeefU)&0x7fffffffU;
 auto h=(mixed%0x1f31dU)*0x41a7U-(mixed/0x1f31dU)*0xb14U;
 if(static_cast<std::int32_t>(h)<0) h+=0x7fffffffU;
 auto& bucket=s->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(h)))&s->Mask];
 auto* n=bucket.Last; if(n==s->Head) return reinterpret_cast<std::uintptr_t>(n);
 while(n->Key>static_cast<std::int32_t>(key)) { if(n==bucket.First) return reinterpret_cast<std::uintptr_t>(n); n=n->Prev; }
 if(n->Key<static_cast<std::int32_t>(key)) return reinterpret_cast<std::uintptr_t>(n);
 if(!n) n=s->Head;
 if(n==s->Head) return reinterpret_cast<std::uintptr_t>(n);
 n->Zero=0; n->Value=value; n->Count=1;
 return Attach_Signal_If_Present_QP(statics::Signal_Generator(),o->SignalBase,s->Listener,0x22);
}
REIMPL_REPLACE(0x1404d6300,leaf::Reset_Tracked_Object_RH);
void Accumulate_Object_Time_RH(void* self,float delta,void* object) {
 auto* s=static_cast<TimeOwner*>(self); auto* data=s->Holder->Data; if(!data) return;
 data->Time=delta+data->Time; data->Frame=(*engine::modes::Manager_Field<FrameCounter*,0x38>())->Frame;
 auto* o=static_cast<TimeObject*>(object); if(!o||!o->Flags||!o->Flags->Flag6b||!o->Flags->Flag41) return;
 if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(o))) o=o->Linked;
 std::uint32_t key=o->Key; void* node; Find_Node_By_Dword_Key_JK(data->Map,&node,&key);
 struct MapHead { std::uint64_t Traits; void* Head; }; static_assert(offsetof(MapHead,Head)==8);
 if(node==reinterpret_cast<MapHead*>(data->Map)->Head) {
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),o->Signal,s->Listener,0x28);
  struct Value { std::uint32_t Key; float Time; } input{o->Key,delta};
  InsertResult out; Insert_Integer_Dword_QK(data->Map,&out,&input);
 } else static_cast<TimeNode*>(node)->Time=delta+static_cast<TimeNode*>(node)->Time;
}
REIMPL_REPLACE(0x14058bc70,leaf::Accumulate_Object_Time_RH);
void* InstantiatedGoalClass_Construct_RH(void* self,void* owner,void* goal,void* source) {
 auto* s=static_cast<Goal*>(self); engine::ai::Install_Goal_Reference_Base(&s->Vtable); s->RefCount=0;
 engine::ai::Install_Goal_Listener_Base(&s->ListenerVtable); s->Zero18=nullptr;
 Construct_AIDiagnostics_Object21(s->Diagnostics); s->Goal48=goal;
 engine::ai::Install_Instantiated_Goal_Tables(s);
 s->Zero50=nullptr; s->Source=source; s->Zero60=s->Zero68=s->Frame70=s->Zero78=s->Zero80=s->Zero88=0; s->Owner=owner;
 // signature from call site 1406917bd/7cc: RCX=source only, full RAX used; slot 6.
 if(source&&Slot<void*(*)(void*)>(source,6)(source)) {
  auto* generated=static_cast<SignalObject*>(Slot<void*(*)(void*)>(s->Source,6)(s->Source));
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),generated?generated->Signal:nullptr,&s->ListenerVtable,0x10);
 }
 const auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(); std::memcpy(&s->Frame70,&frame,4); return self;
}
REIMPL_REPLACE(0x140691710,leaf::InstantiatedGoalClass_Construct_RH);
void Drain_Event_Queue_RH(void* self) {
 // Rule 7: the void tail to 1403b03e0 has callers 14005e8ee and 14008e380; both ignore RAX.
 auto mode=*engine::modes::Manager_Field<std::int32_t,0x18>();
 if(mode==1||mode==2||mode==4) {
  auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
  auto* state=*engine::modes::Manager_Field<ModeFlag*,0x38>();
  if(count>0&&state&&state->Enabled) Pack_Queued_Events_PX(self); return;
 }
 if(mode!=0&&mode!=3) return;
 events::Drain_Local_Events(self,events::Scheduled_Storage());
}
REIMPL_REPLACE(0x1403b08c0,leaf::Drain_Event_Queue_RH);
}
