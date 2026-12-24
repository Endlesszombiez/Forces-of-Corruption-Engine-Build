#include "game/collision/object_extents.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/render/scene_root.hpp"
#include "game/maps/catalog.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/audio/music_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/foundation/thread_text.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/io/random_history.hpp"
#include "game/application/startup_settings.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/formatting.hpp"
#include "game/io/logging.hpp"
#include "game/render/terrain_decal_loading.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_sender.hpp"
// Leaf UT: original names unknown; layouts follow the assigned disassembly.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <intrin.h>
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <windows.h>
#include <cstdarg>
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
struct AudioOwner { std::uint8_t Pad[0x40]; void* Audio; };
static_assert(offsetof(AudioOwner,Audio)==0x40);
struct BehaviorOwner { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(BehaviorOwner,Owner)==0x28);
struct SpatialOwner { game_stl::Vector<void*> Entries; std::uint32_t Index; std::uint8_t Pad[0x14]; std::uint8_t Active; };
static_assert(offsetof(SpatialOwner,Index)==0x18);
static_assert(offsetof(SpatialOwner,Active)==0x30);
struct CopyRecord { std::uint32_t Values[5]; std::uint8_t Flags[2]; std::uint8_t Pad[2]; game_stl::Vector<game_stl::String> Strings; };
static_assert(offsetof(CopyRecord,Values)==0); static_assert(offsetof(CopyRecord,Flags)==0x14); static_assert(offsetof(CopyRecord,Strings)==0x18);
struct GoalOwner { std::uint8_t Pad[0x88]; game_stl::Vector<void*> Goals; };
static_assert(offsetof(GoalOwner,Goals)==0x88);
struct NamedType { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(NamedType,Name)==0xf8);
struct TerrainPath { std::uint8_t Pad[0xd8]; game_stl::Vector<std::uint8_t> Path; std::uint8_t PadF0[0x51]; std::uint8_t Full,Segments; };
static_assert(offsetof(TerrainPath,Path)==0xd8); static_assert(offsetof(TerrainPath,Full)==0x141); static_assert(offsetof(TerrainPath,Segments)==0x142);
struct Reference { void** Vtable; std::uint8_t Pad[0xd8]; std::uint32_t Mode; };
static_assert(offsetof(Reference,Mode)==0xe0);
struct ShadowOwner { std::uint8_t Pad[0x120]; Reference* Shadow; };
static_assert(offsetof(ShadowOwner,Shadow)==0x120);
struct AttachedShadow { std::uint8_t Pad[0x68]; Reference* Shadow; void* Parent; std::uint32_t Position[2]; float Radius; };
static_assert(offsetof(AttachedShadow,Shadow)==0x68); static_assert(offsetof(AttachedShadow,Parent)==0x70); static_assert(offsetof(AttachedShadow,Position)==0x78); static_assert(offsetof(AttachedShadow,Radius)==0x80);
struct Texture { std::uint8_t Pad[0x50]; std::uint8_t Pool[0x50]; std::uint8_t RectA[16],RectB[16]; void* Owned; };
static_assert(offsetof(Texture,Pool)==0x50); static_assert(offsetof(Texture,RectA)==0xa0); static_assert(offsetof(Texture,RectB)==0xb0); static_assert(offsetof(Texture,Owned)==0xc0);
// Reference slots 0/1: signature from call sites 14026407b/140264069 and
// 14014ae57/14014ae42: only RCX is defined, no return is consumed.
void AddRef(Reference* p) { reinterpret_cast<void(*)(void*)>(p->Vtable[0])(p); }
void Release(Reference* p) { reinterpret_cast<void(*)(void*)>(p->Vtable[1])(p); }
}
namespace leaf {
std::uint32_t Format_No_RTTI_UT(std::uintptr_t value,void* output) {
 return Format_String_UA(output,"%s:%8.8X","No-RTTI-In-Release",static_cast<unsigned>(value));
}
REIMPL_REPLACE(0x14024c300,leaf::Format_No_RTTI_UT);
void Clear_Weather_Audio_UT(void* self) {
 auto* s=static_cast<AudioOwner*>(self);
 if(s->Audio) { Remove_Or_Fade_Audio_UC(audio::Primary_Sound_Manager_Field<void,0x0>(),s->Audio,0.0f); s->Audio=nullptr; }
 Clear_Weather_State_OG(self);
}
REIMPL_REPLACE(0x140325150,leaf::Clear_Weather_Audio_UT);
std::uintptr_t Stop_Garrison_Vehicle_UT(void* self) {
 auto* s=static_cast<BehaviorOwner*>(self); Refresh_Object_Then_Forward(s->Owner);
 void* signals=s->Owner?static_cast<void*>(static_cast<std::uint8_t*>(s->Owner)+0x38):nullptr;
 Dispatch_Optional_Signal_UB(statics::Signal_Generator(),signals,11,0);
 return GameObject_Stop_Locomotor_OP(s->Owner);
}
REIMPL_REPLACE(0x140636030,leaf::Stop_Garrison_Vehicle_UT);
void Find_Active_Spatial_Ids_UT(void* self,const void* shape,void* output) {
 auto* out=static_cast<game_stl::Vector<std::uint32_t>*>(output);
 if(out->Last-out->First!=0) out->Last=out->First;
 auto* s=static_cast<SpatialOwner*>(self); if(!s->Active) return;
 const auto count=static_cast<std::uint64_t>(s->Entries.Last-s->Entries.First); if(!count) return;
 std::uint32_t index=s->Index; if(index>=count) index=static_cast<std::uint32_t>(count-1);
 Find_Intersecting_Spatial_Ids_UM(s->Entries.First[index],shape,output);
}
REIMPL_REPLACE(0x1405d8380,leaf::Find_Active_Spatial_Ids_UT);
void* Copy_String_Record_UT(void* self,const void* source) {
 auto* d=static_cast<CopyRecord*>(self); const auto* s=static_cast<const CopyRecord*>(source);
 for(unsigned i=0;i<5;++i) d->Values[i]=s->Values[i];
 d->Flags[0]=s->Flags[0]; d->Flags[1]=s->Flags[1];
 // 14025cbc0 ignores the uninitialized fourth argument loaded at 140341c87.
 if(&d->Strings!=&s->Strings) Assign_String_Range_TZ(&d->Strings,s->Strings.First,s->Strings.Last);
 return self;
}
REIMPL_REPLACE(0x140341c40,leaf::Copy_String_Record_UT);
void Register_And_Clear_Goals_UT(void* self) {
 auto* s=static_cast<GoalOwner*>(self); std::uint32_t i=0;
 while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(s->Goals.Last-s->Goals.First)) { Register_Goal_TW(self,s->Goals.First+i); ++i; }
 Resize_Reference_Vector_TX(&s->Goals,0,0,0);
}
REIMPL_REPLACE(0x140720110,leaf::Register_And_Clear_Goals_UT);
void* Make_Planet_Name_UT(void* output,const void* type) {
 game_stl::String prefix{}; std::memcpy(prefix.Buffer,"Planet_",7); prefix.Size=7; prefix.Capacity=15;
 Concatenate_And_Move_String_TY(output,&prefix,&static_cast<const NamedType*>(type)->Name);
 game_stl::Tidy(&prefix); return output;
}
REIMPL_REPLACE(0x1404dc450,leaf::Make_Planet_Name_UT);
void Draw_Terrain_Path_UT(void* self) {
 auto* s=static_cast<TerrainPath*>(self); Release_Pointer_Vector_Elements_LB_Entry(self);
 auto count=[&] { return static_cast<std::uint32_t>((s->Path.Last-s->Path.First)/0x34); };
 if(s->Segments&&count()>1) { std::uint32_t i=1; do { float a[3],b[3]; std::memcpy(a,Get_Entry_Clamped(&s->Path,i-1),12); std::memcpy(b,Get_Entry_Clamped(&s->Path,i),12); Draw_Terrain_Line_UD(self,a,b); ++i; } while(i<count()); }
 if(s->Full) Draw_Full_Weight_Terrain_Edges_UJ(self);
}
REIMPL_REPLACE(0x14067a840,leaf::Draw_Terrain_Path_UT);
std::uintptr_t Select_Global_Cursor_UT(void*,std::uint32_t index,std::uint8_t force) {
 if(index>=53)return 0;
 return Select_Cursor_PO(engine::input::Get_Cursor_Manager(),static_cast<std::int32_t>(index),force);
}
REIMPL_REPLACE(0x140038f80,leaf::Select_Global_Cursor_UT);
void Attach_Shadow_UT(void* self,void* parent,const std::uint32_t* position,float radius,std::uint32_t mode) {
 auto* s=static_cast<AttachedShadow*>(self); if(s->Shadow||!parent) return;
 void* memory=game_stl::Game_New(0x148); auto* p=memory?static_cast<Reference*>(Construct_Shadow_Blob_TY(memory)):nullptr;
 Reference* current=s->Shadow;
 if(current!=p) { if(current) Release(current); s->Shadow=p; current=p; if(p) { AddRef(p); current=s->Shadow; } }
 s->Parent=parent; current->Mode=mode; Append_Child_And_Set_Owner_BS(parent,s->Shadow);
 s->Position[0]=position[0]; s->Radius=radius; s->Position[1]=position[1];
}
REIMPL_REPLACE(0x140264000,leaf::Attach_Shadow_UT);
void Set_Shadow_Enabled_UT(void* self,std::uint8_t enabled) {
 auto* s=static_cast<ShadowOwner*>(self);
 if(enabled==1) { if(s->Shadow) return; void* memory=game_stl::Game_New(0x148); auto* p=memory?static_cast<Reference*>(Construct_Shadow_Blob_TY(memory)):nullptr;
 Reference* current=s->Shadow; if(current!=p) { if(current) Release(current); s->Shadow=p; current=p; if(p) { AddRef(p); current=s->Shadow; } }
 current->Mode=1;
 reimpl::original<void(*)(void*)>(0x14014b5b0)(self);
 } else if(enabled==0&&s->Shadow) {
 void* owner=engine::graphics::Find_Renderable_Scene_As<>(self);
 if(owner) { void* root=engine::graphics::Scene_Root<void*>(owner); if(root) Remove_Reference_NT(root,s->Shadow); }
 if(s->Shadow) { Release(s->Shadow); s->Shadow=nullptr; }
 }
}
REIMPL_REPLACE(0x14014adf0,leaf::Set_Shadow_Enabled_UT);
void* Assign_Texture_With_Owned_Rect_UT(void* self,const void* source) {
    return engine::graphics::Assign_Draw_Text(self,source);
}
REIMPL_REPLACE(0x14025b410,leaf::Assign_Texture_With_Owned_Rect_UT);
}

