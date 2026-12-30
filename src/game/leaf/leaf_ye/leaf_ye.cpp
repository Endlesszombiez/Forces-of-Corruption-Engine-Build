#include "game/ui/story_summary.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include <cstdint>
namespace leaf {std::uint64_t Resolve_First_Entry_In_Id_Range_A(void*,std::int32_t,std::int32_t);std::uint64_t Resolve_First_Entry_In_Id_Range_B(void*,std::int32_t,std::int32_t);std::uint64_t Resolve_First_Entry_In_Id_Range_C(void*,std::int32_t,std::int32_t);}
#include "game/video/playback.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/chat_dialog.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/control_notification.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/config/production.hpp"
#include "game/production/construction_record.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/render_features.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/effect_instance.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
// Recovered leaf group YE. Original names unknown unless stated.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <intrin.h>

namespace {
using I32=std::int32_t;
using U32=std::uint32_t;
using U64=std::uint64_t;
using UP=std::uintptr_t;
// Event payload: id and owner used by the GUI event producers.
struct Event_YE { void** Vtable; std::uint8_t Pad08[0x48]; U32 Id; U32 Pad54; I32 Owner; std::uint8_t Pad5c[0x4c]; U32 Kind; };
static_assert(offsetof(Event_YE,Id)==0x50);
static_assert(offsetof(Event_YE,Owner)==0x58);
static_assert(offsetof(Event_YE,Kind)==0xa8);
// Spline editing object; point-vector member is passed intact to its helper.
struct Spline_YE { std::uint8_t Pad00[0x20]; std::uint8_t Points[0x18]; std::uint8_t Pad38[0xb4]; I32 Selected; std::uint8_t Padf0[0xc0]; float* Values; };
static_assert(offsetof(Spline_YE,Points)==0x20);
static_assert(offsetof(Spline_YE,Selected)==0xec);
static_assert(offsetof(Spline_YE,Values)==0x1b0);
// GameObjectClass fields used by the refresh routine (disassembly 14038ed10).
struct Refresh_Object_YE { void** Vtable; std::uint8_t Pad08[0x10]; std::uint8_t Membership[0x20]; std::uint8_t Pad38[0x240]; void** Children; std::uint8_t Pad280[8]; std::int8_t Count; std::uint8_t Pad289[0x17]; void* Link; std::uint8_t Pad2a8[0x121]; std::uint8_t Disabled; };
static_assert(offsetof(Refresh_Object_YE,Membership)==0x18);
static_assert(offsetof(Refresh_Object_YE,Children)==0x278);
static_assert(offsetof(Refresh_Object_YE,Count)==0x288);
static_assert(offsetof(Refresh_Object_YE,Link)==0x2a0);
static_assert(offsetof(Refresh_Object_YE,Disabled)==0x3c9);
struct Action_Data_YE { std::uint8_t Pad00[0x280]; game_stl::String Sound; };
static_assert(offsetof(Action_Data_YE,Sound)==0x280);
struct Action_Table_YE { std::uint8_t Pad00[0x28]; UP (*Invoke)(void*,UP,UP,UP); };
static_assert(offsetof(Action_Table_YE,Invoke)==0x28);
struct Action_YE { std::uint8_t Pad00[0x80]; Action_Data_YE* Data; std::uint8_t Pad88[0x10]; Action_Table_YE* Actions; };
static_assert(offsetof(Action_YE,Data)==0x80);
static_assert(offsetof(Action_YE,Actions)==0x98);
I32 Error_Sound_YE() { return leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0); }
}
namespace leaf {
void Move_Fleet_Event_YE(void* source,void* event) {
 auto* e=static_cast<Event_YE*>(event);
 if(e->Kind-0x74u<=2 || e->Kind==0x1f2) Move_Fleet_From_GUI_XL(engine::ui::Command_Bar_At<void,0x140b27f60>(),source,event);
}
REIMPL_REPLACE(0x140346a50,leaf::Move_Fleet_Event_YE);
extern "C" void* Owned_Named_Method_140346a50() noexcept {return reinterpret_cast<void*>(&leaf::Move_Fleet_Event_YE);}

bool Set_Selected_Spline_Value_YE(void* self,float value) {return engine::graphics::Set_Selected_Terrain_Track_Width(*static_cast<engine::graphics::Terrain_Spline*>(self),value);}
REIMPL_REPLACE(0x140156240,leaf::Set_Selected_Spline_Value_YE);

I32 Play_Editor_Sound_YE() {
 const auto index=*reimpl::at<I32>(0x140a11c8c);
 if(index<0)return 0;
 auto* event=foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),static_cast<U32>(index));
 if(!event)return 0;
 const auto owner=*reimpl::at<I32>(0x140a6219c);
 const auto saved=localization::Current_As<I32>();
 localization::Current_As<I32>()=owner;
 const auto result=Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,1.0f,0,0);
 localization::Current_As<I32>()=saved;
 return result;
}
REIMPL_REPLACE(0x1400e8e70,leaf::Play_Editor_Sound_YE);

void Sell_Object_Event_YE(void*,void* object) {
 if(!object)return;
 auto* e=static_cast<Event_YE*>(object);
 if(*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()==1) {
  auto* player=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),e->Owner);
  if(player==Current_Pointer(::players::Primary_Field<void>()))Error_Sound_YE();
  return;
 }
 auto* block=game_stl::Game_New(0x50);
 auto* event=block?reimpl::original<void*(*)(void*)>(0x140689810)(block):nullptr;
 tiny::Set_Dword_Field<0x48>(event,e->Id);
 Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x140524a80,leaf::Sell_Object_Event_YE);

void Garrison_Object_Event_YE(void*,void* object) {
 if(!object)return;
 auto* e=static_cast<Event_YE*>(object);
 bool valid=Is_Ring_Position_Unchanged_WD(object);
 if(valid) {
  // Signature from call site 1400453d9 / 1400453ed: rcx object, edx query; rax pointer.
  using Query=void*(*)(void*,U32);
  auto fn=reinterpret_cast<Query>(e->Vtable[2]);
  auto* component=fn(object,0x4f);
  if(!component)component=reinterpret_cast<Query>(e->Vtable[2])(object,0x56);
  if(component)valid=reimpl::original<bool(*)(void*)>(0x140444520)(component);
 }
 if(!valid){Error_Sound_YE();return;}
 auto* block=game_stl::Game_New(0x50);
 auto* event=block?reimpl::original<void*(*)(void*)>(0x140440ad0)(block):nullptr;
 Set_Dword_Pair_SA(event,e->Id,0x3fffff);
 Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x1400453b0,leaf::Garrison_Object_Event_YE);

UP Invoke_Action_YE(void* self,std::uintptr_t pass_rdx,UP pass_r8,UP pass_r9) {
 auto* s=static_cast<Action_YE*>(self);
 if(!s->Actions || !s->Actions->Invoke)return 0;
 if(static_cast<std::uint8_t>(pass_rdx)==1) {
  pass_rdx=reinterpret_cast<UP>(s->Data);
  if(s->Data && s->Data->Sound.Size) {
  const char* text=s->Data->Sound.c_str();
  if(text) {
   game_stl::String name; game_stl::Construct_Empty(&name);
   Assign_String_TA(&name,text,std::strlen(text));
   Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);
   const auto capacity=name.Capacity;
   game_stl::Tidy(&name);
   pass_rdx=capacity<16?capacity:0;pass_r8=pass_r9=0;
  }
 }
 }
 // Signature from tail call 140350ddb: rcx self; preserve incoming integer positions (rule 9).
 return s->Actions->Invoke(self,pass_rdx,pass_r8,pass_r9);
}
REIMPL_REPLACE(0x140350cc0,leaf::Invoke_Action_YE);

void Refresh_Object_Children_YE(void* self) {
 auto* s=static_cast<Refresh_Object_YE*>(self);
 if(s->Disabled)return;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode)return;
 // Signatures from call sites 14038ed41, 14038ed72, 14038ed90, 14038edb9.
 // Mode slot 30 bool; child slot 24 void; object slot 2 query; mode slot 70 pointer.
 auto mode_table=*static_cast<void***>(mode);
 if(!reinterpret_cast<bool(*)(void*)>(mode_table[30])(mode))return;
 for(I32 i=0;i<s->Count;++i) {
  auto* child=s->Children[static_cast<std::int8_t>(i)];
  reinterpret_cast<void(*)(void*)>((*static_cast<void***>(child))[24])(child);
 }
 auto* queried=reinterpret_cast<void*(*)(void*,U32)>(s->Vtable[2])(self,1);
 if(s->Link)Set_Flag_Pair(s->Link,1);
 if(queried) {
  auto* scene=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(mode))[70])(mode);
  if(!scene)return;
  auto* member=reimpl::original<void*(*)(void*)>(0x140508ec0)(scene);
  if(member)Detach_Intrusive_Membership_BP(member,s->Membership);
 }
 float position[3]{1.0f,1.0f,0.0f};
 Move_Object_And_Children_XN(self,position);
}
REIMPL_REPLACE(0x14038ed10,leaf::Refresh_Object_Children_YE);
} // namespace leaf

#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
namespace {
// VisiblePerceptualEvaluatorClass<TacticalGamePerceptualEvaluatorClass>.
// Both vtables verified by RTTI; callback record at +88 is a qword and dword.
struct Evaluator_YE { void* Vtable; std::uint8_t Pad08[0x10]; void* Secondary; std::uint8_t Pad20[0x68]; void* Callback; U32 Flags; U32 Padding; U64 Kind; void* Head; U64 Count; };
static_assert(offsetof(Evaluator_YE,Secondary)==0x18);
static_assert(offsetof(Evaluator_YE,Callback)==0x88);
static_assert(offsetof(Evaluator_YE,Flags)==0x90);
static_assert(offsetof(Evaluator_YE,Kind)==0x98);
static_assert(offsetof(Evaluator_YE,Head)==0xa0);
static_assert(offsetof(Evaluator_YE,Count)==0xa8);
static_assert(sizeof(Evaluator_YE)==0xb0);
struct Tree_Head_YE { void* Left; void* Parent; void* Right; std::uint16_t Flags; std::uint8_t Pad1a[0x66]; };
static_assert(offsetof(Tree_Head_YE,Left)==0);
static_assert(offsetof(Tree_Head_YE,Parent)==8);
static_assert(offsetof(Tree_Head_YE,Right)==0x10);
static_assert(offsetof(Tree_Head_YE,Flags)==0x18);
static_assert(sizeof(Tree_Head_YE)==0x80);
// Bink handle frame fields, and texture owner supplied to Copy_Bink_To_Texture.
struct Bink_YE { U32 Width; U32 Height; U32 Frames; U32 Frame; };
static_assert(offsetof(Bink_YE,Frames)==8);
static_assert(offsetof(Bink_YE,Frame)==0xc);
struct Texture_YE { std::uint8_t Pad00[0x10]; void* Texture; };
static_assert(offsetof(Texture_YE,Texture)==0x10);
// Camera transition object and its planet/model fields.
struct Planet_Type_YE { std::uint8_t Pad00[0x658]; float Radius; };
static_assert(offsetof(Planet_Type_YE,Radius)==0x658);
struct Planet_YE { std::uint8_t Pad00[0x78]; float Position[3]; std::uint8_t Pad84[0x214]; Planet_Type_YE* Type; void* Link; };
static_assert(offsetof(Planet_YE,Position)==0x78);
static_assert(offsetof(Planet_YE,Type)==0x298);
static_assert(offsetof(Planet_YE,Link)==0x2a0);
struct Zoom_YE { std::uint8_t Pad00[0x20]; void* Planet; float Position[3]; float Radius; U64 Progress; float Light; I32 State; std::uint8_t Pad48[0x10]; void* Callback; U32 Argument; };
static_assert(offsetof(Zoom_YE,Planet)==0x20);
static_assert(offsetof(Zoom_YE,Position)==0x28);
static_assert(offsetof(Zoom_YE,Radius)==0x34);
static_assert(offsetof(Zoom_YE,Progress)==0x38);
static_assert(offsetof(Zoom_YE,Light)==0x40);
static_assert(offsetof(Zoom_YE,State)==0x44);
static_assert(offsetof(Zoom_YE,Callback)==0x58);
static_assert(offsetof(Zoom_YE,Argument)==0x60);
struct Hierarchy_YE { std::uint8_t Pad00[0xc4]; I32 Animation; };
static_assert(offsetof(Hierarchy_YE,Animation)==0xc4);
struct Mode_YE { void** Vtable; std::uint8_t Pad08[0x28]; void* Tactical; std::uint8_t Pad38[0x68]; std::uint8_t Tutorial[0x10]; };
static_assert(offsetof(Mode_YE,Tactical)==0x30);
static_assert(offsetof(Mode_YE,Tutorial)==0xa0);
// Intrusive command list: sentinel is embedded at +8; next link is +8.
struct Command_Node_YE { void* Prev; Command_Node_YE* Next; void* Owner; void* Value; };
static_assert(offsetof(Command_Node_YE,Next)==8);
static_assert(offsetof(Command_Node_YE,Value)==0x18);
struct Command_List_YE { U64 Unknown; Command_Node_YE Head; };
static_assert(offsetof(Command_List_YE,Head)==8);
struct Command_YE { void** Vtable; std::uint8_t Pad08[0x10]; void* Owner; };
static_assert(offsetof(Command_YE,Owner)==0x18);
struct Command_Owner_YE { void** Vtable; std::uint8_t Pad08[0x28]; void* Queue; };
static_assert(offsetof(Command_Owner_YE,Queue)==0x30);
struct Damage_Type_YE { std::uint8_t Pad00[0xeb0]; float* Thresholds; I32 Count; std::uint8_t Padebc[0xc]; I32* Animations; std::uint8_t Paded0[8]; game_stl::String* Sounds; };
static_assert(offsetof(Damage_Type_YE,Thresholds)==0xeb0);
static_assert(offsetof(Damage_Type_YE,Count)==0xeb8);
static_assert(offsetof(Damage_Type_YE,Animations)==0xec8);
static_assert(offsetof(Damage_Type_YE,Sounds)==0xed8);
struct Damage_Object_YE { void** Vtable; std::uint8_t Pad08[0x54]; float Health; std::uint8_t Pad60[0x238]; Damage_Type_YE* Type; void* Link; std::uint8_t Pad2a8[0x58]; I32 Animation; std::uint8_t Pad304[0x44]; std::int8_t Mode; };
static_assert(offsetof(Damage_Object_YE,Health)==0x5c);
static_assert(offsetof(Damage_Object_YE,Type)==0x298);
static_assert(offsetof(Damage_Object_YE,Link)==0x2a0);
static_assert(offsetof(Damage_Object_YE,Animation)==0x300);
static_assert(offsetof(Damage_Object_YE,Mode)==0x348);
}
namespace leaf {
bool Register_Visible_Evaluators_YE(void* self) {
 Register_Game_Evaluators_XW(self);
 auto* first=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalGame,0x140737ee0,3);
 engine::ai::Publish_New_Child_Evaluator(self,*engine::ai::Perception_Token_Field<U32,0x140a43e10>(),first);
 auto* second=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalGame,0x140737f80,2);
 return engine::ai::Publish_New_Child_Evaluator(self,*engine::ai::Perception_Token_Field<U32,0x140a43e44>(),second);
}
REIMPL_REPLACE(0x140738010,leaf::Register_Visible_Evaluators_YE);

