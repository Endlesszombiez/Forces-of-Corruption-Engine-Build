#include "game/ui/tutorial_menu.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include <stdexcept>
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_hg/leaf_api_hg.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/ui/audio_options.hpp"
#include "game/ui/audio_options_text.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/vertical_scrollbar.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/ui/control_notification.hpp"
#include "game/ui/radio.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/events/ev_b/production_event.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/visibility/scratch.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/visibility/grid.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/custom_image.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
// Original names unknown. Field layouts follow the assigned native instructions.
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
struct Diagnostic_YB { std::uint8_t Pad[0xb0]; void* Link; std::uint8_t Active; };
FIELD(Diagnostic_YB,Link,0xb0); FIELD(Diagnostic_YB,Active,0xb8);
struct Key_Source_YB { std::uint8_t Pad[0x68]; std::uint8_t Key[0x30]; };
FIELD(Key_Source_YB,Key,0x68);
struct Key_Owner_YB { std::uint8_t Pad[0xb8]; Key_Source_YB* Source; };
FIELD(Key_Owner_YB,Source,0xb8);
struct Camera_YB { std::uint8_t Pad[0x348]; std::uint8_t Changed; std::uint8_t Pad349; std::uint8_t Initialized; std::uint8_t Pad34B[0x31]; std::uint32_t Count; };
FIELD(Camera_YB,Changed,0x348); FIELD(Camera_YB,Initialized,0x34a); FIELD(Camera_YB,Count,0x37c);
struct Owner_YB { std::uint8_t Pad[0x58]; std::int32_t Id; };
FIELD(Owner_YB,Id,0x58);
struct Sound_Data_YB { std::uint8_t Pad[0x2338]; void* Sound; };
FIELD(Sound_Data_YB,Sound,0x2338);
struct Player_YB { std::uint8_t Pad[0x68]; Sound_Data_YB* Data; };
FIELD(Player_YB,Data,0x68);
struct First_Sound_YB { std::uint8_t Pad[0x278]; std::uint8_t Played; };
FIELD(First_Sound_YB,Played,0x278);
struct Mouse_YB { std::uint8_t Pad[0x211c]; std::int32_t Mode; std::uint8_t Pad2120[0xc]; float Position[2]; };
FIELD(Mouse_YB,Mode,0x211c); FIELD(Mouse_YB,Position,0x212c);
struct GUI_Manager_YB { std::uint8_t Pad[0xa0]; std::uint8_t Events[1]; };
FIELD(GUI_Manager_YB,Events,0xa0);
struct Dial_YB { std::uint8_t Pad[0x1110]; std::uint8_t Items[0x18]; std::uint8_t Dirty; std::uint8_t Pad1129[0x1083]; std::uint8_t Open; };
FIELD(Dial_YB,Items,0x1110); FIELD(Dial_YB,Dirty,0x1128); FIELD(Dial_YB,Open,0x21ac);
}
namespace leaf {
std::uintptr_t Release_Diagnostic_Link_YB(void* self) {
 auto* s=static_cast<Diagnostic_YB*>(self);
 if(s->Active && s->Link) {
  Clear_Diagnostics_Nodes_OD(self);
  if(*engine::modes::Manager_Field<void*,0x38>()) return Print_Diagnostic_Back_Link_VR(s->Link);
  s->Active=0; s->Link=nullptr;
 }
 return 0;
}
REIMPL_REPLACE(0x1404767c0,leaf::Release_Diagnostic_Link_YB);
bool Check_Object_Key_Owner_YB(void* self) {
 auto* s=static_cast<Key_Owner_YB*>(self); if(!s->Source)return false;
 alignas(8) std::uint8_t key[0x38];
 Copy_Object_Key_Owner_XR(key,s->Source->Key);
 const bool result=leaf::Entry_Absent_Or_Sub_Flag_Set_W(key);
 leaf::Reset_Map_Pair_JL(key);
 return result;
}
REIMPL_REPLACE(0x140084b90,leaf::Check_Object_Key_Owner_YB);
void Initialize_Mode_Camera_YB(void* self,void* options) {
 auto* s=static_cast<Camera_YB*>(self);s->Initialized=0;s->Count=0;
 if(!*engine::config::Game_Constants_Field<std::uint8_t,0x15d2>())return;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x1402ccd3c: RCX=mode, RDX=entry options;
 // The mode query returns EAX; only RCX and the entry RDX are defined here.
 using Query=std::int32_t(*)(void*,void*);
 if((*reinterpret_cast<Query* const*>(mode))[28](mode,options)==2) {
  s->Initialized=Initialize_Attacker_Camera_XQ(self,mode,options);s->Count=1;s->Changed=1;
 }
}
REIMPL_REPLACE(0x1402ccd00,leaf::Initialize_Mode_Camera_YB);
bool Play_First_Owner_Sound_YB(void* self,void* owner) {
 if(!owner || !Current_Pointer(::players::Primary_Field<void>()))return false;
 auto* p=Current_Pointer(::players::Primary_Field<void>());
 auto* o=static_cast<Owner_YB*>(owner);auto* s=static_cast<First_Sound_YB*>(self);
 if(!leaf_f::Get_Flag_Is_One(static_cast<leaf_f::FlagTableOwner*>(p),o->Id) || s->Played==1)return false;
 auto* manager=engine::modes::Manager_Field<void,0x0>();
 if(o->Id!=leaf::Get_Child_Value_4_Or_Minus_One_O(manager) && o->Id!=Lookup_Value08_Or_Minus_One_LE_Entry(manager))return false;
 s->Played=1;
 auto* player=static_cast<Player_YB*>(Current_Pointer(::players::Primary_Field<void>()));
 if(!player->Data->Sound)return false;
 Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),player->Data->Sound,0.0f,0,0);return true;
}
REIMPL_REPLACE(0x1403613a0,leaf::Play_First_Owner_Sound_YB);
bool Click_Selected_Mouse_Widget_YB(void* self) {
 auto* s=static_cast<Mouse_YB*>(self);float position[2]={s->Position[0],s->Position[1]};void* hit=nullptr;
 if(!Select_Mouse_Widget_XP(self,position,&hit))return false;
 if(hit!=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(s->Mode==1?0x43:0xe9)))return false;
 void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(s->Mode==1?0x43:0xe9));
 // Signature from call site 0x1402e72e8: RCX=widget, DL=1, R8=vtable scratch.
 using Enable=void(*)(void*,std::uint8_t);
 (*reinterpret_cast<Enable* const*>(widget))[65](widget,1);
 // Signature from call site 0x1402e72fa: RCX=widget, EDX=1, R8=vtable scratch.
 using Select=void(*)(void*,std::uint32_t);
 (*reinterpret_cast<Select* const*>(widget))[58](widget,1);
 const char* name=Text_CStr_Or_Null_Entry(widget);
 auto* manager=*engine::modes::Manager_Field<GUI_Manager_YB*,0x38>();
 Post_GUI_Item_Clicked_UQ(manager->Events,name);return true;
}
REIMPL_REPLACE(0x1402e7260,leaf::Click_Selected_Mouse_Widget_YB);
std::uintptr_t Close_Dial_YB(void* self) {
 auto* s=static_cast<Dial_YB*>(self);
 if(s->Open) {
  s->Dirty=1;foundation::free_dynamic_vector_storage(s->Items);
  game_stl::String sound; sound.Pointer=static_cast<char*>(game_stl::Game_New(0x20));sound.Size=0x13;sound.Capacity=0x1f;
  std::memcpy(sound.Pointer,"GUI_Dial_Switch_SFX",0x13);sound.Pointer[0x13]=0;
  Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);
  if(sound.Capacity>=16)game_stl::Deallocate_Bytes(sound.Pointer,sound.Capacity+1);
 }
 s->Open=0;void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x47));
 if(!widget)return 0;
 // Signature from call site 0x1403de54c: RCX=widget, RDX=texture, R8D=0;
 // call followed by return forwards RAX (CODEX_INDIRECT rule 5).
 using Set=std::uintptr_t(*)(void*,const char*,std::uint32_t);
 auto fn=(*reinterpret_cast<Set* const*>(widget))[20];
 const char* texture=statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(widget), 1);
 return fn(widget,texture,0);
}
REIMPL_REPLACE(0x1403de450,leaf::Close_Dial_YB);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
namespace {
struct Button_YB { std::uint8_t Pad00[0x28]; void* Proxy; std::uint8_t Pad30[0x58]; void* Parent; std::uint8_t Pad90[0x30]; std::uint8_t Flags; std::uint8_t PadC1[0x1c4]; std::uint8_t Options; std::uint8_t Pad286[0x36a]; std::uint32_t State; };
FIELD(Button_YB,Proxy,0x28);FIELD(Button_YB,Parent,0x88);FIELD(Button_YB,Flags,0xc0);FIELD(Button_YB,Options,0x285);FIELD(Button_YB,State,0x5f0);
struct Siphon_Ability_YB { void** Vtable; std::uint8_t Pad08[0x10]; game_stl::String Name; std::uint8_t Pad38[4]; std::uint32_t Style; std::uint8_t Pad40[0x138]; float Minimum; float Maximum; std::int32_t Duration; };
FIELD(Siphon_Ability_YB,Vtable,0);FIELD(Siphon_Ability_YB,Name,0x18);FIELD(Siphon_Ability_YB,Style,0x3c);FIELD(Siphon_Ability_YB,Minimum,0x178);FIELD(Siphon_Ability_YB,Maximum,0x17c);FIELD(Siphon_Ability_YB,Duration,0x180);
struct Heal_Type_YB { std::uint8_t Pad[0xf8]; game_stl::String Name; };
FIELD(Heal_Type_YB,Name,0xf8);
struct Heal_Object_YB { void** Vtable; std::uint8_t Pad08[0x108]; void* Link; std::uint8_t Pad118[0x180]; Heal_Type_YB* Type; std::uint8_t Pad2A0[0xd8]; std::uint8_t Owner; };
FIELD(Heal_Object_YB,Vtable,0);FIELD(Heal_Object_YB,Link,0x110);FIELD(Heal_Object_YB,Type,0x298);FIELD(Heal_Object_YB,Owner,0x378);
struct Heal_Panel_YB { std::uint8_t Pad[0x1b00]; std::uint8_t Objects[8]; Heal_Object_YB** First; std::int32_t Count; };
FIELD(Heal_Panel_YB,Objects,0x1b00);FIELD(Heal_Panel_YB,First,0x1b08);FIELD(Heal_Panel_YB,Count,0x1b10);
struct Production_Object_YB { std::uint8_t Pad[0x50]; std::uint32_t Id; };
FIELD(Production_Object_YB,Id,0x50);
struct Production_Panel_YB { std::uint8_t Pad[0x2150]; Production_Object_YB* Object; };
FIELD(Production_Panel_YB,Object,0x2150);
struct Production_Type_YB { std::uint8_t Pad00[0x1450]; void* GroundSound; std::uint8_t Pad1458[0x18]; void* GroundCancel; std::uint8_t Pad1478[0x18]; void* SpaceSound; std::uint8_t Pad1498[0x18]; void* SpaceCancel; std::uint8_t Pad14B8[0xb8]; void* Speech; std::uint8_t Pad1578[0x48]; void* CancelSpeech; };
FIELD(Production_Type_YB,GroundSound,0x1450);FIELD(Production_Type_YB,GroundCancel,0x1470);FIELD(Production_Type_YB,SpaceSound,0x1490);FIELD(Production_Type_YB,SpaceCancel,0x14b0);FIELD(Production_Type_YB,Speech,0x1570);FIELD(Production_Type_YB,CancelSpeech,0x15c0);
struct Timer_YB { std::uint8_t Pad[0x2b4]; std::int32_t Remaining; std::int32_t Owner; };
FIELD(Timer_YB,Remaining,0x2b4);FIELD(Timer_YB,Owner,0x2b8);
struct Warning_Slot_YB { void* Sound; std::uint64_t Unused; };
FIELD(Warning_Slot_YB,Sound,0);static_assert(sizeof(Warning_Slot_YB)==16);
struct Warning_Data_YB { std::uint8_t Pad[0x2568]; Warning_Slot_YB Sounds[12]; };
FIELD(Warning_Data_YB,Sounds,0x2568);
struct Warning_Player_YB { std::uint8_t Pad[0x68]; Warning_Data_YB* Data; };
FIELD(Warning_Player_YB,Data,0x68);
struct Production_Item_YB { void** Vtable; Production_Type_YB* Type; float Scale; std::uint8_t State[0x30]; };
FIELD(Production_Item_YB,Vtable,0);FIELD(Production_Item_YB,Type,8);FIELD(Production_Item_YB,Scale,0x10);FIELD(Production_Item_YB,State,0x14);
struct Production_Queue_YB { game_stl::Vector<Production_Item_YB*> Items[2]; std::int32_t Owner; };
FIELD(Production_Queue_YB,Items,0);FIELD(Production_Queue_YB,Owner,0x30);
struct Siphon_Event_YB { std::uint8_t Pad[0x24]; std::int32_t Owner; };
FIELD(Siphon_Event_YB,Owner,0x24);
struct Credit_Player_YB { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x20]; float Credits; };
FIELD(Credit_Player_YB,Id,0x4c);FIELD(Credit_Player_YB,Credits,0x70);
game_stl::String Heap_Text_YB(std::uintptr_t va,std::uint64_t length,std::uint64_t capacity=0x1f) {
 game_stl::String s;s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));s.Size=length;s.Capacity=capacity;
 std::memcpy(s.Pointer,(engine::ui::Audio_Options_Text(va)?engine::ui::Audio_Options_Text(va):(engine::saves::Dialog_Text(va)?engine::saves::Dialog_Text(va):reimpl::at<const char>(va))),length);s.Pointer[length]=0;return s;
}
void Free_Text_YB(game_stl::String* s) {if(s->Capacity>=16)game_stl::Deallocate_Bytes(s->Pointer,s->Capacity+1);}
void Free_Text_YB(game_stl::WString* s) {if(s->Capacity>=8)game_stl::Deallocate_Bytes(s->Pointer,(s->Capacity+1)*2);}
}
namespace leaf {
std::uintptr_t Activate_Button_YB(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 auto* s=static_cast<Button_YB*>(self);
 if(s->Proxy) {
  // ButtonComponentClass slot 62 (0x14034d470); integer tail-forward.
  using Forward=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
  return (*reinterpret_cast<Forward* const*>(s->Proxy))[62](s->Proxy,pass_rdx,pass_r8,pass_r9);
 }
 if(s->Flags&2)return 0;
 if(s->Parent && leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(s->Parent)))return 0;
 if((s->Options&8) || s->State!=1)return 0;
 s->State=2;if(s->Options&4)return 0;
 if(!reimpl::original<const char*(*)(void*)>(0x14034c5b0)(self))return 0;
 const char* sound=reimpl::original<const char*(*)(void*)>(0x14034c5b0)(self);
 game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
 leaf::Assign_String_TA(&name,sound,std::strlen(sound));
 Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);Free_Text_YB(&name);return 0;
}
REIMPL_REPLACE(0x14034d470,leaf::Activate_Button_YB);
bool Audition_Selected_SFX_YB() {
 game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
 auto name=Heap_Text_YB(0x140802b98,0x12);
 const auto index=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&name),&text,nullptr,nullptr,nullptr));
 Free_Text_YB(&name);
 if(index!=-1) {
  auto* event=static_cast<game_stl::String*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),static_cast<std::uint32_t>(index)));
  if(event) {Debug_Printf("SFXEventAuditionDialogClass: Auditioning SFXEvent %s\012",event->c_str());Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,1,0);}
 }
 Free_Text_YB(&text);return true;
}
REIMPL_REPLACE(0x14005bb50,leaf::Audition_Selected_SFX_YB);
void Validate_Siphon_Credits_YB(void* self) {
 Validate_Special_Ability_NT(self);auto* s=static_cast<Siphon_Ability_YB*>(self);
 if(s->Minimum<0.0f || s->Minimum>1.0f) {
  engine::abilities::Warn("Error: (%s) Min_Siphon_Percentage is out of the allowable 0-1 range.",s->Name.c_str());
  const float value=s->Minimum;s->Minimum=0.0f>value?0.0f:(1.0f<value?1.0f:value);
 }
 if(s->Maximum<0.0f || s->Maximum>1.0f) {
  engine::abilities::Warn("Error: (%s) Max_Siphon_Percentage is out of the allowable 0-1 range.",s->Name.c_str());
  const float value=s->Maximum;s->Maximum=0.0f>value?0.0f:(1.0f<value?1.0f:value);
 }
 // SiphonCreditsAbilityClass slot 2, implementation 0x14070e8b0 returns its class name.
 using Name=const char*(*)(void*);
 if(s->Style!=6) {
  const char* name=(*reinterpret_cast<Name* const*>(self))[2](self);
  engine::abilities::Warn("Error: The only activation style supported for %s is Ground_Activated.",name);s->Style=6;
 }
 if(s->Duration<=0) {
  const char* name=(*reinterpret_cast<Name* const*>(self))[2](self);
  engine::abilities::Warn("Error: (%s) Siphon_Duration_In_Cycles must be greater than zero.",name);s->Duration=1;
 }
}
REIMPL_REPLACE(0x14070e9e0,leaf::Validate_Siphon_Credits_YB);
void Invoke_Instant_Heal_YB(void* self,std::int32_t ability) {
 auto* s=static_cast<Heal_Panel_YB*>(self);if(static_cast<std::uint32_t>(ability)-1>=0x4c || ability!=0x18 || s->Count<=0)return;
 auto* object=s->First[0];
 // Signature from call sites 0x1402f95be/0x1402f9610: RCX=object, EDX=interface ID, RAX result.
 using Get=void*(*)(void*,std::uint32_t);
 if(object->Owner!=0xff) {
  void* component=(*reinterpret_cast<Get* const*>(object))[2](object,0x46);if(!component)return;
  if(!Slot_Value_Nonpositive(component,0x18)) {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return;}
 }
 if((*reinterpret_cast<Get* const*>(object))[2](object,0x16)) {
  if(!object->Link)return;object=static_cast<Heal_Object_YB*>(Get_First_Node_Link(object->Link));if(!object)return;
 }
 Debug_Printf("CommandBarClass::Invoke_Instant_Area_Effect_Heal_Ability - %s (%d)\012",object->Type->Name.c_str(),0x18);
 void* event=game_stl::Game_New(0x268);if(event)event=Construct_SetUnitAbilityModeEvent_Entry(event,1);
 float position[3]={0,0,0};const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 Initialize_Object_Command_BU(event,s->Objects,0x18,static_cast<std::uint32_t>(owner),position,1,0x3fffff);
 Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x1402f9570,leaf::Invoke_Instant_Heal_YB);