namespace {
struct PlayerRecord {
 std::uint8_t Pad0[0x4c];
 std::int32_t Id;
 std::uint8_t Pad50[0x18];
 void* Data;
};
static_assert(offsetof(PlayerRecord,Id)==0x4c);
static_assert(offsetof(PlayerRecord,Data)==0x68);
struct CinematicOwner {
 std::uint8_t Pad0[0x38];
 void* Values;
 std::uint8_t Pad40[0x320];
 void* Groups;
};
static_assert(offsetof(CinematicOwner,Values)==0x38);
static_assert(offsetof(CinematicOwner,Groups)==0x360);
struct CinematicType {
 std::uint8_t Pad0[0x478];
 std::uint32_t Id;
};
static_assert(offsetof(CinematicType,Id)==0x478);
struct TlsText {
 std::uint8_t Pad0[0x10];
 game_stl::String Text;
 std::uint32_t Flags;
};
static_assert(offsetof(TlsText,Text)==0x10);
static_assert(offsetof(TlsText,Flags)==0x30);
struct ReferenceTarget {
 std::uint8_t Pad0[0x38];
 std::uint8_t Signals;
 std::uint8_t Pad39[0x17];
 std::uint32_t Id;
};
static_assert(offsetof(ReferenceTarget,Signals)==0x38);
static_assert(offsetof(ReferenceTarget,Id)==0x50);
struct TargetListener {
 std::uint8_t Pad0[0x18];
 std::uint8_t Listener;
 std::uint8_t Pad19[0xf];
 Reference* Target;
 std::uint32_t Id;
 std::int32_t Index;
};
static_assert(offsetof(TargetListener,Listener)==0x18);
static_assert(offsetof(TargetListener,Target)==0x28);
static_assert(offsetof(TargetListener,Id)==0x30);
static_assert(offsetof(TargetListener,Index)==0x34);
struct LocomotorRecord {
 std::uint8_t Pad0[0x4c];
 std::int32_t Id;
 std::uint8_t Pad50[0x1f];
 std::uint8_t Tail;
};
static_assert(offsetof(LocomotorRecord,Id)==0x4c);
static_assert(offsetof(LocomotorRecord,Tail)==0x6f);
static_assert(sizeof(LocomotorRecord)==0x70);
struct LocomotorOwner {
 std::uint8_t Pad0[0x138];
 game_stl::Vector<LocomotorRecord> Records;
 std::uint8_t Pad150[0x98];
 std::uint32_t State;
 std::uint8_t Pad1EC[0x5c];
 std::int32_t Id;
 std::uint8_t Pad24C[0x29];
 std::uint8_t Dirty;
 std::uint8_t Pad276[0x12];
 std::uint32_t Tick;
};
static_assert(offsetof(LocomotorOwner,Records)==0x138);
static_assert(offsetof(LocomotorOwner,State)==0x1e8);
static_assert(offsetof(LocomotorOwner,Id)==0x248);
static_assert(offsetof(LocomotorOwner,Dirty)==0x275);
static_assert(offsetof(LocomotorOwner,Tick)==0x288);
struct LuaOwner {
 std::uint8_t Pad0[0x40];
 struct LuaThread* Threads;
 std::uint8_t Pad48[0x10];
 lua50::lua_State* State;
};
static_assert(offsetof(LuaOwner,Threads)==0x40);
static_assert(offsetof(LuaOwner,State)==0x58);
struct LuaThread {
 lua50::lua_State* State;
 std::uint8_t Pad8[0x37];
 std::uint8_t Tail;
};
static_assert(offsetof(LuaThread,State)==0x0);
static_assert(offsetof(LuaThread,Tail)==0x3f);
struct LuaLookup {
 std::uint8_t Pad0[0x8];
 struct LuaLocal* Value;
};
static_assert(offsetof(LuaLookup,Value)==0x8);
struct LuaLocal {
 std::uint8_t Pad0[0x10];
 game_stl::String Name;
 std::int32_t Index;
};
static_assert(offsetof(LuaLocal,Name)==0x10);
static_assert(offsetof(LuaLocal,Index)==0x30);
struct LuaDebugGlobals {
 std::uint32_t Event;
 std::uint8_t Pad4[0x4];
 const char* Name;
 const char* What;
 std::uint8_t Pad18[0x8];
 const char* Source;
 std::int32_t Line;
};
static_assert(offsetof(LuaDebugGlobals,Event)==0x0);
static_assert(offsetof(LuaDebugGlobals,Name)==0x8);
static_assert(offsetof(LuaDebugGlobals,What)==0x10);
static_assert(offsetof(LuaDebugGlobals,Source)==0x20);
static_assert(offsetof(LuaDebugGlobals,Line)==0x28);
}
namespace leaf {

void Queue_Player_Transition_UT(void*,void* first,void* second) {
 if(!first||!second||!Current_Pointer(::players::Primary_Field<void>())) return;
 auto* current=static_cast<PlayerRecord*>(Current_Pointer(::players::Primary_Field<void>())); if(!current->Data) return;
 void* value; std::int32_t kind;
 if(static_cast<PlayerRecord*>(first)->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
 if(*audio::Music_Field<std::uint32_t,0xc>()==9) return;
 value=reinterpret_cast<void*>(reimpl::original<std::uint64_t(*)(void*,std::uint64_t)>(0x14033e5a0)(current->Data,reinterpret_cast<std::uint64_t>(static_cast<PlayerRecord*>(second)->Data))); kind=9;
 } else {
 if(*audio::Music_Field<std::uint32_t,0xc>()==10) return;
 value=reinterpret_cast<void*>(reimpl::original<std::uint64_t(*)(void*,std::uint64_t)>(0x14033e540)(current->Data,reinterpret_cast<std::uint64_t>(static_cast<PlayerRecord*>(first)->Data))); kind=10;
 }
 if(value) Queue_Playback_TX(audio::Music_Field<void,0x0>(),value,kind,0,0);
}
REIMPL_REPLACE(0x14028f250,leaf::Queue_Player_Transition_UT);
void Attach_Cinematic_Weight_UT(void* self,void* object,void* type,float weight,void* owner) {
 if(!object||!type) return; void* groups=static_cast<CinematicOwner*>(object)->Groups; if(!groups) return;
 auto* global=*engine::modes::Manager_Field<void*,0x38>(); std::int32_t id;
 if(global) { // signature from call site 14069cb4e: RCX only, EAX consumed (slot 28).
 auto table=*static_cast<void***>(global); id=reinterpret_cast<std::int32_t(*)(void*)>(table[28])(global);
 } else id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 void* child=Find_Current_Global_Child_ST(groups,id); if(!child) return;
 void* values=static_cast<CinematicOwner*>(child)->Values; if(!values) return;
 auto value=engine::ai::Lookup_Perception_Value(values,static_cast<CinematicType*>(type)->Id);
 if(value) Add_Weight_And_Attach_TZ(self,reinterpret_cast<void*>(value),weight,owner);
}
REIMPL_REPLACE(0x14069cb00,leaf::Attach_Cinematic_Weight_UT);
void* Trim_Text_TLS_UT(const char* text) {return foundation::Trim_Thread_Text(text);}
REIMPL_REPLACE(0x140200350,leaf::Trim_Text_TLS_UT);
void Set_Listener_Target_UT(void* self,void* target) {
 auto* s=static_cast<TargetListener*>(self); auto* p=static_cast<Reference*>(target); if(s->Target==p) return;
 if(s->Target) Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),&reinterpret_cast<ReferenceTarget*>(s->Target)->Signals,&s->Listener,16);
 s->Index=-1;
 if(p) { Attach_Signal_If_Present_QP(statics::Signal_Generator(),&reinterpret_cast<ReferenceTarget*>(p)->Signals,&s->Listener,16);
 game_stl::String key; Construct_Object_Key_TZ(&key,p); void* global=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
 // signature from call site 140725283: RCX, RDX=key, R8=index; return unused (slot 4).
 auto table=*static_cast<void***>(global); reinterpret_cast<void(*)(void*,void*,void*)>(table[4])(global,&key,&s->Index);
 s->Id=reinterpret_cast<ReferenceTarget*>(p)->Id; game_stl::Tidy(&key);
 }
 if(s->Target!=p) { if(s->Target) Release(s->Target); s->Target=p; if(p) AddRef(p); }
}
REIMPL_REPLACE(0x1407251f0,leaf::Set_Listener_Target_UT);
void* Append_Filtered_Locomotor_UT(void* self,void* value,void* object) {
 auto* s=static_cast<LocomotorOwner*>(self); auto* input=static_cast<LocomotorRecord*>(value);
 if(s->Id&&input->Id!=s->Id) { if(input->Id) return nullptr; auto* it=s->Records.First; while(it!=s->Records.Last&&it->Id!=s->Id) ++it;
 void* result; Insert_Triple_Vector_UF(&s->Records,&result,it,value); return result; }
 if(s->Records.Last==s->Records.End) Insert_Locomotor_Element_SL(&s->Records,s->Records.Last,value);
 else { new(static_cast<void*>(s->Records.Last)) LocomotorElement(*static_cast<const LocomotorElement*>(value)); ++s->Records.Last; }
 s->Dirty=0; void* global=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1405543ca: RCX only; full RAX used, slot 70.
 auto table=*static_cast<void***>(global); void* collisions=reinterpret_cast<void*(*)(void*)>(table[70])(global);
 if(collisions) Notify_Collisions_For_Object_TU(collisions,object);
 static_cast<LocomotorDataPackClass*>(self)->LocomotorDataPackClass::Notify_Queued_Path_Changed(object);
 s->Tick=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(); s->State=0; return s->Records.Last-1;
}
REIMPL_REPLACE(0x140554310,leaf::Append_Filtered_Locomotor_UT);
void Build_Lua_Callstack_UT(void* state,void* output) {
 game_stl::String line{}; line.Capacity=15; Resize_String_UA(output,0,0);
 std::int32_t depth=0; while(Lua_Get_Stack_CU(state,depth,reimpl::at<void>(0x140b09f10))==1) ++depth;
 auto* debug=reimpl::at<LuaDebugGlobals>(0x140b09f10);
 for(std::int32_t i=1;i<=depth;++i) {
 if(Lua_Get_Stack_CU(state,i,debug)!=1||lua_getinfo(static_cast<lua50::lua_State*>(state),reimpl::at<const char>(0x1408567ec),debug)!=1) break;
 Format_String_UA(&line,"LuaScript::CALLSTACK -- %2d: [%s:%s] %s:%d\012",i,debug->What,debug->Name,debug->Source?debug->Source+1:nullptr,debug->Line);
 Append_String_TY(output,line.c_str(),line.Size);
 }
 game_stl::Tidy(&line);
}
REIMPL_REPLACE(0x140252a60,leaf::Build_Lua_Callstack_UT);
void Describe_Lua_Local_UT(void* self,const void* name,std::int32_t* type,void* text) {
 auto* s=static_cast<LuaOwner*>(self); void* map=reimpl::at<void>(0x140b09ec0);
 const auto hash=reimpl::original<std::int64_t(*)(std::uint64_t,const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uint64_t>(map),static_cast<const std::string*>(name));
 std::uint8_t position[16]; auto* found=static_cast<LuaLookup*>(Find_String_Hash_Position_KO(map,position,name,static_cast<std::uint64_t>(hash)));
 auto* sentinel=*reimpl::at<LuaLocal*>(0x140b09ec8); auto* local=found->Value?found->Value:sentinel;
 auto* state=s->State; bool have=false;
 if(local!=sentinel&&*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()&&*engine::lua::Debugger_Field<void*,0x140b09e78>()==self) {
 auto thread=*engine::lua::Debugger_Field<std::int32_t,0x140a15834>(); if(thread!=-1) state=s->Threads[thread].State;
 std::uint8_t debug[128]; auto bytes=*engine::lua::Debugger_Field<std::uintptr_t,0x140b09eb0>()-*engine::lua::Debugger_Field<std::uintptr_t,0x140b09ea8>();
 auto level=static_cast<std::int32_t>(static_cast<std::int64_t>(bytes)>>3)-*engine::lua::Debugger_Field<std::int32_t,0x140b09e80>()-1;
 if(Lua_Get_Stack_CU(state,level,debug)) { const char* actual=lua_getlocal(state,debug,local->Index); if(actual) {
 if(!reimpl::original<bool(*)(game_stl::String*,const char*)>(0x14004f5b0)(&local->Name,actual)) have=true;
 else lua_settop(state,-2);
 } }
 }
 if(!have) { const auto* key=static_cast<const game_stl::String*>(name); lua_pushlstring(state,key->c_str(),key->Size); lua_gettable(state,-10001); }
 Describe_Lua_Value_UF(state,type,text,1);
}
REIMPL_REPLACE(0x1402526a0,leaf::Describe_Lua_Local_UT);
}