static void Update_Movie_Frame_Body_YE() {
 if(!engine::ui::Movie_UI_Scene<void*>()||!*engine::video::Field<Bink_YE*,0x140b30690>())return;
 // Imports verified: BinkWait, BinkDoFrame, BinkNextFrame, one handle argument each.
 if((*reimpl::at<I32(*)(void*)>(reimpl::Import::bink2w64_BinkWait))(*engine::video::Field<Bink_YE*,0x140b30690>()))return;
 (*reimpl::at<I32(*)(void*)>(reimpl::Import::bink2w64_BinkDoFrame))(*engine::video::Field<Bink_YE*,0x140b30690>());
 auto* b=*engine::video::Field<Bink_YE*,0x140b30690>();
 const auto previous=b->Frame;
 auto* texture=(*engine::video::Field<Texture_YE*,0x140b306e8>())->Texture;
 if(!Record_Bar_Frame_PT(texture,b,b->Width,b->Height))Copy_Bink_To_Texture_RV(b,texture);
 b=*engine::video::Field<Bink_YE*,0x140b30690>();
 if(!*engine::video::Field<std::uint8_t,0x140b30698>()&&b->Frame>=b->Frames){engine::video::Request_Stop();return;}
 (*reimpl::at<void(*)(void*)>(reimpl::Import::bink2w64_BinkNextFrame))(b);
 const auto frame=(*engine::video::Field<Bink_YE*,0x140b30690>())->Frame;
 if(*player_profile::Field<std::uint8_t>(&PlayerProfileClass::Subtitles))Update_Timed_Tactical_Text_WP(frame,static_cast<I32>(previous));
 if(*engine::config::Game_Constants_Field<std::uint8_t,0x11708>())Create_Frame_Number_Text_WT(static_cast<I32>(frame));
 if(!*engine::video::Field<void*,0x140b306d0>()||!*engine::video::Field<void*,0x140b30690>())return;
 auto* sound=reinterpret_cast<void*>(Resolve_First_Entry_In_Id_Range_B(*engine::video::Field<void*,0x140b306d0>(),static_cast<I32>(frame),static_cast<I32>(previous)));
 if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
 auto* playback=reinterpret_cast<void*>(Resolve_First_Entry_In_Id_Range_A(*engine::video::Field<void*,0x140b306d0>(),static_cast<I32>(frame),static_cast<I32>(previous)));
 if(playback)Queue_Playback_TX(audio::Music_Field<void,0x0>(),playback,0x11,0,0);
 auto* speech=reinterpret_cast<void*>(Resolve_First_Entry_In_Id_Range_C(*engine::video::Field<void*,0x140b306d0>(),static_cast<I32>(frame),static_cast<I32>(previous)));
 if(speech){Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),0);Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),speech);}
}
void Update_Movie_Frame_YE(void*){engine::video::Update(Update_Movie_Frame_Body_YE);}
REIMPL_REPLACE(0x14044dea0,leaf::Update_Movie_Frame_YE);

bool Start_Planet_Zoom_YE(void* self,void* planet,void* callback,U32 argument) {
 auto* s=static_cast<Zoom_YE*>(self);if(s->State)return false;
 auto* mode=*engine::modes::Manager_Field<Mode_YE*,0x38>();
 reimpl::original<void(*)(void*,void*)>(0x14032f320)(mode->Tutorial,planet);
 game_stl::String sound;game_stl::Construct_Empty(&sound);std::memcpy(sound.Buffer,"GUI_Zoom",9);sound.Size=8;
 Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);game_stl::Tidy(&sound);
 auto* p=static_cast<Planet_YE*>(planet);s->Planet=planet;std::memcpy(s->Position,p->Position,12);
 float radius=0.0f;
 if(p->Link&&reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(p->Link)))radius=p->Type->Radius*4.92f;
 s->Radius=radius;
 auto* hierarchy=static_cast<Hierarchy_YE*>(game::Get_Hierarchy_Model(p->Link));hierarchy->Animation=1;
 s->State=1;s->Progress=0;
 mode=*engine::modes::Manager_Field<Mode_YE*,0x38>();
 // Signature from call site 1403c4035: mode slot 32, rcx only, rax scene.
 auto* scene=reinterpret_cast<void*(*)(void*)>(mode->Vtable[32])(mode);
 s->Light=RtsScene_Get_Light_Intensity(scene,0,-1);s->Callback=callback;s->Argument=argument;return true;
}
REIMPL_REPLACE(0x1403c3ee0,leaf::Start_Planet_Zoom_YE);

bool Refund_Selected_Force_YE() {
 if(!*reimpl::at<I32>(0x140a11db8)){Error_Sound_YE();return false;}
 game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=31;name.Capacity=31;
 std::memcpy(name.Pointer,"IDC_SKIRMISH_BUY_FORCES_LISTBOX\000",32);
 auto index=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11d88),&name);game_stl::Tidy(&name);
 if(index!=-1) {
  auto* object=(*reimpl::at<void**>(0x140a11d98))[index];
  I32 matches=0;const auto count=*reimpl::at<I32>(0x140a11db8);auto* array=*reimpl::at<void**>(0x140a11db0);
  if(count>0){for(I32 i=0;i<count;++i)if(array[i]==object)++matches;
   if(matches>0){*reimpl::at<U32>(0x140a62218)+=Get_Type_Cost_VS(object,nullptr);Remove_First_Vector_Pointer_BV(reimpl::at<void>(0x140a11da8),&object);return true;}}
 }
 Error_Sound_YE();return false;
}
REIMPL_REPLACE(0x1400f0c30,leaf::Refund_Selected_Force_YE);

void Dispatch_Command_List_YE(void* context,void* list) {
 auto* l=static_cast<Command_List_YE*>(list);
 const auto queued=engine::graphics::Render_Features().Sort;
 auto* node=l->Head.Next;
 if(!queued) {
  while(node!=&l->Head){auto* value=node->Value;
   // Signature from 1401816aa: command slot 2, rcx command, rdx context.
   reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(value))[2])(value,context);node=node->Next;}
  return;
 }
 auto* pending=engine::graphics::Postprocess_Pending<void*>();
 for(;node!=&l->Head;node=node->Next) {
  auto* value=static_cast<Command_YE*>(node->Value);auto* owner=static_cast<Command_Owner_YE*>(value->Owner);
  // Signature from 1401816f8: owner slot 4, rcx only, rax RTTI identity.
  if(owner&&reinterpret_cast<void*(*)(void*)>(owner->Vtable[4])(owner)==engine::graphics::Effect_Instance_Type())Append_Object_Qword_TZ(owner->Queue,reinterpret_cast<U64>(value));
  else if(pending->Last!=pending->End)*pending->Last++=value;
  else {U64 pointer=reinterpret_cast<U64>(value);Insert_Qword_Vector_TB(pending,pending->Last,&pointer);}
 }
 Process_All_Sorted_Object_Keys_XV(context);
 for(U32 i=0;static_cast<U64>(i)<pending->size();++i){void* value=pending->First[i];
  // Signature from 14018178a: same command slot 2; destructor at 1401817a8.
  reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(value))[2])(value,context);
  value=pending->First[i];if(value)reinterpret_cast<void*(*)(void*,U32,void*)>((*static_cast<void***>(value))[0])(value,1,value);
 }
 if(pending->size())pending->Last=pending->First;
}
REIMPL_REPLACE(0x140181670,leaf::Dispatch_Command_List_YE);

void Update_Damage_Animation_YE(void* self) {
 auto* s=static_cast<Damage_Object_YE*>(self);auto* type=s->Type;const I32 count=type->Count;
 if(!count||!s->Link)return;
 auto* hierarchy=static_cast<Hierarchy_YE*>(game::Get_Hierarchy_Model(s->Link));if(!hierarchy)return;
 const auto maximum=Max_Object_Field_C4(hierarchy);if(maximum==-1)return;
 float fraction;
 if(s->Mode!=-1) {
  // Signature from call site 1403ac30e: object slot 2; rcx self, edx 0x16; r8 is vtable scratch.
  auto* component=reinterpret_cast<void*(*)(void*,U32)>(s->Vtable[2])(self,0x16);
  fraction=component?Mean_Aggregate_Value_CA(component):0.0f;
 }else{const auto health=Get_Modified_Speed_RJ(type,self);s->Health=s->Health<health?s->Health:health;fraction=s->Health/health;}
 I32 animation=0;for(I32 i=0;i<count;++i)if(type->Thresholds[i]>=fraction)animation=type->Animations[i];
 if(animation>=static_cast<I32>(static_cast<U32>(maximum)+1))return;
 if(animation!=s->Animation){s->Animation=animation;auto* name=type->Sounds+animation;
  game_stl::String null_name;game_stl::Construct_Empty(&null_name);std::memcpy(null_name.Buffer,"NULL",5);null_name.Size=4;
  auto found=reimpl::original<I32(*)(void*,void*,std::uint8_t,std::uint8_t)>(0x140200da0)(name,&null_name,1,1);game_stl::Tidy(&null_name);
  if(found==-1)Start_Named_Object_Sfx_XS(audio::Primary_Sound_Manager_Field<void,0x0>(),name,self,0.0f,0);
 }
 hierarchy->Animation=animation;
}
REIMPL_REPLACE(0x1403ac290,leaf::Update_Damage_Animation_YE);
} // namespace leaf