void Begin_Production_YB(void* self,std::int32_t type) {
 if(type==-1)return;auto* s=static_cast<Production_Panel_YB*>(self);
 void* player=Current_Pointer(::players::Primary_Field<void>());
 auto* data=foundation::Type_Directory_Element_As<Production_Type_YB>(foundation::Type_Directory_Field<void,0x0>(),type);
 if(!Can_Produce_Type_WC(player,data,s->Object,1,0,nullptr,nullptr))return;
 if(data->Speech)Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),data->Speech);
 else if(Current_Pointer(::players::Primary_Field<void>())==player) {
  void* mode=*engine::modes::Manager_Field<void*,0x38>();
  // Signature from call sites 0x1403cab8e and 0x1403cabb0: RCX=mode, AL predicate.
  using IsMode=std::uint8_t(*)(void*);void* sound=nullptr;
  if(mode && (*reinterpret_cast<IsMode* const*>(mode))[31](mode)==1)sound=data->GroundSound;
  else {mode=*engine::modes::Manager_Field<void*,0x38>();if(mode && (*reinterpret_cast<IsMode* const*>(mode))[30](mode)==1)sound=data->SpaceSound;}
  if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
 }
 void* event=events::Create_Production_Event();
 Store_Record_0x48_To_0x5c(event,type,static_cast<std::int32_t>(s->Object->Id),-1,0,-1,-1);
 Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);Clear_Text_Button_Entries_VV(self,1);
}
REIMPL_REPLACE(0x1403caae0,leaf::Begin_Production_YB);
bool Play_Timer_Warning_YB(void* self) {
 auto* s=static_cast<Timer_YB*>(self);auto* player=static_cast<Warning_Player_YB*>(Current_Pointer(::players::Primary_Field<void>()));
 if(!player || !player->Data)return false;auto* data=player->Data;
 void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner);if(!owner)return false;
 const auto rate=*engine::simulation::Synchronizer_Field<std::uint32_t,0x20>();
 const std::int32_t times[4]={static_cast<std::int32_t>(rate*60),static_cast<std::int32_t>(rate*30),static_cast<std::int32_t>(rate*15),static_cast<std::int32_t>(rate*5)};
 void* sound=nullptr;
 if(owner==player) {for(int i=0;i<4;++i)if(s->Remaining==times[i]){sound=data->Sounds[i].Sound;break;}}
 else if(Flag_Table_Is_Clear_For_Entry(owner,player)) {
  if(s->Remaining==times[0])sound=data->Sounds[5].Sound;if(s->Remaining==times[1])sound=data->Sounds[4].Sound;
  if(s->Remaining==times[2])sound=data->Sounds[6].Sound;if(s->Remaining==times[3])sound=data->Sounds[7].Sound;
 } else {
  if(!collision::Owners_Related(owner,player))return false;
  for(int i=0;i<4;++i)if(s->Remaining==times[i])sound=data->Sounds[8+i].Sound;
 }
 if(!sound)return false;Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);return true;
}
REIMPL_REPLACE(0x1403611f0,leaf::Play_Timer_Warning_YB);
void Remove_Production_Item_YB(void* self,std::int32_t kind,std::int32_t index,std::uint8_t refund) {
 auto* s=static_cast<Production_Queue_YB*>(self);if(static_cast<std::uint32_t>(kind)-2>1 || index<0)return;
 auto& items=s->Items[kind-2];if(index>=static_cast<std::int32_t>(items.Last-items.First))return;
 void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner);
 if(player && refund) {const float amount=reimpl::original<float(*)(void*)>(0x140499000)(items.First[index]);Player_Add_Credits_NF(player,amount,1);}
 if(s->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
  auto* type=items.First[index]->Type;
  if(type->CancelSpeech)Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),type->CancelSpeech);
  else {void* sound=type->SpaceCancel;if(!sound)sound=type->GroundCancel;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);}
 }
 auto** before_signal=items.First;void* signal=statics::Signal_Generator();
 Dispatch_Optional_Signal_UB(signal,player,3,reinterpret_cast<std::uintptr_t>(before_signal[index]));
 void* item=items.First[index];if(item) {
  // Signature from call site 0x14049894d: RCX=item, EDX=1; result ignored.
  using Release=void(*)(void*,std::uint32_t);(*reinterpret_cast<Release* const*>(item))[1](item,1);
 }
 auto** position=items.First+index;std::memmove(position,position+1,static_cast<std::size_t>(items.Last-(position+1))*8);--items.Last;
 if(items.Last!=items.First && index==0)Set_Registry_Value_And_Scaled(items.First[0]->State,items.First[0]->Scale);
}
REIMPL_REPLACE(0x140498820,leaf::Remove_Production_Item_YB);
void Siphon_Credits_YB(void* self) {
 auto* s=static_cast<Siphon_Event_YB*>(self);game_stl::Vector<void*> recipients{nullptr,nullptr,nullptr};
 auto count=[](){return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);};
 for(std::int32_t i=0;i<count();++i) {
  auto* player=static_cast<Credit_Player_YB*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
  if(player->Id!=s->Owner && Flag_Table_Is_Clear(player,s->Owner)) {
   if(recipients.Last==recipients.End)Insert_Qword_SV(&recipients,recipients.Last,&player);else *recipients.Last++=player;
  }
 }
 const auto size=static_cast<std::uint32_t>(recipients.Last-recipients.First);
 if(size) {
  auto* player=static_cast<Credit_Player_YB*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Owner));
  float amount=*engine::config::Game_Constants_Field<float,0x117ec>();if(!(player->Credits>amount))amount=player->Credits;
  const float share=amount/static_cast<float>(size);Player_Add_Credits_NF(player,-amount,1);
  for(std::uint32_t i=0;i<size;++i) {
   Player_Add_Credits_NF(recipients.First[i],share,1);
   if(Current_Pointer(::players::Primary_Field<void>())==recipients.First[i] && *audio::Audio_Constants_Field<void*,0x88>())Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x88>(),0.0f,0,0);
  }
 }
 if(recipients.First)game_stl::Deallocate_Bytes(recipients.First,static_cast<std::uint64_t>(recipients.End-recipients.First)*8);
}
REIMPL_REPLACE(0x140498cd0,leaf::Siphon_Credits_YB);
}