namespace {
#pragma pack(push, 1)
struct TerrainDecal {
 void* Vtable;
 std::uint8_t Pad8[0x8];
 void* SecondaryVtable;
 std::uint8_t Pad18[0x8];
 void* Owner;
 std::uint8_t Pad28[0x5];
 std::uint8_t Enabled;
 std::uint8_t Pad2E[0xb6];
 std::uint8_t Dirty;
 std::uint8_t PadE5[0x63];
 std::uint32_t Count;
 std::uint8_t Pad14C[0x4];
 std::uint32_t State;
 std::uint8_t Pad154[0x8];
 std::uint32_t Capacity;
 std::uint32_t Mode;
 std::uint64_t Handle;
 std::uint8_t Pad16C[0x34];
 std::uint64_t Storage[15];
 std::uint32_t Flags;
 std::uint64_t Blend;
 std::uint8_t Active;
 std::uint8_t Pad225[0x3];
 float Opacity;
};
static_assert(offsetof(TerrainDecal,Vtable)==0x0);
static_assert(offsetof(TerrainDecal,SecondaryVtable)==0x10);
static_assert(offsetof(TerrainDecal,Owner)==0x20);
static_assert(offsetof(TerrainDecal,Enabled)==0x2d);
static_assert(offsetof(TerrainDecal,Dirty)==0xe4);
static_assert(offsetof(TerrainDecal,Count)==0x148);
static_assert(offsetof(TerrainDecal,State)==0x150);
static_assert(offsetof(TerrainDecal,Capacity)==0x15c);
static_assert(offsetof(TerrainDecal,Mode)==0x160);
static_assert(offsetof(TerrainDecal,Handle)==0x164);
static_assert(offsetof(TerrainDecal,Storage)==0x1a0);
static_assert(offsetof(TerrainDecal,Flags)==0x218);
static_assert(offsetof(TerrainDecal,Blend)==0x21c);
static_assert(offsetof(TerrainDecal,Active)==0x224);
static_assert(offsetof(TerrainDecal,Opacity)==0x228);
// alTerrainDecal RTTI: 140819878 and secondary 1408198a0.
#pragma pack(pop)
struct DynamicStrings {
 void* Vtable;
 void* Data;
 std::int32_t Count;
 std::uint32_t Capacity;
};
static_assert(offsetof(DynamicStrings,Vtable)==0x0);
static_assert(offsetof(DynamicStrings,Data)==0x8);
static_assert(offsetof(DynamicStrings,Count)==0x10);
static_assert(offsetof(DynamicStrings,Capacity)==0x14);
struct TextCrawl {
 void* Vtable;
 std::uint32_t State;
 std::uint8_t PadC[0x4];
 std::uint8_t Description[0x50];
 std::uint8_t Pad60[0x8];
 DynamicStrings Lines;
 game_stl::String Text;
 std::uint8_t PadA0[0x10];
 DynamicStrings OtherLines;
 game_stl::String OtherText;
 std::uint8_t PadE8[0x10];
 game_stl::String Names[4];
};
static_assert(offsetof(TextCrawl,Vtable)==0x0);
static_assert(offsetof(TextCrawl,State)==0x8);
static_assert(offsetof(TextCrawl,Description)==0x10);
static_assert(offsetof(TextCrawl,Lines)==0x68);
static_assert(offsetof(TextCrawl,Text)==0x80);
static_assert(offsetof(TextCrawl,OtherLines)==0xb0);
static_assert(offsetof(TextCrawl,OtherText)==0xc8);
static_assert(offsetof(TextCrawl,Names)==0xf8);
struct SplineEntry {
 std::uint32_t Position[3];
 std::uint32_t Count;
 std::uint8_t Pad10[0x1b];
 std::uint8_t Tail;
};
static_assert(offsetof(SplineEntry,Position)==0x0);
static_assert(offsetof(SplineEntry,Count)==0xc);
static_assert(offsetof(SplineEntry,Tail)==0x2b);
static_assert(sizeof(SplineEntry)==0x2c);
struct SplineOwner {
 std::uint8_t Pad0[0x98];
 game_stl::Vector<SplineEntry> Entries;
 std::uint8_t PadB0[0x50];
 std::uint8_t* OutputEnd;
};
static_assert(offsetof(SplineOwner,Entries)==0x98);
static_assert(offsetof(SplineOwner,OutputEnd)==0x100);
struct CollisionPath {
 std::uint8_t Pad0[0x200];
 std::uint8_t Path;
 std::uint8_t Pad201[0xa7];
 std::uint32_t Kind;
};
static_assert(offsetof(CollisionPath,Path)==0x200);
static_assert(offsetof(CollisionPath,Kind)==0x2a8);
struct CollisionType {
 std::uint8_t Pad0[0x3c8];
 float Threshold;
};
static_assert(offsetof(CollisionType,Threshold)==0x3c8);
struct Relationship {
 std::uint8_t Pad0[0x8];
 std::uint32_t Kind;
 std::uint32_t Id;
};
static_assert(offsetof(Relationship,Kind)==0x8);
static_assert(offsetof(Relationship,Id)==0xc);
struct CollisionObject {
 void** Vtable;
 std::uint8_t Pad8[0x48];
 std::uint32_t Id;
 std::uint8_t Pad54[0x24];
 std::uint32_t Field78;
 std::uint32_t Field7C;
 std::uint32_t Field80;
 std::uint8_t Field84;
 std::uint8_t Pad85[0x23];
 CollisionPath* Movement;
 std::uint8_t PadB0[0x160];
 Relationship* Relation;
 std::uint8_t Pad218[0x80];
 CollisionType* Type;
 std::uint8_t Pad2A0[0xc8];
 std::uint8_t BehaviorFlag;
 std::uint8_t Pad369[0x1a];
 std::uint8_t RelationFlag;
};
static_assert(offsetof(CollisionObject,Vtable)==0x0);
static_assert(offsetof(CollisionObject,Id)==0x50);
static_assert(offsetof(CollisionObject,Field78)==0x78);
static_assert(offsetof(CollisionObject,Field7C)==0x7c);
static_assert(offsetof(CollisionObject,Field80)==0x80);
static_assert(offsetof(CollisionObject,Field84)==0x84);
static_assert(offsetof(CollisionObject,Movement)==0xa8);
static_assert(offsetof(CollisionObject,Relation)==0x210);
static_assert(offsetof(CollisionObject,Type)==0x298);
static_assert(offsetof(CollisionObject,BehaviorFlag)==0x368);
static_assert(offsetof(CollisionObject,RelationFlag)==0x383);
struct ListObject {
 std::uint8_t Pad0[0x60];
 void* Owner;
 std::uint8_t Pad68[0x38];
 float Value;
};
static_assert(offsetof(ListObject,Owner)==0x60);
static_assert(offsetof(ListObject,Value)==0xa0);
struct ListNode {
 std::uint8_t Pad0[0x8];
 ListNode* Next;
 std::uint8_t Pad10[0x8];
 ListObject* Value;
};
static_assert(offsetof(ListNode,Next)==0x8);
static_assert(offsetof(ListNode,Value)==0x18);
struct ListHeader {
 std::uint8_t Pad0[0x8];
 std::uint64_t Sentinel;
 ListNode* First;
};
static_assert(offsetof(ListHeader,Sentinel)==0x8);
static_assert(offsetof(ListHeader,First)==0x10);
struct ListLink40 {
 std::uint8_t Pad0[0x40];
 ListHeader* List;
};
static_assert(offsetof(ListLink40,List)==0x40);
struct ListLink50 {
 std::uint8_t Pad0[0x50];
 ListLink40* Link;
};
static_assert(offsetof(ListLink50,Link)==0x50);
struct ListLink28 {
 std::uint8_t Pad0[0x28];
 ListLink50* Link;
};
static_assert(offsetof(ListLink28,Link)==0x28);
struct ListOwnerF0 {
 std::uint8_t Pad0[0xf0];
 void* Target;
};
static_assert(offsetof(ListOwnerF0,Target)==0xf0);
struct ListOwnerA0 {
 std::uint8_t Pad0[0xa0];
 ListOwnerF0* Owner;
};
static_assert(offsetof(ListOwnerA0,Owner)==0xa0);
}
namespace leaf {

void* Construct_Terrain_Decal_UT(void* self) {return engine::graphics::Construct_Terrain_Decal(self);}
REIMPL_REPLACE(0x14014ee40,leaf::Construct_Terrain_Decal_UT);
void* Construct_Text_Crawl_UT(void* self,void* source) {return engine::text::Construct_Crawl_Data(self,source,nullptr);}
REIMPL_REPLACE(0x1406b6140,leaf::Construct_Text_Crawl_UT);
void Remove_Last_Spline_Section_UT(void* self) {
 auto* s=static_cast<SplineOwner*>(self); const auto count=static_cast<std::int32_t>(s->Entries.Last-s->Entries.First);
 if(count<=2) return; if(count==3) { Rebuild_Spline_Segments_BY(self); return; }
 // The count is in record count-2 at +0xc, not in the last record.
 auto* entry=s->Entries.First+count-2;
 for(std::uint32_t i=0;i<entry->Count;++i) s->OutputEnd-=0x18;
 Emit_Offset_Path_Corner_UB(self,count-2); Append_Outline_Edge_TX(self,count-2);
}
REIMPL_REPLACE(0x14015b0d0,leaf::Remove_Last_Spline_Section_UT);
bool Read_Collision_Path_State_UT(void* self,void* reader,std::uint8_t* overall) {
 if(Read_Reference_State_TX(self,reader,overall)) return true;
 if(static_cast<ChunkReaderClass*>(reader)->Cur_Chunk_Id()!=0x10000) return false;
 std::uint8_t valid=1; auto* s=static_cast<CollisionObject*>(self);
 auto* chunks=static_cast<ChunkReaderClass*>(reader);
 while(chunks->Open_Micro_Chunk()) {
 auto kind=chunks->Cur_Micro_Chunk_Id(); void* field=nullptr; std::uint32_t bytes=4;
 switch(kind) { case 0:field=&s->Field78;break;case 1:field=&s->Field7C;break;case 2:field=&s->Field80;break;case 3:field=&s->Field84;bytes=1;break;default:valid=0;break; }
 if(field) chunks->Read(field,static_cast<std::int32_t>(bytes),nullptr);
 chunks->Close_Micro_Chunk();
 }
 *overall&=valid; return true;
}
REIMPL_REPLACE(0x140684a20,leaf::Read_Collision_Path_State_UT);
bool Collision_Within_Time_UT(void* self,void* other) {
 auto* a=static_cast<CollisionObject*>(self); auto* b=static_cast<CollisionObject*>(other); if(!a||!a->Movement||!b) return false; auto* path=a->Movement;
 if(b->BehaviorFlag!=255) { // signature from call site 1406837db: RCX, EDX=0x36; RAX used, slot 2.
 auto* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(b->Vtable[2])(b,0x36);
 if(!Key_Absent_From_Owner_List(behavior,reinterpret_cast<std::uint64_t>(a))) return false;
 }
 if(a->RelationFlag!=255&&a->Relation&&(a->Relation->Id==b->Id||a->Relation->Kind==7)) return false;
 if(b->RelationFlag!=255&&b->Relation&&(b->Relation->Id==a->Id||b->Relation->Kind==7)) return false;
 if(path->Kind==1&&(!b->Movement||b->Movement->Kind!=1)) return false;
 float distance=0;
 if(!Find_Path_Intersection_NR(Get_Singleton_Token_TY(),a,b,&path->Path,&distance)) return false;
 float time=distance/collision::Collision_Type_Speed(a->Type,a);
 float lower=*engine::config::Game_Constants_Field<float,0x14e0>(); float threshold=lower>a->Type->Threshold?lower:a->Type->Threshold;
 if(reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(a,b)&&reimpl::original<bool(*)(void*)>(0x1405c8890)(b)) threshold+=1.5f;
 return time<static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*threshold;
}
REIMPL_REPLACE(0x140683790,leaf::Collision_Within_Time_UT);
void Raise_Matching_List_Value_UT(void* self,float value) {
 auto* s=static_cast<ListOwnerA0*>(self); auto* target=static_cast<ListLink28*>(Get_Target_Child_Value_UB(s->Owner->Target));
 auto* list=target->Link->Link->List; auto* sentinel=reinterpret_cast<ListNode*>(&list->Sentinel);
 for(auto* it=list->First;it!=sentinel;it=it->Next) {
 auto* entry=it->Value;
 auto* owner=entry?&entry->Owner:reinterpret_cast<void**>(std::uintptr_t{0xa0});
 if(*owner==s->Owner) { auto* field=entry?&entry->Value:reinterpret_cast<float*>(std::uintptr_t{0xe0}); if(value>*field) *field=value; }
 }
}
REIMPL_REPLACE(0x14064c1b0,leaf::Raise_Matching_List_Value_UT);
}