#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/core/debug.hpp"
namespace {
// Faction SFX fields referenced by the tactical routines.
struct Faction_YE { std::uint8_t Pad00[0x21f0]; void* Cancel; std::uint8_t Pad21f8[8]; void* Retreat; std::uint8_t Pad2208[8]; void* Retreat3; std::uint8_t Pad2218[8]; void* Retreat4; std::uint8_t Pad2228[8]; void* Retreat6; std::uint8_t Pad2238[0x28]; void* Drag; std::uint8_t Pad2268[0x230]; void* Advantage; };
static_assert(offsetof(Faction_YE,Cancel)==0x21f0);
static_assert(offsetof(Faction_YE,Retreat)==0x2200);
static_assert(offsetof(Faction_YE,Retreat3)==0x2210);
static_assert(offsetof(Faction_YE,Retreat4)==0x2220);
static_assert(offsetof(Faction_YE,Retreat6)==0x2230);
static_assert(offsetof(Faction_YE,Drag)==0x2260);
static_assert(offsetof(Faction_YE,Advantage)==0x2498);
struct Player_YE { std::uint8_t Pad00[0x62]; std::uint8_t AI; std::uint8_t Pad63[5]; Faction_YE* Faction; float Credits; std::uint8_t Pad74[0x254]; void** Reinforcements; I32 Reinforcement_Count; };
static_assert(offsetof(Player_YE,AI)==0x62);
static_assert(offsetof(Player_YE,Faction)==0x68);
static_assert(offsetof(Player_YE,Credits)==0x70);
static_assert(offsetof(Player_YE,Reinforcements)==0x2c8);
static_assert(offsetof(Player_YE,Reinforcement_Count)==0x2d0);
struct Cancellation_Type_YE { std::uint8_t Pad00[0x1260]; void* Sound; };
static_assert(offsetof(Cancellation_Type_YE,Sound)==0x1260);
struct Light_YE { std::uint8_t Pad00[8]; I32 State; };
static_assert(offsetof(Light_YE,State)==8);
struct Tactical_Object_YE { std::uint8_t Pad00[0x54]; I32 ID; std::uint8_t Pad58[0x150]; Light_YE* Light; std::uint8_t Pad1b0[0xe8]; Cancellation_Type_YE* Type; std::uint8_t Pad2a0[0xa8]; std::int8_t Mode; };
static_assert(offsetof(Tactical_Object_YE,ID)==0x54);
static_assert(offsetof(Tactical_Object_YE,Light)==0x1a8);
static_assert(offsetof(Tactical_Object_YE,Type)==0x298);
static_assert(offsetof(Tactical_Object_YE,Mode)==0x348);
struct Tactical_List_YE { void** Vtable; std::uint8_t Pad08[0x10]; I32 State; I32 Owner; U32 Unknown20; I32 Count24; std::uint8_t Pad28[8]; std::uint8_t Storage[8]; Tactical_Object_YE** Objects; I32 Count; std::uint8_t Pad44[0x3a]; std::uint8_t Disabled; };
static_assert(offsetof(Tactical_List_YE,State)==0x18);
static_assert(offsetof(Tactical_List_YE,Owner)==0x1c);
static_assert(offsetof(Tactical_List_YE,Count24)==0x24);
static_assert(offsetof(Tactical_List_YE,Storage)==0x30);
static_assert(offsetof(Tactical_List_YE,Objects)==0x38);
static_assert(offsetof(Tactical_List_YE,Count)==0x40);
static_assert(offsetof(Tactical_List_YE,Disabled)==0x7e);
struct Advantage_YE { void** Vtable; U32 Unknown08; U32 Kind; std::uint8_t Pad10[8]; void* Objects; std::uint8_t Pad20[0x2ad]; std::uint8_t Warned4; std::uint8_t Warned8; std::uint8_t Enabled; };
static_assert(offsetof(Advantage_YE,Kind)==0xc);
static_assert(offsetof(Advantage_YE,Objects)==0x18);
static_assert(offsetof(Advantage_YE,Warned4)==0x2cd);
static_assert(offsetof(Advantage_YE,Warned8)==0x2ce);
static_assert(offsetof(Advantage_YE,Enabled)==0x2cf);
struct Match_YE { I32 Unknown; I32 Player4; I32 Player8; };
static_assert(offsetof(Match_YE,Player4)==4);
static_assert(offsetof(Match_YE,Player8)==8);
void* Player_By_Id_YE(I32 id) {return ::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),id);}
}
namespace leaf {
void Cancel_Tactical_List_YE(void* self,I32 owner,std::uint8_t cancel) {
 auto* s=static_cast<Tactical_List_YE*>(self);
 if(owner==-1||s->Disabled==1||s->Owner!=owner)return;
 if(cancel==1){if(s->State!=1)return;const auto id=s->Owner;
  if(Current_Pointer_Field_4C(::players::Primary_Field<void>())==id){void* sound=nullptr;
   if(s->Count>0&&s->Objects[0]&&s->Objects[0]->Type->Sound)sound=s->Objects[0]->Type->Sound;
   if(sound){Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);Player_By_Id_YE(s->Owner);}
   else{auto* p=static_cast<Player_YE*>(Player_By_Id_YE(id));sound=p->Faction->Cancel;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);}
  }
 }else if(s->State==3)return;
 Set_Object_List_Counters_PT(self,1);
 // Signature from 14053503f: tactical list slot 10, rcx only, return ignored.
 reinterpret_cast<void(*)(void*)>(s->Vtable[10])(self);
 for(I32 i=0;i<s->Count;++i){auto* o=s->Objects[i];if(o&&o->Mode==-1&&o->ID!=0x3fffff&&o->Light&&o->Light->State==5)gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(o),0);}
 s->Owner=-1;tiny::Set_Dword_Field<0x18>(self,0);s->Count24=0;foundation::free_dynamic_vector_storage(s->Storage);
}
REIMPL_REPLACE(0x140534f40,leaf::Cancel_Tactical_List_YE);

void Check_Tactical_Advantage_YE(void* self,I32 frame) {
 auto* s=static_cast<Advantage_YE*>(self);if(!s->Objects)return;
 // Signature from 14036493d: rcx self, edx frame still incoming, al boolean.
 if(!reinterpret_cast<bool(*)(void*,I32)>(s->Vtable[30])(self,frame)||!s->Enabled||frame%15)return;
 if(((s->Kind-1)&0xfffffffcu)||s->Kind==3)return;
 float factor=*engine::config::Game_Constants_Field<float,0x15ac>();if(0.0f>=factor)return;
 float start=static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())* *engine::config::Game_Constants_Field<float,0x15a8>();
 if(start>static_cast<float>(frame)||(s->Warned4&&s->Warned8))return;
 auto* match=static_cast<Match_YE*>(Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>()));if(!match)return;
 // Signature from 140364a12: rcx self; rdx holds vtable scratch, eax kind.
 bool filter=reinterpret_cast<U32(*)(void*)>(s->Vtable[28])(self)==2;
 float a=Sum_Eligible_Object_Ratings_MV(s->Objects,match->Player8,filter,1);
 float b=Sum_Eligible_Object_Ratings_MV(s->Objects,match->Player4,filter,1);
 // minss/maxss choose their second operand for unordered comparisons.
 float low=(b<a?b:a)*factor;float high=b>a?b:a;
 if(low>=high)return;
 I32 id;
 if(high==b){if(s->Warned4)return;s->Warned4=1;Notify_Item_If_Ready_Entry(self,match->Player4);id=match->Player4;}
 else{if(s->Warned8)return;s->Warned8=1;Notify_Item_If_Ready_Entry(self,match->Player8);id=match->Player8;}
 auto* p=static_cast<Player_YE*>(Player_By_Id_YE(id));if(!p||p!=Current_Pointer(::players::Primary_Field<void>())||!p->Faction)return;
 Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),p->Faction->Advantage,0.0f,0,0);
}
REIMPL_REPLACE(0x140364920,leaf::Check_Tactical_Advantage_YE);
} // namespace leaf

#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
namespace {
struct Production_Type_YE { std::uint8_t Pad00[0xf8]; game_stl::String Name; std::uint8_t Pad118[0x918]; I32 Category; std::uint8_t Pada34[0xa1c]; void* Fallback; std::uint8_t Pad1458[0x38]; void* Sound; std::uint8_t Pad1498[0xd8]; void* Speech; };
static_assert(offsetof(Production_Type_YE,Name)==0xf8);
static_assert(offsetof(Production_Type_YE,Category)==0xa30);
static_assert(offsetof(Production_Type_YE,Fallback)==0x1450);
static_assert(offsetof(Production_Type_YE,Sound)==0x1490);
static_assert(offsetof(Production_Type_YE,Speech)==0x1570);
struct Production_Modifier_YE { std::uint8_t Pad00[0x140]; std::uint8_t Modifiers[0x18]; };
static_assert(offsetof(Production_Modifier_YE,Modifiers)==0x140);
struct Production_Component_YE { std::uint8_t Pad00[0x138]; Production_Modifier_YE* Modifiers; };
static_assert(offsetof(Production_Component_YE,Modifiers)==0x138);
struct Producer_YE { std::uint8_t Pad00[0x50]; U32 Id; std::uint8_t Pad54[0x9c]; Production_Component_YE* Component; std::uint8_t Padf8[0x1a0]; Production_Type_YE* Type; std::uint8_t Pad2a0[0x18]; void* Manager; };
static_assert(offsetof(Producer_YE,Id)==0x50);
static_assert(offsetof(Producer_YE,Component)==0xf0);
static_assert(offsetof(Producer_YE,Type)==0x298);
static_assert(offsetof(Producer_YE,Manager)==0x2b8);
struct Production_Manager_YE { game_stl::Vector<U64> Queues[2]; I32 Owner; };
static_assert(offsetof(Production_Manager_YE,Queues)==0);
static_assert(offsetof(Production_Manager_YE,Owner)==0x30);
// ObjectUnderConstructionClass, vtable 140868d18; unaligned clock is two dwords.
struct Construction_YE { void** Vtable; void* Type; float Time; U32 Clock[2]; float Remaining; I32 Owner; U32 Argument; float Cost; U32 Producer_Id; void* Next; };
static_assert(offsetof(Construction_YE,Type)==8);
static_assert(offsetof(Construction_YE,Time)==0x10);
static_assert(offsetof(Construction_YE,Clock)==0x14);
static_assert(offsetof(Construction_YE,Remaining)==0x1c);
static_assert(offsetof(Construction_YE,Owner)==0x20);
static_assert(offsetof(Construction_YE,Argument)==0x24);
static_assert(offsetof(Construction_YE,Cost)==0x28);
static_assert(offsetof(Construction_YE,Producer_Id)==0x2c);
static_assert(offsetof(Construction_YE,Next)==0x30);
struct Retreat_GUI_YE { std::uint8_t Pad00[0x20b0]; std::uint8_t Enabled; std::uint8_t Pad20b1[0x7ef]; void (*Callback)(); };
static_assert(offsetof(Retreat_GUI_YE,Enabled)==0x20b0);
static_assert(offsetof(Retreat_GUI_YE,Callback)==0x28a0);
struct Retreat_Control_YE { void** Vtable; std::uint8_t Pad08[0xa4]; U32 Fieldac; std::uint8_t Padb0[4]; U32 Fieldb4; std::uint8_t Padb8[8]; std::uint8_t Flags; };
static_assert(offsetof(Retreat_Control_YE,Fieldac)==0xac);
static_assert(offsetof(Retreat_Control_YE,Fieldb4)==0xb4);
static_assert(offsetof(Retreat_Control_YE,Flags)==0xc0);
struct Retreat_Successor_YE { std::uint8_t Pad00[0x18]; void* Objects; };
static_assert(offsetof(Retreat_Successor_YE,Objects)==0x18);
}
namespace leaf {
bool Produce_Tactical_Object_YE(void* self,void* type,void* producer,U32 argument) {
 auto* s=static_cast<Production_Manager_YE*>(self);auto* t=static_cast<Production_Type_YE*>(type);auto* o=static_cast<Producer_YE*>(producer);
 if(!Can_Build_Type_VX(self,type,producer,0)){Debug_Printf("Tactical build attempt failed - Unable to produce type %s at location %s.",t?t->Name.c_str():"<none>",o&&o->Type?o->Type->Name.c_str():"<none>");return false;}
 const auto category=t->Category;auto* player=static_cast<Player_YE*>(Player_By_Id_YE(s->Owner));if(!player)return false;
 if(player->AI&&static_cast<I32>(s->Queues[category-2].Last-s->Queues[category-2].First)>=engine::config::Current_Production_Configuration().Queue_Limit){Debug_Printf("Tactical build attempt failed - No space in queue to produce type %s at location %s.",t->Name.c_str(),o&&o->Type?o->Type->Name.c_str():"<none>");return false;}
 float time=Modified_Build_Cost_PL(self,type);float cost=Modified_Object_Cost_QL(self,type);U32 id=o?o->Id:0x3fffff;
 if(o&&o->Component&&o->Component->Modifiers){void* compare=engine::modifiers::Float_Greater_Table();void* combine=engine::modifiers::Float_Plus_Table();time*=Reduce_Float_Modifiers_OV(o->Component->Modifiers->Modifiers,&combine,&compare)+1.0f;}
 if(!static_cast<std::uint8_t>(Flag62_Zero_Or_Global_Byte(player))){if(cost>player->Credits)return false;Debug_Printf("Producing type %s, code = %f, time = %f\012",t->Name.c_str(),static_cast<double>(cost),static_cast<double>(time));Player_Add_Credits_NF(player,-cost,0);}
 auto* r=static_cast<Construction_YE*>(game_stl::Game_New(0x38));if(r){engine::production::Install_Construction_Table(r);r->Clock[0]=r->Clock[1]=0;r->Time=time;r->Cost=cost;r->Type=type;r->Owner=s->Owner;r->Argument=argument;r->Producer_Id=id;r->Next=nullptr;Set_Registry_Value_And_Scaled(r->Clock,time);r->Remaining=time;}
 auto& q=s->Queues[category-2];U64 value=reinterpret_cast<U64>(r);if(q.Last==q.End)Insert_Qword_Vector_TB(&q,q.Last,&value);else *q.Last++=value;
 if(s->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())){if(t->Speech){Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),t->Speech);return true;}void* sound=t->Sound?t->Sound:t->Fallback;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);}
 return true;
}
REIMPL_REPLACE(0x140496a20,leaf::Produce_Tactical_Object_YE);
void Retreat_Clicked_YE(void* self){
 auto* s=static_cast<Retreat_GUI_YE*>(self);if(!s->Enabled){Error_Sound_YE();return;}
 auto mode=[](){return *engine::modes::Manager_Field<Mode_YE*,0x38>();};
 // Signature from call sites 14030d765 and 14030d904: rcx mode, eax kind.
 auto kind=[](Mode_YE* m){return reinterpret_cast<I32(*)(void*)>(m->Vtable[28])(m);};
 if(!mode()||kind(mode())!=1)return;auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());auto* tactical=static_cast<Tactical_List_YE*>(mode()->Tactical);if(!tactical)return;
 auto* control=reinterpret_cast<Retreat_Control_YE*>(leaf_c::Global_Table72_Value(0xe8));
 if((+[](void* receiver) -> std::uint8_t { return static_cast<std::uint8_t>(::collision::Session_Has_Owner(receiver)); })(tactical)==1){if(tactical->Owner==owner){reimpl::original<void(*)(void*,I32)>(0x1403408b0)(tactical,owner);control->Flags&=0xef;control->Fieldb4=control->Fieldac=0;}return;}
 auto* next=static_cast<Retreat_Successor_YE*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),mode()));void* object=nullptr;
 if(next){auto* key=static_cast<I32*>(Get_Head_If_Count_Entry(next->Objects));if(key)object=reimpl::original<void*(*)(void*,void*,I32)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),mode(),*key);}
 std::uint8_t pending=0;if(mode()&&*engine::tutorial::Field<std::uint8_t>(0x72)&&object){void* manager=static_cast<Producer_YE*>(object)->Manager;
  if(reimpl::original<bool(*)(void*,void*)>(0x1402b0470)(manager,object)){pending=static_cast<std::uint8_t>(Has_Pending_Contained_Object_OH(manager));pending|=static_cast<std::uint8_t>(Has_Object_Theater_Entry_CM(engine::tutorial::Field<void>(0x0),object,0));}
  else if(reimpl::original<bool(*)(void*,void*)>(0x1402b0310)(manager,object))pending=Has_Object_Theater_Entry_CM(engine::tutorial::Field<void>(0x0),object,1);
 }
 if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())&&!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())&&!reimpl::original<bool(*)(void*,void*)>(0x1404472a0)(engine::tutorial::Field<void>(0x0),object)&&!pending){
  // Signature from call site 14030d8ea: no defined argument registers after preceding call.
  if(s->Callback)s->Callback();return;
 }
 if(!mode()||kind(mode())!=1)return;owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());Post_Generic_Story_Trigger_UR(mode()->Tutorial,"retreat_clicked");if(!mode()->Tactical)return;
 auto result=Request_Retreat_TE(mode()->Tactical,owner,1);if(result){auto* p=static_cast<Player_YE*>(Current_Pointer(::players::Primary_Field<void>()));void* sound=p->Faction->Retreat;
 if(result==3||result==4||result==6){p=static_cast<Player_YE*>(Current_Pointer(::players::Primary_Field<void>()));sound=result==3?p->Faction->Retreat3:result==4?p->Faction->Retreat4:p->Faction->Retreat6;}
 if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);}
 // Signature from call site 14030da0b: rcx control, edx 0, r8b 1, xmm3 .5, stack dword 3.
 reinterpret_cast<void(*)(void*,U32,std::uint8_t,float,U32)>(control->Vtable[36])(control,0,1,0.5f,3);
}
REIMPL_REPLACE(0x14030d710,leaf::Retreat_Clicked_YE);
} // namespace leaf