#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
namespace {
struct Mode_YB { void** Vtable; std::uint8_t Pad08[0x28]; void* Session; void* Scene; std::uint8_t Pad40[0x2f8]; void* Render; };
FIELD(Mode_YB,Vtable,0);FIELD(Mode_YB,Session,0x30);FIELD(Mode_YB,Scene,0x38);FIELD(Mode_YB,Render,0x338);
struct Shadow_YB { std::uint8_t Pad00[0x94]; std::uint8_t Enabled; std::uint8_t Pad95[0x1b]; float Alpha; std::uint8_t PadB4[4]; float Color[4]; std::uint8_t PadC8[0x18]; std::uint32_t Texture; };
FIELD(Shadow_YB,Enabled,0x94);FIELD(Shadow_YB,Alpha,0xb0);FIELD(Shadow_YB,Color,0xb8);FIELD(Shadow_YB,Texture,0xe0);
struct Shadow_Panel_YB { std::uint8_t Pad00[0x20b2]; std::uint8_t Active; std::uint8_t Pad20B3[0xd]; Shadow_YB* Blob; };
FIELD(Shadow_Panel_YB,Active,0x20b2);FIELD(Shadow_Panel_YB,Blob,0x20c0);
struct Shadow_Data_YB { std::uint8_t Pad00[0x2000]; void* Sound; std::uint8_t Pad2008[0x6d0]; game_stl::String Texture; };
FIELD(Shadow_Data_YB,Sound,0x2000);FIELD(Shadow_Data_YB,Texture,0x26d8);
struct Shadow_Player_YB { std::uint8_t Pad[0x68]; Shadow_Data_YB* Data; };
FIELD(Shadow_Player_YB,Data,0x68);
struct Slice_YB { void* Object; float Price; float Chance; };
FIELD(Slice_YB,Object,0);FIELD(Slice_YB,Price,8);FIELD(Slice_YB,Chance,0xc);static_assert(sizeof(Slice_YB)==16);
struct Ability_Group_YB { std::uint8_t Pad00[8]; Heal_Object_YB** First; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Ability_Group_YB,First,8);FIELD(Ability_Group_YB,Count,0x10);static_assert(sizeof(Ability_Group_YB)==24);
using Ability_Callback_YB=void(*)(void*,std::uint32_t,std::int32_t,std::uint32_t,float,float,std::uint8_t,std::uint8_t);
struct Ability_Panel_YB { std::uint8_t Pad00[0x18c0]; Ability_Group_YB Groups[77]; std::uint8_t Pad1FF8[0xbb]; std::uint8_t Invoked; std::uint8_t Pad20B4[0x7b4]; Ability_Callback_YB Invoke; };
FIELD(Ability_Panel_YB,Groups,0x18c0);FIELD(Ability_Panel_YB,Invoked,0x20b3);FIELD(Ability_Panel_YB,Invoke,0x2868);
struct Ability_Object_YB { std::uint8_t Pad[0x348]; std::uint8_t Owner; };
FIELD(Ability_Object_YB,Owner,0x348);
struct Ability_Record_YB { std::uint8_t Pad00[0x20]; float Value; std::uint8_t Pad24[0x64]; std::uint32_t Id; std::uint8_t Pad8C[0x1c]; float Range; };
FIELD(Ability_Record_YB,Value,0x20);FIELD(Ability_Record_YB,Id,0x88);FIELD(Ability_Record_YB,Range,0xa8);
struct Retreat_Panel_YB { std::uint8_t Pad[0x20b0]; std::uint8_t Enabled; std::uint8_t Pad20B1[0x7ef]; void (*Callback)(); };
FIELD(Retreat_Panel_YB,Enabled,0x20b0);FIELD(Retreat_Panel_YB,Callback,0x28a0);
struct Retreat_Button_YB { std::uint8_t Pad00[0xac]; std::uint32_t StateA; std::uint8_t PadB0[4]; std::uint32_t StateB; std::uint8_t PadB8[8]; std::uint8_t Flags; };
FIELD(Retreat_Button_YB,StateA,0xac);FIELD(Retreat_Button_YB,StateB,0xb4);FIELD(Retreat_Button_YB,Flags,0xc0);
struct Retreat_Session_YB { std::uint8_t Pad[0x1c]; std::int32_t Owner; };
FIELD(Retreat_Session_YB,Owner,0x1c);
struct Retreat_Item_YB { std::uint8_t Pad[0x18]; void* Group; };
FIELD(Retreat_Item_YB,Group,0x18);
struct Retreat_Object_YB { std::uint8_t Pad[0x2b8]; void* Data; };
FIELD(Retreat_Object_YB,Data,0x2b8);
struct Retreat_Data_YB { std::uint8_t Pad[0x2130]; Warning_Slot_YB Sounds[4]; };
FIELD(Retreat_Data_YB,Sounds,0x2130);
struct Retreat_Player_YB { std::uint8_t Pad[0x68]; Retreat_Data_YB* Data; };
FIELD(Retreat_Player_YB,Data,0x68);
std::int32_t Mode_Kind_YB(void* mode) {
 // Signature from call sites 0x1402e7a74/0x14030e345/0x14030e4e4:
 // RCX=mode, EAX=mode kind; other volatile registers are undefined.
 using Query=std::int32_t(*)(void*);return (*reinterpret_cast<Query* const*>(mode))[28](mode);
}
void* Object_Interface_YB(void* object,std::uint32_t id) {
 // Signature from call sites 0x1402e09a2/0x1402e09ef/0x1402e0a2b/0x1402e0a85:
 // RCX=object, EDX=interface ID, full RAX read as a pointer.
 using Get=void*(*)(void*,std::uint32_t);return (*reinterpret_cast<Get* const*>(object))[2](object,id);
}
}
namespace leaf {
void Toggle_Shadow_Blob_YB(void* self,std::uint8_t disable) {
 auto* s=static_cast<Shadow_Panel_YB*>(self);const auto old=s->Active;
 if(disable) {if(!old)return;s->Active=0;}else s->Active=static_cast<std::uint8_t>(old==0);
 if(old) {
  if(s->Blob) {
   auto* mode=*engine::modes::Manager_Field<Mode_YB*,0x38>();if(mode && mode->Render)Remove_Reference_NT(mode->Render,s->Blob);
   if(s->Blob) {
    // Signature from call site 0x1402e79b5: RCX=blob only, result ignored.
    using Release=void(*)(void*);(*reinterpret_cast<Release* const*>(s->Blob))[1](s->Blob);s->Blob=nullptr;
   }
  }
  auto* player=static_cast<Shadow_Player_YB*>(Current_Pointer(::players::Primary_Field<void>()));
  if(player && player->Data->Sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),player->Data->Sound,0.0f,0,0);return;
 }
 if(s->Blob)return;auto* mode=*engine::modes::Manager_Field<Mode_YB*,0x38>();void* scene=mode->Scene;if(!scene)return;
 const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 reimpl::original<void(*)(void*,std::int32_t)>(0x1404953d0)(scene,owner);
 mode=*engine::modes::Manager_Field<Mode_YB*,0x38>();const auto kind=mode?Mode_Kind_YB(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 mode=*engine::modes::Manager_Field<Mode_YB*,0x38>();if(kind!=1 || !mode || !mode->Render)return;void* render=mode->Render;
 auto* player=static_cast<Shadow_Player_YB*>(Current_Pointer(::players::Primary_Field<void>()));
 const auto texture=static_cast<std::int32_t>(Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&player->Data->Texture));if(texture<=0)return;
 void* memory=game_stl::Game_New(0x148);auto* blob=memory?static_cast<Shadow_YB*>(Construct_Shadow_Blob_TY(memory)):nullptr;
 if(s->Blob!=blob) {
  if(s->Blob) { // Signature from call site 0x1402e7b0c: RCX=old blob only.
   using Release=void(*)(void*);(*reinterpret_cast<Release* const*>(s->Blob))[1](s->Blob);
  }
  s->Blob=blob;if(blob) { // Signature from call site 0x1402e7b21: RCX=new blob only.
   using AddRef=void(*)(void*);(*reinterpret_cast<AddRef* const*>(blob))[0](blob);
  }
 }
 s->Blob->Texture=static_cast<std::uint32_t>(texture);float color[4];
 auto* c=engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,1.0f,1.0f,1.0f,1.0f);
 std::memcpy(s->Blob->Color,c,16);
 s->Blob->Alpha=1.0f;s->Blob->Enabled=1;Set_Byte_2c_Unless_Owner_Thread(s->Blob,0);Append_Child_And_Set_Owner_BS(render,s->Blob);
}
REIMPL_REPLACE(0x1402e7950,leaf::Toggle_Shadow_Blob_YB);
void Confirm_Slice_YB() {
 if(*reimpl::at<std::uint32_t>(0x140a11f24)==0x3fffff)return;auto name=Heap_Text_YB(0x140817768,0x11);
 const auto index=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f20),&name);Free_Text_YB(&name);
 auto* first=*reimpl::at<Slice_YB*>(0x140a62240);auto* last=*reimpl::at<Slice_YB*>(0x140a62248);
 if(index<0 || index>=static_cast<std::int32_t>(last-first))return;auto* item=first+index;if(!item->Object)return;
 if(0.0f>=item->Chance) {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return;}
 auto* player=static_cast<Credit_Player_YB*>(Current_Pointer(::players::Primary_Field<void>()));
 if(item->Price>player->Credits) {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return;}
 const bool single=((*reimpl::at<std::uintptr_t>(0x140a62248)-*reimpl::at<std::uintptr_t>(0x140a62240))&~std::uintptr_t{15})==16;
 void* event=game_stl::Game_New(0x158);if(event)event=SpecialAbilityEvent_Construct_QE(event);
 reimpl::original<void(*)(void*,const void*,std::uint8_t,std::uint32_t,float,void*)>(0x1404b5480)(event,item,single,*reimpl::at<std::uint32_t>(0x140a11f24),*reimpl::at<float>(0x140a62234),*reimpl::at<void*>(0x140a62238));
 Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);auto sound=Heap_Text_YB(0x140817780,0x19);
 Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);Free_Text_YB(&sound);
 auto* mode=*engine::modes::Manager_Field<GUI_Manager_YB*,0x38>();Post_Generic_Story_Trigger_UR(mode->Events,reimpl::at<const char>(0x14081779c));Close_Slice_Selection_Dialog();
}
REIMPL_REPLACE(0x1400f5d10,leaf::Confirm_Slice_YB);
void Invoke_Ability_Target_YB(void* self,std::int32_t ability,std::uint32_t argument) {
 auto* s=static_cast<Ability_Panel_YB*>(self);if(static_cast<std::uint32_t>(ability)-1>=0x4c)return;
 auto& group=s->Groups[ability];if(group.Count<=0)return;bool found=false;Heal_Object_YB* object=nullptr;
 for(std::int32_t i=0;i<group.Count;++i) {
  object=group.First[i];
  if(object->Owner!=0xff) {
   void* component=Object_Interface_YB(object,0x46);if(!component)return;
   if(Slot_Value_Nonpositive(component,ability))goto invoke;
  }else if(static_cast<Ability_Object_YB*>(static_cast<void*>(object))->Owner!=0xff && !engine::ability::Flag2a(engine::ability::Table_As<void>(),ability)) {
   void* container=Object_Interface_YB(object,0x16);std::int32_t j=0;
   auto count=collision::Interface_Member_Count(container);
   while(j<count && !found) {
    void* child=collision::Interface_Member_At(container,j);
    if(child && static_cast<Heal_Object_YB*>(child)->Owner!=0xff) {
     void* component=Object_Interface_YB(child,0x46);if(!component)break;
     if(Slot_Value_Nonpositive(component,ability)) {found=true;break;}
    }
    ++j;count=collision::Interface_Member_Count(container);
   }
  }
 }
 if(!found) {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return;}
invoke:
 if(Object_Interface_YB(object,0x16)) {if(!object->Link)return;object=static_cast<Heal_Object_YB*>(Get_First_Node_Link(object->Link));if(!object)return;}
 if(!Has_Unit_Ability_VO(object,ability))return;
 auto* record=static_cast<Ability_Record_YB*>(Scan_Records_From_Index_Entry(object,ability));if(!record)return;
 std::uint8_t first=0,second=1;
 switch(ability) {case 5:case 0x32:case 0x43:case 0x4a:first=1;second=0;break;case 0x2a:case 0x2f:first=1;break;case 0x49:second=0;break;default:break;}
 // Signature from call site 0x1402e0b5a: RCX=&group, EDX=id,
 // R8D=ability, R9D=argument; stack float,float,byte,byte.
 s->Invoke(&group,record->Id,ability,argument,record->Value,record->Range,first,second);s->Invoked=1;
}
REIMPL_REPLACE(0x1402e0920,leaf::Invoke_Ability_Target_YB);
void Request_Retreat_YB(void* self) {
 auto* s=static_cast<Retreat_Panel_YB*>(self);if(!s->Enabled){Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return;}
 auto mode=[](){return *engine::modes::Manager_Field<Mode_YB*,0x38>();};if(!mode() || Mode_Kind_YB(mode())!=2)return;
 const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());void* session=mode()->Session;if(!session)return;
 auto* button=reinterpret_cast<Retreat_Button_YB*>(leaf_c::Global_Table72_Value(0xe8));
 if(::collision::Session_Has_Owner(session)) {
  if(static_cast<Retreat_Session_YB*>(session)->Owner==owner) {reimpl::original<void(*)(void*,std::int32_t)>(0x1403408b0)(session,owner);button->Flags&=0xef;button->StateB=0;button->StateA=0;}return;
 }
 auto* item=static_cast<Retreat_Item_YB*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),mode()));void* object=nullptr;
 if(item) {auto* key=static_cast<std::uint32_t*>(Get_Item_470_If_Count_Positive_Entry(item->Group));if(key)object=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),mode(),*key);}
 std::uint8_t available=0;
 if(mode() && *engine::tutorial::Field<std::uint8_t>(0x72) && object) {
  auto* o=static_cast<Retreat_Object_YB*>(object);
  if(reimpl::original<bool(*)(void*,void*)>(0x1402b0470)(o->Data,object)) {
   available=static_cast<std::uint8_t>(Has_Pending_Contained_Object_OH(o->Data));available|=static_cast<std::uint8_t>(Has_Object_Theater_Entry_CM(engine::tutorial::Field<void>(0x0),object,0));
  }else if(reimpl::original<bool(*)(void*,void*)>(0x1402b0310)(o->Data,object))available=Has_Object_Theater_Entry_CM(engine::tutorial::Field<void>(0x0),object,1);
 }
 if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && !Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && !reimpl::original<bool(*)(void*,void*)>(0x1404472a0)(engine::tutorial::Field<void>(0x0),object) && !available) {
  // Signature from call site 0x14030e4ca: no argument registers remain defined after 0x1404472a0.
  if(s->Callback)s->Callback();return;
 }
 if(!mode() || Mode_Kind_YB(mode())!=2)return;
 const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());Post_Generic_Story_Trigger_UR(reinterpret_cast<GUI_Manager_YB*>(mode())->Events,"retreat_clicked");
 session=mode()->Session;if(!session)return;
 const auto result=Request_Retreat_TE(session,current,1);
 if(result) {
  auto* player=static_cast<Retreat_Player_YB*>(Current_Pointer(::players::Primary_Field<void>()));void* sound=player->Data->Sounds[0].Sound;
  if(result==3 || result==4 || result==6) {player=static_cast<Retreat_Player_YB*>(Current_Pointer(::players::Primary_Field<void>()));sound=player->Data->Sounds[result==3?1:result==4?2:3].Sound;}
  if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
 }
 // Signature from call site 0x14030e5eb: RCX=button, EDX=0, R8B=1,
 // XMM3=0.5f, stack dword=3; result ignored.
 using Animate=void(*)(void*,std::uint32_t,std::uint8_t,float,std::uint32_t);
 (*reinterpret_cast<Animate* const*>(button))[36](button,0,1,0.5f,3);
}
REIMPL_REPLACE(0x14030e2f0,leaf::Request_Retreat_YB);
}