namespace {
// Quantized animation records, 0x88-byte stride (1401a0600, 1401a0ab0).
struct QuantizedAnimationRecord {
 std::uint8_t Pad0[0x40]; std::uint16_t PositionIndex; std::uint8_t Pad42[0x1a];
 std::uint16_t ColorIndex; std::uint16_t InitialRotation[4]; std::uint16_t RotationIndex;
 AnimationBits PositionBits; AnimationBits RotationBits;
};
static_assert(sizeof(QuantizedAnimationRecord)==0x88);
static_assert(offsetof(QuantizedAnimationRecord,PositionIndex)==0x40);
static_assert(offsetof(QuantizedAnimationRecord,ColorIndex)==0x5c);
static_assert(offsetof(QuantizedAnimationRecord,InitialRotation)==0x5e);
static_assert(offsetof(QuantizedAnimationRecord,RotationIndex)==0x66);
static_assert(offsetof(QuantizedAnimationRecord,PositionBits)==0x68);
static_assert(offsetof(QuantizedAnimationRecord,RotationBits)==0x78);
struct AnimationSource {
 game_stl::Vector<std::uint16_t> Position;
 game_stl::Vector<std::uint8_t> Color;
 game_stl::Vector<std::uint16_t> Rotation;
};
static_assert(sizeof(AnimationSource)==0x48);
static_assert(offsetof(AnimationSource,Position)==0);
static_assert(offsetof(AnimationSource,Color)==0x18);
static_assert(offsetof(AnimationSource,Rotation)==0x30);
struct AnimationOwner {
 std::uint8_t Pad[0x30]; std::int32_t Frames; std::uint32_t Pad34;
 game_stl::Vector<QuantizedAnimationRecord> Records;
 game_stl::Vector<std::uint16_t> Rotations,Positions;
 game_stl::Vector<std::uint8_t> Colors;
 std::uint32_t RotationStride,PositionStride,ColorStride;
};
static_assert(offsetof(AnimationOwner,Frames)==0x30);
static_assert(offsetof(AnimationOwner,Records)==0x38);
static_assert(offsetof(AnimationOwner,Rotations)==0x50);
static_assert(offsetof(AnimationOwner,Positions)==0x68);
static_assert(offsetof(AnimationOwner,Colors)==0x80);
static_assert(offsetof(AnimationOwner,RotationStride)==0x98);
static_assert(offsetof(AnimationOwner,PositionStride)==0x9c);
static_assert(offsetof(AnimationOwner,ColorStride)==0xa0);
AnimationSource* Animation_Sources() { return *reimpl::at<AnimationSource*>(0x140a705c8); }
struct PreviewObject {
 void** Vtable; std::uint8_t Pad8[0x7c]; float Position[3]; std::uint8_t Pad90[0x18]; void* Movement;
};
static_assert(offsetof(PreviewObject,Position)==0x84); static_assert(offsetof(PreviewObject,Movement)==0xa8);
struct PreviewOwner {
 game_stl::Vector<PreviewObject*> Objects; void* Leader; std::uint8_t Pad20[0x24]; std::uint32_t State;
 std::uint8_t Pad48[0x18]; std::uint8_t UseExisting; std::uint8_t Pad61[3]; std::uint32_t SavedState;
 float Scale; std::uint32_t Unknown6C; std::uint32_t Flags;
 std::uint8_t Pad74[4]; game_stl::Vector<void*> Paths; game_stl::Vector<float> Times;
};
static_assert(offsetof(PreviewOwner,Objects)==0); static_assert(offsetof(PreviewOwner,Leader)==0x18);
static_assert(offsetof(PreviewOwner,State)==0x44); static_assert(offsetof(PreviewOwner,UseExisting)==0x60);
static_assert(offsetof(PreviewOwner,SavedState)==0x64); static_assert(offsetof(PreviewOwner,Scale)==0x68);
static_assert(offsetof(PreviewOwner,Unknown6C)==0x6c); static_assert(offsetof(PreviewOwner,Flags)==0x70);
static_assert(offsetof(PreviewOwner,Paths)==0x78); static_assert(offsetof(PreviewOwner,Times)==0x90);
struct MovementPath { std::uint8_t Pad[0x200]; game_stl::Vector<std::uint8_t> Path; };
static_assert(offsetof(MovementPath,Path)==0x200);
}
namespace leaf {
void Compact_Animation_Tracks_UT(void* self) {
 auto* s=static_cast<AnimationOwner*>(self); std::uint16_t positions=0,rotations=0,colors=0;
 auto count=[&] { return static_cast<std::uint64_t>(s->Records.Last-s->Records.First); };
 for(std::uint32_t i=0;i<count();++i) {
 auto* sources=Animation_Sources(); auto* record=s->Records.First+i;
 record->PositionIndex=65535; record->RotationIndex=65535; record->ColorIndex=65535;
 if(static_cast<std::uint64_t>(sources[i].Position.Last-sources[i].Position.First)>3) { record->PositionIndex=positions; positions=static_cast<std::uint16_t>(positions+3); }
 if(static_cast<std::uint64_t>(sources[i].Rotation.Last-sources[i].Rotation.First)>4) { record->RotationIndex=rotations; rotations=static_cast<std::uint16_t>(rotations+4); }
 if(static_cast<std::uint64_t>(sources[i].Color.Last-sources[i].Color.First)>3) { record->ColorIndex=colors; colors=static_cast<std::uint16_t>(colors+3); }
 }
 s->RotationStride=rotations; s->PositionStride=positions; s->ColorStride=colors;
 auto product=[&](std::uint32_t stride) { return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(stride*static_cast<std::uint32_t>(s->Frames)))); };
 Resize_Zero_Words_UB(&s->Rotations,product(rotations)); Resize_Words_TZ(&s->Positions,product(s->PositionStride)); Resize_Zero_Bytes_UC(&s->Colors,product(s->ColorStride));
 for(std::int32_t frame=0;frame<s->Frames;++frame) {
 auto offset=[&](std::uint32_t stride) { return static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)*stride)); };
 auto* position=s->Positions.Last!=s->Positions.First?s->Positions.First+offset(s->PositionStride):nullptr;
 auto* color=s->Colors.Last!=s->Colors.First?s->Colors.First+offset(s->ColorStride):nullptr;
 auto* rotation=s->Rotations.Last!=s->Rotations.First?s->Rotations.First+offset(s->RotationStride):nullptr;
 for(std::uint32_t i=0;i<count();++i) {
 auto* source=Animation_Sources()+i; auto* record=s->Records.First+i;
 if(record->PositionIndex!=65535) for(unsigned j=0;j<3;++j) position[record->PositionIndex+j]=source->Position.First[static_cast<std::int64_t>(frame)*3+j];
 if(record->RotationIndex!=65535) for(unsigned j=0;j<4;++j) rotation[record->RotationIndex+j]=source->Rotation.First[static_cast<std::int64_t>(frame)*4+j];
 if(record->ColorIndex!=65535) for(unsigned j=0;j<3;++j) color[record->ColorIndex+j]=source->Color.First[static_cast<std::int64_t>(frame)*3+j];
 for(unsigned j=0;j<4;++j) record->InitialRotation[j]=source->Rotation.First[j];
 }
 }
 for(std::uint32_t i=0;i<count();++i) {
 auto* source=Animation_Sources()+i; if(source->Rotation.Last-source->Rotation.First) source->Rotation.Last=source->Rotation.First;
 source=Animation_Sources()+i; if(source->Position.Last-source->Position.First) source->Position.Last=source->Position.First;
 source=Animation_Sources()+i; if(source->Color.Last!=source->Color.First) source->Color.Last=source->Color.First;
 }
}
REIMPL_REPLACE(0x1401a0600,leaf::Compact_Animation_Tracks_UT);
bool Read_Animation_Tracks_UT(void* self,void* input,std::uintptr_t,std::int32_t index) {
 auto* s=static_cast<AnimationOwner*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
 Resize_Words_TZ(&Animation_Sources()[index].Position,0); Resize_Zero_Bytes_UC(&Animation_Sources()[index].Color,0); Resize_Zero_Words_UB(&Animation_Sources()[index].Rotation,0);
 // Jump table at 1401a0c94: cases 1003..1008, confirmed from six image RVAs.
 while(reader->Open_Chunk()) {
 auto kind=reader->Cur_Chunk_Id(); void* data=nullptr; std::int32_t bytes=0; bool read=false;
 switch(kind) {
 case 0x1003:Read_Animation_Record_OK(s->Records.First+index,reader);break;
 case 0x1004: { auto n=static_cast<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(reader->Cur_Chunk_Length())))>>1); Resize_Words_TZ(&Animation_Sources()[index].Position,static_cast<std::uint64_t>(static_cast<std::int64_t>(n))); data=Animation_Sources()[index].Position.First; bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(n)*2); read=true; break; }
 case 0x1005: { auto n=static_cast<std::int32_t>(reader->Cur_Chunk_Length()); Resize_Zero_Bytes_UC(&Animation_Sources()[index].Color,static_cast<std::uint64_t>(static_cast<std::int64_t>(n))); data=Animation_Sources()[index].Color.First; bytes=n; read=true; break; }
 case 0x1006: { auto n=static_cast<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(reader->Cur_Chunk_Length())))>>1); Resize_Zero_Words_UB(&Animation_Sources()[index].Rotation,static_cast<std::uint64_t>(static_cast<std::int64_t>(n))); data=Animation_Sources()[index].Rotation.First; bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(n)*2); read=true; break; }
 case 0x1007:case 0x1008: { auto* bits=kind==0x1007?&s->Records.First[index].PositionBits:&s->Records.First[index].RotationBits; resize_animation_bits(bits,s->Frames); data=animation_bits_data(bits); bytes=animation_bits_bytes(bits); read=true; break; }
 default:break;
 }
 if(read) reader->Read(data,bytes,nullptr); reader->Close_Chunk();
 }
 return true;
}
REIMPL_REPLACE(0x1401a0ab0,leaf::Read_Animation_Tracks_UT);
void Reset_Movement_Previews_UT(void* self) {
 auto* s=static_cast<PreviewOwner*>(self); s->SavedState=s->State; s->Scale=1.0f; s->Unknown6C=0; s->Flags=0;
 float leader=s->Leader?collision::Collision_Object_Radius(s->Leader):0.0f; leader+=4.0f; // .rdata 1408007e0.
 Resize_Qwords_Zero_TY(&s->Paths,0); if(s->Times.Last-s->Times.First) s->Times.Last=s->Times.First;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(s->Objects.Last-s->Objects.First);++i) {
 auto* object=s->Objects.First[i]; if(!object->Movement) continue; void* path;
 if(s->UseExisting) path=&static_cast<MovementPath*>(object->Movement)->Path;
 else { void* memory=game_stl::Game_New(0x48); path=memory?Init_Default_Record(memory):nullptr;
 float radius=reimpl::original<float(*)(void*)>(0x1403972a0)(object); float doubled=radius*2.0f; float added=radius+4.0f;
 Build_Movement_Preview_TT(object,path,doubled<added?doubled:added);
 }
 if(!path) continue; auto* points=static_cast<game_stl::Vector<std::uint8_t>*>(path);
 if(static_cast<std::uint32_t>((points->Last-points->First)/0x34)<2) continue;
 if(s->Paths.Last==s->Paths.End) { auto value=reinterpret_cast<std::uint64_t>(path); Insert_Qword_Vector_TB(&s->Paths,s->Paths.Last,&value); } else *s->Paths.Last++=path;
 float first[3]; std::memcpy(first,Get_Entry_Clamped(path,0),12); auto* second=static_cast<float*>(Get_Entry_Clamped(path,1)); float time;
 if(first[0]==second[0]&&first[1]==second[1]&&first[2]==second[2]) {
 float width,height; collision::Collision_Object_Dimensions(object,&width,&height);
 // signature from call site 1404419bc: RCX, EDX=1; RAX is receiver of slot 63.
 void* iface=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,1);
 // signature from call site 1404419cd: RCX, RDX=16-byte Euler, R8D=0; no return read.
 float euler[4]; auto table=*static_cast<void***>(iface); reinterpret_cast<void(*)(void*,float*,std::uint32_t)>(table[63])(iface,euler,0);
 float relative[4]; Subtract_Euler_Once_CE(euler,relative,object->Position);
 float angle=::Wrap_Degrees_180(relative[2]);
 float fraction=static_cast<float>(foundation::Absolute(static_cast<double>(angle)))/90.0f;
 float blend=0.0f>fraction?0.0f:(1.0f<fraction?1.0f:fraction);
 float maximum=width>height?width:height; height=height+(maximum-height)*blend; time=height+leader;
 } else time=collision::Collision_Object_Height(object)+leader;
 if(s->Times.Last==s->Times.End) { std::uint32_t value; std::memcpy(&value,&time,4); Insert_Dword_Reallocate_TA(&s->Times,s->Times.Last,&value); } else *s->Times.Last++=time;
 }
}
REIMPL_REPLACE(0x140441750,leaf::Reset_Movement_Previews_UT);
}