#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
namespace {
struct Drag_GUI_YE { std::uint8_t Pad00[0x2160]; void* Dragging; std::uint8_t Pad2168[0x6e0]; UP (*Start)(UP,UP,UP,UP); std::uint8_t Pad2850[8]; void (*Reset)(U32,void*,UP,UP); };
static_assert(offsetof(Drag_GUI_YE,Dragging)==0x2160);
static_assert(offsetof(Drag_GUI_YE,Start)==0x2848);
static_assert(offsetof(Drag_GUI_YE,Reset)==0x2858);
struct Drag_Type_YE { std::uint8_t Pad00[0xf8]; game_stl::String Name; std::uint8_t Pad118[4]; U32 Id; };
static_assert(offsetof(Drag_Type_YE,Name)==0xf8);
static_assert(offsetof(Drag_Type_YE,Id)==0x11c);
struct Persistent_Map_YE { std::uint8_t Pad00[0x40]; std::uint8_t Map[0x10]; };
static_assert(offsetof(Persistent_Map_YE,Map)==0x40);
struct Persistent_Entry_YE { std::uint8_t Pad00[0x20]; I32* Ids; I32 Count; };
static_assert(offsetof(Persistent_Entry_YE,Ids)==0x20);
static_assert(offsetof(Persistent_Entry_YE,Count)==0x28);
struct Inspection_Record_YE { std::uint8_t Bytes[0x1a8]; };
static_assert(sizeof(Inspection_Record_YE)==0x1a8);
void Destroy_Inspection_Range_YE(Inspection_Record_YE* first,Inspection_Record_YE* last){for(;first!=last;++first)leaf::Destroy_Inspection_Record_OK(first);}
}
namespace leaf {
UP Drag_Reinforcement_YE(void* self,void* object,UP pass_r8,UP pass_r9){
 auto* s=static_cast<Drag_GUI_YE*>(self);if(s->Dragging)return 0;
 // Signature from call site 1402ea5ff: ecx zero; rdx/r8/r9 are untouched incoming parameters.
 if(s->Reset)s->Reset(0,object,pass_r8,pass_r9);
 auto* type=reinterpret_cast<Drag_Type_YE*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(object),0));if(!type)return 0;
 if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1){auto* p=static_cast<Player_YE*>(Current_Pointer(::players::Primary_Field<void>()));auto count=p->Reinforcement_Count;if(count<=0)return 0;
 for(I32 i=0;i<count;++i)if(p->Reinforcements[i]==type){void* sound=p->Faction->Drag;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
 // Signature from tail 1402ea6cd: ecx type id. Without SFX rdx=0 and r8=faction; r9 is volatile after Current_Pointer. Rule 9 retains all slots.
 if(s->Start)return s->Start(type->Id,0,sound?0:reinterpret_cast<UP>(p->Faction),0);return 0;}return 0;
 }
 auto* next=static_cast<Persistent_Map_YE*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>()));I32 owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());std::uint8_t result[16];
 auto* entry=*static_cast<Persistent_Entry_YE**>(Insert_Persistent_Units_QP(next->Map,result,&owner));
 for(I32 i=0;i<entry->Count;++i){if(entry->Ids[i]==0x3fffff)continue;auto* o=reimpl::original<Producer_YE*(*)(void*,void*,I32)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>(),entry->Ids[i]);if(!o||GameObject_Get_Effective_Type_OV(o)!=type)continue;
 auto* p=static_cast<Player_YE*>(Current_Pointer(::players::Primary_Field<void>()));if(p->Faction->Drag)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),p->Faction->Drag,0.0f,0,0);
 if(s->Start){Debug_Printf("Initiating drag of reinforcement item %s, id %d\012",type->Name.c_str(),o->Id);
 // Signature from call site 1402ea7db: ecx index; remaining slots volatile after Debug_Printf.
 s->Start(static_cast<U32>(i),0,0,0);return 0;}}
 return 0;
}
REIMPL_REPLACE(0x1402ea5d0,leaf::Drag_Reinforcement_YE);
void* Insert_Inspection_Record_YE(void* self,void* position,const void* source){
 auto* v=static_cast<game_stl::Vector<Inspection_Record_YE>*>(self);auto* pos=static_cast<Inspection_Record_YE*>(position);constexpr U64 maximum=0x9a90e7d95bc609;
 U64 index=static_cast<U64>(pos-v->First),size=v->size();if(size==maximum)Throw_Container_Length_RX();U64 capacity=v->capacity();capacity=capacity>maximum-capacity/2?maximum:((size+1>capacity+capacity/2)?size+1:capacity+capacity/2);
 auto* buffer=static_cast<Inspection_Record_YE*>(game_stl::Allocate_Bytes(capacity*sizeof(Inspection_Record_YE)));auto* inserted=buffer+index;auto* cleanup_begin=inserted+1;
 // Outer allocation/inserted-range cleanup: unwind funclet 1407e2b00.
 try {Copy_Effect_Description_XU(inserted,source);cleanup_begin=inserted;
  auto* current=buffer;
  if(pos==v->Last){
   try{for(auto* old=v->First;old!=v->Last;++old){Copy_Effect_Description_XU(current,old);++current;}}
   catch(...){Destroy_Inspection_Range_YE(buffer,current);throw;}
  }else{
   try{for(auto* old=v->First;old!=pos;++old){Move_Inspection_Record_OK(current,old);++current;}}
   catch(...){Destroy_Inspection_Range_YE(buffer,current);throw;}
   cleanup_begin=buffer;current=inserted+1;
   try{for(auto* old=pos;old!=v->Last;++old){Move_Inspection_Record_OK(current,old);++current;}}
   catch(...){Destroy_Inspection_Range_YE(inserted+1,current);throw;}
  }
 }catch(...){Destroy_Inspection_Range_YE(cleanup_begin,inserted+1);game_stl::Deallocate_Bytes(buffer,capacity*sizeof(Inspection_Record_YE));throw;}
 if(v->First){Destroy_Inspection_Range_YE(v->First,v->Last);game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(Inspection_Record_YE));}
 v->First=buffer;v->Last=buffer+size+1;v->End=buffer+capacity;return inserted;
}
REIMPL_REPLACE(0x14010c540,leaf::Insert_Inspection_Record_YE);
} // namespace leaf