#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include <intrin.h>
namespace {
// GUI event payload, as initialized in 0x1401eaa80 and 0x1401f19e0.
#pragma pack(push,4)
struct GUI_Event_YB { std::int32_t Kind; std::uint32_t Padding04; game_stl::String Name; std::uint8_t Flag; std::uint8_t Padding29[3]; std::uint32_t Values[4]; std::uint32_t Padding3C; game_stl::WString Text; std::uint64_t Extra[2]; };
struct GUI_Input_YB { std::int32_t Kind; std::uint32_t Values[2]; std::uint8_t Flag; std::uint8_t Padding0D[3]; std::uint64_t Value10; std::uint32_t Value18; std::uint32_t Padding1C; game_stl::WString Text; };
#pragma pack(pop)
FIELD(GUI_Event_YB,Kind,0);FIELD(GUI_Event_YB,Name,8);FIELD(GUI_Event_YB,Flag,0x28);FIELD(GUI_Event_YB,Values,0x2c);FIELD(GUI_Event_YB,Text,0x40);FIELD(GUI_Event_YB,Extra,0x60);static_assert(sizeof(GUI_Event_YB)==0x70);
FIELD(GUI_Input_YB,Values,4);FIELD(GUI_Input_YB,Value10,0x10);FIELD(GUI_Input_YB,Value18,0x18);FIELD(GUI_Input_YB,Kind,0);FIELD(GUI_Input_YB,Flag,0xc);FIELD(GUI_Input_YB,Text,0x20);static_assert(sizeof(GUI_Input_YB)==0x40);
struct GUI_Control_YB;
struct GUI_Node_YB { GUI_Node_YB* Next; GUI_Node_YB* Prev; GUI_Control_YB* Control; };
FIELD(GUI_Node_YB,Next,0);FIELD(GUI_Node_YB,Control,0x10);
struct GUI_Parent_YB { std::uint8_t Pad[0xc8]; GUI_Node_YB* Head; };
FIELD(GUI_Parent_YB,Head,0xc8);
struct GUI_Control_YB { void** Vtable; std::uint32_t Id; std::uint8_t Pad0C[4]; game_stl::String Name; std::uint32_t Kind; std::uint8_t Pad34[0x44]; std::uint8_t Enabled; std::uint8_t Pad79[7]; GUI_Parent_YB* Parent; std::uint8_t Pad88[8]; std::uint8_t Clickable; std::uint8_t Pad91[7]; std::uint8_t Selected; std::uint8_t Pad99[3]; std::uint32_t Group; std::uint8_t PadA0[8]; std::uint8_t Texture[0x158]; std::uint32_t SelectedRect[4]; std::uint32_t NormalRect[4]; std::uint8_t Pad220[0x10]; std::uint32_t HoverRect[4]; std::uint8_t Pad240[0x69]; std::uint8_t HoverSound; };
FIELD(GUI_Control_YB,Vtable,0);FIELD(GUI_Control_YB,Id,8);FIELD(GUI_Control_YB,Name,0x10);FIELD(GUI_Control_YB,Kind,0x30);FIELD(GUI_Control_YB,Enabled,0x78);FIELD(GUI_Control_YB,Parent,0x80);FIELD(GUI_Control_YB,Clickable,0x90);FIELD(GUI_Control_YB,Selected,0x98);FIELD(GUI_Control_YB,Group,0x9c);FIELD(GUI_Control_YB,Texture,0xa8);FIELD(GUI_Control_YB,SelectedRect,0x200);FIELD(GUI_Control_YB,NormalRect,0x210);FIELD(GUI_Control_YB,HoverRect,0x230);FIELD(GUI_Control_YB,HoverSound,0x2a9);
void Construct_GUI_Event_YB(GUI_Event_YB* e,std::int32_t kind,GUI_Control_YB* control) {
 e->Kind=kind;e->Name.Pointer=nullptr;e->Name.Size=0;e->Name.Capacity=15;e->Flag=0;
 for(auto& v:e->Values)v=0;e->Text.Pointer=nullptr;e->Text.Size=0;e->Text.Capacity=7;e->Extra[0]=0;e->Extra[1]=0;
 if(&e->Name!=&control->Name)leaf::Assign_String_TA(&e->Name,control->Name.c_str(),control->Name.Size);
}
void Destroy_GUI_Event_YB(GUI_Event_YB* e) {
 e->Kind=-1;e->Name.Size=0;(e->Name.Capacity>=16?e->Name.Pointer:e->Name.Buffer)[0]=0;e->Flag=0;
 for(auto& v:e->Values)v=0;e->Extra[0]=0;e->Extra[1]=0;e->Text.Size=0;(e->Text.Capacity>=8?e->Text.Pointer:e->Text.Buffer)[0]=0;
 Free_Text_YB(&e->Text);e->Text.Size=0;e->Text.Capacity=7;e->Text.Buffer[0]=0;Free_Text_YB(&e->Name);
}
void Dispatch_GUI_Event_YB(GUI_Control_YB* control,GUI_Event_YB* event) {
 // Signature from call sites 0x1401eab2c/0x1401ead22/0x1401f1b4d:
 // RCX=event; control->Parent holds the dispatch table itself, not a receiver.
 using Dispatch=void(*)(GUI_Event_YB*);reinterpret_cast<Dispatch*>(control->Parent)[29](event);
}
void Set_Control_Rect_YB(GUI_Control_YB* s,const std::uint32_t* rect) {leaf::Set_Texture_Pixel_Rect_BQ(s->Texture,rect[0],rect[1],rect[2],rect[3]);}
struct Visibility_Manager_YB { std::uint8_t Pad[0x68]; std::int32_t Count; };
FIELD(Visibility_Manager_YB,Count,0x68);
struct Visibility_Mode_YB { void** Vtable; std::uint8_t Pad08[0x10]; Visibility_Manager_YB* Objects; };
FIELD(Visibility_Mode_YB,Vtable,0);FIELD(Visibility_Mode_YB,Objects,0x18);
struct Visibility_YB { std::uint8_t Pad00[0x20]; std::uint8_t Limit[8]; Visibility_Mode_YB* Mode; std::uint8_t Pad30[5]; std::uint8_t Limited; std::uint8_t All; };
FIELD(Visibility_YB,Limit,0x20);FIELD(Visibility_YB,Mode,0x28);FIELD(Visibility_YB,Limited,0x35);FIELD(Visibility_YB,All,0x36);
struct Visibility_Type_YB { std::uint8_t Pad00[0x58]; std::uint8_t AlwaysA; std::uint8_t AlwaysB; std::uint8_t Attacker; std::uint8_t Defender; std::uint8_t Pad5C[0x1d9c]; float Radius; };
FIELD(Visibility_Type_YB,AlwaysA,0x58);FIELD(Visibility_Type_YB,AlwaysB,0x59);FIELD(Visibility_Type_YB,Attacker,0x5a);FIELD(Visibility_Type_YB,Defender,0x5b);FIELD(Visibility_Type_YB,Radius,0x1df8);
struct Visibility_Object_YB { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5C[0x1c]; float Position[3]; std::uint8_t Pad84[0x214]; Visibility_Type_YB* Type; std::uint8_t Pad2A0[0xa1]; std::uint8_t Allegiance; };
FIELD(Visibility_Object_YB,Owner,0x58);FIELD(Visibility_Object_YB,Position,0x78);FIELD(Visibility_Object_YB,Type,0x298);FIELD(Visibility_Object_YB,Allegiance,0x341);
struct Battle_Sides_YB { std::uint32_t Key; std::int32_t Attacker; std::int32_t Defender; };
FIELD(Battle_Sides_YB,Attacker,4);FIELD(Battle_Sides_YB,Defender,8);
}
namespace leaf {
void Handle_Button_Highlight_YB(void* self,const void* event) {
    engine::ui::Handle_Custom_Image_Event(self,event);
}
REIMPL_REPLACE(0x1401eaa80,leaf::Handle_Button_Highlight_YB);
void Handle_Radio_Button_YB(void* self,const void* event) {engine::ui::Handle_Radio_Event(self,event);}
REIMPL_REPLACE(0x1401f19e0,leaf::Handle_Radio_Button_YB);
void Update_Mode_Visibility_YB(void* self) {
 auto* s=static_cast<Visibility_YB*>(self);std::int32_t attacker=-1,defender=-1;
 auto* item=static_cast<Retreat_Item_YB*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),s->Mode));
 if(item) {auto* sides=static_cast<Battle_Sides_YB*>(Mode_Kind_YB(s->Mode)==2?Get_Item_470_If_Count_Positive_Entry(item->Group):Get_Head_If_Count_Entry(item->Group));if(sides){defender=sides->Defender;attacker=sides->Attacker;}}
 auto* cells=&engine::visibility::Cell_Scratch();
 for(std::int32_t i=0;i<s->Mode->Objects->Count;++i) {
  auto* object=static_cast<Visibility_Object_YB*>(Cached_List_Element_At_Entry(s->Mode->Objects,i));auto* type=object->Type;auto owner=object->Owner;std::uint8_t force=0;
  if(type->Attacker && attacker!=-1){owner=attacker;force=1;}else if(type->Defender && defender!=-1){owner=defender;force=1;}
  bool always=type->AlwaysA || type->AlwaysB;
  if(!always && !force && !Object_Interface_YB(object,0x18))continue;
  if(!Object_Interface_YB(object,1) && !always && !force)continue;
  if(cells->Last!=cells->First)cells->Last=cells->First;
  Update_Object_Visibility_Radius_XQ(s->Mode,owner,object,reinterpret_cast<std::uintptr_t>(cells),force);
  const float radius=object->Type->Radius;if(radius==0.0f || owner!=defender || attacker==-1)continue;
  // Signature from call site 0x1403c039f: RCX=mode, EDX=owner, full RAX pointer.
  using Get=void*(*)(void*,std::int32_t);void* player=(*reinterpret_cast<Get* const*>(s->Mode))[68](s->Mode,owner);
  if(object->Allegiance!=0xff && (!player || !engine::calculation::Player_Eligibility(player)))continue;
  void* flags=Indexed_Element_Or_Null_Entry(s->Mode,attacker);if(cells->Last!=cells->First)cells->Last=cells->First;
  Apply_Scaled_Player_Effect_PN(s->Mode,attacker,object->Position,radius,0.0f,reinterpret_cast<std::uint64_t>(cells));
  engine::visibility::Clear_Table_At_Indices(flags,cells);
 }
 if(!s->All && (!s->Limited || !leaf_h::Span_Sum_Within_Global_Limit(reinterpret_cast<const leaf_h::IntSpan*>(s->Limit))) && attacker!=-1 && defender!=-1) {
  void* attack=Indexed_Element_Or_Null_Entry(s->Mode,attacker);void* defend=Indexed_Element_Or_Null_Entry(s->Mode,defender);Update_Flag_Arrays(defend,attack);return;
 }
 auto count=[](){return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);};
 for(std::int32_t i=0;i<count();++i) {auto* player=static_cast<Credit_Player_YB*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));void* flags=Indexed_Element_Or_Null_Entry(s->Mode,player->Id);if(flags)Update_Flag_Arrays(flags,nullptr);}
}
REIMPL_REPLACE(0x1403c01e0,leaf::Update_Mode_Visibility_YB);
}