namespace {
struct TextFont {
 std::uint8_t Pad0[0xc];
 std::int32_t LineHeight;
};
static_assert(offsetof(TextFont,LineHeight)==0xc);
struct TextConsole {
 std::uint8_t Pad0[0x8];
 void* Renderer;
 TextFont* Font;
 std::uint8_t Pad18[0x40];
 game_stl::Vector<void*> Lines;
 std::uint8_t Pad70[0x8];
 void* Pending;
 game_stl::String Text;
 std::uint8_t Display;
};
static_assert(offsetof(TextConsole,Renderer)==0x8);
static_assert(offsetof(TextConsole,Font)==0x10);
static_assert(offsetof(TextConsole,Lines)==0x58);
static_assert(offsetof(TextConsole,Pending)==0x78);
static_assert(offsetof(TextConsole,Text)==0x80);
static_assert(offsetof(TextConsole,Display)==0xa0);
struct NetworkProfile {
 std::uint8_t Pad0[0x40];
 game_stl::WString Text;
 std::uint8_t Pad60[0x4c];
 std::uint32_t Kind;
 std::uint8_t PadB0[0x4];
 std::uint8_t HasFile;
 std::uint8_t Flag;
 std::uint8_t PadB6[0x6];
 std::uint32_t ValueBC;
 std::uint32_t ValueC0;
 std::uint8_t PadC4[0x4];
 game_stl::Vector<std::uint64_t> Pairs;
};
static_assert(offsetof(NetworkProfile,Text)==0x40);
static_assert(offsetof(NetworkProfile,Kind)==0xac);
static_assert(offsetof(NetworkProfile,HasFile)==0xb4);
static_assert(offsetof(NetworkProfile,Flag)==0xb5);
static_assert(offsetof(NetworkProfile,ValueBC)==0xbc);
static_assert(offsetof(NetworkProfile,ValueC0)==0xc0);
static_assert(offsetof(NetworkProfile,Pairs)==0xc8);
struct ProfileOwner {
 std::uint8_t Pad0[0x78];
 game_stl::WString Name;
 game_stl::WString File;
 std::uint8_t PadB8[0x8];
 std::uint32_t Kind;
 std::uint8_t PadC4[0x15c];
 std::uint32_t Crc;
 std::uint8_t Pad224[0x4];
 std::uint8_t HasFile;
 std::uint8_t Flag;
 std::uint8_t Pad22A[0x6];
 game_stl::Vector<std::uint64_t> Pairs;
 std::uint32_t ValueBC;
 std::uint32_t ValueC0;
};
static_assert(offsetof(ProfileOwner,Name)==0x78);
static_assert(offsetof(ProfileOwner,File)==0x98);
static_assert(offsetof(ProfileOwner,Kind)==0xc0);
static_assert(offsetof(ProfileOwner,Crc)==0x220);
static_assert(offsetof(ProfileOwner,HasFile)==0x228);
static_assert(offsetof(ProfileOwner,Flag)==0x229);
static_assert(offsetof(ProfileOwner,Pairs)==0x230);
static_assert(offsetof(ProfileOwner,ValueBC)==0x248);
static_assert(offsetof(ProfileOwner,ValueC0)==0x24c);


}
namespace leaf {
void Append_Console_Line_UT(void* self,const void* input) {
 auto* s=static_cast<TextConsole*>(self); auto* text=static_cast<const game_stl::String*>(input);
 if(!s->Display) {
 if(s->Pending) return; Append_String_TY(&s->Text,text->c_str(),text->Size);
 if(s->Text.Capacity-s->Text.Size<2) { Grow_String_Append_SW(&s->Text,2,0,"\015\012",2); return; }
 auto size=s->Text.Size; s->Text.Size=size+2; auto* data=s->Text.Capacity>=16?s->Text.Pointer:s->Text.Buffer; data[size]='\r'; data[size+1]='\n'; data[size+2]=0; return;
 }
 float color[4]; ::Float4_Set(color,1.0f,0.0f,0.0f,1.0f);
 game_stl::WString wide; Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(input));
 auto count=static_cast<std::int32_t>(s->Lines.Last-s->Lines.First); auto height=s->Font->LineHeight;
 auto horizontal=Read_First_Of_Zeroed_Pair(); float x=30.0f/static_cast<float>(horizontal);
 // LEA EAX zero-extends the wrapped line coordinate before CVTSI2SS RAX.
 auto coordinate=static_cast<std::uint32_t>(static_cast<std::uint32_t>(count)*static_cast<std::uint32_t>(height)+40);
 auto vertical=Read_Second_Of_Zeroed_Pair(); float y=static_cast<float>(static_cast<std::uint64_t>(coordinate))/static_cast<float>(vertical);
 void* memory=game_stl::Game_New(200);
 if(memory) { float copy[4]; Copy_Float4(copy,color); void* line=Construct_Positioned_Draw_Text_TZ(memory,&wide,x,y,copy,s->Font,0,0);
 if(line) { if(s->Lines.Last==s->Lines.End) Insert_Qword_SV(&s->Lines,s->Lines.Last,&line); else *s->Lines.Last++=line;
 reimpl::original<void(*)(void*,void*)>(0x14025c080)(s->Renderer,line);
 } }
 game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x140475c90,leaf::Append_Console_Line_UT);