#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
namespace {
struct Int_Vector_YE { void** Vtable; I32* Data; I32 Count; U32 Capacity; };
static_assert(offsetof(Int_Vector_YE,Data)==8);
static_assert(offsetof(Int_Vector_YE,Count)==0x10);
static_assert(offsetof(Int_Vector_YE,Capacity)==0x14);
struct Conflict_YE { U32 Planet; I32 Owner; I32 Enemy; U32 Pad0c; Int_Vector_YE Units; U32 Unknown; U32 Pad2c; game_stl::String Name; std::uint8_t Flag; std::uint8_t Pad51[7]; };
static_assert(offsetof(Conflict_YE,Planet)==0);
static_assert(offsetof(Conflict_YE,Owner)==4);
static_assert(offsetof(Conflict_YE,Enemy)==8);
static_assert(offsetof(Conflict_YE,Units)==0x10);
static_assert(offsetof(Conflict_YE,Unknown)==0x28);
static_assert(offsetof(Conflict_YE,Name)==0x30);
static_assert(offsetof(Conflict_YE,Flag)==0x50);
static_assert(sizeof(Conflict_YE)==0x58);
struct Conflict_Vector_YE { void** Vtable; Conflict_YE* Data; I32 Count; U32 Capacity; };
static_assert(offsetof(Conflict_Vector_YE,Data)==8);
static_assert(offsetof(Conflict_Vector_YE,Count)==0x10);
static_assert(offsetof(Conflict_Vector_YE,Capacity)==0x14);
struct Conflict_Manager_YE { std::uint8_t Pad00[0x468]; Conflict_Vector_YE Conflicts; };
static_assert(offsetof(Conflict_Manager_YE,Conflicts)==0x468);
struct Planet_Contents_YE { std::uint8_t Pad00[0xc8]; Event_YE** Objects; I32 Count; std::uint8_t Padd4[0x68]; I32 Owner; std::uint8_t Pad140[8]; I32 Present; };
static_assert(offsetof(Planet_Contents_YE,Objects)==0xc8);
static_assert(offsetof(Planet_Contents_YE,Count)==0xd0);
static_assert(offsetof(Planet_Contents_YE,Owner)==0x13c);
static_assert(offsetof(Planet_Contents_YE,Present)==0x148);
struct Conflict_Planet_YE { std::uint8_t Pad00[0x50]; U32 Id; std::uint8_t Pad54[0x64]; Planet_Contents_YE* Contents; std::uint8_t Padc0[0x1d8]; Production_Type_YE* Type; };
static_assert(offsetof(Conflict_Planet_YE,Id)==0x50);
static_assert(offsetof(Conflict_Planet_YE,Contents)==0xb8);
static_assert(offsetof(Conflict_Planet_YE,Type)==0x298);
struct Conflict_Faction_YE { std::uint8_t Pad00[0x650]; void* Sound; };
static_assert(offsetof(Conflict_Faction_YE,Sound)==0x650);
void Empty_Wide_YE(game_stl::WString* s){s->Buffer[0]=0;s->Size=0;s->Capacity=7;}
void Small_Name_YE(game_stl::String* s,const char* bytes,U64 length){std::memcpy(s->Buffer,bytes,static_cast<std::size_t>(length+1));s->Buffer[length]=0;s->Size=length;s->Capacity=15;}
void Heap_Name_YE(game_stl::String* s,const char* bytes,U64 length,U64 capacity=31){s->Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));s->Size=length;s->Capacity=capacity;std::memcpy(s->Pointer,bytes,static_cast<std::size_t>(length+1));}
struct GUI_Row_YE { game_stl::WString Text; U32 Color[4]; U32 Secondary_Color[4]; U32 Value; U32 Pad44; void* Owned; };
static_assert(offsetof(GUI_Row_YE,Text)==0);
static_assert(offsetof(GUI_Row_YE,Color)==0x20);
static_assert(offsetof(GUI_Row_YE,Secondary_Color)==0x30);
static_assert(offsetof(GUI_Row_YE,Value)==0x40);
static_assert(offsetof(GUI_Row_YE,Owned)==0x48);
static_assert(sizeof(GUI_Row_YE)==0x50);
void Construct_Row_YE(GUI_Row_YE* r){engine::ui::Construct_Listbox_Column(r);}
void Destroy_Row_YE(GUI_Row_YE* r){engine::ui::Destroy_Listbox_Column(r);}
void Append_Row_YE(game_stl::Vector<GUI_Row_YE>* v,const GUI_Row_YE* r){if(v->Last==v->End)leaf::Insert_Record80_SU(v,v->Last,r);else{engine::ui::Copy_Listbox_Column(v->Last,r);++v->Last;}}
void Tidy_Rows_YE(game_stl::Vector<GUI_Row_YE>* v){if(v->First){for(auto* r=v->First;r!=v->Last;++r)Destroy_Row_YE(r);game_stl::Free_Storage(v);}}
void* GUI_YE(){return engine::ui::Primary_GUI_Field<void,0>();}
const std::string* Std_Name_YE(const game_stl::String* s){return reinterpret_cast<const std::string*>(s);}
void Set_Rows_YE(I32 dialog,const game_stl::String* name,void* rows,I32 index,std::uint8_t select){engine::ui::Add_Named_Listbox_Row(GUI_YE(),dialog,name,rows,index,0,0,select,0);}
}
namespace leaf {
void Initiate_Space_Conflict_YE(void* self,void* planet,I32 owner,I32 enemy,const char* name,std::uint8_t prepend){
 if(!planet)return;auto* p=static_cast<Conflict_Planet_YE*>(planet);Debug_Printf("GameObjectManagerClass::Initiate_Space_Conflict -- Planet %s\012",p->Type->Name.c_str());
 Conflict_YE local;local.Planet=p->Id;local.Owner=owner;local.Enemy=-1;engine::modes::Install_Vector_Table(&local.Units,engine::modes::Vector_Kind::Indices);local.Units.Data=nullptr;local.Units.Count=0;local.Units.Capacity=0x80000000;local.Unknown=0x3fffff;game_stl::Construct_Empty(&local.Name);local.Flag=0;
 if(name)Assign_String_TA(&local.Name,name,std::strlen(name));
 bool accept=true;
 if(p->Contents&&enemy==-1){bool found=false;for(I32 i=0;i<p->Contents->Count;++i){auto* o=p->Contents->Objects[i];if(o&&static_cast<std::uint8_t>(Get_Object_Gate(o))!=1&&o->Owner!=owner){enemy=o->Owner;found=true;break;}}if(!found)enemy=-1;}
 if(enemy==-1){auto* c=p->Contents;if(!c->Present||c->Owner==owner||c->Owner==-1)accept=false;else enemy=c->Owner;}
 if(accept){local.Enemy=enemy;auto& q=static_cast<Conflict_Manager_YE*>(self)->Conflicts;
 if(prepend)Prepend_Record88_QJ(&q,&local);else{I32 cap=static_cast<I32>(q.Capacity<<1)>>1;if(q.Count>=cap){I32 growth=cap/10;if(growth<10)growth=10;Resize_Selection_Records_PQ(&q,growth+cap,0,1);}auto* r=&q.Data[q.Count++];r->Planet=local.Planet;r->Owner=local.Owner;r->Enemy=enemy;
 if(&r->Units!=&local.Units){foundation::free_dynamic_vector_storage(&r->Units);r->Units.Capacity=local.Units.Capacity;I32 count=static_cast<I32>(local.Units.Capacity<<1)>>1;if(count){foundation::set_dword_vector_capacity(&r->Units,static_cast<U32>(count),0,1);for(I32 i=0;i<local.Units.Count;++i)r->Units.Data[i]=local.Units.Data[i];r->Units.Count=local.Units.Count;}}
 r->Unknown=local.Unknown;if(&r->Name!=&local.Name)Assign_String_TA(&r->Name,local.Name.c_str(),local.Name.Size);r->Flag=local.Flag;}
 if(Current_Pointer_Field_4C(::players::Primary_Field<void>())==owner&&*engine::modes::Manager_Field<I32,0x1f4>()==owner){void* sound=reimpl::original<void*(*)(void*,I32)>(0x140371450)(p->Type,*engine::modes::Manager_Field<I32,0x1f8>());if(sound){audio::Reset_Speech_Conversation();audio::Cancel_SFX_Conversation(audio::SFX_Conversation_Field<void,0x10>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),0);Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),sound);}else{auto* player=static_cast<Player_YE*>(Current_Pointer(::players::Primary_Field<void>()));sound=reinterpret_cast<Conflict_Faction_YE*>(player->Faction)->Sound;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);}}
 }
 game_stl::Tidy(&local.Name);foundation::free_dynamic_vector_storage(&local.Units);
}
REIMPL_REPLACE(0x1402af7c0,leaf::Initiate_Space_Conflict_YE);
void Recolor_Text_Id_YE(const void* color){
 if(*reimpl::at<I32>(0x140a1223c)<0)return;auto dialog=[](){return *reimpl::at<I32>(0x140a12238);};game_stl::String name;Small_Name_YE(&name,"IDC_TEXTID_LIST",15);game_stl::WString wide;Empty_Wide_YE(&wide);
 Read_Entry_Wide_Text_BP(GUI_YE(),dialog(),Std_Name_YE(&name),&wide,nullptr,nullptr,nullptr);game_stl::Tidy(&name);
 Small_Name_YE(&name,"IDC_TEXTID_LIST",15);engine::ui::Remove_Named_Listbox_Row(GUI_YE(),dialog(),&name,*reimpl::at<I32>(0x140a1223c),0);game_stl::Tidy(&name);
 game_stl::Vector<GUI_Row_YE> rows{nullptr,nullptr,nullptr};GUI_Row_YE row;Construct_Row_YE(&row);std::memcpy(row.Color,color,16);std::memcpy(row.Secondary_Color,color,16);Assign_Wide_Text_TC(&row.Text,wide.c_str(),wide.Size);row.Value=0;Append_Row_YE(&rows,&row);
 Small_Name_YE(&name,"IDC_TEXTID_LIST",15);Set_Rows_YE(dialog(),&name,&rows,*reimpl::at<I32>(0x140a1223c),1);game_stl::Tidy(&name);
 Small_Name_YE(&name,"IDC_TEXTID_LIST",15);Sort_Dialog_Control_Preserve_Selection_XV(GUI_YE(),dialog(),Std_Name_YE(&name),reimpl::at<void>(0x140123c70),0);game_stl::Tidy(&name);
 Small_Name_YE(&name,"IDC_TEXTID_LIST",15);engine::ui::Refresh_Named_Listbox(GUI_YE(),dialog(),&name);game_stl::Tidy(&name);
 Heap_Name_YE(&name,"IDC_TEXT_ID_LIST",16);engine::ui::Select_Named_Listbox_Id(GUI_YE(),dialog(),&name,*reimpl::at<I32>(0x140a1223c));game_stl::Tidy(&name);
 Destroy_Row_YE(&row);Tidy_Rows_YE(&rows);game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x1401234b0,leaf::Recolor_Text_Id_YE);
} // namespace leaf

#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
void Clone_String_YE(game_stl::String* result,const game_stl::String* source){result->Size=source->Size;if(source->Size<16){std::memcpy(result->Buffer,source->c_str(),16);result->Capacity=15;}else{U64 cap=source->Size|15;if(cap>0x7fffffffffffffff)cap=0x7fffffffffffffff;result->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));result->Capacity=cap;std::memcpy(result->Pointer,source->c_str(),static_cast<std::size_t>(source->Size+1));}}
struct String_Node_YE { String_Node_YE* Left; String_Node_YE* Parent; String_Node_YE* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1a[6]; game_stl::String Key; };
static_assert(offsetof(String_Node_YE,Left)==0);
static_assert(offsetof(String_Node_YE,Parent)==8);
static_assert(offsetof(String_Node_YE,Right)==0x10);
static_assert(offsetof(String_Node_YE,Nil)==0x19);
static_assert(offsetof(String_Node_YE,Key)==0x20);
int Compare_String_YE(const game_stl::String& a,const game_stl::String& b){U64 n=a.Size<b.Size?a.Size:b.Size;int c=std::memcmp(a.c_str(),b.c_str(),static_cast<std::size_t>(n));return c?c:a.Size<b.Size?-1:a.Size>b.Size?1:0;}
struct Speech_Record_YE { game_stl::String Name; std::uint8_t Pad20[0x20]; game_stl::Vector<game_stl::String> Lines; };
static_assert(offsetof(Speech_Record_YE,Name)==0);
static_assert(offsetof(Speech_Record_YE,Lines)==0x40);
struct Chat_Input_YE { I32 Kind; U32 Pad04; game_stl::String Name; std::uint8_t Pad28[0x18]; game_stl::WString Text; };
static_assert(offsetof(Chat_Input_YE,Kind)==0);
static_assert(offsetof(Chat_Input_YE,Name)==8);
static_assert(offsetof(Chat_Input_YE,Text)==0x40);
bool Name_Equals_YE(const game_stl::String& name,const char* bytes,U64 length){return name.Size==length&&std::memcmp(name.c_str(),bytes,static_cast<std::size_t>(length))==0;}
void Focus_Chat_YE(){game_stl::String name;game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,"IDC_IME_EDITBOX",15);leaf::Select_Named_Gadget_PC(GUI_YE(),engine::ui::Chat_Dialog().Id,&name,1);game_stl::Tidy(&name);}
void Send_Chat_YE(game_stl::WString* text){game_stl::String name;Heap_Name_YE(&name,"IDC_TEAM_MEMBERS_ONLY",21);engine::ui::Chat_Dialog().Team_Only=engine::ui::Named_Checkbox_State(GUI_YE(),engine::ui::Chat_Dialog().Id,&name);game_stl::Tidy(&name);
 void* block=game_stl::Game_New(0x50);void* event=block?reimpl::original<void*(*)(void*)>(0x14044d1d0)(block):nullptr;leaf::Assign_Name_And_Set_Flag(event,text,engine::ui::Chat_Dialog().Team_Only);leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
 Heap_Name_YE(&name,"GUI_Common_Chat_Send",20);leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);game_stl::Tidy(&name);
 game_stl::WString empty;Empty_Wide_YE(&empty);leaf::Assign_Wide_Text_TC(&empty,L"",0);Small_Name_YE(&name,"IDC_IME_EDITBOX",15);leaf::Set_Named_Control_Text_UC(GUI_YE(),engine::ui::Chat_Dialog().Id,&name,&empty);game_stl::Tidy(&name);game_stl::Tidy(&empty);Focus_Chat_YE();
}
}
namespace leaf {
void Populate_Speech_List_YE(){
 auto dialog=[](){return *reimpl::at<I32>(0x140a11f28);};game_stl::String name;Heap_Name_YE(&name,"IDC_SPEECHID_LIST",17);engine::ui::Clear_Named_Listbox_Rows(GUI_YE(),dialog(),&name,0);game_stl::Tidy(&name);
 U32 count=static_cast<U32>(statics::Vector_Size<0x48,3>(audio::Speech_Field<std::uint8_t,0x0>()));
 for(U32 index=0;index<count;++index){game_stl::Vector<GUI_Row_YE> rows{nullptr,nullptr,nullptr};GUI_Row_YE first,second;Construct_Row_YE(&first);Construct_Row_YE(&second);
 auto* speech=static_cast<Speech_Record_YE*>(Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),static_cast<I32>(index)));
 if(speech){game_stl::String key;Clone_String_YE(&key,&speech->Name);std::memcpy(first.Secondary_Color,engine::graphics::Palette_Color(10),16);U32 secondary[4];std::memcpy(secondary,engine::graphics::Palette_Color(10),16);
 auto* head=*reimpl::at<String_Node_YE*>(0x140a62270);auto* candidate=head;auto* node=head->Parent;
 while(!node->Nil){if(Compare_String_YE(node->Key,key)<0)node=node->Right;else{candidate=node;node=node->Left;}}
 bool found=!candidate->Nil&&Compare_String_YE(key,candidate->Key)>=0&&candidate!=head;
 if(found||!*reimpl::at<std::uint8_t>(0x140a62259)){
 if(!found&&*reimpl::at<std::uint8_t>(0x140a11f30)){std::memcpy(first.Secondary_Color,engine::graphics::Palette_Color(1),16);std::memcpy(secondary,engine::graphics::Palette_Color(1),16);}
 game_stl::WString converted;auto* wide=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&converted,Std_Name_YE(&key)));if(&first.Text!=wide){game_stl::Tidy(&first.Text);first.Text=*wide;Empty_Wide_YE(wide);}game_stl::Tidy(&converted);first.Value=0;Append_Row_YE(&rows,&first);
 std::memcpy(second.Color,secondary,16);std::memcpy(second.Secondary_Color,secondary,16);Format_Wide_String_TZ(&second.Text,reimpl::at<const wchar_t>(0x1407ffa20),static_cast<std::int64_t>(speech->Lines.Last-speech->Lines.First));second.Value=0x3f666666;Append_Row_YE(&rows,&second);
 Heap_Name_YE(&name,"IDC_SPEECHID_LIST",17);Set_Rows_YE(dialog(),&name,&rows,static_cast<I32>(index),0);game_stl::Tidy(&name);
 }
 game_stl::Tidy(&key);}
 Destroy_Row_YE(&second);Destroy_Row_YE(&first);Tidy_Rows_YE(&rows);
 }
 Heap_Name_YE(&name,"IDC_SPEECHID_LIST",17);Sort_Dialog_Control_Preserve_Selection_XV(GUI_YE(),dialog(),Std_Name_YE(&name),reimpl::at<void>(0x1400fa040),0);game_stl::Tidy(&name);
 Heap_Name_YE(&name,"IDC_SPEECHID_LIST",17);engine::ui::Refresh_Named_Listbox(GUI_YE(),dialog(),&name);game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400f7d00,leaf::Populate_Speech_List_YE);