#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
namespace {
// GUIGadgetVScrollbarClass, slot 14 (0x1401ecb90).
struct Scrollbar_YB {
 std::uint8_t Pad00[0x78]; std::uint8_t Enabled; std::uint8_t Pad79[0x17]; std::uint8_t Dragging; std::uint8_t Pad91[7]; float Value; std::uint8_t Active; std::uint8_t Pad9D[3]; void* Target; std::uint8_t UpdatingTarget; std::uint8_t PadA9[0x1f];
 std::uint8_t Thumb[0x90]; std::uint8_t FirstButton[0x90]; std::uint8_t SecondButton[0x90];
 std::uint32_t Rects[6][4]; std::uint8_t Pad2D8[0x60]; float Regions[3][4]; std::uint8_t Hover; std::uint8_t Pad369[3]; std::int32_t State;
};
FIELD(Scrollbar_YB,Enabled,0x78);FIELD(Scrollbar_YB,Dragging,0x90);FIELD(Scrollbar_YB,Value,0x98);FIELD(Scrollbar_YB,Active,0x9c);FIELD(Scrollbar_YB,Target,0xa0);FIELD(Scrollbar_YB,UpdatingTarget,0xa8);FIELD(Scrollbar_YB,Thumb,0xc8);FIELD(Scrollbar_YB,FirstButton,0x158);FIELD(Scrollbar_YB,SecondButton,0x1e8);FIELD(Scrollbar_YB,Rects,0x278);FIELD(Scrollbar_YB,Regions,0x338);FIELD(Scrollbar_YB,Hover,0x368);FIELD(Scrollbar_YB,State,0x36c);
void Empty_GUI_Input_YB(GUI_Input_YB* e,std::int32_t kind) {e->Kind=kind;e->Values[0]=0;e->Values[1]=0;e->Flag=0;e->Value10=0;e->Value18=0;e->Text.Pointer=nullptr;e->Text.Size=0;e->Text.Capacity=7;}
void Destroy_GUI_Input_YB(GUI_Input_YB* e) {e->Kind=-1;e->Values[0]=0;e->Values[1]=0;e->Flag=0;e->Value10=0;e->Value18=0;e->Text.Size=0;(e->Text.Capacity>=8?e->Text.Pointer:e->Text.Buffer)[0]=0;Free_Text_YB(&e->Text);}
void Scrollbar_Position_YB(Scrollbar_YB* s) {
 // Signatures from call sites 0x1401ecc26/0x1401ecc36 and the kind-0xe path:
 // RCX=thumb; slot14 returns XMM0; captured slot2 receives XMM1/XMM2.
 using Get=float(*)(void*);using Set=void(*)(void*,float,float);
 auto* captured=*reinterpret_cast<Set**>(s->Thumb);
 float y=engine::ui::Vertical_Scrollbar_Thumb_Y(s);
 float x=(*reinterpret_cast<Get**>(s->Thumb))[14](s->Thumb);
 captured[2](s->Thumb,x,y);
}
}
namespace leaf {
void Handle_Vertical_Scrollbar_YB(void* self,const void* event) {
 auto* s=static_cast<Scrollbar_YB*>(self);auto* input=static_cast<const GUI_Input_YB*>(event);
 if(input->Kind==0x17) {float value;std::memcpy(&value,&input->Value18,4);value=value>0.0f?value:0.0f;value=value<1.0f?value:1.0f;s->Value=value;
  if(s->Target) {value=value>0.0f?value:0.0f;s->UpdatingTarget=1;value=value<1.0f?value:1.0f;try{Set_Listbox_Scroll_Fraction_NL(s->Target,value);}catch(...){s->UpdatingTarget=0;throw;}s->UpdatingTarget=0;}Scrollbar_Position_YB(s);
 }
 if(!s->Active || !s->Enabled)return;
 auto hit=[&](int region){return Point_In_Rect_Inclusive_U(self,reinterpret_cast<const float*>(input->Values),s->Regions[region]);};
 auto rect=[&](void* target,const std::uint32_t* r){Set_Texture_Pixel_Rect_BQ(target,r[0],r[1],r[2],r[3]);};
 auto defaults=[&](){rect(s->FirstButton,s->Rects[0]);rect(s->SecondButton,s->Rects[3]);};
 auto kind=input->Kind;
 if(kind==0) {
  if(s->Enabled!=1)defaults();
  else if(!s->Dragging) {
   void* target=s->Target;s->State=0;
   if(target) {std::int32_t code=-1;if(hit(2)==1)code=0x1b;else if(hit(1))code=0x1a;
    if(code!=-1){GUI_Input_YB packet{};Empty_GUI_Input_YB(&packet,code);engine::ui::Control_Wide_Guard owned(packet.Text);
     // Signature from call sites 0x1401ecd31/0x1401ece0a: RCX=target, RDX=packet; ignored result.
     using Handle=void(*)(void*,GUI_Input_YB*);(*reinterpret_cast<Handle**>(target))[14](target,&packet);}
   }
   if(hit(0))defaults();else if(hit(1)){rect(s->FirstButton,s->Rects[2]);rect(s->SecondButton,s->Rects[3]);}
   else {std::uint32_t r[4];r[2]=s->Rects[0][2];r[3]=s->Rects[0][3];bool second=hit(2);r[0]=s->Rects[0][0];r[1]=s->Rects[0][1];rect(s->FirstButton,r);rect(s->SecondButton,s->Rects[second?5:3]);}
  }
 }else if(kind==0xe)Scrollbar_Position_YB(s);
 else if((kind==1 || kind==0x10) && s->Enabled==1) {
  s->State=-1;
  // Signature from call sites 0x1401ecf14-0x1401ecf45: RCX=texture, XMM0 read as float.
  using Get=float(*)(void*);auto get=[](void* o,int slot){return (*reinterpret_cast<Get**>(o))[slot](o);};
  float top=get(s->Thumb,15);top-=get(s->FirstButton,15);float width=get(s->Thumb,16),height=get(s->Thumb,17);
  const bool dragging=s->Dragging==1;
  if(dragging){s->Value=GUIGadgetVScrollbarClass_Get_Fraction_OZ(self);Notify_Scroll_Value(self);}
  float x,y;std::memcpy(&x,&input->Values[0],4);std::memcpy(&y,&input->Values[1],4);
  const bool outside=!(x>=0.0f) || !(y>=top) || x>width || y>height+top;
  if(!outside)defaults();else if(!dragging){if(hit(1)){rect(s->FirstButton,s->Rects[1]);rect(s->SecondButton,s->Rects[3]);}else if(hit(2)){rect(s->FirstButton,s->Rects[0]);rect(s->SecondButton,s->Rects[4]);}}
 }else if(kind==0x14) {if(s->Enabled==1){s->Hover=0;if(!s->Dragging)defaults();}else defaults();}
 else if(kind==0x13) {if(s->Enabled==1)s->Hover=1;else defaults();}
 else if(kind!=0xf && kind!=0x11)defaults();
 if(input->Kind==0) {if(s->Enabled!=1)return;if(hit(2)!=1 && hit(2)!=1)return;engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Press");}
 if(input->Kind==0x13 && s->Enabled==1 && (hit(2)==1 || hit(1)==1)){engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Hilight");}
}
REIMPL_REPLACE(0x1401ecb90,leaf::Handle_Vertical_Scrollbar_YB);
}

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
namespace {
const std::string* Narrow_View_YB(const game_stl::String* s){return reinterpret_cast<const std::string*>(s);}
struct Tutorial_Records_YB {
    game_stl::Vector<void*> Values{};
    ~Tutorial_Records_YB() { if (Values.First) game_stl::Free_Storage(&Values); }
};
}
namespace leaf {
void Open_Tutorial_Map_Dialog_YB() {
    auto& menu = engine::ui::Tutorial_Menu();
    if (menu.Dialog != -1) return;
    void* gui = engine::ui::Primary_GUI_Manager();
    const std::string name("IDD_SELECT_TUTORIAL_DIALOG"), close("IDC_DIALOG_CLOSE_BUTTON"),
                      list("IDC_STAGING_MAP_LIST");
    menu.Dialog = static_cast<std::int32_t>(Create_Named_Dialog_UZ(
        gui, &name, reinterpret_cast<void*>(&Handle_Staging_Map_Event_ABM), 0, 1, 1.0f, 1));
    if (menu.Dialog == -1) { Show_Main_Menu_AAY(); return; }
    Set_Gadget_Visible_NY(gui, menu.Dialog, &close, 0);
    auto* style = static_cast<engine::ui::Dialog_Style*>(Find_Override_Record_KW(gui, menu.Dialog, &list, 11));
    if (!style) throw std::runtime_error("Missing tutorial list style");
    float normal[4], selected[4];
    Copy_Float4(normal, style->Foreground);
    Copy_Float4(selected, style->Background);
    Tutorial_Records_YB records;
    Collect_Selected_Objects_UC(engine::resources::Campaigns(), &records.Values, 0, 0);
    for (auto** it = records.Values.First; it != records.Values.Last; ++it) {
        auto* map = static_cast<engine::resources::Campaign_Record*>(*it);
        if (!map || !map->Flag260) continue; // CampaignDataClass::Tutorial
        const auto index = static_cast<std::uint32_t>(menu.Maps.size());
        const bool played = Contains_Integer_Text_TW(&player_profile::Global(), map->Id);
        const char* icon = played ? "checked_box.tga" : "i_dialogue_blank.tga";
        menu.Maps.push_back(map);
        game_stl::WString label{};
        engine::ui::Control_Wide_Guard cleanup(label);
        Get_Localized_Name_VV(map, &label);
        Dispatch_Named_Dialog_Entry_Thunk(gui, menu.Dialog, &list, &label, index, normal, selected,
                                          index, 0, 0, reinterpret_cast<std::uintptr_t>(icon));
    }
    Sort_Dialog_Control_Preserve_Selection_XV(gui, menu.Dialog, &list,
        reinterpret_cast<void*>(&statics::Compare_Wide_Names_No_Case), 1);
    if (!menu.Maps.empty()) {
        engine::ui::Select_Named_Listbox_Row(gui, menu.Dialog, &list, 0);
        Refresh_Staging_Map_Description_CW();
    }
}
REIMPL_REPLACE(0x1400e4300,leaf::Open_Tutorial_Map_Dialog_YB);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
namespace {
struct Save_Row_YB {game_stl::WString Text;float FirstColor[4];float SecondColor[4];std::uint32_t Weight;std::uint32_t Padding44;void* Attachment;};
FIELD(Save_Row_YB,Text,0);FIELD(Save_Row_YB,FirstColor,0x20);FIELD(Save_Row_YB,SecondColor,0x30);FIELD(Save_Row_YB,Weight,0x40);FIELD(Save_Row_YB,Attachment,0x48);static_assert(sizeof(Save_Row_YB)==0x50);
void Assign_Narrow_YB(game_stl::String* s,const char* source,std::uint64_t length){leaf::Assign_String_TA(s,source,length);}
void Append_Save_Row_YB(game_stl::Vector<Save_Row_YB>* rows,Save_Row_YB* row) {if(rows->Last==rows->End)leaf::Insert_Record80_SU(rows,rows->Last,row);else{engine::ui::Copy_Listbox_Column(rows->Last,row);++rows->Last;}}
void Add_Save_Row_YB(std::uintptr_t dialogAddress,const game_stl::WString* title,const SYSTEMTIME* timestamp,std::int32_t id,std::int32_t sortIndex,std::uint32_t weight,const game_stl::Vector<std::int32_t>* source=nullptr,std::uint32_t sourceIndex=0) {
 game_stl::Vector<Save_Row_YB> rows{nullptr,nullptr,nullptr};Save_Row_YB row;engine::ui::Construct_Listbox_Column(&row);
 leaf::Assign_Wide_Text_TC(&row.Text,title->c_str(),title->Size);row.Weight=0;Append_Save_Row_YB(&rows,&row);
 char buffer[64]{};
 // IAT slots 0x1407fd1d0=GetDateFormatA, 0x1407fd338=GetTimeFormatA.
 using Format=int(WINAPI*)(LCID,DWORD,const SYSTEMTIME*,LPCSTR,LPSTR,int);
 if(!(*reimpl::at<Format>(reimpl::Import::KERNEL32_GetDateFormatA))(0x400,0,timestamp,nullptr,buffer,63))buffer[0]=0;buffer[63]=0;
 game_stl::String narrow;game_stl::Construct_Empty(&narrow);Assign_Narrow_YB(&narrow,buffer,std::strlen(buffer));
 game_stl::WString date;leaf::Construct_Wide_From_UTF8_BP(&date,Narrow_View_YB(&narrow));Free_Text_YB(&narrow);
 if(!(*reimpl::at<Format>(reimpl::Import::KERNEL32_GetTimeFormatA))(0x400,0,timestamp,nullptr,buffer,63))buffer[0]=0;buffer[63]=0;
 game_stl::Construct_Empty(&narrow);Assign_Narrow_YB(&narrow,buffer,std::strlen(buffer));game_stl::WString time;
 auto* converted=static_cast<game_stl::WString*>(leaf::Construct_Wide_From_UTF8_BP(&time,Narrow_View_YB(&narrow)));
 if(converted->Capacity-converted->Size<3)converted=static_cast<game_stl::WString*>(leaf::Grow_Insert_WString_TD(converted,3,0,0,const_cast<wchar_t*>(L" - "),3));
 else {auto size=converted->Size;converted->Size=size+3;auto* data=const_cast<wchar_t*>(converted->c_str());std::memmove(data+3,data,size*2+2);std::memmove(data,const_cast<wchar_t*>(L" - "),6);}
 game_stl::WString moved=*converted;converted->Size=0;converted->Capacity=7;converted->Buffer[0]=0;
 leaf::Append_WString_ST(&date,moved.c_str(),moved.Size);Free_Text_YB(&moved);Free_Text_YB(&time);time.Size=0;time.Capacity=7;time.Buffer[0]=0;Free_Text_YB(&narrow);
 leaf::Assign_Wide_Text_TC(&row.Text,date.c_str(),date.Size);row.Weight=weight;Append_Save_Row_YB(&rows,&row);
 const auto key=leaf::Save_Record_Sort_Key_CN(&engine::saves::Metadata(),sortIndex);auto name=Heap_Text_YB(0x1408153e8,0x12);
 engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),(dialogAddress==0x140a11bd0?engine::saves::Save_Dialog().Dialog:dialogAddress==0x140a11800?engine::saves::Load_Dialog().Dialog:*reimpl::at<std::int32_t>(dialogAddress)),&name,&rows,source?source->First[sourceIndex]:id,key,0,0,0);
 Free_Text_YB(&name);Free_Text_YB(&date);date.Size=0;date.Capacity=7;date.Buffer[0]=0;engine::ui::Destroy_Listbox_Column(&row);
 if(rows.First){for(auto* r=rows.First;r!=rows.Last;++r)engine::ui::Destroy_Listbox_Column(r);game_stl::Free_Storage(&rows);}
}
void Finish_Save_List_YB(std::uintptr_t dialogAddress) {
 auto name=Heap_Text_YB(0x1408153e8,0x12);leaf::Sort_Dialog_Control_Preserve_Selection_XV(engine::ui::Primary_GUI_Field<void,0>(),(dialogAddress==0x140a11bd0?engine::saves::Save_Dialog().Dialog:dialogAddress==0x140a11800?engine::saves::Load_Dialog().Dialog:*reimpl::at<std::int32_t>(dialogAddress)),Narrow_View_YB(&name),reinterpret_cast<void*>(reimpl::original<std::int32_t(*)(void*,void*)>(0x140057530)),0);Free_Text_YB(&name);
 game_stl::Construct_Empty(&name);Assign_Narrow_YB(&name,"IDC_SAVE_GAME_LIST",0x12);
 engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),(dialogAddress==0x140a11bd0?engine::saves::Save_Dialog().Dialog:dialogAddress==0x140a11800?engine::saves::Load_Dialog().Dialog:*reimpl::at<std::int32_t>(dialogAddress)),&name);Free_Text_YB(&name);
}
}
namespace leaf {
void Refresh_Save_Game_List_YB() {
 engine::saves::Load_Dialog().Selected=-1;void* gui=engine::ui::Primary_GUI_Field<void,0>();auto dialog=[](){return engine::saves::Load_Dialog().Dialog;};
 auto name=Heap_Text_YB(0x1408153e8,0x12);engine::ui::Clear_Named_Listbox_Rows(gui,dialog(),&name,0);Free_Text_YB(&name);
 name=Heap_Text_YB(0x140815418,0x14);void* translated=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_SAVED_GAMES");Set_Gadget_Text_NY(gui,dialog(),Narrow_View_YB(&name),translated);Free_Text_YB(&name);
 for(std::int32_t slot=0;slot<100;++slot) {
  if(reimpl::original<std::uint8_t(*)(void*,std::int32_t)>(0x140055220)(&engine::saves::Metadata(),slot))continue;
  SYSTEMTIME timestamp{};game_stl::WString title;Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(),&title,slot,&timestamp);
  game_stl::String temporary;auto* narrow=static_cast<const std::string*>(reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x140054c60)(&engine::saves::Metadata(),&temporary,slot));
  game_stl::WString wide;auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,narrow));
  if(&title!=result){leaf::Tidy_WString_Member_Entry(&title);title=*result;result->Size=0;result->Capacity=7;result->Buffer[0]=0;}
  Free_Text_YB(&wide);wide.Size=0;wide.Capacity=7;wide.Buffer[0]=0;Free_Text_YB(&temporary);
  std::uintptr_t key=0;if(title.Size==10 && !std::memcmp(title.c_str(),engine::saves::Dialog_Wide_Text(0x140802788),20))key=0x140815430;
  else if(title.Size==11 && !std::memcmp(title.c_str(),engine::saves::Dialog_Wide_Text(0x140802750),22))key=0x140815448;
  if(key){auto* text=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),(engine::saves::Dialog_Text(key)?engine::saves::Dialog_Text(key):reimpl::at<const char>(key))));if(&title!=text)Assign_Wide_Text_TC(&title,text->c_str(),text->Size);}
  if(title.Size)Add_Save_Row_YB(0x140a11800,&title,&timestamp,slot,slot,0x3f2e147b);Free_Text_YB(&title);
 }
 Finish_Save_List_YB(0x140a11800);
}
REIMPL_REPLACE(0x1400bdbb0,leaf::Refresh_Save_Game_List_YB);
void Open_Load_Game_List_YB(void* slots,std::uint8_t recordings) {
 if(*reimpl::at<std::uint8_t>(0x140a6207d))return;
 void* gui=engine::ui::Primary_GUI_Field<void,0>();auto dialog=[](){return *reimpl::at<std::int32_t>(0x140a11adc);};
 auto name=Heap_Text_YB(0x1408153b8,0x14);*reimpl::at<std::uint32_t>(0x140a11adc)=Create_Named_Dialog_UZ(gui,&name,reimpl::at<void>(0x1400ce460),0,1,1.0f,1);Free_Text_YB(&name);
 name=Heap_Text_YB(0x1407ffb28,0x17);Set_Gadget_Visible_NY(gui,dialog(),Narrow_View_YB(&name),0);Free_Text_YB(&name);
 name=Heap_Text_YB(0x1408153d0,0x14);Invoke_Named_Control_Slot12_RD(gui,dialog(),Narrow_View_YB(&name));Free_Text_YB(&name);
 *reimpl::at<std::uint8_t>(0x140a6207e)=recordings;Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
 auto* indices=static_cast<game_stl::Vector<std::int32_t>*>(slots);
 for(std::uint32_t i=0;static_cast<std::int32_t>(i)<static_cast<std::int32_t>(indices->Last-indices->First);++i){SYSTEMTIME timestamp{};game_stl::WString title;Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(),&title,indices->First[i],&timestamp);
  // The original sorts by loop index, but uses the supplied slot as row ID.
  if(title.Size)Add_Save_Row_YB(0x140a11adc,&title,&timestamp,0,static_cast<std::int32_t>(i),0x3f333333,indices,i);Free_Text_YB(&title);
 }
 Finish_Save_List_YB(0x140a11adc);*reimpl::at<std::int32_t>(0x140a11ae0)=-1;*reimpl::at<std::uint8_t>(0x140a6207d)=1;
}
REIMPL_REPLACE(0x1400cd970,leaf::Open_Load_Game_List_YB);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
namespace leaf {
void Handle_Audio_Options_YB(const void* event) {
 auto* e=static_cast<const GUI_Event_YB*>(event);void* gui=engine::ui::Primary_GUI_Field<void,0>();auto id=[](){return engine::ui::Audio_Options().Id;};
 if(Back_Entry_Has_Id(gui,id())!=1)return;
 auto close=[](){Close_Audio_Options_HG();};auto restore=[](){Restore_Audio_Options_HG();};auto refresh=[](){Refresh_Audio_Options_Volumes_JJ();};
 // These counted audio names match their original non-NUL byte lengths.
 auto match=[&](std::uintptr_t va,std::uint64_t size){return e->Name.Size==size && !std::memcmp(e->Name.c_str(),engine::ui::Audio_Options_Text(va),size);};
 constexpr std::uintptr_t sliders[]={0x1408045a8,0x1408045c8,0x1408045e8,0x140804608};constexpr std::uint64_t sizes[]={0x18,0x1f,0x18,0x17};
 void* audio=audio::Primary_Audio_Field<void,0x0>();
 switch(e->Kind) {
 case 0:restore();close();Initialize_Options_Dialog_VB();break;
 case 1:
  if(e->Name.Size==6 && !std::memcmp(e->Name.c_str(),"IDC_OK",6)) {
   *player_profile::Field<float>(&PlayerProfileClass::VolumeMaster)=Scale_Entry_Or_One_Entry(audio,0);*player_profile::Field<float>(&PlayerProfileClass::VolumeSFX)=Scale_Entry_Or_One_Entry(audio,1);*player_profile::Field<float>(&PlayerProfileClass::VolumeSpeech)=Scale_Entry_Or_One_Entry(audio,2);*player_profile::Field<float>(&PlayerProfileClass::VolumeMusic)=Scale_Entry_Or_One_Entry(audio,3);
   auto name=Heap_Text_YB(0x140804620,0x17);auto subtitles=engine::ui::Named_Checkbox_State(gui,id(),&name);Free_Text_YB(&name);*player_profile::Field<std::uint8_t>(&PlayerProfileClass::Subtitles)=subtitles;
   player_profile::Global().PlayerProfileClass::Save();close();Initialize_Options_Dialog_VB();
  }else if(e->Name.Size==10 && !std::memcmp(e->Name.c_str(),"IDC_CANCEL",10)){restore();refresh();close();Initialize_Options_Dialog_VB();}
  else if(match(0x140804638,0x13)) {
   for(std::uint32_t i=0;i<4;++i)Set_Audio_Volume_Ramp_BZ(audio,i,0.75f,0.0f);
   for(std::uint32_t i=0;i<4;++i){auto name=Heap_Text_YB(sliders[i],sizes[i]);float value=Scale_Entry_Or_One_Entry(audio,i);Dispatch_Gadget_Float23_BS(gui,id(),Narrow_View_YB(&name),value);Free_Text_YB(&name);}
   auto name=Heap_Text_YB(0x140804620,0x17);Dispatch_Gadget_Flag22_BS(gui,id(),Narrow_View_YB(&name),1);Free_Text_YB(&name);refresh();
  }break;
 case 4:
  for(std::uint32_t i=0;i<4;++i)if(match(sliders[i],sizes[i])){float value;std::memcpy(&value,&e->Values[3],4);Set_Audio_Volume_Ramp_BZ(audio,i,value,0.0f);refresh();break;}break;
 case 5:
  if(match(sliders[1],sizes[1])){auto sound=Heap_Text_YB(0x140804650,0x1a);Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);Free_Text_YB(&sound);}
  else if(match(sliders[2],sizes[2])) {Close_Queued_Ambient_Stream(audio::Primary_Audio_Field<void,0xf40>());const char* text=Localize_Audio_Suffix_CN(const_cast<char*>(engine::ui::Audio_Options_Text(0x140804670)),localization::Current_As<std::int32_t>());game_stl::String name;game_stl::Construct_Empty(&name);Assign_Narrow_YB(&name,text,std::strlen(text));Start_Speech_Stream_TK(audio::Primary_Audio_Field<void,0xf40>(),&name,1.0f);Free_Text_YB(&name);}break;
 case 8:Set_Audio_Sliders_Disabled_RK(0);break;
 case 9:Set_Audio_Sliders_Disabled_RK(1);break;
 default:break;
 }
}
REIMPL_REPLACE(0x140081c20,leaf::Handle_Audio_Options_YB);
}