void Set_Network_Profile_UT(void* self,const void* name,std::int32_t kind) {
 auto* s=static_cast<ProfileOwner*>(self); auto* input=static_cast<const game_stl::WString*>(name);
 if(&s->Name!=input) Assign_Wide_Text_TC(&s->Name,input->c_str(),input->Size);
 if(kind!=-1) s->Kind=static_cast<std::uint32_t>(kind);
 game_stl::String narrow; Construct_Utf8_From_Wide_BV(&narrow,input->c_str());
 auto* profile=static_cast<NetworkProfile*>(Find_Named_Record_KL(engine::maps::Get(),&narrow)); game_stl::Tidy(&narrow);
 if(profile) {
 if(kind==-1) s->Kind=profile->Kind; std::uint32_t crc=0; std::uint8_t file;
 if(profile->HasFile) { if(&s->File!=&profile->Text) Assign_Wide_Text_TC(&s->File,profile->Text.c_str(),profile->Text.Size); file=1; crc=Cached_File_Crc_KL(engine::maps::Get(),profile); }
 else { Assign_Wide_Text_TC(&s->File,L"",0); file=0; }
 s->Crc=crc; s->HasFile=file; s->Flag=profile->Flag; Assign_Pair_Vector_PJ(&s->Pairs,&profile->Pairs); s->ValueBC=profile->ValueBC; s->ValueC0=profile->ValueC0;
 }
 Broadcast_Network_Setup_UO(self);
}
REIMPL_REPLACE(0x14033a060,leaf::Set_Network_Profile_UT);
void Log_Masked_Stack_UT(std::uint32_t mask,const char* format,...) {
 auto* message=engine::logging::Stack_Log_Message();auto* stack=engine::logging::Stack_Log_Stack();
 if(!engine::logging::Random_History()||!(*engine::application::Startup_Field<std::uint32_t >(&engine::application::Startup().Sync_Filter)&mask)) return;
 char buffer[0x1008]; va_list arguments; va_start(arguments,format);
 auto* options=(&foundation::formatting::Printf_Options());
 foundation::formatting::Narrow(*options|1,buffer,std::uint64_t{0x1000},format,nullptr,arguments); va_end(arguments);
 leaf::Set_Stack_Label(stack);
 Assign_String_TA(message,buffer,std::strlen(buffer));
 // Keep the inline append path (memmove) and growth helper, including aliasing.
 auto* source=stack->c_str(); auto bytes=stack->Size;
 if(message->Capacity-message->Size<bytes) Grow_String_Append_SW(message,bytes,0,source,bytes);
 else { char* data=message->Capacity>=16?message->Pointer:message->Buffer; auto old=message->Size; message->Size+=bytes; std::memmove(data+old,source,bytes); data[old+bytes]=0; }
 auto* filename=engine::logging::Random_History_Name(); Log_To_File_TZ(filename,message->c_str());
}
REIMPL_REPLACE(0x14027d160,leaf::Log_Masked_Stack_UT);
// The HeapFree ownership branch returns BOOL in EAX; preserve it, including
// through the call/ret wrappers 140355090 and 140355100. Other cleanup paths
// end in void deallocation or leave residual RAX, represented by zero (rule 5).

}