void Handle_In_Game_Chat_YE(void* event){
 auto* e=static_cast<Chat_Input_YE*>(event);if(e->Kind==0){if(engine::ui::Chat_Dialog().Active){Disable_Entry_By_Id_BP(GUI_YE(),engine::ui::Chat_Dialog().Id,1);engine::ui::Chat_Dialog().Id=-1;engine::ui::Chat_Dialog().Active=0;}return;}
 if(e->Kind==1){if(Name_Equals_YE(e->Name,"IDC_LAN_CANCEL_BUTTON",21))engine::ui::Close_Chat_Dialog();if(Name_Equals_YE(e->Name,"IDC_DIALOG_CLOSE_BUTTON",23))engine::ui::Close_Chat_Dialog();if(!Name_Equals_YE(e->Name,"IDC_BUTTON_IN_GAME_CHAT_SEND",28))return;
 game_stl::String name;Small_Name_YE(&name,"IDC_IME_EDITBOX",15);game_stl::WString text;Empty_Wide_YE(&text);Get_Gadget_Wide_Name_TY(GUI_YE(),engine::ui::Chat_Dialog().Id,Std_Name_YE(&name),&text);game_stl::Tidy(&name);if(text.Size)Send_Chat_YE(&text);game_stl::Tidy(&text);
 }else if(e->Kind==6){if(Name_Equals_YE(e->Name,"IDC_IME_EDITBOX",15)&&e->Text.Size)Send_Chat_YE(&e->Text);
 }else if(e->Kind==12&&engine::ui::Chat_Dialog().Active){game_stl::String name;game_stl::Construct_Empty(&name);Assign_String_TA(&name,"IDC_IME_EDITBOX",15);bool focused=Find_Gadget_Flag_KJ(GUI_YE(),engine::ui::Chat_Dialog().Id,&name)!=0;game_stl::Tidy(&name);if(!focused)Focus_Chat_YE();}
}
REIMPL_REPLACE(0x1400a4c80,leaf::Handle_In_Game_Chat_YE);
} // namespace leaf