#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
namespace {
struct List_Item_YB {std::int32_t Id;std::uint8_t Pad04[0x94];Save_Row_YB* Record;};FIELD(List_Item_YB,Id,0);FIELD(List_Item_YB,Record,0x98);
// GUIGadgetListboxClass, event-handler slot 14, 0x1401ceca0.
struct Listbox_YB {
 void** Vtable;std::uint8_t Pad08[8];game_stl::String Name;std::uint8_t Pad30[0x48];std::uint8_t Enabled;std::uint8_t Pad79[7];GUI_Parent_YB* Parent;std::uint8_t Pad88[0xa];std::uint8_t Keyboard;std::uint8_t Pad93[5];std::int32_t FirstVisible;std::int32_t VisibleCount;float RowHeight;std::uint8_t PadA4[4];List_Item_YB** Rows;std::uint8_t PadB0[0x10];std::uint8_t Active,Selectable;std::uint8_t PadC2[2];std::int32_t Selected;std::uint8_t TextEnabled;std::uint8_t PadC9[7];void* Label;std::uint8_t PadD8[0x10];float OriginY;std::uint8_t PadEC[0xac];std::int32_t Count;std::uint8_t Pad19C[4];std::uint8_t SelectOnPress,SelectOnRelease;
};
FIELD(Listbox_YB,Vtable,0);FIELD(Listbox_YB,Name,0x10);FIELD(Listbox_YB,Enabled,0x78);FIELD(Listbox_YB,Parent,0x80);FIELD(Listbox_YB,Keyboard,0x92);FIELD(Listbox_YB,FirstVisible,0x98);FIELD(Listbox_YB,VisibleCount,0x9c);FIELD(Listbox_YB,RowHeight,0xa0);FIELD(Listbox_YB,Rows,0xa8);FIELD(Listbox_YB,Active,0xc0);FIELD(Listbox_YB,Selectable,0xc1);FIELD(Listbox_YB,Selected,0xc4);FIELD(Listbox_YB,TextEnabled,0xc8);FIELD(Listbox_YB,Label,0xd0);FIELD(Listbox_YB,OriginY,0xe8);FIELD(Listbox_YB,Count,0x198);FIELD(Listbox_YB,SelectOnPress,0x1a0);FIELD(Listbox_YB,SelectOnRelease,0x1a1);
void Empty_Wide_YB(game_stl::WString* s){s->Pointer=nullptr;s->Size=0;s->Capacity=7;}
void Copy_Event_Wide_YB(game_stl::WString* dst,const game_stl::WString* src) {
 leaf::Assign_Wide_Text_TC(dst,src->c_str(),src->Size);
}
void Send_Listbox_Selection_YB(Listbox_YB* s,std::int32_t snapshot,bool useSnapshot) {
 game_stl::WString text{};Empty_Wide_YB(&text);engine::ui::Control_Wide_Guard ownedText(text);std::uint32_t id=0xffffffff;
 if(s->TextEnabled && s->Count>0 && s->Selected>=0 && s->Selectable){auto* row=s->Rows[s->Selected];leaf::Assign_Wide_Text_TC(&text,row->Record->Text.c_str(),row->Record->Text.Size);id=static_cast<std::uint32_t>(row->Id);}
 GUI_Event_YB packet{};engine::ui::Control_Message_Guard ownedPacket(packet.Name,packet.Text);Construct_GUI_Event_YB(&packet,0xb,reinterpret_cast<GUI_Control_YB*>(s));packet.Values[0]=static_cast<std::uint32_t>(useSnapshot?snapshot:s->Selected);packet.Values[1]=id;Copy_Event_Wide_YB(&packet.Text,&text);
 // Signature from call sites 0x1401cf035, 0x1401cf60e, 0x1401cf99f:
 // RCX=&event, parent+0xe8 is the callback target; no receiver argument.
 Dispatch_GUI_Event_YB(reinterpret_cast<GUI_Control_YB*>(s),&packet);
}
}
namespace leaf {
void Handle_Listbox_Input_YB(void* self,const void* event) {
 auto* s=static_cast<Listbox_YB*>(self);auto* input=static_cast<const GUI_Input_YB*>(event);if(!s->Active)return;
 auto kind=input->Kind;bool changed=(static_cast<std::uint32_t>(kind-0x11)<2 || kind==0xe),notify=false,moved=false;
 if(s->Enabled==1 && ((kind==0 && s->SelectOnPress==1) || (kind==1 && s->SelectOnRelease==1))) {
  float y;std::memcpy(&y,&input->Values[1],4);auto index=_mm_cvttss_si32(_mm_set_ss((y-s->OriginY)/s->RowHeight));if(index<0)index=0;if(index>=s->VisibleCount)index=s->VisibleCount;index+=s->FirstVisible;if(index<0)index=0;if(index>s->Count-1)index=s->Count-1;s->Selected=index;
  if(s->TextEnabled==1){s->Selectable=1;if(index!=-1){engine::ui::Play_Control_Sound("GUI_Common_Dialog_Listbox_Entry_Select");Send_Listbox_Selection_YB(s,index,true);}}
  changed=true;notify=true;kind=input->Kind;
 }
 if(kind==0x1a && s->Enabled==1 && s->FirstVisible>0){--s->FirstVisible;changed=true;kind=input->Kind;}
 if(kind==0x1b && s->Enabled==1 && s->FirstVisible+s->VisibleCount<s->Count){++s->FirstVisible;changed=true;kind=input->Kind;}
 auto up=[&](){if(s->Selectable==1){if(s->Selected>0){--s->Selected;if(s->Selected<s->FirstVisible)s->FirstVisible=s->Selected;return true;}}else if(s->FirstVisible>0){--s->FirstVisible;return true;}return false;};
 auto down=[&](){if(s->Selectable==1){if(s->Selected<s->Count-1){++s->Selected;if(s->Selected-s->FirstVisible>=s->VisibleCount)++s->FirstVisible;return true;}}else if(s->FirstVisible+s->VisibleCount<s->Count){++s->FirstVisible;return true;}return false;};
 if(kind==9 && s->Enabled==1 && s->Keyboard==1){const bool selecting=s->Selectable==1;if(up()){changed=true;moved=selecting;}}
 if(input->Kind==10 && s->Enabled==1 && s->Keyboard==1){const bool selecting=s->Selectable==1;if(down()){changed=true;moved=selecting;}}
 bool keyNotify=false;
 if(input->Kind==0xd && s->Keyboard==1 && s->Enabled==1 && s->Count>0) {
  switch(static_cast<std::uint32_t>(input->Value10)) {
  case 0x23:if(s->Selectable==1)s->Selected=s->Count-1;s->FirstVisible=s->Count-s->VisibleCount;if(s->FirstVisible<=0)s->FirstVisible=0;changed=true;break;
  case 0x24:if(s->Selectable==1)s->Selected=0;s->FirstVisible=0;changed=true;break;
  case 0x26:if(up())changed=true;break;
  case 0x28:if(down())changed=true;break;
  default:break;
  }
  keyNotify=changed && s->Selectable==1;
 }
 if((keyNotify || moved) && s->Selected!=-1){Send_Listbox_Selection_YB(s,0,false);changed=true;}
 if(input->Kind==6 && s->Enabled==1 && s->TextEnabled==1 && s->Count>0 && s->Selected>=0 && s->Selectable) {
  game_stl::WString text{};Empty_Wide_YB(&text);engine::ui::Control_Wide_Guard ownedText(text);auto* row=s->Rows[s->Selected];Assign_Wide_Text_TC(&text,row->Record->Text.c_str(),row->Record->Text.Size);auto id=row->Id;
  if(id!=-1){GUI_Event_YB packet{};engine::ui::Control_Message_Guard ownedPacket(packet.Name,packet.Text);Construct_GUI_Event_YB(&packet,0xa,reinterpret_cast<GUI_Control_YB*>(s));packet.Values[0]=static_cast<std::uint32_t>(id);packet.Values[1]=static_cast<std::uint32_t>(id);Copy_Event_Wide_YB(&packet.Text,&text);Dispatch_GUI_Event_YB(reinterpret_cast<GUI_Control_YB*>(s),&packet);changed=true;}
 }
 if(changed){Update_List_Row_Rendering_VD(self);Refresh_Listbox_Scrollbar_OU(self);}
 if(notify && s->Label && s->Selected!=-1){game_stl::WString text{};Empty_Wide_YB(&text);engine::ui::Control_Wide_Guard ownedText(text);float first[4],second[4];Float4_Set_One(first);Float4_Set_One(second);std::uint32_t id=0xffffffff;
  if(s->Count>0 && s->Selected<s->Count){auto* row=s->Rows[s->Selected];Assign_Wide_Text_TC(&text,row->Record->Text.c_str(),row->Record->Text.Size);std::memcpy(first,row->Record->FirstColor,16);std::memcpy(second,row->Record->SecondColor,16);id=static_cast<std::uint32_t>(row->Id);}else (text.Capacity>=8?text.Pointer:text.Buffer)[0]=0;
  Set_Label_Value_WV(s->Label,id,&text,first,second);
 }
}
REIMPL_REPLACE(0x1401ceca0,leaf::Handle_Listbox_Input_YB);
}