namespace {
struct ProductionType {
 std::uint8_t Pad0[0xf8];
 game_stl::String Name;
 std::uint8_t Pad118[0x754];
 std::int32_t GroundCount;
 std::uint8_t Pad870[0x69c];
 std::uint32_t Limit;
};
static_assert(offsetof(ProductionType,Name)==0xf8);
static_assert(offsetof(ProductionType,GroundCount)==0x86c);
static_assert(offsetof(ProductionType,Limit)==0xf0c);
struct ProductionEntry {
 std::uint8_t Pad0[0x8];
 ProductionType* Type;
};
static_assert(offsetof(ProductionEntry,Type)==0x8);
struct ProductionQueue {
 std::uint8_t Pad0[0x8];
 DynamicVectorClass<ProductionEntry*> Entries;
};
static_assert(offsetof(ProductionQueue,Entries)==0x8);
struct ProductionObject {
 std::uint8_t Pad0[0x38];
 std::uint8_t Signals;
 std::uint8_t Pad39[0x1f];
 std::int32_t OwnerId;
 std::uint8_t Pad5C[0x5c];
 void* Ground;
 std::uint8_t PadC0[0x10];
 ProductionQueue* Queue;
 std::uint8_t PadD8[0x1c0];
 NamedType* Type;
};
static_assert(offsetof(ProductionObject,Signals)==0x38);
static_assert(offsetof(ProductionObject,OwnerId)==0x58);
static_assert(offsetof(ProductionObject,Ground)==0xb8);
static_assert(offsetof(ProductionObject,Queue)==0xd0);
static_assert(offsetof(ProductionObject,Type)==0x298);
struct Broadcaster {
 std::uint8_t Pad0[0xbc];
 std::uint32_t Mode;
 std::uint8_t PadC0[0x4];
 std::uint8_t Stopping;
 std::uint8_t PadC5[0x3];
 DynamicVectorClass<void*> Pending;
 DynamicVectorClass<void*> Outgoing;
 std::uint8_t PadF8[0x48];
 HANDLE Mutex;
 const char* LockOwner;
 std::uint8_t Started;
 std::uint8_t Pad151[0x17];
 std::uint32_t State;
 std::uint8_t Pad16C[0x4];
 std::uint8_t Flag;
 std::uint8_t Pad171[0x9f];
 std::uint32_t Count;
 std::uint8_t Pad214[0x4];
 std::uint32_t Index;
 std::uint32_t Kind;
};
static_assert(offsetof(Broadcaster,Mode)==0xbc);
static_assert(offsetof(Broadcaster,Stopping)==0xc4);
static_assert(offsetof(Broadcaster,Pending)==0xc8);
static_assert(offsetof(Broadcaster,Outgoing)==0xe0);
static_assert(offsetof(Broadcaster,Mutex)==0x140);
static_assert(offsetof(Broadcaster,LockOwner)==0x148);
static_assert(offsetof(Broadcaster,Started)==0x150);
static_assert(offsetof(Broadcaster,State)==0x168);
static_assert(offsetof(Broadcaster,Flag)==0x170);
static_assert(offsetof(Broadcaster,Count)==0x210);
static_assert(offsetof(Broadcaster,Index)==0x218);
static_assert(offsetof(Broadcaster,Kind)==0x21c);
struct NetworkService {
 std::uint8_t Pad0[0xa0];
 std::uint16_t Port;
};
static_assert(offsetof(NetworkService,Port)==0xa0);

struct PortRecord { std::int32_t Value; std::uint16_t Port; std::uint16_t Pad; };
static_assert(offsetof(PortRecord,Value)==0); static_assert(offsetof(PortRecord,Port)==4);
}
namespace leaf {
bool Reevaluate_Ground_Production_UT(void* self,void* object,std::uint32_t limit) {
 auto* s=static_cast<ProductionObject*>(object); if(!s||!s->Queue||!s->Ground) return false;
 auto* queue=s->Queue; void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->OwnerId); if(!owner) return false;
 bool removed=false;
 for(std::int32_t i=queue->Entries.ActiveCount-1;i>=0;--i) {
 auto* entry=queue->Entries.Vector[i]; auto* type=entry->Type;
 if(type->GroundCount<=0) continue;
 if(!type->Limit&&!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1)) continue;
 bool disallowed=limit<type->Limit; if(!Evaluate_Conditions_KR(type,object,nullptr)) disallowed=true;
 if(!Check_Required_Object_Types_OO(owner,object,entry->Type,nullptr)||disallowed) {
 removed=true; auto* signalEntry=queue->Entries.Vector[i]; Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&s->Signals,3,reinterpret_cast<std::uintptr_t>(signalEntry));
 Debug_Printf("%s: Reevaluate_All_Ground_Production(): Deleting %s from production queue\012",s->Type->Name.c_str(),entry->Type->Name.c_str());
 Erase_Pointer_Vector_BP(&queue->Entries,i);
 if(i==0) { Reset_First_Task_SZ(self,object,0); return true; }
 }
 }
 return removed;
}
REIMPL_REPLACE(0x140402490,leaf::Reevaluate_Ground_Production_UT);
bool Initialize_Broadcaster_UT(void* self,std::uint16_t port,std::uint32_t kind,std::uint32_t mode) {
 auto* service=net::Primary_Handler_As<NetworkService>(); if(!service) return false;
 auto* s=static_cast<Broadcaster*>(self);
 using Wait=DWORD(WINAPI*)(HANDLE,DWORD); using ReleaseMutexFn=BOOL(WINAPI*)(HANDLE); using LastError=DWORD(WINAPI*)(); using Time=DWORD(WINAPI*)();
 if((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(s->Mutex,10000)==0) s->LockOwner=reimpl::at<const char>(0x14085e8b0);
 else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012","BroadcasterClass::Init",s->LockOwner?s->LockOwner:"Unknown");
 s->Count=0; s->State=0; auto* owner=s->LockOwner; s->LockOwner=nullptr;
 if(!(*reimpl::at<ReleaseMutexFn>(reimpl::Import::KERNEL32_ReleaseMutex))(s->Mutex)) { auto error=(*reimpl::at<LastError>(reimpl::Import::KERNEL32_GetLastError))(); Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner); }
 s->Index=0; s->Kind=kind; s->Mode=mode; s->Flag=0; if(!port) port=service->Port;
 if(!*reimpl::at<std::int32_t>(0x140a17340)) {
 PortRecord value; auto* record=leaf_f::Init_Int_Word_Record(reinterpret_cast<leaf_f::IntWordRecord*>(&value),-1,0);
 reimpl::original<bool(*)(void*,const void*)>(0x1403332d0)(reimpl::at<void>(0x140a17330),record);
 }
 (*reimpl::at<PortRecord*>(0x140a17338))->Port=port;
 Refresh_Network_Profile_TP(self); Add_Unique_Callback_Context_CK(service,reimpl::at<void>(0x14033a490),self);
 auto now=engine::timing::Clock_Ticks(); Broadcast_Lobby_Record_UJ(self,now-engine::timing::Clock_Origin());
 s->Started=1; s->Stopping=0; net::Packet_Trace_Flag()=1;
 statics::Clear_Vector_Class<0x14001f270>(reinterpret_cast<statics::VectorClassLayout*>(&s->Pending)); statics::Clear_Vector_Class<0x14001f270>(reinterpret_cast<statics::VectorClassLayout*>(&s->Outgoing)); return true;
}
REIMPL_REPLACE(0x1403362d0,leaf::Initialize_Broadcaster_UT);
}