#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
namespace {
struct Rect_YE { U32 Left,Top,Width,Height; };
struct Scroll_Widget_YE {
 std::uint8_t Pad00[0x10]; game_stl::String Name; std::uint8_t Pad30[0x48]; std::uint8_t Active,Enabled; std::uint8_t Pad7a[6]; void** Callback_Table; std::uint8_t Pad88[8]; std::uint8_t Dragging; std::uint8_t Pad91[0xb]; float Progress,Steps; std::uint8_t Hover; std::uint8_t Pada5[3]; I32 Selected; std::uint8_t Padac[4]; Rect_YE Track;
 std::uint8_t Padc0[0x38]; std::uint8_t Thumb[0x1b0]; std::uint8_t Decrease[0x90]; std::uint8_t Increase[0x90]; std::uint8_t Pad3c8[0x60]; Rect_YE Normal_Decrease,Pressed_Decrease,Hover_Decrease,Normal_Increase,Pressed_Increase,Hover_Increase; std::uint8_t Pad488[0x60]; Rect_YE Decrease_Rect,Increase_Rect;
};
static_assert(offsetof(Scroll_Widget_YE,Name)==0x10);
static_assert(offsetof(Scroll_Widget_YE,Active)==0x78);
static_assert(offsetof(Scroll_Widget_YE,Enabled)==0x79);
static_assert(offsetof(Scroll_Widget_YE,Callback_Table)==0x80);
static_assert(offsetof(Scroll_Widget_YE,Dragging)==0x90);
static_assert(offsetof(Scroll_Widget_YE,Progress)==0x9c);
static_assert(offsetof(Scroll_Widget_YE,Steps)==0xa0);
static_assert(offsetof(Scroll_Widget_YE,Hover)==0xa4);
static_assert(offsetof(Scroll_Widget_YE,Selected)==0xa8);
static_assert(offsetof(Scroll_Widget_YE,Track)==0xb0);
static_assert(offsetof(Scroll_Widget_YE,Thumb)==0xf8);
static_assert(offsetof(Scroll_Widget_YE,Decrease)==0x2a8);
static_assert(offsetof(Scroll_Widget_YE,Increase)==0x338);
static_assert(offsetof(Scroll_Widget_YE,Normal_Decrease)==0x428);
static_assert(offsetof(Scroll_Widget_YE,Pressed_Decrease)==0x438);
static_assert(offsetof(Scroll_Widget_YE,Hover_Decrease)==0x448);
static_assert(offsetof(Scroll_Widget_YE,Normal_Increase)==0x458);
static_assert(offsetof(Scroll_Widget_YE,Pressed_Increase)==0x468);
static_assert(offsetof(Scroll_Widget_YE,Hover_Increase)==0x478);
static_assert(offsetof(Scroll_Widget_YE,Decrease_Rect)==0x4e8);
static_assert(offsetof(Scroll_Widget_YE,Increase_Rect)==0x4f8);
struct Scroll_Event_YE { I32 Kind; float X,Y; U32 Other[3]; float Value; };
static_assert(offsetof(Scroll_Event_YE,Kind)==0);
static_assert(offsetof(Scroll_Event_YE,X)==4);
static_assert(offsetof(Scroll_Event_YE,Y)==8);
static_assert(offsetof(Scroll_Event_YE,Value)==0x18);
struct Scroll_Notification_YE { I32 Kind; U32 Pad04; game_stl::String Name; std::uint8_t Flag; std::uint8_t Pad29[3]; U32 Values[3]; float Progress; U32 Pad3c; game_stl::WString Text; U64 Tail[2]; };
static_assert(offsetof(Scroll_Notification_YE,Kind)==0);
static_assert(offsetof(Scroll_Notification_YE,Name)==8);
static_assert(offsetof(Scroll_Notification_YE,Flag)==0x28);
static_assert(offsetof(Scroll_Notification_YE,Values)==0x2c);
static_assert(offsetof(Scroll_Notification_YE,Progress)==0x38);
static_assert(offsetof(Scroll_Notification_YE,Text)==0x40);
static_assert(offsetof(Scroll_Notification_YE,Tail)==0x60);
void Scroll_Position_YE(Scroll_Widget_YE* s){auto** saved=*reinterpret_cast<void***>(s->Thumb);float y=leaf::Scaled_Offset_B(s);
 // Signatures from call sites 1401d6e4b/6f27/711c/73c6: rcx thumb, xmm0 float.
 float x=reinterpret_cast<float(*)(void*)>((*reinterpret_cast<void***>(s->Thumb))[14])(s->Thumb);
 // Signatures from 1401d6e5b/6f37/712c/73d6: rcx thumb, xmm1 x, xmm2 y.
 reinterpret_cast<void(*)(void*,float,float)>(saved[2])(s->Thumb,x,y);
}
float Clamp_Progress_YE(float value){value=value>0.0f?value:0.0f;return value<1.0f?value:1.0f;}
bool Scroll_Hit_YE(Scroll_Widget_YE* s,Scroll_Event_YE* e,Rect_YE* rect){return leaf::Point_In_Rect_Inclusive_U(s,&e->X,reinterpret_cast<const float*>(rect))!=0;}
void Scroll_Rect_YE(void* object,const Rect_YE& r){leaf::Set_Texture_Pixel_Rect_BQ(object,r.Left,r.Top,r.Width,r.Height);}
void Notify_Scroll_YE(Scroll_Widget_YE* s){s->Progress=leaf::Scroll_Progress_PT(s);Scroll_Notification_YE e;engine::ui::Control_Message_Guard owned(e.Name,e.Text);e.Kind=4;game_stl::Construct_Empty(&e.Name);e.Flag=0;e.Values[0]=e.Values[1]=e.Values[2]=0;e.Progress=0;Empty_Wide_YE(&e.Text);e.Tail[0]=e.Tail[1]=0;leaf::Assign_String_TA(&e.Name,s->Name.c_str(),s->Name.Size);e.Progress=s->Progress;e.Flag=0;
 // Signature from call sites 1401d6fce/71c3: rcx notification; other registers volatile after assign.
 engine::ui::Notify_Control(s->Callback_Table,&e);
}

}
namespace leaf {
void Handle_Scroll_Event_YE(void* self,void* event){auto* s=static_cast<Scroll_Widget_YE*>(self);auto* e=static_cast<Scroll_Event_YE*>(event);
 if(e->Kind==23){s->Progress=Clamp_Progress_YE(e->Value);Scroll_Position_YE(s);}if(!s->Enabled||!s->Active)return;
 if(e->Kind==0){if(s->Active==1){if(s->Dragging)goto sounds;s->Selected=0;
 if(Scroll_Hit_YE(s,e,&s->Increase_Rect)){s->Progress=Clamp_Progress_YE(1.0f/(s->Steps-1.0f)+s->Progress);Scroll_Position_YE(s);Notify_Scroll_YE(s);}
 else if(Scroll_Hit_YE(s,e,&s->Decrease_Rect)){s->Progress=Clamp_Progress_YE(s->Progress-1.0f/(s->Steps-1.0f));Scroll_Position_YE(s);Notify_Scroll_YE(s);}
 if(!Scroll_Hit_YE(s,e,&s->Track)){if(Scroll_Hit_YE(s,e,&s->Decrease_Rect)){Scroll_Rect_YE(s->Decrease,s->Hover_Decrease);Scroll_Rect_YE(s->Increase,s->Normal_Increase);goto sounds;}
 const auto decrease=s->Normal_Decrease;bool hit=Scroll_Hit_YE(s,e,&s->Increase_Rect);Scroll_Rect_YE(s->Decrease,decrease);Scroll_Rect_YE(s->Increase,hit?s->Hover_Increase:s->Normal_Increase);goto sounds;}}
 }else if(e->Kind==14){Scroll_Position_YE(s);goto sounds;}
 else if((e->Kind==1||e->Kind==16)&&s->Active==1){s->Selected=-1;
 // Signatures from call sites 1401d740c,741f,742c,743b: rcx subobject only, xmm0 float.
 auto metric=[](void* object,std::size_t slot){return reinterpret_cast<float(*)(void*)>((*static_cast<void***>(object))[slot])(object);};
 float top=metric(s->Thumb,15);top-=metric(s->Decrease,15);float width=metric(s->Thumb,16);float height=metric(s->Thumb,17);
 if(s->Dragging==1)s->Progress=Scroll_Progress_PT(s);
 // jb rejects unordered X/zero and Y/top; ja accepts unordered upper bounds.
 bool inside=e->X>=0.0f&&e->Y>=top&&!(e->X>width)&&!(e->Y>top+height);
 if(s->Dragging==1&&!inside)goto sounds;
 if(inside){Scroll_Rect_YE(s->Decrease,s->Normal_Decrease);Scroll_Rect_YE(s->Increase,s->Normal_Increase);goto sounds;}
 if(Scroll_Hit_YE(s,e,&s->Decrease_Rect)){Scroll_Rect_YE(s->Decrease,s->Pressed_Decrease);Scroll_Rect_YE(s->Increase,s->Normal_Increase);goto sounds;}
 if(!Scroll_Hit_YE(s,e,&s->Increase_Rect))goto sounds;Scroll_Rect_YE(s->Decrease,s->Normal_Decrease);Scroll_Rect_YE(s->Increase,s->Pressed_Increase);goto sounds;
 }else if(e->Kind==20){if(s->Active==1){s->Hover=0;if(s->Dragging)goto sounds;}}
 else if(e->Kind==19){if(s->Active==1){s->Hover=1;goto sounds;}}
 else if(((static_cast<U32>(e->Kind)-15)&0xfffffffdu)==0)goto sounds;
 Scroll_Rect_YE(s->Decrease,s->Normal_Decrease);Scroll_Rect_YE(s->Increase,s->Normal_Increase);
 sounds:
 if(e->Kind==0){if(s->Active!=1)return;if(!Scroll_Hit_YE(s,e,&s->Increase_Rect)){if(!Scroll_Hit_YE(s,e,&s->Increase_Rect))return;}engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Press");}
 if(e->Kind==19&&s->Active==1&&(Scroll_Hit_YE(s,e,&s->Increase_Rect)||Scroll_Hit_YE(s,e,&s->Decrease_Rect))){engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Hilight");}
}
REIMPL_REPLACE(0x1401d6de0,leaf::Handle_Scroll_Event_YE);
} // namespace leaf

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
namespace {
struct Story_Command_YE { U32 Kind; U32 Pad04; void* Data; };
static_assert(offsetof(Story_Command_YE,Kind)==0);
static_assert(offsetof(Story_Command_YE,Data)==8);
void Clone_Wide_YE(game_stl::WString* result,const game_stl::WString* source){result->Size=source->Size;if(source->Size<8){std::memcpy(result->Buffer,source->c_str(),16);result->Capacity=7;}else{U64 cap=source->Size|7;if(cap>0x7ffffffffffffffe)cap=0x7ffffffffffffffe;result->Pointer=static_cast<wchar_t*>(game_stl::Allocate_Bytes((cap+1)*2));result->Capacity=cap;std::memcpy(result->Pointer,source->c_str(),static_cast<std::size_t>((source->Size+1)*2));}}
void Hide_Story_Recap_YE(){game_stl::String name;Small_Name_YE(&name,"IDC_STORY_RECAP",15);engine::ui::Reset_Named_Listbox_Scroll(GUI_YE(),engine::ui::Story_Summary().Dialog,&name);game_stl::Tidy(&name);}
}
namespace leaf {
void Run_Story_Sequence_YE(U32 frame){
 auto& state=engine::ui::Story_Summary();
 if(!state.Goals||state.Record<0||state.Record>=state.Goals->Records.Count)return;
 auto* record=state.Goals->Records.Data+state.Record;record->Flags[1]=1;
 auto* commands=static_cast<game_stl::Vector<Story_Command_YE*>*>(Find_Named_Resource_TE(record->Text.c_str(),record->ID));bool proceed=true;if(!commands)return;
 while(static_cast<U64>(state.Command)<commands->size()){if(frame<state.Resume_At||!proceed)return;auto* command=commands->First[state.Command];
 // Switch table at 140109150, 20 image-relative dwords; cases 5,10,14,15,17 share default.
 const auto kind=command->Kind;switch(kind){
 case 0:case 1:case 2:{void* data=command->Data;if(kind==2){audio::Reset_Speech_Conversation();audio::Cancel_SFX_Conversation(audio::SFX_Conversation_Field<void,0x10>());Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);}
 game_stl::String name;game_stl::Construct_Empty(&name);auto* text=static_cast<const char*>(data);Assign_String_TA(&name,text,std::strlen(text));if(kind==0)Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);else if(kind==1)Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&name,0,0,0);else Queue_Speech_Event_TZ(audio::Speech_Field<void,0x0>(),&name);game_stl::Tidy(&name);if(kind==2)audio::Speech_Completion_Flag()=0;break;}
 case 3:case 4:Play_Screen_Movie_WL(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<const char*>(command->Data),kind==3?1:0);break;
 case 6:Set_Loading_Image_TM(static_cast<const char*>(command->Data));break;
 case 7:{const char* format=record->Voice.Size?record->Voice.c_str():nullptr;auto* source=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),static_cast<const char*>(command->Data)));game_stl::WString text;Clone_Wide_YE(&text,source);if(format){wchar_t buffer[2048];Format_Wide_Counted_IY(buffer,0x800,text.c_str(),format);Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));}Append_Story_Recap_KU(&text);game_stl::Tidy(&text);Hide_Story_Recap_YE();break;}
 case 8:Append_Story_Recap_QI(record->Object);Hide_Story_Recap_YE();break;
 case 9:{game_stl::String name;Small_Name_YE(&name,"IDC_STATIC",10);void* text=Find_Localized_Text_UP(localization::Master_As<void>(),static_cast<const char*>(command->Data));Set_Gadget_Text_NY(GUI_YE(),state.Dialog,Std_Name_YE(&name),text);game_stl::Tidy(&name);break;}
 case 11:{auto* bytes=static_cast<U32*>(command->Data);leaf_f::Float4_From_Byte_Args(engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Dialog_Text),static_cast<std::uint8_t>(bytes[0]),static_cast<std::uint8_t>(bytes[1]),static_cast<std::uint8_t>(bytes[2]),static_cast<std::uint8_t>(bytes[3]));break;}
 case 12:Append_Blank_Story_Lines_KU(*static_cast<I32*>(command->Data));break;
 case 13:state.Resume_At=*static_cast<U32*>(command->Data)+frame;break;
 case 16:Refresh_Image_Control_CW();break;
 case 18:Reset_Text_And_Flags_Entry(engine::ui::Command_Bar_At<void,0x140b27f60>());break;
 case 19:proceed=audio::Speech_Completion_Flag()!=0;if(!proceed)continue;break;
 default:break;}
 ++state.Command;
 }
}
REIMPL_REPLACE(0x1401089e0,leaf::Run_Story_Sequence_YE);
} // namespace leaf

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
namespace {
struct Planet_Display_YE { U64 Unknown00; game_stl::WString Name; void* Icon; float Credits; std::uint8_t Pad34[0x34]; I32 Population; U32 Pad6c; game_stl::String Ground; float Ground_Percent; U32 Pad94; game_stl::String Space; float Space_Percent; std::uint8_t Padbc[0x1c]; game_stl::Vector<game_stl::String> Heroes; game_stl::Vector<game_stl::String> Hero_Labels; std::uint8_t Pad108[0xa0]; };
static_assert(offsetof(Planet_Display_YE,Name)==8);
static_assert(offsetof(Planet_Display_YE,Icon)==0x28);
static_assert(offsetof(Planet_Display_YE,Credits)==0x30);
static_assert(offsetof(Planet_Display_YE,Population)==0x68);
static_assert(offsetof(Planet_Display_YE,Ground)==0x70);
static_assert(offsetof(Planet_Display_YE,Ground_Percent)==0x90);
static_assert(offsetof(Planet_Display_YE,Space)==0x98);
static_assert(offsetof(Planet_Display_YE,Space_Percent)==0xb8);
static_assert(offsetof(Planet_Display_YE,Heroes)==0xd8);
static_assert(offsetof(Planet_Display_YE,Hero_Labels)==0xf0);
static_assert(sizeof(Planet_Display_YE)==0x1a8);
I32 Planet_Dialog_YE(){return *reimpl::at<I32>(0x140a12230);}
void Refresh_Control_YE(const game_stl::String* name){engine::ui::Clear_Named_Custom_Image_Border_Color(GUI_YE(),Planet_Dialog_YE(),name);}
void Clear_Control_YE(const game_stl::String* name){engine::ui::Clear_Named_Custom_Image_Tint(GUI_YE(),Planet_Dialog_YE(),name);}
void Visible_Control_YE(const game_stl::String* name,std::uint8_t visible){leaf::Set_Gadget_Visible_NY(GUI_YE(),Planet_Dialog_YE(),Std_Name_YE(name),visible);}
void Image_Control_YE(const game_stl::String* name,const game_stl::String* image){float color[8];auto* value=engine::graphics::Color_Constructor<float*(*)(void*,U32,U32,U32,U32)>(color,255,255,255,255);leaf::Set_Gadget_Image_By_Name_BS(GUI_YE(),Planet_Dialog_YE(),Std_Name_YE(name),Std_Name_YE(image),value,2,1);}
void Copy_Text_Control_YE(const game_stl::String* name,const game_stl::WString* text,bool copy_name){game_stl::WString wide;Empty_Wide_YE(&wide);leaf::Assign_Wide_Text_TC(&wide,text->c_str(),std::wcslen(text->c_str()));if(copy_name){game_stl::String key;game_stl::Construct_Empty(&key);leaf::Assign_String_TA(&key,name->c_str(),std::strlen(name->c_str()));leaf::Set_Gadget_Text_NY(GUI_YE(),Planet_Dialog_YE(),Std_Name_YE(&key),&wide);game_stl::Tidy(&key);}else leaf::Set_Gadget_Text_NY(GUI_YE(),Planet_Dialog_YE(),Std_Name_YE(name),&wide);game_stl::Tidy(&wide);}
}
namespace leaf {
void Update_Planet_Display_YE(I32 index,I32 slot){auto* first=*reimpl::at<Planet_Display_YE*>(0x140a62538);auto* last=*reimpl::at<Planet_Display_YE*>(0x140a62540);if(static_cast<I32>(last-first)<=index)return;
 game_stl::WString wide;Empty_Wide_YE(&wide);game_stl::String name;game_stl::Construct_Empty(&name);Planet_Display_YE record;Copy_Effect_Description_XU(&record,first+index);Assign_Wide_Text_TC(&wide,record.Name.c_str(),record.Name.Size);Format_String_UA(&name,"IDC_PLANET_NAME%d",slot);Copy_Text_Control_YE(&name,&wide,false);
 Format_String_UA(&name,"IDC_PLANET_ICON%d",slot);float color[8];auto* value=engine::graphics::Color_Constructor<float*(*)(void*,U32,U32,U32,U32)>(color,255,255,255,255);engine::ui::Set_Named_Custom_Image(GUI_YE(),Planet_Dialog_YE(),&name,record.Icon,value,1,1);Refresh_Control_YE(&name);engine::ui::Set_Named_Custom_Image_Scrolling(GUI_YE(),Planet_Dialog_YE(),&name,1);Visible_Control_YE(&name,1);Named_Control_Slot11_RA(GUI_YE(),Planet_Dialog_YE(),Std_Name_YE(&name));
 Format_String_UA(&name,"IDC_CREDIT_STATIC%d",slot);Format_Wide_String_TZ(&wide,reimpl::at<const wchar_t>(0x140816868),static_cast<double>(record.Credits));Copy_Text_Control_YE(&name,&wide,true);
 auto percent=[&](const game_stl::String* image,float amount,UP icon_format,UP text_format){Format_String_UA(&name,reimpl::at<const char>(icon_format),slot);if(image->Size){Image_Control_YE(&name,image);Visible_Control_YE(&name,1);Refresh_Control_YE(&name);Format_String_UA(&name,reimpl::at<const char>(text_format),slot);Format_Wide_String_TZ(&wide,reimpl::at<const wchar_t>(0x140804ed0),_mm_cvttss_si32(_mm_set_ss(amount*100.0f)));Copy_Text_Control_YE(&name,&wide,true);Visible_Control_YE(&name,1);}else{Clear_Control_YE(&name);Visible_Control_YE(&name,0);Format_String_UA(&name,reimpl::at<const char>(text_format),slot);Visible_Control_YE(&name,0);}};
 percent(&record.Ground,record.Ground_Percent,0x140816740,0x140816768);percent(&record.Space,record.Space_Percent,0x140816730,0x140816750);
 const auto count=static_cast<I32>(record.Heroes.Last-record.Heroes.First);if(count!=0){for(I32 i=0;i<8;++i){Format_String_UA(&name,"IDC_HERO%d_ICON%d",slot,i);game_stl::String label;game_stl::Construct_Empty(&label);if(i<count){Visible_Control_YE(&name,1);Image_Control_YE(&name,&record.Heroes.First[i]);Refresh_Control_YE(&name);auto& source=record.Hero_Labels.First[i];Assign_String_TA(&label,source.c_str(),source.Size);}else{Clear_Control_YE(&name);Visible_Control_YE(&name,0);}engine::ui::Set_Named_Custom_Image_Name(GUI_YE(),Planet_Dialog_YE(),&name,&label);game_stl::Tidy(&label);}}
 Format_String_UA(&name,"IDC_POP_CAP_%d",slot);Format_Wide_String_TZ(&wide,reimpl::at<const wchar_t>(0x1408185b8),record.Population);Visible_Control_YE(&name,1);Copy_Text_Control_YE(&name,&wide,true);Destroy_Inspection_Record_OK(&record);game_stl::Tidy(&name);game_stl::Tidy(&wide);
}
REIMPL_REPLACE(0x14011c020,leaf::Update_Planet_Display_YE);
} // namespace leaf