namespace leaf {
void Refresh_Save_Dialog_List_YB(){
 auto& state=engine::saves::Save_Dialog();auto* gui=engine::ui::Primary_GUI_Field<void,0>();
 auto name=Heap_Text_YB(0x1408153e8,18);engine::ui::Clear_Named_Listbox_Rows(gui,state.Dialog,&name,0);
 const int count=engine::saves::Metadata().Records.ActiveCount;
 auto* empty=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_EMPTY_SLOT"));
 const float color[4]{1,1,1,1};
 leaf::Dispatch_Named_Dialog_Entry_Thunk(gui,state.Dialog,Narrow_View_YB(&name),empty,count,const_cast<float*>(color),const_cast<float*>(color),0,0,0,0);
 Free_Text_YB(&name);
 for(int slot=0;slot<count;++slot){
  SYSTEMTIME timestamp{};game_stl::WString title;Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(),&title,slot,&timestamp);
  game_stl::String basename;reimpl::original<void*(*)(void*,void*,int)>(0x140054c60)(&engine::saves::Metadata(),&basename,slot);
  game_stl::WString converted;Construct_Wide_From_UTF8_BP(&converted,Narrow_View_YB(&basename));game_stl::Tidy(&basename);
  game_stl::Tidy(&title);title=converted;
  if(title.Size)Add_Save_Row_YB(0x140a11bd0,&title,&timestamp,slot,slot,0x3f2e147b);game_stl::Tidy(&title);
 }
 Finish_Save_List_YB(0x140a11bd0);
 name=Heap_Text_YB(0x1408153e8,18);engine::ui::Select_Named_Listbox_Id(gui,state.Dialog,&name,count);Free_Text_YB(&name);
 state.New_Slot=count;state.Selected=count;
 name=Heap_Text_YB(0x140816968,20);leaf::Named_Control_Slot11_RA(gui,state.Dialog,Narrow_View_YB(&name));Free_Text_YB(&name);
 name=Heap_Text_YB(0x140816908,23);
 // The empty slot is selected after a deletion. Clear the previous filename too.
 game_stl::WString blank{};blank.Capacity=7;
 Set_Named_Control_Text_UC(gui,state.Dialog,&name,&blank);
 Select_Named_Gadget_PC(gui,state.Dialog,&name,1);Free_Text_YB(&name);
 name=Heap_Text_YB(0x1408153e8,18);engine::ui::Refresh_Named_Listbox(gui,state.Dialog,&name);Free_Text_YB(&name);
}
}
REIMPL_REPLACE(0x1400dd6d0,leaf::Refresh_Save_Dialog_List_YB);