namespace {
struct ModeReceiver {
 void** Vtable;
 std::uint8_t Pad8[0x88];
 void* Camera;
};
static_assert(offsetof(ModeReceiver,Vtable)==0x0);
static_assert(offsetof(ModeReceiver,Camera)==0x90);
struct SelectionBounds {
 std::uint8_t Pad0[0x78];
 std::uint32_t Bounds[6];
};
static_assert(offsetof(SelectionBounds,Bounds)==0x78);
struct SelectionSlot { SelectionBounds** Object; std::uint64_t Unknown[2]; };
static_assert(sizeof(SelectionSlot)==24); static_assert(offsetof(SelectionSlot,Object)==0);
struct SelectionOwner {
 std::uint8_t Pad0[0x28];
 ModeReceiver* Mode;
 std::uint8_t Pad30[0x28];
 SelectionSlot* Entries;
 std::uint8_t Pad60[0x10];
 foundation::IdentityMap Map;
 std::uint8_t PadB0[0x40];
 std::uint32_t CommittedPosition[3];
 std::uint32_t CommittedBounds[6];
 float PreviousPosition[3];
 float Position[3];
 float CommittedScreen[2];
 float PreviousScreen[2];
 float Screen[2];
};
static_assert(offsetof(SelectionOwner,Mode)==0x28);
static_assert(offsetof(SelectionOwner,Entries)==0x58);
static_assert(offsetof(SelectionOwner,Map)==0x70);
static_assert(offsetof(SelectionOwner,CommittedPosition)==0xf0);
static_assert(offsetof(SelectionOwner,CommittedBounds)==0xfc);
static_assert(offsetof(SelectionOwner,PreviousPosition)==0x114);
static_assert(offsetof(SelectionOwner,Position)==0x120);
static_assert(offsetof(SelectionOwner,CommittedScreen)==0x12c);
static_assert(offsetof(SelectionOwner,PreviousScreen)==0x134);
static_assert(offsetof(SelectionOwner,Screen)==0x13c);

// GameModeClass slots 28 and 63. virtual_methods.tsv gives land implementations
// 14018ceb0 (EAX=1) / 1403b8020 and space 14018cec0 (EAX=2) / 1404d7780.
// Bounds takes RCX and RDX, writes six floats and returns RDX; neither target
// reads the scratch XMM1-XMM3 values at 1403c15e2. Base 14035e390 agrees.
std::uint32_t Mode_Kind(ModeReceiver* mode) { return reinterpret_cast<std::uint32_t(*)(void*)>(mode->Vtable[28])(mode); }
void Mode_Bounds(ModeReceiver* mode,float* bounds) { reinterpret_cast<float*(*)(void*,float*)>(mode->Vtable[63])(mode,bounds); }
}
namespace leaf {
void Update_Selection_Position_UT(void* self,const float* screen,std::uint8_t commit,void* object) {
 auto* s=static_cast<SelectionOwner*>(self);
 for(unsigned i=0;i<3;++i) s->PreviousPosition[i]=s->Position[i];
 s->PreviousScreen[0]=s->Screen[0]; s->PreviousScreen[1]=s->Screen[1]; bool valid=false;
 if(Mode_Kind(s->Mode)==1) {
 float hit[4]; valid=Screen_Terrain_Point_TA(s->Mode,_mm_cvttss_si32(_mm_load_ss(screen)),_mm_cvttss_si32(_mm_load_ss(screen+1)),hit)!=0;
 if(valid) { s->Position[0]=hit[0]; s->Position[2]=hit[2]; s->Position[1]=hit[1]; s->Screen[0]=screen[0]; s->Screen[1]=screen[1]; }
 } else if(Mode_Kind(s->Mode)==2) {
 float origin[4],direction[4]; auto* mode=s->Mode;
 Camera_Pixel_Ray_RY(mode->Camera,_mm_cvttss_si32(_mm_load_ss(screen)),_mm_cvttss_si32(_mm_load_ss(screen+1)),origin,direction);
 direction[2]=origin[2]+direction[2]*10000.0f; direction[1]=origin[1]+direction[1]*10000.0f; direction[0]=origin[0]+direction[0]*10000.0f;
 float y=((direction[1]-origin[1])/(direction[2]-origin[2]))*(0.0f-origin[2])+origin[1];
 float x=((direction[0]-origin[0])/(direction[2]-origin[2]))*(0.0f-origin[2])+origin[0];
 float bounds[6]; Mode_Bounds(mode,bounds);
 auto clamp=[](float v,float lower,float upper) { if(lower>v) return lower; return upper<v?upper:v; };
 if(clamp(x,bounds[0]-bounds[3],bounds[0]+bounds[3])==x&&clamp(y,bounds[1]-bounds[4],bounds[1]+bounds[4])==y) {
 s->Position[0]=x; s->Position[1]=y; s->Position[2]=0; s->Screen[0]=screen[0]; s->Screen[1]=screen[1]; valid=true;
 }
 }
 if(!commit||!valid) return;
 auto key=reinterpret_cast<std::uint64_t>(object); foundation::IdentityNode* node; foundation::find_identity(&s->Map,&node,&key);
 auto* bounds=static_cast<SelectionBounds*>(object);
 if(node!=s->Map.sentinel) { auto index=static_cast<std::int32_t>(node->value); bounds=*s->Entries[index].Object; }
 for(unsigned i=0;i<6;++i) s->CommittedBounds[i]=bounds->Bounds[i];
 std::memcpy(s->CommittedPosition,s->Position,12); s->CommittedScreen[0]=s->Screen[0]; s->CommittedScreen[1]=s->Screen[1];
}
REIMPL_REPLACE(0x1403c1400,leaf::Update_Selection_Position_UT);
}