#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
struct Lua_Type_YE { void* Unknown; Lua_Type_YE* Parent; };
static_assert(offsetof(Lua_Type_YE,Parent)==8);
struct Lua_Value_YE { void** Vtable; U64 Refcount; union { game_stl::String Text; double Number; }; };
static_assert(offsetof(Lua_Value_YE,Vtable)==0);
static_assert(offsetof(Lua_Value_YE,Text)==0x10);
static_assert(offsetof(Lua_Value_YE,Number)==0x10);
struct Lua_Arguments_YE { std::uint8_t Pad00[0x10]; game_stl::Vector<Lua_Value_YE*> Values; };
static_assert(offsetof(Lua_Arguments_YE,Values)==0x10);
struct Target_Wrapper_YE { std::uint8_t Pad00[0x38]; void* Target; };
static_assert(offsetof(Target_Wrapper_YE,Target)==0x38);
struct AI_Player_YE { std::uint8_t Pad00[0x360]; void* AI; std::uint8_t Pad368[0x110]; I32 Token; };
static_assert(offsetof(AI_Player_YE,AI)==0x360);
static_assert(offsetof(AI_Player_YE,Token)==0x478);
struct AI_Manager_YE { std::uint8_t Pad00[0x38]; void* Perception; void* Targets; };
static_assert(offsetof(AI_Manager_YE,Perception)==0x38);
static_assert(offsetof(AI_Manager_YE,Targets)==0x40);
struct Perception_Manager_YE { void** Vtable; std::uint8_t Pad08[0x20]; void* Owner; };
static_assert(offsetof(Perception_Manager_YE,Owner)==0x28);
struct Perception_Context_YE { std::uint8_t Map[0x40]; void* Manager; void* Target; void* Player; };
static_assert(offsetof(Perception_Context_YE,Manager)==0x40);
static_assert(offsetof(Perception_Context_YE,Target)==0x48);
static_assert(offsetof(Perception_Context_YE,Player)==0x50);
static_assert(sizeof(Perception_Context_YE)==0x58);
struct Weighted_Target_YE { void* Target; float Cumulative; U32 Padding; };
static_assert(offsetof(Weighted_Target_YE,Target)==0);
static_assert(offsetof(Weighted_Target_YE,Cumulative)==8);
static_assert(sizeof(Weighted_Target_YE)==16);
struct Position_YE { float X,Y,Z; };
static_assert(offsetof(Position_YE,X)==0);
static_assert(offsetof(Position_YE,Y)==4);
static_assert(offsetof(Position_YE,Z)==8);
AI_Player_YE* AI_Wrapper_Player_YE(void* value){return reinterpret_cast<AI_Player_YE*>(tiny::Get_Qword_Field<0x28>(value));}
// Signatures from call sites 1406983e0,459,4f0,58a,63c,743,7a1,844:
// rcx LuaVar only; rax type descriptor. Earlier argument registers are volatile.
bool Lua_Type_Matches_YE(Lua_Value_YE* value,UP identity){if(!value)return false;auto* info=reinterpret_cast<Lua_Type_YE*(*)(void*)>(value->Vtable[4])(value);for(;info;info=info->Parent)if(engine::lua::Type_Matches(info,identity))return true;return false;}
// Signatures from call sites 140698413,771,7cc,d2e: rcx LuaVar only, return ignored.
void Lua_Release_YE(Lua_Value_YE* value){reinterpret_cast<void(*)(void*)>(value->Vtable[1])(value);}
Lua_Value_YE* Cast_Target_YE(Lua_Value_YE* value,UP type){if(!value)return nullptr;
 // Signatures from 14069873b and 140698799: rcx LuaVar only, return ignored.
 reinterpret_cast<void(*)(void*)>(value->Vtable[0])(value);bool match=Lua_Type_Matches_YE(value,type);Lua_Release_YE(value);return match?value:nullptr;}
void Append_Weighted_YE(game_stl::Vector<Weighted_Target_YE>* list,void* target,float score){Weighted_Target_YE record;record.Target=target;I32 size=static_cast<I32>(list->size());record.Cumulative=(size==0?0.0f:list->First[static_cast<U32>(size-1)].Cumulative)+score;if(list->Last==list->End)leaf::Insert_Words16_SW(list,list->Last,&record);else{list->Last->Target=record.Target;list->Last->Cumulative=record.Cumulative;++list->Last;}}
}
namespace leaf {
void* Find_Target_YE(void* self,void* script,void* arguments){auto* args=static_cast<Lua_Arguments_YE*>(arguments);U64 count=args->Values.size();if(count-4>3){Script_Error_VR(script,"FindTarget -- Invalid number of parameters: expected between 4 and 7, got %d.",count);return nullptr;}
 Lua_Value_YE* player=nullptr;auto* first=args->Values.First[0];if(first){
 // Signature from call site 1406983d8: rcx arg0, incoming rdx script, r8 computed 64-bit count.
 reinterpret_cast<void(*)(void*,void*,U64)>(first->Vtable[0])(first,script,count);
 if(Lua_Type_Matches_YE(first,0x140a44260)){
 // Signature from call site 14069848b: rcx arg0 only; other positions volatile after Get_Type_Info.
 reinterpret_cast<void(*)(void*)>(first->Vtable[0])(first);player=first;}Lua_Release_YE(first);}
 auto error=[&](const char* message,const char* text=nullptr)->void*{if(text)Script_Error_VR(script,message,text);else Script_Error_VR(script,message);if(player)Lua_Release_YE(player);return nullptr;};
 if(!player||!AI_Wrapper_Player_YE(player)||!AI_Wrapper_Player_YE(player)->AI)return error("FindTarget -- Parameter 1 is not a valid AI player.");
 auto* value=args->Values.First[1];if(!Lua_Type_Matches_YE(value,0x140a157d0))return error("FindTarget -- Parameter 2 is not a valid string");
 // Verified IAT Get_Managed_Object and imported variable ThePerceptionFunctionManagerPtr.
 void* function=engine::ai::Get_Perception_Function(engine::ai::Perception_Manager_Slot(),&value->Text);if(!function)return error("FindTarget -- unrecognized perception function %s.",value->Text.c_str());
 value=args->Values.First[2];if(!Lua_Type_Matches_YE(value,0x140a157d0))return error("FindTarget -- Parameter 3 is not a valid string.");I32 application;
 auto* registry=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Goal_Application);
 // Signature from call site 14069852b: rcx registry, rdx String*, r8 int output, al boolean.
 if(!reinterpret_cast<bool(*)(void*,const void*,I32*)>((*static_cast<void***>(registry))[4])(registry,&value->Text,&application))return error("FindTarget -- unrecognized goal application %s.",value->Text.c_str());if(application==16)return error("FindTarget -- can't find a target for a global goal!");
 value=args->Values.First[3];if(!Lua_Type_Matches_YE(value,0x140a157d0))return error("FindTarget -- Parameter 4 is not a valid string.");U32 reach;registry=*(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Reachability));
 // Signature from call site 1406985c7: rcx registry, rdx String*, r8 uint output, al boolean.
 if(!reinterpret_cast<bool(*)(void*,const void*,U32*)>((*static_cast<void***>(registry))[4])(registry,&value->Text,&reach))return error("FindTarget -- unrecognized goal reachability %s.",value->Text.c_str());if(reach==0xffffffff)return error("FindTarget -- can't find a target for a global goal!");
 float factor=0.0f;if(args->Values.size()!=4){value=args->Values.First[4];if(!Lua_Type_Matches_YE(value,0x140a157c0))return error("FindTarget -- fifth parameter is not a valid number.");double probability=value->Number;if(0.0>=probability||probability>1.0)return error("FindTarget -- Probability of selecting best target is not in (0,1].");factor=1.0f/static_cast<float>(probability)-1.0f;}
 I32 mode_kind=-1;switch(reach){case 0:case 1:case 2:case 3:case 4:case 5:mode_kind=0;break;case 6:case 7:case 8:case 9:case 10:{auto* mode=*engine::modes::Manager_Field<Mode_YE*,0x38>();
 // Mode discriminator is int(this); the recovered RDX image-base scratch is unused.
 mode_kind=mode?reinterpret_cast<I32(*)(void*)>(mode->Vtable[28])(mode):*engine::modes::Manager_Field<I32,0x1c>();break;}default:break;}
 auto* manager=static_cast<AI_Manager_YE*>(Find_Current_Global_Child_ST(AI_Wrapper_Player_YE(player)->AI,mode_kind));if(!manager)return error("FindTarget -- could not locate tactical AI manager.");
 void* reference=nullptr;if(args->Values.size()>5){auto* wrapped=Cast_Target_YE(args->Values.First[5],0x140a44280);if(wrapped)reference=reinterpret_cast<Target_Wrapper_YE*>(wrapped)->Target;if(!reference){wrapped=Cast_Target_YE(args->Values.First[5],0x140a43b18);if(!wrapped||!::engine::lua::Wrapped_Object_Value<void*>(wrapped))return error("FindTarget -- Parameter 6 is not a valid AITargetLocationWrapper.");void* target_manager=manager->Targets;auto** saved=*static_cast<void***>(target_manager);void* object=::engine::lua::Wrapped_Object_Value<void*>(wrapped);
 // Signature from call site 1406987f6: rcx target manager, rdx wrapped object, rax target.
 reference=reinterpret_cast<void*(*)(void*,void*)>(saved[8])(target_manager,object);}}
 float radius=0.0f;if(args->Values.size()>6){value=args->Values.First[6];if(!Lua_Type_Matches_YE(value,0x140a157c0))return error("FindTarget -- Seventh parameter is not a valid number.");radius=static_cast<float>(value->Number);}float radius_squared=radius*radius;
 auto* perception=static_cast<Perception_Manager_YE*>(manager->Perception);game_stl::Vector<Weighted_Target_YE> weighted{nullptr,nullptr,nullptr};
 // Signature from call site 1406988aa: rcx perception manager only, rax vector.
 auto* targets=reinterpret_cast<game_stl::Vector<void*>*(*)(void*)>(perception->Vtable[8])(perception);I32 owner=AI_Wrapper_Player_YE(player)->Token;I32 opponent=-1;if(Owner_Index_Lookup_Field30(perception->Owner))opponent=static_cast<AI_Player_YE*>(Owner_Index_Lookup_Field30(perception->Owner))->Token;I32 local=-1;if(auto* p=static_cast<AI_Player_YE*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>())))local=p->Token;
 double best_score=0.0;void* best=nullptr;
 for(U32 index=0;static_cast<U64>(index)<targets->size();++index){void* target=targets->First[index];auto** saved=*static_cast<void***>(target);void* ai=AI_Wrapper_Player_YE(player)->AI;
 // Signature from call site 14069895d: rcx target, edx application, r8 AI; al boolean.
 if(!reinterpret_cast<bool(*)(void*,I32,void*)>(saved[4])(target,application,ai))continue;
 // Signatures from 14069896e and 140698981: rcx target only, rax reachability object.
 auto reach_object=[&](){return reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(target))[7])(target);};
 if(reach_object()&&reference){void* object=reach_object();
 // Signature from call site 140698997: rcx object, rdx reference, r8d reach, r9d zero, xmm0 float.
 float distance=reinterpret_cast<float(*)(void*,void*,U32,U32)>((*static_cast<void***>(object))[7])(object,reference,reach,0);if(distance==1.0e18f)continue;}
 Perception_Context_YE context;Construct_Hash_Map_U32_JL(&context,reinterpret_cast<U64>(perception));Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<I32,0x140a43c4c>(),owner);if(opponent!=-1)Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<I32,0x140a43c50>(),opponent);if(local!=-1)Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<I32,0x140a43c5c>(),local);
 // Signature from call site 140698a02: rcx target only, full rax pointer token.
 void* token=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(target))[5])(target);Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<I32,0x140a43c58>(),token);context.Target=target;context.Player=AI_Wrapper_Player_YE(player);double score=0.0;
 // Verified IAT PerceptionFunctionClass::Evaluate, call site 140698a40.
 if(engine::ai::Evaluate_Perception(function,&context,&score)){
 bool within=true;if(radius_squared>0.0f){
 // Signatures from 140698a5a and 140698a66: rcx target/reference; rdx at latter holds vtable scratch. rax Vector3*.
 auto* a=reinterpret_cast<Position_YE*(*)(void*)>((*static_cast<void***>(target))[13])(target);auto* b=reinterpret_cast<Position_YE*(*)(void*)>((*static_cast<void***>(reference))[13])(reference);float dy=b->Y-a->Y;float dx=b->X-a->X;float dz=b->Z-a->Z;float distance=dy*dy+dx*dx;distance+=dz*dz;if(distance>radius_squared)within=false;}
 if(within){if(score>best_score){float previous=static_cast<float>(best_score);if(!(0.0f>=previous))Append_Weighted_YE(&weighted,best,previous);best=target;best_score=score;}else{float weight=static_cast<float>(score);if(!(0.0f>=weight))Append_Weighted_YE(&weighted,target,weight);}}
 }
 foundation::Destroy_Trivial_Hash_Map32(&context);
 }
 void* selected=best;bool picked=false;if(static_cast<I32>(weighted.size())!=0&&factor!=0.0f){float bonus=weighted.Last[-1].Cumulative/factor;if(!(0.0f>=bonus))Append_Weighted_YE(&weighted,best,bonus);selected=Pick_Cumulative_Weighted_Entry_CP(&weighted);picked=true;}
 void* result=nullptr;if(picked||selected){void* wrapper=Get_Target_Location_Wrapper_XU(selected,script,1);result=luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaVar*>(wrapper));}
 if(weighted.First)game_stl::Free_Storage(&weighted);Lua_Release_YE(player);return result;
}
REIMPL_REPLACE(0x140698360,leaf::Find_Target_YE);
} // namespace leaf
