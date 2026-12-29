#include "game/io/script_probe_scope.hpp"
#include "game/lua/script/chunk_cache.hpp"
#include "game/render/texture_scratch.hpp"
#include <vector>
#include "game/application/tactical_controls.hpp"
#include "game/application/menu_probe.hpp"
#include "game/application/development_session.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/saves/path_storage.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/leaf/leaf_v/configuration_flags.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/menu_background.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/application/demo_timer.hpp"
#include "game/ui/menu_state.hpp"
#include "game/leaf/leaf_acv/leaf_api_acv.hpp"
#include "game/leaf/leaf_hf/leaf_api_hf.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/events/ev_c/fleet_management_event.hpp"
#include "game/lua/cleanup.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/model_animations.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/input/mouse_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/text/font_manager.hpp"
#include "game/application/menu_text.hpp"
#include "game/application/runtime.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
using String = game_stl::String;
// Story event subclasses: vectors and selector read by 1404544e0/4e70/4fc0/555f0.
struct Story_AAY {
    std::uint8_t Padding[0x360];
    union { std::int32_t Selector; String* Names; };
    String* NamesEnd;
    String* OtherNames;
    union { String* OtherEnd; std::int32_t* Counts; };
    String* Last;
    std::uint8_t Padding388[0x20];
    std::uint32_t Mode;
};
static_assert(offsetof(Story_AAY, Selector)==0x360);
static_assert(offsetof(Story_AAY, Names)==0x360);
static_assert(offsetof(Story_AAY, NamesEnd)==0x368);
static_assert(offsetof(Story_AAY, OtherNames)==0x370);
static_assert(offsetof(Story_AAY, Counts)==0x378);
static_assert(offsetof(Story_AAY, OtherEnd)==0x378);
static_assert(offsetof(Story_AAY, Last)==0x380);
static_assert(offsetof(Story_AAY, Mode)==0x3a8);
struct Type_AAY { std::uint8_t Padding[0xf8]; String Name; };
static_assert(offsetof(Type_AAY, Name)==0xf8);
struct Object_AAY { std::uint8_t Padding[0x298]; Type_AAY* Type; };
static_assert(offsetof(Object_AAY, Type)==0x298);
bool Equal_AAY(const String& a,const String& b) {
    return a.Size==b.Size && foundation::Compare_Byte_Spans(a.c_str(),b.c_str(),a.Size)==0;
}
struct Radius_State_AAY { std::uint8_t Padding[0x108]; float Base; float Extra; std::uint8_t Enabled; };
static_assert(offsetof(Radius_State_AAY, Base)==0x108);
static_assert(offsetof(Radius_State_AAY, Extra)==0x10c);
static_assert(offsetof(Radius_State_AAY, Enabled)==0x110);
struct Radius_Source_AAY { std::uint8_t Padding[0x100]; Radius_State_AAY* State; };
static_assert(offsetof(Radius_Source_AAY, State)==0x100);
struct Radius_Owner_AAY { std::uint8_t Padding[0x184]; float Radius; };
static_assert(offsetof(Radius_Owner_AAY, Radius)==0x184);
}
namespace leaf {
// StoryEvent object-name and event-kind match. The name vector is +368..370.
void Match_Story_Object_Kind_AAY(void* self,void* object,const std::int32_t* kind) {
    if(!object)return;
    auto* e=static_cast<Story_AAY*>(self);
    if(*kind!=e->Selector && (e->Selector!=8 || *kind==-1))return;
    auto* first=e->NamesEnd;
    auto count=e->OtherNames-first;
    if(!count)return;
    const auto& name=static_cast<Object_AAY*>(object)->Type->Name;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i)
        if(Equal_AAY(first[i],name)){Trigger_Story_Event_AAN(self,object,0);return;}
}
REIMPL_REPLACE(0x1404544e0,leaf::Match_Story_Object_Kind_AAY);

void Match_Story_String_Pair_AAY(void* self,const void* firstArg,const void* secondArg) {
    if(!firstArg)return;
    auto* e=static_cast<Story_AAY*>(self);
    const auto& first=*static_cast<const String*>(firstArg);
    const auto* second=static_cast<const String*>(secondArg);
    const auto count=e->NamesEnd-e->Names;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
        if(!Equal_AAY(e->Names[i],first))continue;
        const auto innerCount=e->Last-reinterpret_cast<String*>(e->Counts);
        // Original repeatedly compares element i, without advancing its pointer.
        for(std::uint32_t j=0;j<static_cast<std::uint64_t>(innerCount);++j)
            if(Equal_AAY(reinterpret_cast<String*>(e->Counts)[i],*second)) {
                Trigger_Story_Event_AAN(self,nullptr,0);return;
            }
    }
}
REIMPL_REPLACE(0x140454e70,leaf::Match_Story_String_Pair_AAY);

void Match_Story_String_Object_AAY(void* self,const void* nameArg,void* object) {
    if(!nameArg || !object)return;
    auto* e=static_cast<Story_AAY*>(self);
    const auto& name=*static_cast<const String*>(nameArg);
    auto* first=e->Names;const auto count=e->NamesEnd-first;
    Type_AAY* type=static_cast<Object_AAY*>(object)->Type;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
        if(!Equal_AAY(first[i],name))continue;
        auto* other=reinterpret_cast<String*>(e->Counts);
        const auto innerCount=e->Last-other;
        for(std::uint32_t j=0;j<static_cast<std::uint64_t>(innerCount);++j)
            if(Equal_AAY(other[j],type->Name)){Trigger_Story_Event_AAN(self,object,0);return;}
        return;
    }
}
REIMPL_REPLACE(0x140454fc0,leaf::Match_Story_String_Object_AAY);

void Count_Story_String_Object_AAY(void* self,const void* nameArg,void* object) {
    if(!nameArg)return;
    auto* e=static_cast<Story_AAY*>(self);
    const auto& name=*static_cast<const String*>(nameArg);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(e->NamesEnd-e->Names);++i) {
        if(!Equal_AAY(e->Names[i],name))continue;
        if(!object){Trigger_Story_Event_AAN(self,nullptr,0);continue;}
        if(!Faction_Selection_Mode_Matches_CC(self,object,e->Mode)) {
            Story_Log_Printf_NL("Event didn't trigger because filter did not match\015\012");continue;
        }
        e->Counts[i]=static_cast<std::int32_t>(static_cast<std::uint32_t>(e->Counts[i])-1);
        if(e->Counts[i]<=0)Trigger_Story_Event_AAN(self,object,0);
        return;
    }
}
REIMPL_REPLACE(0x1404555f0,leaf::Count_Story_String_Object_AAY);

void Update_Disable_Radius_AAY(void* self,void* source) {
    if(!source)return;
    auto* state=static_cast<Radius_Source_AAY*>(source)->State;
    if(!state || state->Enabled!=1)return;
    auto* owner=static_cast<Radius_Owner_AAY*>(self);
    const float limit=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(owner->Radius),_mm_set_ss(state->Base+state->Extra)));
    if(Disable_And_Record_Targets_AAT(self,source,limit)==1 && !(limit>=owner->Radius)) {
        state->Extra=limit;return;
    }
    reimpl::original<void(*)(void*)>(0x14055e310)(state);
}
REIMPL_REPLACE(0x1407120f0,leaf::Update_Disable_Radius_AAY);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
namespace {
// Mode manager and world fields read by 14028f520 and 14028c7e0.
struct World_AAY { std::uint8_t Pad[0x618]; std::int32_t State; };
static_assert(offsetof(World_AAY,State)==0x618);
struct Mode_AAY { void** Vtable;std::uint8_t Pad[0x10];World_AAY* World; };
static_assert(offsetof(Mode_AAY,Vtable)==0);
static_assert(offsetof(Mode_AAY,World)==0x18);
struct Mode_Manager_AAY {
 std::uint8_t Pad[0x2c];std::int32_t PauseCount;std::uint8_t Pad30[8];Mode_AAY* Mode;
 std::uint8_t Pad40[0x190];void* Selected;std::uint8_t SelectionFlag;
 std::uint8_t Pad1d9[0x1b];std::int32_t BattlePlayer;
};
static_assert(offsetof(Mode_Manager_AAY,PauseCount)==0x2c);
static_assert(offsetof(Mode_Manager_AAY,Mode)==0x38);
static_assert(offsetof(Mode_Manager_AAY,Selected)==0x1d0);
static_assert(offsetof(Mode_Manager_AAY,SelectionFlag)==0x1d8);
static_assert(offsetof(Mode_Manager_AAY,BattlePlayer)==0x1f4);
struct Planet_Link_AAY {
 std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad84[0x22c];Planet_Link_AAY* Next;
 std::uint8_t Pad2b8[0x7d];std::uint8_t Planet;
};
static_assert(offsetof(Planet_Link_AAY,Position)==0x78);
static_assert(offsetof(Planet_Link_AAY,Next)==0x2b0);
static_assert(offsetof(Planet_Link_AAY,Planet)==0x335);
struct Planet_UI_AAY { std::uint8_t Pad[0xf80];Planet_Link_AAY* Planet; };
static_assert(offsetof(Planet_UI_AAY,Planet)==0xf80);
struct Player_Type_AAY {std::uint8_t Pad[0x2ac8];void* PlanetType;};
static_assert(offsetof(Player_Type_AAY,PlanetType)==0x2ac8);
struct Player_AAY {std::uint8_t Pad[0x68];Player_Type_AAY* Type;};
static_assert(offsetof(Player_AAY,Type)==0x68);
struct Object_List_AAY {std::uint8_t Pad[8];Planet_Link_AAY** Objects;std::int32_t Count;};
static_assert(offsetof(Object_List_AAY,Objects)==8);
static_assert(offsetof(Object_List_AAY,Count)==0x10);
struct Node_AAY {Node_AAY* Next;Node_AAY* Prev;void* Object;};
static_assert(offsetof(Node_AAY,Next)==0);
static_assert(offsetof(Node_AAY,Object)==0x10);
struct List_AAY {std::uint8_t Pad[8];Node_AAY* Head;std::uint64_t Size;};
static_assert(offsetof(List_AAY,Head)==8);
static_assert(offsetof(List_AAY,Size)==0x10);
struct Camera_AAY {
 std::uint8_t Pad[0x34a];std::uint8_t Enabled;std::uint8_t Pad34b[0xd];void* Selected;
 void* Target;std::uint8_t Pad368[0x14];std::int32_t Count;
};
static_assert(offsetof(Camera_AAY,Enabled)==0x34a);
static_assert(offsetof(Camera_AAY,Selected)==0x358);
static_assert(offsetof(Camera_AAY,Target)==0x360);
static_assert(offsetof(Camera_AAY,Count)==0x37c);
}
namespace leaf {
void Update_Battle_Production_AAY(void* self,std::int32_t player,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 auto* manager=static_cast<Mode_Manager_AAY*>(self);auto* mode=manager->Mode;
 // signature from call site 14028f536: rcx mode, entry edx/r8/r9 untouched.
 using F=bool(*)(void*,std::int32_t,std::uintptr_t,std::uintptr_t);
 if(reinterpret_cast<F*>(mode->Vtable)[30](mode,player,pass_r8,pass_r9) && manager->BattlePlayer==-1)
  Update_Planet_Production_After_Battle_AAT(mode->World,player);
}
REIMPL_REPLACE(0x14028f520,leaf::Update_Battle_Production_AAY);

std::uintptr_t Select_Global_Camera_Table_AAY(std::uintptr_t pass_rcx,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 (void)pass_rcx;
 auto* mode=*engine::modes::Manager_Field<Mode_AAY*,0x38>();
 // signature from call site 14034710e: entry rdx/r8/r9 are untouched.
 using Check=bool(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
 if(reinterpret_cast<Check*>(mode->Vtable)[30](mode,pass_rdx,pass_r8,pass_r9)) {
  mode=*engine::modes::Manager_Field<Mode_AAY*,0x38>();
  // signature from call sites 140347122/140347140: only rcx defined after call.
  using Get=void*(*)(void*);
  void* camera=reinterpret_cast<Get*>(mode->Vtable)[61](mode);
  if(Camera_Orientation_Differs(camera,0)) {
   mode=*engine::modes::Manager_Field<Mode_AAY*,0x38>();
   camera=reinterpret_cast<Get*>(mode->Vtable)[61](mode);
   return reimpl::original<std::uint64_t(*)(void*,std::uintptr_t)>(0x1402cf880)(camera,0);
  }
 }
 return Start_Cinematic_AAP(engine::camera::Motion_Field<void,0x0>(),0);
}
REIMPL_REPLACE(0x140347100,leaf::Select_Global_Camera_Table_AAY);
extern "C" void* Owned_Named_Method_140347100() noexcept {return reinterpret_cast<void*>(&leaf::Select_Global_Camera_Table_AAY);}

void Find_And_Select_Campaign_Planet_AAY(void* self) {
 auto* ui=static_cast<Planet_UI_AAY*>(self);
 if(!ui->Planet) {
  auto* player=static_cast<Player_AAY*>(Current_Pointer(::players::Primary_Field<void>()));
  void* type=player->Type->PlanetType;
  if(type) {
   auto* mode=*engine::modes::Manager_Field<Mode_AAY*,0x38>();
   auto* list=static_cast<Object_List_AAY*>(Collect_Objects_Of_Type_BQ(mode->World,type,nullptr));
   if(list->Count) {
    auto* planet=list->Objects[0]->Next;
    while(planet && planet->Planet==0xff)planet=planet->Next;
    if(planet)ui->Planet=planet;
   }
  }
 }
 if(ui->Planet){float position[3];std::memcpy(position,ui->Planet->Position,sizeof position);
  Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),position);
  Select_Campaign_Planet_AAO(self,ui->Planet,0);
 }
}
REIMPL_REPLACE(0x1403d2330,leaf::Find_And_Select_Campaign_Planet_AAY);

void Resume_Campaign_Mode_AAY(void* self,std::uint8_t activate,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 auto* m=static_cast<Mode_Manager_AAY*>(self);auto* mode=m->Mode;
 if(!mode || !mode->World)return;
 // signature from call site 14028c80b: rcx and entry dl/r8/r9 defined.
 using Get=std::int32_t(*)(void*,std::uint8_t,std::uintptr_t,std::uintptr_t);
 if(reinterpret_cast<Get*>(mode->Vtable)[28](mode,activate,pass_r8,pass_r9)!=0)return;
 if(*engine::config::Game_Constants_Field<std::uint8_t,0x118a0>()!=1 || !m->Mode || m->PauseCount<=0 || m->Mode->World->State!=0)return;
 mode=m->Mode;
 if(!reimpl::original<bool(*)(void*)>(0x14035f6b0)(mode)){m->Mode->World->State=1;return;}
 if(activate)Activate_State_Six_SG(m->Mode->World);else m->Mode->World->State=3;
 Decrement_Pause_Count_BT(self,0);
 mode=m->Mode;
 if(mode && *engine::config::Game_Constants_Field<std::uint8_t,0x118a0>()==1) {
  // signature from call site 14028c89b: only rcx is defined after calls.
  using F=void(*)(void*);reinterpret_cast<F*>(mode->Vtable)[79](mode);
  if(m->Selected)Select_Battle_Object_AAM(engine::ui::Command_Bar_At<void,0x140b27f60>(),m->Selected,0);
  m->Selected=nullptr;m->SelectionFlag=0;
 }
 Disable_Menu_Components_OI();
}
REIMPL_REPLACE(0x14028c7e0,leaf::Resume_Campaign_Mode_AAY);

bool Start_Next_Selected_Cinematic_AAY(void* self) {
 auto* c=static_cast<Camera_AAY*>(self);
 if(Start_Group_Cinematic_AAP(self))return true;
 if(c->Enabled && c->Count) {
  auto* mode=*engine::modes::Manager_Field<Mode_AAY*,0x38>();
  // signature from call site 1402cda58: rcx only defined after prior call.
  using Get=List_AAY*(*)(void*);auto* list=reinterpret_cast<Get*>(mode->Vtable)[66](mode);
  if(list && list->Size) {
   auto* head=list->Head;auto* begin=head->Next;auto* node=begin;void* next=nullptr;
   bool found=false;
   while(node!=head){if(node->Object==c->Selected){found=true;break;}node=node->Next;}
   if(!found)next=begin->Object;
   else {
    auto* after=node->Next;
    for(;after!=head;after=after->Next)if((next=after->Object)!=nullptr)break;
    if(!next)for(auto* n=begin;n!=node;n=n->Next)if((next=n->Object)!=nullptr)break;
   }
   c->Selected=next;
   // Native 0x1402cdaa2 calls even for a null first entry when !found.
   if((!found || next) && Set_Selected_Object_Camera_XM(self,mode,next))return true;
  }
 }
 if(Initialize_Chase_Camera_XN(self,*engine::modes::Manager_Field<void*,0x38>()))return true;
 if(c->Target && c->Enabled && c->Count && Start_Interesting_Object_Cinematic_AAP(self,0))return true;
 return false;
}
REIMPL_REPLACE(0x1402cda20,leaf::Start_Next_Selected_Cinematic_AAY);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
namespace {
// Original names unknown: key-binding control-name tables, 32-byte entries.
struct Control_Name_AAY { char Text[32]; };
static_assert(sizeof(Control_Name_AAY)==32);
void Refresh_Bindings_AAY(std::int32_t begin,std::int32_t end,std::uintptr_t table) {
 auto* names=reimpl::at<Control_Name_AAY>(table);
 for(auto i=begin;i<end;++i) {
  String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;
  leaf::Assign_String_TA(&key,names[i].Text,std::strlen(names[i].Text));
  leaf::Dispatch_Gadget_Flag28_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11520),reinterpret_cast<const std::string*>(&key),1,1,1);
  if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
 }
 game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
 for(auto i=begin;i<end;++i) {
  void* binding=leaf::Pointer_Array_Element_RW(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),i);
  if(!leaf::Format_Key_Binding_AAS(binding,&text))continue;
  String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;
  leaf::Assign_String_TA(&key,names[i].Text,std::strlen(names[i].Text));
  leaf::Set_Named_Control_Text_UC(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11520),&key,&text);
  if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
 }
 bool equal=profile_keys::Prefix_Equal(player_profile::Global().KeySettingsCopy.Storage(),player_profile::Global().KeySettings.Storage());
 String apply;apply.Capacity=15;apply.Size=9;
 // Original constant at 140804558 is "IDC_APPLY" (qword and byte).
 std::memcpy(apply.Buffer,"IDC_APPLY",9);apply.Buffer[9]=0;
 if(equal)leaf::Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11520),reinterpret_cast<const std::string*>(&apply));
 else leaf::Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11520),reinterpret_cast<const std::string*>(&apply));
 if(apply.Capacity>=16)game_stl::Deallocate_Bytes(apply.Pointer,apply.Capacity+1);
 if(text.Capacity>=8)game_stl::Deallocate_Bytes(text.Pointer,(text.Capacity+1)*2);
}
}
namespace leaf {
void Refresh_Galactic_Key_Bindings_AAY(){Refresh_Bindings_AAY(0,24,0x1408063d0);}
REIMPL_REPLACE(0x1400aa370,leaf::Refresh_Galactic_Key_Bindings_AAY);
void Refresh_Tactical_Key_Bindings_AAY(){Refresh_Bindings_AAY(46,67,0x14080c620);}
REIMPL_REPLACE(0x1400ad900,leaf::Refresh_Tactical_Key_Bindings_AAY);

void Load_Recording_Map_AAY(const char* filename) {
 Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());
 Pop_Active_Mode_WQ(engine::modes::Manager_Field<void,0x0>(),1);
 Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);
 Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
 engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
 String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
 Assign_String_TA(&name,filename,std::strlen(filename));
 auto* result=static_cast<String*>(Get_Configuration_Result_VS(events::Scheduled_Field<void,0x0>(),&name));
 String map;map.Size=result->Size;
 if(map.Size<16){map.Capacity=15;std::memcpy(map.Buffer,result->c_str(),16);}
 else {map.Capacity=(map.Size|15)>0x7fffffffffffffffULL?0x7fffffffffffffffULL:(map.Size|15);
  map.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(map.Capacity+1));
  std::memmove(map.Pointer,result->c_str(),map.Size+1);
 }
 if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 name.Pointer=nullptr;name.Size=0;name.Capacity=15;
 auto index=Resolve_Changed_Name_CB(events::Scheduled_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name));
 if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 *engine::modes::Manager_Field<std::uint32_t,0xe0>()=index;
 foundation::set_load_flag(1);
 Load_Map_AAP(&map,0,0xffffffff,3,1);
 foundation::set_load_flag(0);
 Clear_Queue_Owner_TH(events::Scheduled_Field<void,0x0>());
 name.Pointer=nullptr;name.Size=0;name.Capacity=15;
 Assign_String_TA(&name,filename,std::strlen(filename));
 leaf::Set_Flag_If_Ok_V_Entry(events::Scheduled_Field<void,0x0>(),&name,0);
 if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
 Reset_Cursor_UU();
 if(map.Capacity>=16)game_stl::Deallocate_Bytes(map.Pointer,map.Capacity+1);
}
REIMPL_REPLACE(0x1400c1830,leaf::Load_Recording_Map_AAY);
}

#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include <cmath>
namespace {
struct Demo_Timer_AAY {std::int32_t Index;std::uint32_t Start;std::uint32_t Activity;std::uint8_t Active;std::uint8_t Enabled;};
static_assert(offsetof(Demo_Timer_AAY,Index)==0);
static_assert(offsetof(Demo_Timer_AAY,Start)==4);
static_assert(offsetof(Demo_Timer_AAY,Activity)==8);
static_assert(offsetof(Demo_Timer_AAY,Active)==12);
static_assert(offsetof(Demo_Timer_AAY,Enabled)==13);
}
namespace leaf {
void Update_Demo_Timer_AAY(void* self,std::uint32_t now) {
 auto* t=static_cast<Demo_Timer_AAY*>(self);if(!t->Enabled)return;
 std::uint32_t timeout=*engine::config::Game_Constants_Field<std::uint32_t,0x117c8>()*1000u;
 std::uint32_t age=now-t->Activity;
 std::uint8_t expired=age>timeout;
 *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0;
 *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=expired;
 if(!t->Active)return;
 void* dialog=*engine::ui::Primary_GUI_Field<void*,0x98>();
 if(!dialog && age<=timeout) {
  std::int32_t duration=120;
  if(t->Index<*engine::config::Game_Constants_Field<std::int32_t,0x117e0>())duration=(*engine::config::Game_Constants_Field<std::int32_t*,0x117d8>())[t->Index];
  if(now-t->Start>static_cast<std::uint32_t>(duration)*1000u) {
   Advance_Demo_Map_AAP(self);
   if(!t->Active)return;
   expired=*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>();
   dialog=*engine::ui::Primary_GUI_Field<void*,0x98>();
  }
 }
 if(!dialog || expired || !engine::application::Current().Active)return;
 const std::uint32_t idle=engine::ui::Main_Menu_Active()?8000:20000;
 if(now-t->Activity<=idle)return;
 std::int32_t duration=120;
 if(t->Index<*engine::config::Game_Constants_Field<std::int32_t,0x117e0>())duration=(*engine::config::Game_Constants_Field<std::int32_t*,0x117d8>())[t->Index];
 if(now-t->Start>static_cast<std::uint32_t>(duration)*1000u)Advance_Demo_Map_AAP(self);
}
REIMPL_REPLACE(0x140022c50,leaf::Update_Demo_Timer_AAY);


}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/statics/singletons.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
// FleetManagementEventClass, constructor 1405af020, frame locals occupy 0x70.
struct Fleet_Event_AAY {
 void** Vtable;std::uint32_t RefCount;std::uint8_t Pad0c[4];std::uint8_t Links[0x10];std::uint32_t Type;std::uint32_t Player;
 std::uint32_t Frame;std::uint8_t Pad2c[4];DynamicVectorClass<std::int32_t> Targets;
 std::uint32_t Id48,Id4c,Id50,Id54,Id58,Value,Operation,Unknown;
};
static_assert(sizeof(Fleet_Event_AAY)==0x68);
static_assert(offsetof(Fleet_Event_AAY,Vtable)==0);
static_assert(offsetof(Fleet_Event_AAY,Type)==0x20);
static_assert(offsetof(Fleet_Event_AAY,Player)==0x24);
static_assert(offsetof(Fleet_Event_AAY,Targets)==0x30);
static_assert(offsetof(Fleet_Event_AAY,Id48)==0x48);
static_assert(offsetof(Fleet_Event_AAY,Id4c)==0x4c);
static_assert(offsetof(Fleet_Event_AAY,Id50)==0x50);
static_assert(offsetof(Fleet_Event_AAY,Id54)==0x54);
static_assert(offsetof(Fleet_Event_AAY,Id58)==0x58);
static_assert(offsetof(Fleet_Event_AAY,Value)==0x5c);
static_assert(offsetof(Fleet_Event_AAY,Operation)==0x60);
struct Fleet_Object_AAY {std::uint8_t Pad[0x38];std::uint8_t Signal;std::uint8_t Pad39[0x17];std::uint32_t Id;std::uint8_t Pad54[0x14];void* Owner;std::uint8_t Pad70[0x240];Fleet_Object_AAY* Parent;};
static_assert(offsetof(Fleet_Object_AAY,Signal)==0x38);
static_assert(offsetof(Fleet_Object_AAY,Id)==0x50);
static_assert(offsetof(Fleet_Object_AAY,Owner)==0x68);
static_assert(offsetof(Fleet_Object_AAY,Parent)==0x2b0);
struct Fleet_Context_AAY {void** Vtable;std::uint8_t Pad08[0xe8];void* Script;};
static_assert(offsetof(Fleet_Context_AAY,Vtable)==0);
static_assert(offsetof(Fleet_Context_AAY,Script)==0xf0);
struct Fleet_Count_AAY {std::uint8_t Pad[0x30];std::int32_t Count;};
static_assert(offsetof(Fleet_Count_AAY,Count)==0x30);
struct Fleet_Task_AAY {
 std::uint8_t Pad[0xc];std::uint32_t State;std::uint8_t Pad10[0x18];std::uint8_t Changed;
 std::uint8_t Pad29[0x17];std::uint8_t Listener;std::uint8_t Pad41[0x27];Fleet_Object_AAY* Object;
 std::uint8_t Pad70[0x10];Fleet_Task_AAY* Parent;std::uint8_t Pad88[0x10];Fleet_Object_AAY* Destination;
 Fleet_Context_AAY* Context;std::uint8_t Pada8[0x18];Fleet_Count_AAY* Pending;std::uint8_t Padc8[0x10];std::uint8_t Published;
};
static_assert(offsetof(Fleet_Task_AAY,State)==0xc);
static_assert(offsetof(Fleet_Task_AAY,Changed)==0x28);
static_assert(offsetof(Fleet_Task_AAY,Listener)==0x40);
static_assert(offsetof(Fleet_Task_AAY,Object)==0x68);
static_assert(offsetof(Fleet_Task_AAY,Parent)==0x80);
static_assert(offsetof(Fleet_Task_AAY,Destination)==0x98);
static_assert(offsetof(Fleet_Task_AAY,Context)==0xa0);
static_assert(offsetof(Fleet_Task_AAY,Pending)==0xc0);
static_assert(offsetof(Fleet_Task_AAY,Published)==0xd8);
struct Id_Player_AAY {std::uint8_t Pad[0x4c];std::uint32_t Id;};
static_assert(offsetof(Id_Player_AAY,Id)==0x4c);
std::uint32_t Context_Player_AAY(Fleet_Context_AAY* context){return static_cast<Id_Player_AAY*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(context->Script))->Id;}
void Destroy_Event_Targets_AAY(Fleet_Event_AAY& e){reinterpret_cast<FleetManagementEventClass*>(&e)->~FleetManagementEventClass();}
}
namespace leaf {
void Publish_Fleet_Task_AAY(void* self) {
 auto* t=static_cast<Fleet_Task_AAY*>(self);
 if(!t->Published) {
  void* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(t->Context->Script));
  auto* wrapper=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(t->Object,script,1));
  luascript::LuaTable* table=nullptr;
  if(wrapper){table=luascript::Alloc_Lua_Table();luascript::Push(table,wrapper);luascript::Add_Ref(table);}
  script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(t->Context->Script));
  // signature from call site 140647fc1: rcx context, rdx script, r8 table, slot20.
  using F=void(*)(void*,void*,void*);reinterpret_cast<F*>(t->Context->Vtable)[20](t->Context,script,table);
  t->Published=1;Queue_Sole_Reference_UQ(&table,0,0,0);if(table)luascript::Release(table);
 }
 if(t->Parent){auto* parent=t->Parent->Object->Parent;auto* grandparent=parent->Parent;auto* object=t->Object->Parent;
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?&object->Signal:nullptr,&t->Listener,7);
  t->Changed=1;t->State=10;
  Fleet_Event_AAY e;Construct_FleetManagementEvent_Entry(&e);
  Set_Object_Reference_Ids(&e,grandparent->Id,parent->Id,object->Id,3,0,0x3fffff,0x3fffff);
  e.Player=Context_Player_AAY(t->Context);FleetManagementEvent_Execute_AAU(&e);Destroy_Event_Targets_AAY(e);return;
 }
 t->State=t->Pending && t->Pending->Count>0?9:11;t->Changed=1;
}
REIMPL_REPLACE(0x140647ee0,leaf::Publish_Fleet_Task_AAY);

void Advance_Fleet_Task_AAY(void* self) {
 auto* t=static_cast<Fleet_Task_AAY*>(self);auto* parent=t->Object->Parent;
 if(parent==t->Destination){t->Changed=1;t->State=6;return;}
 // signature from call site 14064816d: rcx parent, edx 3, slot2.
 using Get=void*(*)(void*,std::uint32_t);auto* vtable=*reinterpret_cast<Get**>(parent);
 void* behavior=vtable[2](parent,3);
 if(First_Eligible_Team_Object_Is_Hostile_CC(behavior,parent)){t->Changed=1;t->State=7;return;}
 auto* object=t->Object;
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?&object->Signal:nullptr,&t->Listener,5);
 Fleet_Event_AAY e;Construct_FleetManagementEvent_Entry(&e);
 Set_Object_Reference_Ids(&e,parent->Id,parent->Id,t->Object->Id,4,0,0x3fffff,0x3fffff);
 e.Player=Context_Player_AAY(t->Context);FleetManagementEvent_Execute_AAU(&e);
 Fleet_Event_AAY fresh;Construct_FleetManagementEvent_Entry(&fresh);
 e.RefCount=fresh.RefCount;std::memcpy(e.Links,fresh.Links,sizeof e.Links);std::memcpy(&e.Type,&fresh.Type,sizeof e.Type);
 std::memcpy(&e.Player,&fresh.Player,sizeof e.Player);e.Frame=fresh.Frame;
 leaf::Assign_Dword_Vector_BT(&e.Targets,&fresh.Targets);
 e.Id48=fresh.Id48;e.Id4c=fresh.Id4c;e.Id50=fresh.Id50;e.Id54=fresh.Id54;e.Id58=fresh.Id58;e.Value=fresh.Value;e.Operation=fresh.Operation;
 Destroy_Event_Targets_AAY(fresh);
 Set_Object_Reference_Ids(&e,parent->Id,0x3fffff,t->Object->Id,0,0,0x3fffff,0x3fffff);
 e.Player=Context_Player_AAY(t->Context);FleetManagementEvent_Execute_AAU(&e);Destroy_Event_Targets_AAY(e);
}
REIMPL_REPLACE(0x140648120,leaf::Advance_Fleet_Task_AAY);
}

#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
namespace {
struct Dialog_Event_AAY {std::int32_t Kind;std::uint8_t Pad[4];String Name;std::uint8_t Flag;};
static_assert(offsetof(Dialog_Event_AAY,Kind)==0);
static_assert(offsetof(Dialog_Event_AAY,Name)==8);
static_assert(offsetof(Dialog_Event_AAY,Flag)==0x28);
struct Planet_Row_AAY {Planet_Link_AAY* Planet;std::uint8_t Pad[0x1a0];};
static_assert(sizeof(Planet_Row_AAY)==0x1a8);
static_assert(offsetof(Planet_Row_AAY,Planet)==0);
bool Named_AAY(const String& name,const char* text,std::size_t size) {return name.Size==size && foundation::Compare_Byte_Spans(name.c_str(),text,size)==0;}
}
namespace leaf {
void Fleet_Chart_Event_AAY(void* event) {
 if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a1222c)))return;
 auto* e=static_cast<Dialog_Event_AAY*>(event);auto& name=e->Name;
 auto match=[&](const char* text){return Named_AAY(name,text,std::strlen(text));};
 auto* scroll=reimpl::at<std::int32_t>(0x140a62570);
 if(e->Kind==0){Close_Fleet_Chart_Dialog();return;}
 if(e->Kind==1) {
  if(match("IDC_BUTTON_EXIT"))Close_Fleet_Chart_Dialog();
  if(match("IDC_BUTTON_NEXT")) {
   const auto maximum=static_cast<std::int32_t>((*reimpl::at<std::intptr_t>(0x140a62540)-*reimpl::at<std::intptr_t>(0x140a62538))/0x1a8)-10;
   auto value=static_cast<std::int32_t>(static_cast<std::uint32_t>(*scroll)+1);
   *scroll=value<0?0:(value>(maximum<0?0:maximum)?(maximum<0?0:maximum):value);Update_Fleet_Summary_YK();
  }
  if(match("IDC_BUTTON_BACK")) {
   const auto maximum=static_cast<std::int32_t>((*reimpl::at<std::intptr_t>(0x140a62540)-*reimpl::at<std::intptr_t>(0x140a62538))/0x1a8)-10;
   auto value=static_cast<std::int32_t>(static_cast<std::uint32_t>(*scroll)-1);
   *scroll=value<0?0:(value>(maximum<0?0:maximum)?(maximum<0?0:maximum):value);Update_Fleet_Summary_YK();
  }
  if(match("IDC_BUTTON_PLANETARY")){Sort_Inspection_By_Key_VU(1);Update_Fleet_Summary_YK();}
  if(match("IDC_BUTTON_LAND_FLEETS")){Sort_Inspection_By_Key_VU(9);Update_Fleet_Summary_YK();}
  if(match("IDC_BUTTON_SPACE_FLEETS")){Sort_Inspection_By_Key_VU(10);Update_Fleet_Summary_YK();}return;
 }
 if(e->Kind==4) {
  if(!match("IDC_SCROLLBAR_SLIDER"))return;
  String key;key.Pointer=static_cast<char*>(game_stl::Game_New(32));key.Size=20;key.Capacity=31;
  std::memcpy(key.Pointer,"IDC_SCROLLBAR_SLIDER\000",21);
  const auto fraction=Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a1222c),reinterpret_cast<const std::string*>(&key));
  if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
  auto count=static_cast<std::int32_t>((*reimpl::at<std::intptr_t>(0x140a62580)-*reimpl::at<std::intptr_t>(0x140a62578))>>4)-10;
  auto value=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(count)*fraction+0.5f));
  if(value!=*scroll){*scroll=value;Update_Fleet_Summary_YK();}return;
 }
 if(e->Kind!=2 && e->Kind!=17)return;
 if(e->Kind==17 && e->Flag==1 && foundation::Find_Substring(name.c_str(),reimpl::at<const char>(0x1408054a8)) && !*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a993>()) {
  const std::int32_t combined=static_cast<std::int32_t>(static_cast<std::uint32_t>(*scroll)+static_cast<std::int8_t>(name.c_str()[name.Size-1]));
  const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(combined)-0x30);
  const auto count=static_cast<std::int32_t>((*reimpl::at<std::intptr_t>(0x140a62378)-*reimpl::at<std::intptr_t>(0x140a62370))>>3);
  if(index>=0 && index<count) {
   auto* rows=*reimpl::at<Planet_Row_AAY*>(0x140a62538);auto* planet=rows[static_cast<std::intptr_t>(combined)-0x30].Planet;
   Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(),planet,0);
   float position[3];std::memcpy(position,planet->Position,sizeof position);Set_Camera_Ray_Target_TB(engine::tutorial::Field<void>(0x0),position);Close_Fleet_Chart_Dialog();
  }
 }
 if(!e->Flag)return;
 if(match("IDC_DROID_LOG_RADIO")){Close_Fleet_Chart_Dialog();Show_Droid_Log_Dialog_VG();}
 else if(match("IDC_DATA_CHART_RADIO")){Close_Fleet_Chart_Dialog();Show_Campaign_Chart_XK();}
 else if(match("IDC_TECH_TREE_RADIO")){Close_Fleet_Chart_Dialog();Initialize_Tech_Tree_Dialog_VB();}
 else if(match("IDC_SUMMARY_SCREEN_RADIO"))return;
 else if(match("IDC_PRODUCTION_RADIO")){Close_Fleet_Chart_Dialog();Show_Production_Summary_YX(*engine::modes::Manager_Field<void*,0x38>());}
 else if(match("IDC_FLEETS_RADIO"))return;
 else if(match("IDC_ECONOMY_RADIO")){Close_Fleet_Chart_Dialog();Open_Income_Summary_YZ(*engine::modes::Manager_Field<void*,0x38>(),0,0,0);}
}
REIMPL_REPLACE(0x140114df0,leaf::Fleet_Chart_Event_AAY);
}

#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
namespace {
// Projectile/owner effect state read by 1404c7050.
struct Projectile_State_AAY {
 std::uint8_t Pad00[0x30];void* Reference;float Age;float Origin[3];std::uint8_t Pad48[0xc];float Lifetime;
 std::uint8_t Pad58[4];float Elapsed;std::uint8_t Pad60[0xc];float Duration;
 std::uint8_t Pad70[0x10];float Previous[3];std::uint32_t Frame;float Step;std::uint8_t Pad94[4];float Velocity[3];
};
static_assert(offsetof(Projectile_State_AAY,Reference)==0x30);
static_assert(offsetof(Projectile_State_AAY,Age)==0x38);
static_assert(offsetof(Projectile_State_AAY,Origin)==0x3c);
static_assert(offsetof(Projectile_State_AAY,Lifetime)==0x54);
static_assert(offsetof(Projectile_State_AAY,Elapsed)==0x5c);
static_assert(offsetof(Projectile_State_AAY,Duration)==0x6c);
static_assert(offsetof(Projectile_State_AAY,Previous)==0x80);
static_assert(offsetof(Projectile_State_AAY,Frame)==0x8c);
static_assert(offsetof(Projectile_State_AAY,Step)==0x90);
static_assert(offsetof(Projectile_State_AAY,Velocity)==0x98);
struct Effect_Type_AAY {
 std::uint8_t Pad00[0x6c];std::uint8_t Disable,Repair,Distract,Capture,Aura,Invulnerable;std::uint8_t Pad72[0xc];std::uint8_t Moving;
 std::uint8_t Pad7f[0x3fd];float Radius,Rate;std::uint8_t Pad484[0x3c];float Timeout;
 std::uint8_t Pad4c4[0xdec];void* Sound;std::uint8_t Pad12b8[0x7a8];void* Effect;
 std::uint8_t Pad1a68[0x580];std::uint32_t Kind;std::uint8_t Pad1fec[0x444];std::int32_t Modifier;
};
static_assert(offsetof(Effect_Type_AAY,Disable)==0x6c);static_assert(offsetof(Effect_Type_AAY,Repair)==0x6d);
static_assert(offsetof(Effect_Type_AAY,Distract)==0x6e);static_assert(offsetof(Effect_Type_AAY,Capture)==0x6f);
static_assert(offsetof(Effect_Type_AAY,Aura)==0x70);static_assert(offsetof(Effect_Type_AAY,Invulnerable)==0x71);
static_assert(offsetof(Effect_Type_AAY,Moving)==0x7e);static_assert(offsetof(Effect_Type_AAY,Radius)==0x47c);
static_assert(offsetof(Effect_Type_AAY,Rate)==0x480);static_assert(offsetof(Effect_Type_AAY,Timeout)==0x4c0);
static_assert(offsetof(Effect_Type_AAY,Sound)==0x12b0);static_assert(offsetof(Effect_Type_AAY,Effect)==0x1a60);
static_assert(offsetof(Effect_Type_AAY,Kind)==0x1fe8);static_assert(offsetof(Effect_Type_AAY,Modifier)==0x2430);
struct Frame_AAY {std::uint8_t Pad[0x10];std::uint32_t Frame;};static_assert(offsetof(Frame_AAY,Frame)==0x10);
struct Clock_AAY {std::uint8_t Pad[0x20];Frame_AAY* Clock;};static_assert(offsetof(Clock_AAY,Clock)==0x20);
struct Projectile_AAY {
 std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad84[0x64];Projectile_State_AAY* State;
 std::uint8_t Padf0[0x1a8];Effect_Type_AAY* Type;std::uint8_t Pad2a0[0x18];Clock_AAY* Clock;
};
static_assert(offsetof(Projectile_AAY,Position)==0x78);static_assert(offsetof(Projectile_AAY,State)==0xe8);
static_assert(offsetof(Projectile_AAY,Type)==0x298);static_assert(offsetof(Projectile_AAY,Clock)==0x2b8);
}
namespace leaf {
void Update_Projectile_Effects_AAY(void* self,void* object,const float* position,std::uint8_t forced,std::uint8_t elapsed) {
 auto* o=static_cast<Projectile_AAY*>(object);auto* state=o->State;if(!state)return;
 float old[3];std::memcpy(old,o->Position,sizeof old);Set_Position_Refresh(static_cast<GameObjectClass*>(object),position,0);
 state->Elapsed=state->Elapsed+state->Step;
 float step=*engine::simulation::Synchronizer_Field<float,0x24>();
 state->Velocity[1]=(position[1]-old[1])*step;state->Velocity[2]=(position[2]-old[2])*step;state->Velocity[0]=(position[0]-old[0])*step;
 auto* type=o->Type;if(!type)return;
 bool trigger=elapsed || state->Elapsed>=state->Duration;
 if(state->Duration==0.0f || (type->Kind==3 && type->Timeout>0.0f)) {
  const auto frames=static_cast<std::int32_t>(o->Clock->Clock->Frame-state->Frame);
  const float time=static_cast<float>(frames)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
  trigger=elapsed || time>type->Timeout;
 }
 bool finish=false;
 if(type->Moving) {
  if(((type->Kind-4)&0xfffffff9u)==0 && type->Kind!=10) {
   if(state->Age>=state->Lifetime) {Set_Position_Refresh(static_cast<GameObjectClass*>(object),position,0);finish=true;}
  } else if(type->Kind==0) {
   const float dx=state->Previous[0]-state->Origin[0],dy=state->Previous[1]-state->Origin[1],dz=state->Previous[2]-state->Origin[2];
   const float px=state->Previous[0]-position[0],py=state->Previous[1]-position[1],pz=state->Previous[2]-position[2];
   if((py*py+px*px)+pz*pz>(dy*dy+dx*dx)+dz*dz)finish=true;
  }
 }
 if(finish || trigger || forced==1)engine::application::Observe_Space_Player_Projectile_Expiry(object,position,forced,elapsed,trigger,finish,state->Elapsed,state->Duration);
 if(finish || trigger) {
  if(!forced) {
   if(type->Effect && Create_Damage_Effect_ZJ(self,type->Effect,object,position) && type->Sound)
    Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Sound,const_cast<float*>(position),object,0.0f,forced);
   if(type->Radius>0.0f && type->Rate>0.0f)Apply_Area_Damage_ZJ(self,object,o->Position,nullptr,nullptr);
   if(type->Disable==1)Apply_Radius_Behavior_Disable_AAT(self,type);
   if(type->Distract==1)Distract_Nearby_Objects_AAH(self,type);
   if(type->Repair==1)Repair_Nearby_Allies_AAI(self,type);
   if(type->Capture==1)Capture_Nearby_Units_AAS(self,type);
   if(type->Invulnerable==1)Apply_Invulnerability_WS(self,type);
   if(type->Aura==1)Apply_Type_Aura_AAJ(self,type);
   if(type->Modifier)Apply_Radius_Modifier_AAG(self,type);
  }
  finish=true;
 } else finish=forced==1;
 if(finish) {
  if(state->Reference) {
   // signature from call site 1404c738b: only rcx reference is defined, slot1.
   using F=void(*)(void*);(*static_cast<F**>(state->Reference))[1](state->Reference);state->Reference=nullptr;
  }
  Destroy_Object_ZI(object,1);
 }
}
REIMPL_REPLACE(0x1404c7050,leaf::Update_Projectile_Effects_AAY);
}

#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
namespace {
struct Mode_Update_AAY {
 std::uint8_t Pad00[0x18];std::uint32_t Kind;std::uint8_t Pad1c[0x10];std::int32_t Pause;
 std::uint8_t Pad30[8];Mode_AAY* Mode;std::uint8_t Pad40[0x140];std::uint8_t Votes[0x20];String VoteName;
 std::uint8_t Pad1c0[4];std::uint8_t Voting;std::uint8_t Pad1c5[0xb];void* Selected;std::uint8_t SelectionFlag;
 std::uint8_t Pad1d9[3];std::uint32_t Start;std::uint8_t Pad1e0[2];std::uint8_t Announce;std::uint8_t Pad1e3[0xd];std::int32_t Countdown;
};
static_assert(offsetof(Mode_Update_AAY,Kind)==0x18);static_assert(offsetof(Mode_Update_AAY,Pause)==0x2c);
static_assert(offsetof(Mode_Update_AAY,Mode)==0x38);static_assert(offsetof(Mode_Update_AAY,Votes)==0x180);
static_assert(offsetof(Mode_Update_AAY,VoteName)==0x1a0);static_assert(offsetof(Mode_Update_AAY,Voting)==0x1c4);
static_assert(offsetof(Mode_Update_AAY,Selected)==0x1d0);static_assert(offsetof(Mode_Update_AAY,SelectionFlag)==0x1d8);
static_assert(offsetof(Mode_Update_AAY,Start)==0x1dc);static_assert(offsetof(Mode_Update_AAY,Announce)==0x1e2);
static_assert(offsetof(Mode_Update_AAY,Countdown)==0x1f0);
}
namespace leaf {
void Update_Active_Mode_AAY(void* self,std::uint32_t frame) {
 if(*engine::simulation::Synchronizer_Field<std::uint8_t,0x35>())return;
 auto* m=static_cast<Mode_Update_AAY*>(self);
 if(m->Countdown>0){--m->Countdown;if(!m->Countdown)Update_Shadow_Graphics_WV(self);}
 if(!m->Mode)return;
 Service_Scoring_Script_ZD(statics::Quit_Handler_Singleton());
 // signature from call site 14028d463: rcx mode, edx frame defined.
 {
  // Fighter launches can load the same script in many independent states.
  // Keep file lookup and execution per instance, and discard code at tick end.
  engine::io::ScriptProbeScope mode_probes;
  engine::lua::ScriptChunkScope mode_chunks;
  engine::graphics::Texture_Scratch texture_buffers;
  using Tick=void(*)(void*,std::uint32_t);reinterpret_cast<Tick*>(m->Mode->Vtable)[22](m->Mode,frame);
 }
 Poll_Dialog_Votes_SY(&m->Votes);
 if(m->Voting) {
  String vote;Copy_String_Construct(&vote,&m->VoteName);
  if(Named_AAY(vote,"PENDING_TACTICAL_BATTLE_VOTE",28)) {
   auto no=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x140490750)(&m->Votes,2,0);
   auto yes=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x140490750)(&m->Votes,2,1);
   if(static_cast<std::uint32_t>(no)+static_cast<std::uint32_t>(yes)==static_cast<std::uint32_t>(Count_Flagged62_And_180(::players::Primary_Field<void>()))) {
    void* event=game_stl::Game_New(0x50);if(event)event=reimpl::original<void*(*)(void*)>(0x1404adfd0)(event);
    reimpl::original<void(*)(void*,std::uint8_t)>(0x1404ae100)(event,no<=0);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    reimpl::original<void(*)(void*)>(0x1404908b0)(&m->Votes);
   }
  }
  if(vote.Capacity>=16)game_stl::Deallocate_Bytes(vote.Pointer,vote.Capacity+1);
 }
 if(!*engine::config::Game_Constants_Field<std::uint8_t,0x118a1>() || !m->Mode || m->Pause<=0 || m->Mode->World->State!=0)return;
 if(((m->Kind-1)&0xfffffffcu)==0 && m->Kind!=3) {
  // signature from call site 14028d5f8: rcx mode, rdx selection, r8d flag, r9d start.
  using F=void(*)(void*,void*,std::uint32_t,std::uint32_t);
  reinterpret_cast<F*>(m->Mode->Vtable)[78](m->Mode,m->Selected,m->SelectionFlag,m->Start);
  auto timeout=*engine::config::Game_Constants_Field<std::uint32_t,0x11e28>()*1000u;
  if(m->Start) {
   auto now=engine::timing::Clock_Ticks();
   if(now-engine::timing::Clock_Origin()-m->Start>timeout){Set_Player_Values_PU(&m->Votes,2,0);m->Start=0;}
  }
 } else if(m->Announce) {
  auto count=static_cast<std::int32_t>((*audio::Speech_Field<std::intptr_t,0x68>()-*audio::Speech_Field<std::intptr_t,0x60>())>>3);
  if(count==0){m->Announce=0;Announce_Battle_Selection_AAM(self);}
 }
}
REIMPL_REPLACE(0x14028d400,leaf::Update_Active_Mode_AAY);
}

namespace {
// GameObjectClass fields used by LuaAssembleFleetCommandClass::Function_Call.
struct Assemble_Object_AAY {
 std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[4];std::uint32_t Player;
 std::uint8_t Pad5c[0x23c];Type_AAY* Type;std::uint8_t Pad2a0[0x10];Assemble_Object_AAY* Parent;
 std::uint8_t Pad2b8[0x7d];std::uint8_t Planet,Fleet,Landed;
};
static_assert(offsetof(Assemble_Object_AAY,Id)==0x50);
static_assert(offsetof(Assemble_Object_AAY,Player)==0x58);
static_assert(offsetof(Assemble_Object_AAY,Type)==0x298);
static_assert(offsetof(Assemble_Object_AAY,Parent)==0x2b0);
static_assert(offsetof(Assemble_Object_AAY,Planet)==0x335);
static_assert(offsetof(Assemble_Object_AAY,Fleet)==0x336);
static_assert(offsetof(Assemble_Object_AAY,Landed)==0x337);
static_assert(offsetof(Fleet_Event_AAY,RefCount)==8);
}
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
namespace leaf {
void* Assemble_Fleet_AAY(void*,void* scriptArg,void* argsArg) {
 using namespace luascript;
 auto* script=static_cast<LuaScriptClass*>(scriptArg);auto* args=static_cast<LuaTable*>(argsArg);
 if(args->Value.Last-args->Value.First!=1){Script_Error_VR(script,"Assemble_Fleet -- invalid number of parameters.  Expected 1, got %d.",static_cast<int>(args->Value.Last-args->Value.First));return nullptr;}
 auto* var=args->Value.First[0];
 if(!Is_Kind_Of(var,0x140a15790)){Script_Error_VR(script,"Assemble_Fleet -- invalid type for parameter 1.  Expected lua table of units.");return nullptr;}
 var->AddRef();return engine::lua::With_Reference(var,[&]()->void* {auto* units=static_cast<LuaTable*>(var);
 if(units->Value.Last==units->Value.First){Script_Error_VR(script,"Assemble_Fleet -- table of units to assemble is empty.");return nullptr;}
 Fleet_Event_AAY event;Construct_FleetManagementEvent_Entry(&event);
 return engine::lua::With_Cleanup(&event,+[](void* p) noexcept {Destroy_Event_Targets_AAY(*static_cast<Fleet_Event_AAY*>(p));},[&]()->void* {
 Assemble_Object_AAY* fleet=nullptr;LuaTable* result=nullptr;bool failed=false;
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(units->Value.Last-units->Value.First);++i){
  auto* wrapper=units->Value.First[i];
  if(!Is_Kind_Of(wrapper,0x140a43b18)){Script_Error_VR(script,"Assemble_Fleet -- unexpected type found in table of units to assemble.  These should all be GameObjectWrappers");failed=true;break;}
  wrapper->AddRef();
  failed=engine::lua::With_Reference(wrapper,[&]()->bool {
  auto* obj=*reinterpret_cast<Assemble_Object_AAY**>(reinterpret_cast<char*>(wrapper)+0x60);
  if(!obj){Script_Error_VR(script,"Assemble_Fleet -- dead object found in table of units to assemble.");return true;}
  event.Player=obj->Player;auto* parent=obj->Parent;
  auto execute=[&](std::uint32_t planet,std::uint32_t dest,std::uint32_t unit,std::int32_t op){Set_Object_Reference_Ids(&event,planet,dest,unit,op,0,0x3fffff,0x3fffff);FleetManagementEvent_Execute_AAU(&event);};
  if(parent){
   if(parent->Fleet!=0xff){
    auto* planet=parent->Parent;
    if(!planet){Script_Error_VR(script,"Assemble_Fleet -- unit %s is in a fleet that is in transit.",obj->Type->Name.c_str());failed=true;}
    else if(fleet){if(planet!=fleet->Parent){Script_Error_VR(script,"Assemble_Fleet -- failed because not all units are at the same planet");failed=true;}else if(parent!=fleet)execute(planet->Id,fleet->Id,parent->Id,3);}
    else fleet=parent;
   }else if(parent->Planet!=0xff){
    if(fleet && fleet->Parent!=parent){Script_Error_VR(script,"Assemble_Fleet -- failed because not all units are at the same planet");failed=true;}
    else if(obj->Fleet!=0xff){if(fleet)execute(parent->Id,fleet->Id,obj->Id,3);else fleet=obj;}
    else if(obj->Landed!=0xff){
     execute(parent->Id,0x3fffff,obj->Id,4);
     if(obj->Parent==parent){Script_Error_VR(script,"Assemble_Fleet - unknown error putting landed unit %s into orbit.",obj->Type->Name.c_str());failed=true;}
     else{execute(parent->Id,fleet?fleet->Id:0x3fffff,obj->Id,0);fleet=obj->Parent;
      if(!fleet || fleet->Fleet==0xff){Script_Error_VR(script,"Assemble_Fleet - unknown error adding unit %s to a fleet.",obj->Type->Name.c_str());failed=true;}}
    }
   }else{Script_Error_VR(script,"Assemble_Fleet - unit %s is neither in a fleet nor landed.  This is a very unhappy state; how did it happen?",obj->Type->Name.c_str());failed=true;}
  }
  return failed;
  });if(failed)break;
 }
 if(!failed)return Return_Variable(nullptr,static_cast<LuaVar*>(Wrap_Game_Object_RP(fleet,script,1)));
 return result;
 });
 });
}
REIMPL_REPLACE(0x1406a62d0,leaf::Assemble_Fleet_AAY);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
namespace {
struct Map_Mode_AAY {std::uint8_t Pad[0x18];void* Primary;void* Secondary;};
static_assert(offsetof(Map_Mode_AAY,Primary)==0x18);
static_assert(offsetof(Map_Mode_AAY,Secondary)==0x20);
void Concat_Recording_AAY(String& path,const char* suffix,std::uint64_t length){
 if(0x7fffffffffffffffULL-path.Size<length)reimpl::original<void(*)()>(0x140022610)();
 String result;result.Pointer=nullptr;result.Size=path.Size+length;result.Capacity=15;
 if(result.Size>15){result.Capacity=result.Size|15;if(result.Capacity>0x7fffffffffffffffULL)result.Capacity=0x7fffffffffffffffULL;else if(result.Capacity<22)result.Capacity=22;result.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(result.Capacity+1));}
 auto* data=result.Capacity>15?result.Pointer:result.Buffer;
 std::memmove(data,path.c_str(),path.Size);std::memmove(data+path.Size,suffix,length);data[result.Size]=0;
 game_stl::Tidy(&path);path=result;
}
}
namespace leaf {
std::uint32_t Load_Map_Dialog_AAY(const char* filename){
 if(!filename)return false;
 Debug_Printf("LoadMapDialogClass::Load_Map '%s'\012",filename);
 FileClass file(filename);if(!file.FileClass::Open(0,false))return false;
 file.FileClass::Close();
 Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());Pop_Active_Mode_WQ(engine::modes::Manager_Field<void,0x0>(),1);
 Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
 engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
 String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;Assign_String_TA(&name,filename,std::strlen(filename));
 bool loaded=Load_Map_AAP(&name,5,0xffffffff,0,1);game_stl::Tidy(&name);if(!loaded)return false;
 if(!*reimpl::at<std::uint8_t>(0x140a61f81))*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled)=0;
 else{
  name.Pointer=nullptr;name.Size=0;name.Capacity=15;Assign_String_TA(&name,filename,std::strlen(filename));
  Rename_And_Clear_Buffers_TX(events::Scheduled_Field<void,0x0>(),&name);game_stl::Tidy(&name);*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Enabled)=1;
  String base;auto* path=static_cast<String*>(Build_User_Data_Path_UA(&base,engine::saves::Recordings_Name));
  if(path->Capacity-path->Size>=1){auto n=path->Size++;auto* data=path->Capacity>15?path->Pointer:path->Buffer;data[n]='\\';data[n+1]=0;}
  else path=static_cast<String*>(Grow_String_Append_SW(path,1,0,reimpl::at<const char>(0x140802234),1));
  String moved=*path;path->Size=0;path->Capacity=15;path->Buffer[0]=0;
  auto& recording=*engine::application::Startup_Field<String >(&engine::application::Startup().Recording_Path);game_stl::Tidy(&recording);recording=moved;game_stl::Tidy(&base);
  SYSTEMTIME time;(*reimpl::at<void(WINAPI*)(SYSTEMTIME*)>(reimpl::Import::KERNEL32_GetLocalTime))(&time);
  char stamp[272];Format_Narrow_Unbounded_Flagged_IY(stamp,"%d-%d-%d - %02d-%02d-%02d",static_cast<int>(time.wMonth),static_cast<int>(time.wDay),static_cast<int>(time.wYear),static_cast<int>(time.wHour),static_cast<int>(time.wMinute),static_cast<int>(time.wSecond));
  Concat_Recording_AAY(recording,stamp,std::strlen(stamp));Concat_Recording_AAY(recording,".rec",4);
 }
 auto* mode=*engine::modes::Manager_Field<Map_Mode_AAY*,0x38>();Set_Contained_Render_Color_XA(mode->Primary,0);
 mode=*engine::modes::Manager_Field<Map_Mode_AAY*,0x38>();Set_Contained_Render_Color_XA(mode->Secondary,0);Reset_Cursor_UU();
 char upper[272];std::strcpy(upper,filename);foundation::Uppercase(upper);
 if(foundation::Find_Substring(upper,reimpl::at<const char>(0x1408155e0)))Switch_Player_Side_XK(::players::Primary_Field<void>());
 if(foundation::Find_Substring(upper,reimpl::at<const char>(0x1408155f8)))Switch_Player_Side_XK(::players::Primary_Field<void>());
 return true;
}
REIMPL_REPLACE(0x1400c0110,leaf::Load_Map_Dialog_AAY);
}

#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
namespace leaf {
std::uint32_t Quick_Load_Map_AAY(){
 Reset_Cursor_UU();
 String arial;arial.Pointer=nullptr;arial.Size=5;arial.Capacity=15;std::memcpy(arial.Buffer,"Arial\000",6);
 void* font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&arial,16,1,0,0,1.0f);game_stl::Tidy(&arial);
 const auto* source=&engine::config::Splash_Name(engine::config::Game_Constants_Field<void,0x0>(),localization::Current_As<std::int32_t>(),localization::Region_As<std::int32_t>());
 String splash;splash.Size=source->Size;splash.Capacity=15;
 if(splash.Size<16)std::memcpy(splash.Buffer,source->c_str(),16);
 else{splash.Capacity=splash.Size|15;if(splash.Capacity>0x7fffffffffffffffULL)splash.Capacity=0x7fffffffffffffffULL;splash.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(splash.Capacity+1));std::memmove(splash.Pointer,source->c_str(),splash.Size+1);}
 if(!splash.Size){auto* fallback="Splash.TGA";Assign_String_TA(&splash,fallback,std::strlen(fallback));}
 void* texture=Load_Texture_Wrapper_BT(splash.c_str(),1,0);
 engine::ui::Create_Splash_Rectangle(texture);
 auto add=[](void* item){engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),item);};
 char text[256];wchar_t wide[264];Format_Narrow_Unbounded_Flagged_IY(text,"  Quick Loading Map %s...",reimpl::at<String>(0x140a10cc0)->c_str());
 reimpl::original<std::size_t(*)(wchar_t*,const char*,std::size_t)>(0x140780628)(wide,text,256);
 float color[4];auto* preset=engine::graphics::Palette_Color(10);Copy_Float4(color,preset);
 game_stl::WString label;label.Pointer=nullptr;label.Size=0;label.Capacity=7;Assign_Wide_Text_TC(&label,wide,std::wcslen(wide));
 void* draw=game_stl::Game_New(200);
 if(draw){float copied[4];auto* c=Copy_Float4(copied,color);float width=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&label),font,0);draw=Construct_Positioned_Draw_Text_TZ(draw,&label,0.5f-width/2.0f,0.75f,c,font,0,0);}
 add(draw);
 if(leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0)) {
  Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());
  End_Scene_Forward_RW();
  Advance_Frame_Time_AAK();
 }
 bool loaded=Load_Map_AAP(reimpl::at<void>(0x140a10cc0),0,0xffffffff,3,1);
 engine::ui::Release_Splash_Rectangle();
 if(draw){Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),draw);(*reinterpret_cast<void*(** const*)(void*,std::uint32_t)>(draw))[0](draw,1);}
 if(font)Release_Cached_Raster_QJ(engine::text::Font_Manager(),font);
 game_stl::Tidy(&label);game_stl::Tidy(&splash);return loaded;
}
REIMPL_REPLACE(0x140068b20,leaf::Quick_Load_Map_AAY);
}

#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
namespace {
// Combat target state and GameObjectClass fields read by 140634810.
struct Combat_Type_AAY {std::uint8_t Pad[0x80];std::uint8_t Special;std::uint8_t Pad81[0x1d];std::uint8_t ForceState2;std::uint8_t Pad9f[5];std::uint8_t AllowTarget;std::uint8_t Pada5;std::uint8_t Face;std::uint8_t Pada7[8];std::uint8_t Stationary;std::uint8_t Padb0[0x2300];float Range;};
static_assert(offsetof(Combat_Type_AAY,Special)==0x80);
static_assert(offsetof(Combat_Type_AAY,ForceState2)==0x9e);
static_assert(offsetof(Combat_Type_AAY,AllowTarget)==0xa4);
static_assert(offsetof(Combat_Type_AAY,Face)==0xa6);
static_assert(offsetof(Combat_Type_AAY,Stationary)==0xaf);
static_assert(offsetof(Combat_Type_AAY,Range)==0x23b0);
struct Combat_Object_AAY;
struct Combat_State_AAY {std::uint8_t Pad[8];Combat_Object_AAY* Target;void* Attachment;std::int32_t State;std::uint8_t Pad1c[0x64];void* Movement;void* Aiming;std::uint8_t Pad90[0xb8];Combat_Object_AAY* Remembered;};
static_assert(offsetof(Combat_State_AAY,Target)==8);
static_assert(offsetof(Combat_State_AAY,Attachment)==0x10);
static_assert(offsetof(Combat_State_AAY,State)==0x18);
static_assert(offsetof(Combat_State_AAY,Movement)==0x80);
static_assert(offsetof(Combat_State_AAY,Aiming)==0x88);
static_assert(offsetof(Combat_State_AAY,Remembered)==0x148);
struct Combat_Locomotor_AAY {std::uint8_t Pad[0x1f0];void* Queue;};
static_assert(offsetof(Combat_Locomotor_AAY,Queue)==0x1f0);
struct Combat_Count_AAY {std::uint8_t Pad[0x10];std::int32_t Count;};
static_assert(offsetof(Combat_Count_AAY,Count)==0x10);
struct Combat_Object_AAY {
 void** Vtable;std::uint8_t Pad08[0x50];std::int32_t Player;std::uint8_t Pad5c[0x1c];float Position[3];
 std::uint8_t Pad84[0x24];Combat_Locomotor_AAY* Locomotor;std::uint8_t Padb0[0x40];Combat_State_AAY* Combat;
 std::uint8_t Padf8[0x1a0];Combat_Type_AAY* Type;std::uint8_t Pad2a0[0x30];Combat_Count_AAY* Abilities;
 std::uint8_t Pad2d8[0x5b];std::uint8_t MovementKind;std::uint8_t Pad334[0x14];std::uint8_t Transport;
 std::uint8_t Pad349[0x57];std::uint8_t Flags,Flags1;std::uint8_t Pad3a2[5];std::uint8_t Invalid;
 std::uint8_t Pad3a8[0xc];std::uint8_t Disabled;
};
static_assert(offsetof(Combat_Object_AAY,Vtable)==0);
static_assert(offsetof(Combat_Object_AAY,Player)==0x58);
static_assert(offsetof(Combat_Object_AAY,Position)==0x78);
static_assert(offsetof(Combat_Object_AAY,Locomotor)==0xa8);
static_assert(offsetof(Combat_Object_AAY,Combat)==0xf0);
static_assert(offsetof(Combat_Object_AAY,Type)==0x298);
static_assert(offsetof(Combat_Object_AAY,Abilities)==0x2d0);
static_assert(offsetof(Combat_Object_AAY,MovementKind)==0x333);
static_assert(offsetof(Combat_Object_AAY,Transport)==0x348);
static_assert(offsetof(Combat_Object_AAY,Flags)==0x3a0);
static_assert(offsetof(Combat_Object_AAY,Flags1)==0x3a1);
static_assert(offsetof(Combat_Object_AAY,Invalid)==0x3a7);
static_assert(offsetof(Combat_Object_AAY,Disabled)==0x3b4);
struct Combat_Ability_Type_AAY {std::uint8_t Pad[0x48];std::uint32_t Kind;};
struct Combat_Ability_AAY {std::uint8_t Pad[0x20];Combat_Ability_Type_AAY* Type;};
static_assert(offsetof(Combat_Ability_Type_AAY,Kind)==0x48);
static_assert(offsetof(Combat_Ability_AAY,Type)==0x20);
// All signatures below come from the named call sites in 140634810; integer
// arguments reflect register write widths, with vtable-address scratch omitted.
template<class R,class... A> R Combat_Virtual_AAY(void* object,std::size_t slot,A... args){return (*reinterpret_cast<R(** const*)(void*,A...)>(object))[slot](object,args...);}
}
namespace leaf {
std::uint32_t Update_Combat_Target_AAY(void* self,void* object,std::uint32_t frame){
 auto* owner=static_cast<Combat_Object_AAY*>(object);auto* state=owner->Combat;
 Clear_Pending_Record_Entry(self);auto* locomotor=owner->Locomotor;
 // 140634853 slot33: rcx; 1406348cd/8e8 slots44/45: rcx,rdx,r8.
 const auto* previous=state->Target;
 const bool locked=Combat_Virtual_AAY<bool>(self,33);
 const char* result=locked?"slot33":"no-queue";
 std::int32_t index=-1;
 void* queue_target=nullptr;
 if(!locked && locomotor && locomotor->Queue){
  auto* target=Find_Queued_Target_CF(locomotor->Queue,&index,0);
  queue_target=target;
  result=target?"ineligible":"no-target";
  if(target)engine::application::Observe_Barrage_Eligibility(owner,frame,target);
  if(target && reimpl::original<bool(*)(void*)>(0x1405680b0)(target)){
   void* attachment=index>=0?Vector_Element_Or_Null(target,index):nullptr;
   if(!Combat_Virtual_AAY<bool>(self,44,target,attachment))result="slot44-false";
   else if(Combat_Virtual_AAY<bool>(self,45,target,attachment))result="slot45-true";
   else{
    result="slot26";
    // 140634907 slot26: rcx,rdx,r8,r9b,stack byte.
    Combat_Virtual_AAY<void>(self,26,target,attachment,std::uint8_t{1},std::uint8_t{1});
    for(std::int32_t i=0;i<(owner->Abilities?owner->Abilities->Count:0);++i){auto* a=static_cast<Combat_Ability_AAY*>(Vector_Element_Or_Null(owner,i));if(a && a->Type->Kind-5U<6)Set_Target_State_KR(a,target,attachment);}
   }
  }
 }
 engine::application::Observe_Barrage_Selection(owner,frame,previous,queue_target,result,index);
 // 140634972 slot30 returns eax; 140634984 slot27 takes dl.
 if(!state->Target){if(Combat_Virtual_AAY<std::int32_t>(self,30))Combat_Virtual_AAY<void>(self,27,std::uint8_t{1});
  if(owner->Flags1&0x10)return 0x650000;
  float rating=-1.0f;void* attachment=nullptr;std::uint8_t flag=0;auto* target=Choose_Order_Target_AAS(self,frame,&attachment,&flag,&rating);
  if(target)Dispatch_Attack_WB(owner,target,0,0,0,0xffffffff,0);return 0x650000;
 }
 auto reset=[&](){Combat_Virtual_AAY<void>(self,27,static_cast<std::uint8_t>(state->Target==state->Remembered));};
 auto setState=[&](std::uint32_t value){Combat_Virtual_AAY<void>(self,31,value);}; // 140634da1 etc.: edx.
 auto* target=state->Target;
 if(target->Invalid || target->Disabled || (target->Flags&0x42) ||
   (leaf::Timeout_Check_Field_2BC_Entry(target) && !owner->Type->AllowTarget) ||
   Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),owner->Player,state->Target,1)==1){reset();return 0x650000;}
 if(!Combat_Virtual_AAY<bool>(self,33) && (GameObject_Can_Move_OT(owner) || !Byte_D1_Of_Ptr_298_Or_Zero(owner) || owner->Type->Stationary)){
  target=state->Target;float rating=1.0e18f;std::int32_t reason=0;
  bool valid=Validate_Attack_Target_WL(self,target,&rating,&reason);bool recovery=Recovery_Cost_Fits_PB(self,target);
  if(!valid || (!recovery && rating!=1.0f)){
   float newRating=-1.0f;void* attachment=nullptr;std::uint8_t flag=0;
   auto* candidate=Choose_Order_Target_AAS(self,frame,&attachment,&flag,&newRating);
   if(!candidate){if(!valid){Combat_Virtual_AAY<void>(self,27,std::uint32_t{0});return 0x650000;}}
   else if(candidate!=target && (!valid || Prefer_Target_AAG(self,candidate,newRating,target,rating)))Dispatch_Attack_WB(owner,candidate,0,0,0,0xffffffff,0);
  }
 }
 // 140634b93/cee/ef4 GameObject slot2: rcx,edx=1; 140634ba8 slot76: rcx,rdx,r8d.
 if(owner->MovementKind!=0xff){auto* move=Combat_Virtual_AAY<void*>(owner,2,std::uint32_t{1});if(move)Combat_Virtual_AAY<void>(move,76,state->Target,std::uint32_t{0});}
 bool allowed=Combat_Virtual_AAY<bool>(self,44,state->Target,state->Attachment) && !Combat_Virtual_AAY<bool>(self,45,state->Target,state->Attachment);
 if(allowed){
  if(state->Aiming){
   void* queued=nullptr;if(locomotor && locomotor->Queue)queued=Find_Queued_Target_CF(locomotor->Queue,nullptr,-1);
   if(!GameObjectClass_Has_Active_Orders_OI(owner) && Can_Execute_Queued_Ability_SN(self))GameObject_Stop_Locomotor_OP(owner);
   if(!GameObjectClass_Is_Locomotor_State24_OI(owner) && !GameObjectClass_Is_Locomotor_State26_OI(owner) &&
    (!reimpl::original<bool(*)(void*,std::uint8_t)>(0x14039a320)(owner,1) || GameObject_Can_Move_OT(owner) || owner->Type->Stationary)){
    if(!reimpl::original<bool(*)(void*,void*)>(0x140631cc0)(state->Aiming,state->Target)){
     if(GameObject_Can_Move_OT(owner) || queued!=state->Target || !state->Target->Type->Special){reset();return 0x650000;}
     if(!GameObjectClass_Has_Active_Orders_OI(owner)){
      auto* move=Combat_Virtual_AAY<void*>(owner,2,std::uint32_t{1});
      if(move){auto* t=state->Target;float position[3]={t->Position[0],t->Position[1],t->Position[2]};
       if(t->Transport!=0xff){auto* resolved=static_cast<Combat_Object_AAY*>(Resolve_Transport_Target_NY(self,t));if(resolved)std::memcpy(position,resolved->Position,sizeof position);}
       float delta[3]={position[0]-owner->Position[0],position[1]-owner->Position[1],position[2]-owner->Position[2]};
       // 140634d7d slot67: rcx,rdx. Rule14: xmm values stored into the pointed record.
       Combat_Virtual_AAY<void>(move,67,delta);
      }
     }setState(3);
    }else setState(Set_Aiming_Target_Object_PY(state->Aiming,state->Target)?4:3);
   }
  }else{
   if(!state->Movement)setState(4);
   else if(GameObjectClass_Has_Active_Orders_OI(owner))setState(leaf::Object_Model_Animation_Count_As<std::int32_t>(owner,5)?2:4);
   else{
    // 140634e2a/f17 slot48: rcx,rdx; 140634eb8 slot47: rcx,edx.
    auto canMove=Combat_Virtual_AAY<std::uint8_t>(self,48,state->Target);
    if(Can_Execute_Queued_Ability_SN(self))GameObject_Stop_Locomotor_OP(owner);
    if((!Byte_D1_Of_Ptr_298_Or_Zero(owner) || owner->Type->Face || owner->Type->Stationary) && canMove){Combat_Virtual_AAY<void>(self,47,std::uint32_t{1});setState(3);}
    else{
     if(!Byte_D1_Of_Ptr_298_Or_Zero(owner)){auto* t=state->Target;if(t->Transport!=0xff)t=static_cast<Combat_Object_AAY*>(Resolve_Transport_Target_NY(self,t));if(t)Face_Object_Toward_PG(owner,t->Position);}
     setState(4);
    }
    if(Combat_Virtual_AAY<std::int32_t>(self,30)==3){
     if(canMove==1){auto* move=Combat_Virtual_AAY<void*>(owner,2,std::uint32_t{1});if(move){
       // 140634f06 slot93: rcx,rdx.
       Combat_Virtual_AAY<void>(move,93,state->Target);if(!Combat_Virtual_AAY<bool>(self,48,state->Target))setState(4);
      }}else setState(4);
    }
   }
  }
 }
 if(Combat_Virtual_AAY<std::int32_t>(self,30)==4)Combat_Virtual_AAY<void>(self,47,std::uint8_t{1}); // 140634f80: dl.
 if(allowed){if(state->Aiming)reimpl::original<bool(*)(void*,void*)>(0x140631cc0)(state->Aiming,state->Target);}
 else{
  if(state->Aiming)reimpl::original<void(*)(void*,std::uint8_t)>(0x1406319d0)(state->Aiming,1);
  if(state->Target){
   // comiss 0,Range; jb includes unordered (NaN).
   if((!GameObject_Can_Move_OT(owner) && !GameObjectClass_Is_Locomotor_State24_OI(owner)) || !(0.0f>=owner->Type->Range)){
    if(Combat_Virtual_AAY<std::int32_t>(self,30)!=2)setState(2);
   }else reset();
  }
 }
 if(state->State==4 && state->Target && state->Target==state->Remembered && state->Target->Type->ForceState2)setState(2);
 return 0x650000;
}
}

REIMPL_REPLACE(0x140634810,leaf::Update_Combat_Target_AAY);

#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
namespace {
void Fixed_String_AAY(String& value,const char* text,std::uint64_t size){value.Pointer=static_cast<char*>(game_stl::Game_New(32));value.Size=size;value.Capacity=31;std::memcpy(value.Pointer,text,size);value.Pointer[size]=0;}
void Add_Render_AAY(void* scene,void* item){engine::ui::Append_UI_Primitive(scene,item);}
}
namespace leaf {
void Show_Main_Menu_AAY(){
 engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::MainMenuEntered);
 auto gui=[](){return engine::ui::Primary_GUI_Field<void,0>();};auto id=[](){return engine::ui::Main_Menu_Dialog_Id();};
 if(engine::ui::Main_Menu_Active()==1 && engine::ui::Find_Visible_Dialog_By_Id(gui(),id()))return;
 auto* connection=engine::steam::Get_Connection();
 Release_Connection_Pair_VW(connection,0,0,0);
 if(*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()>0)engine::ui::Close_All_Dialogs(gui());
 if(*engine::config::Game_Constants_Field<std::uint8_t,0x11e2c>()==1){
  if(!*engine::application::Demo_Field<std::uint8_t,0xc>()){engine::application::Reset_Demo_Timer(engine::application::Demo_Field<void,0x0>());Advance_Demo_Map_AAP(engine::application::Demo_Field<void,0x0>());}
  else engine::application::Check_Demo_Timer(engine::application::Demo_Field<void,0x0>(),engine::timing::Clock_Ticks()-engine::timing::Clock_Origin());
 }
 engine::ui::Ensure_Menu_Background(+[]()->void* {
  game_stl::String name;game_stl::Construct_Empty(&name);
  try {
   Copy_String_Construct(&name,Type_String_Or_Default_LU(engine::config::Game_Constants_Field<void,0x0>(),localization::Current_As<std::uint32_t>()));
   if(!name.Size){const char* fallback=*reimpl::at<const char*>(0x140a118e0);Assign_String_TA(&name,fallback,std::strlen(fallback));}
   void* texture=Load_Texture_Wrapper_BT(name.c_str(),1,0);game_stl::Tidy(&name);return texture;
  }catch(...){game_stl::Tidy(&name);throw;}
 });
 engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::MainMenuBackgroundReturned);
 engine::ui::Main_Menu_Resources().Raster_A=nullptr;engine::ui::Main_Menu_Resources().Raster_B=nullptr;engine::ui::Main_Menu_Resources().Primitive_A=nullptr;engine::ui::Main_Menu_Resources().Primitive_B=nullptr;
 engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::MainMenuDialogBegin);
 String name;Fixed_String_AAY(name,"IDD_MAIN_MENU_DIALOG",20);
 engine::ui::Main_Menu_Dialog_Id()=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui(),&name,reinterpret_cast<void*>(&Handle_Main_Menu_ACV),2,1,1.0f,1));game_stl::Tidy(&name);
 engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::MainMenuDialogReturned);
 Fixed_String_AAY(name,"IDC_DIALOG_CLOSE_BUTTON",23);Set_Gadget_Visible_NY(gui(),id(),reinterpret_cast<const std::string*>(&name),0);game_stl::Tidy(&name);
 Fixed_String_AAY(name,"Main_Menu_Music_Event",21);Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&name,13,0,0);game_stl::Tidy(&name);
 auto* version=Format_Version_String_Once();float color[4];
 engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,40,160,255,128);
 auto* timestamp=Format_Game_Build_Timestamp_CU(0,0);char text[304];Format_Narrow_Unbounded_Flagged_IY(text,"V %s %s",version,timestamp);
 name.Pointer=nullptr;name.Size=0;name.Capacity=15;Assign_String_TA(&name,text,std::strlen(text));game_stl::WString wide;Convert_Ansi_Wide_UC(&wide,&name);game_stl::Tidy(&name);
 void* draw=game_stl::Game_New(200);if(draw){float copied[4];auto* c=Copy_Float4(copied,color);draw=Construct_Positioned_Draw_Text_TZ(draw,&wide,0.0f,0.0f,c,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Menu),0,1);}
 engine::application::Current().Menu_Version_Text=draw;Add_Render_AAY(engine::ui::Overlay_UI_Scene(),draw);
 engine::application::Position_Menu_Version_Text();
 bool resume=Has_Auto_Save_HF(&engine::saves::Metadata());
 Fixed_String_AAY(name,"IDC_MAIN_MENU_RESUME_GAME",25);
 if(resume)Named_Control_Slot11_RA(gui(),id(),reinterpret_cast<const std::string*>(&name));else Invoke_Named_Control_Slot12_RD(gui(),id(),reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);
 Fixed_String_AAY(name,"IDC_MAIN_MENU_PLAY_DEMO",23);Invoke_Named_Control_Slot12_RD(gui(),id(),reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);
 auto named=[&](const char* text,std::uint64_t size){name.Pointer=nullptr;name.Size=0;name.Capacity=15;Assign_String_TA(&name,text,size);};
 named("IDC_MAIN_MENU_PLAY_DEMO",23);Set_Gadget_Visible_NY(gui(),id(),reinterpret_cast<const std::string*>(&name),0);game_stl::Tidy(&name);
 named("IDC_MAIN_MENU_SINGLE_PLAYER_GAMES",33);Named_Control_Slot11_RA(gui(),id(),reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);
 named("IDC_MAIN_MENU_SINGLE_PLAYER_GAMES",33);Set_Gadget_Visible_NY(gui(),id(),reinterpret_cast<const std::string*>(&name),1);game_stl::Tidy(&name);
 named("IDC_MENU_PETRO_LOGO",19);leaf::Take_Value_90_And_Mark_Q(gui(),id(),&name);game_stl::Tidy(&name);
 if(!engine::ui::Main_Menu_Fade().Started){
  engine::ui::Main_Menu_Fade().Started=1;
  if(!engine::ui::Main_Menu_Fade().Primitive){
   float black[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(black,0,0,0,255);
   void* rect=game_stl::Game_New(0x50);if(rect){float copied[4];Copy_Float4(copied,black);rect=FillRect_Construct_JK(rect,0.0f,0.0f,1.0f,1.0f,copied);}
   engine::ui::Main_Menu_Fade().Primitive=rect;Add_Render_AAY(engine::ui::Overlay_UI_Scene(),rect);
   engine::ui::Main_Menu_Fade().Started_At=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();

  }
 }
 engine::ui::Main_Menu_Active()=1;game_stl::Tidy(&wide);
 engine::development::Trace_Startup_Phase(engine::development::Startup_Phase::MainMenuPublished);
 engine::application::Run_Optional_Menu_Probe();
}
}

REIMPL_REPLACE(0x1400c58e0,leaf::Show_Main_Menu_AAY);

#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
namespace {
struct Command_Input_AAY {
 std::uint8_t Pad[0x70];void* Source;void* Destination;DynamicVectorClass<void*> Lines;
 std::uint8_t Pad98[8];std::uint64_t LineCount;std::uint8_t Pada8[0x10];game_stl::Vector<void*> Selection;
 std::uint8_t Padd0[0x14];std::uint8_t Dragging,Selecting;std::uint8_t Pade6[0xe];float Mouse[2];
 std::uint8_t Padfc[0x834];DynamicVectorClass<void*> SpecialObjects;std::int32_t SpecialKind,SpecialMode;
};
static_assert(offsetof(Command_Input_AAY,Source)==0x70);
static_assert(offsetof(Command_Input_AAY,Destination)==0x78);
static_assert(offsetof(Command_Input_AAY,Lines)==0x80);
static_assert(offsetof(Command_Input_AAY,LineCount)==0xa0);
static_assert(offsetof(Command_Input_AAY,Selection)==0xb8);
static_assert(offsetof(Command_Input_AAY,Dragging)==0xe4);
static_assert(offsetof(Command_Input_AAY,Selecting)==0xe5);
static_assert(offsetof(Command_Input_AAY,Mouse)==0xf4);
static_assert(offsetof(Command_Input_AAY,SpecialObjects)==0x930);
static_assert(offsetof(Command_Input_AAY,SpecialKind)==0x948);
static_assert(offsetof(Command_Input_AAY,SpecialMode)==0x94c);
struct Command_Object_AAY {std::uint8_t Pad[0x333];std::uint8_t Movement;std::uint8_t Pad334[2];std::uint8_t Fleet;std::uint8_t Pad337[0x11];std::uint8_t Garrison;std::uint8_t Pad349[0x20];std::uint8_t Station;std::uint8_t Pad36a[0xe];std::uint8_t Ability;std::uint8_t Pad379[0x15];std::uint8_t Hardpoint;};
static_assert(offsetof(Command_Object_AAY,Movement)==0x333);
static_assert(offsetof(Command_Object_AAY,Fleet)==0x336);
static_assert(offsetof(Command_Object_AAY,Garrison)==0x348);
static_assert(offsetof(Command_Object_AAY,Station)==0x369);
static_assert(offsetof(Command_Object_AAY,Ability)==0x378);
static_assert(offsetof(Command_Object_AAY,Hardpoint)==0x38e);
// Private accessor callees retain their exact pointer/integer signatures.
template<std::uintptr_t VA> void* Command_Pointer_AAY(void* p){return reimpl::original<void*(*)(void*)>(VA)(p);}
template<std::uintptr_t VA> std::uint32_t Command_Dword_AAY(void* p){return reimpl::original<std::uint32_t(*)(void*)>(VA)(p);}
template<std::uintptr_t VA> void Command_Void_AAY(void* p){reimpl::original<void(*)(void*)>(VA)(p);}
std::int32_t Command_Count_AAY(void* p){return reimpl::original<std::int32_t(*)(void*)>(0x140047840)(p);}
void** Command_Element_AAY(void* p,std::int32_t index){return reimpl::original<void**(*)(void*,std::int32_t)>(0x140046c40)(p,index);}
void* Command_Mode_AAY(){return Command_Pointer_AAY<0x1400477f0>(engine::modes::Manager_Field<void,0x0>());}
std::int32_t Command_Player_AAY(){return leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());}
void Command_Submit_AAY(void* e){leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),e);}
void Command_Sound_AAY(void* sound){leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);}
void Command_Fail_AAY(){Command_Sound_AAY(*audio::Audio_Constants_Field<void*,0x68>());}
void Command_Zero_Position_AAY(float* point){reimpl::original<float*(*)(float*,float,float,float)>(0x140046400)(point,0.0f,0.0f,0.0f);}
void Command_Screen_Position_AAY(float* point){if(leaf::Get_Active_Mode_LZ(engine::modes::Manager_Field<void,0x0>())==1)leaf::Screen_Terrain_Point_TA(Command_Mode_AAY(),engine::input::Mouse_Position()[0],engine::input::Mouse_Position()[1],point);}
void* Command_Construct_AAY(std::uintptr_t address,std::uint64_t size){auto* e=game_stl::Game_New(size);return e?reimpl::original<void*(*)(void*)>(address)(e):nullptr;}
void Command_Transport_Event_AAY(void* unit,void* target,const float* position,std::int32_t player){auto* e=Command_Construct_AAY(0x14040a130,0x68);reimpl::original<void(*)(void*,void*,void*,const float*,std::int32_t)>(0x14040a650)(e,unit,target,position,player);Command_Submit_AAY(e);}
}
namespace leaf {
void Dispatch_Mouse_Command_AAY(void* self,std::int32_t command,const float* mouse,void* object,void* ability){
 auto* input=static_cast<Command_Input_AAY*>(self);auto* obj=static_cast<Command_Object_AAY*>(object);
 if(command<0 || command>=35)return;
 if(input&&mouse&&input->SpecialKind==28){
  static const bool ping=engine::development::Background()&&engine::development::Environment("EAW_FORK_SCOUT_SURVEY")=="ping";
  if(ping)std::fprintf(stderr,"Fork ping dispatch: cursor=%d count=%d pixel=%.0f,%.0f picked=%u\n",
       command,Command_Count_AAY(&input->SpecialObjects),mouse[0],mouse[1],unsigned(object!=nullptr));
 }
 reimpl::original<void(*)(void*,std::uint8_t)>(0x140048200)(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);
 reimpl::original<void(*)(void*,std::uint8_t)>(0x140048230)(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);
 switch(command-1){
 case 0:case 1:
  if(obj && obj->Fleet==0xff){
   if(obj->Hardpoint!=0xff && ability && Clamp_Field_28_By_Value(ability)<1.0f){
    auto player=Command_Player_AAY();if(!static_cast<std::uint8_t>(Byte_6f_Or_Id_Contained_LH(ability,player))){
     auto* memory=game_stl::Game_New(0x58);auto* e=memory?Construct_Repair_Hardpoint_Event_LU(memory):nullptr;
     player=Command_Player_AAY();auto abilityId=Command_Dword_AAY<0x140047880>(ability);auto objectId=Command_Dword_AAY<0x140047860>(object);Set_Triple_RY(e,objectId,abilityId,player);Command_Submit_AAY(e);
     auto* p=Current_Pointer(::players::Primary_Field<void>());auto* sounds=Command_Pointer_AAY<0x140047850>(p);auto* sound=Command_Pointer_AAY<0x1400478f0>(sounds);if(sound)Command_Sound_AAY(sound);return;
    }
   }
   reimpl::original<void*(*)(void*,const void*)>(0x1400463d0)(input->Mouse,mouse);input->Selecting=1;Select_Object_With_Modifiers_CW(self,object,1);
  }break;
 case 2:if(object)Issue_Escort_Order_XJ(self,object,ability,1);else{float point[2];auto* p=reimpl::original<float*(*)(float*,const float*)>(0x1400463d0)(point,mouse);Issue_Mouse_Movement_AAE(self,p,0,1);}break;
 case 3:case 30:{float point[2];auto* p=reimpl::original<float*(*)(float*,const float*)>(0x1400463d0)(point,mouse);Issue_Mouse_Movement_AAE(self,p,0,1);break;}
 case 4:case 33:Issue_Attack_Command_YC(self,object,ability,0,1);break;
 case 5:case 6:Command_Fail_AAY();break;
 case 7:{float point[2];reimpl::original<void*(*)(void*,const void*)>(0x1400463d0)(point,mouse);Issue_Cursor_Target_Event_YK(self,point);break;}
 case 8:case 9:case 10:
  if(object){if(command==9 && obj->Movement!=0xff)Select_Object_With_Modifiers_CW(self,object,1);
   auto* type=Command_Pointer_AAY<0x140047940>(object);auto* name=Command_Pointer_AAY<0x140047890>(type);auto* text=Command_Pointer_AAY<0x140048cb0>(name);
   const char* message=command==9 ? "%s: Activate command bar tactical build menu...\n" :
                       command==10 ? "%s: Activate command bar tactical sell menu...\n" :
                                     "%s: Activate command bar tactical special ability palette menu...\n";
   Debug_Printf(message,text);
   if(command==9)Show_Production_Options_WR(engine::ui::Command_Bar_At<void,0x140b27f60>(),object);else if(command==10)Show_Sell_Component_YW(engine::ui::Command_Bar_At<void,0x140b27f60>(),object);else Update_Object_Ability_Labels_YZ(engine::ui::Command_Bar_At<void,0x140b27f60>(),object);
  }break;
 case 14:case 19:case 21:case 23:case 25:case 27:Play_Command_Feedback_XJ(self,command);break;
 case 15:if(!static_cast<std::uint8_t>(Command_Dword_AAY<0x1400479e0>(engine::ui::Command_Bar_At<void,0x140b27f60>())))Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(),object,0);break;
 case 24:if(input->SpecialKind>0 && input->SpecialKind<77){float position[4];Screen_To_Ground_TX(self,position,mouse);Play_Command_Feedback_XJ(self,command);Command_Void_AAY<0x140036140>(self);}break;
 case 31:Issue_Garrison_Orders_ZX(self,object);break;
 case 32:Garrison_Object_Event_YE(self,object);break;
 case 11:case 12:{
  bool sent=false;void* mode=Command_Mode_AAY();
  if(mode){
   for(std::int32_t i=0;i<reimpl::original<std::int32_t(*)(void*)>(0x14018ced0)(mode);++i){
    auto player=Command_Player_AAY();auto* unit=reimpl::original<void*(*)(void*,std::int32_t,std::int32_t)>(0x14035e4d0)(mode,player,i);
    if(!unit)continue;auto* abilityState=Command_Pointer_AAY<0x140047900>(unit);if(!abilityState)continue;
    if(static_cast<std::uint8_t>(Command_Dword_AAY<0x1400479f0>(abilityState))==1){float position[4];Command_Zero_Position_AAY(position);Command_Screen_Position_AAY(position);Command_Transport_Event_AAY(unit,object,position,-1);reimpl::original<void(*)(void*,std::uint8_t)>(0x140048240)(abilityState,0);sent=true;break;}
   }
   // 140042bb0 GameMode slot28: rcx, eax return (signature from call site).
   if(!sent && Combat_Virtual_AAY<std::int32_t>(mode,28)==2){
    auto* player=Current_Pointer(::players::Primary_Field<void>());auto* sounds=Command_Pointer_AAY<0x140047850>(player);
    if(static_cast<std::uint8_t>(Command_Dword_AAY<0x140047810>(sounds))==1){
     float position[4];Command_Zero_Position_AAY(position);auto* world=Command_Pointer_AAY<0x140047820>(Command_Mode_AAY());
     auto* units=Filter_Objects_KX(world,0x5c,-1,-1,position,0.0f,0x7fffffff,-1);
     if(units){void* unit=nullptr;for(std::int32_t i=0;i<Command_Count_AAY(units);++i){auto* item=*Command_Element_AAY(units,i);if(item){auto* p=Current_Pointer(::players::Primary_Field<void>());if(Child_Id_Lookup_Then_Flag_Clear(item,p,0)==1){unit=item;break;}}}
      if(unit){auto* a=Command_Pointer_AAY<0x140394e60>(unit);
       if(a && !reimpl::original<bool(*)(void*)>(0x1400479b0)(a) && !static_cast<std::uint8_t>(Command_Dword_AAY<0x1400479d0>(a)) && reimpl::original<std::uint8_t(*)(void*)>(0x140385ac0)(a)==1){
        auto* e=Command_Construct_AAY(0x14040a130,0x68);auto index=Command_Player_AAY();reimpl::original<void(*)(void*,void*,void*,const float*,std::int32_t)>(0x14040a650)(e,unit,object,nullptr,index);Command_Submit_AAY(e);
        Command_Sound_AAY(*audio::Audio_Constants_Field<void*,0x148>());reimpl::original<void(*)(void*,std::uint8_t)>(0x140387d20)(a,0);sent=true;
       }
      }
     }
    }
   }
  }
  if(!sent)Command_Fail_AAY();break;
 }
 case 16:case 17:{
  if(!input->Dragging){if(Get_Active_Mode_LZ(engine::modes::Manager_Field<void,0x0>()))Issue_Selected_Object_Order_ZZ(self,object,1);}
  else{
   auto count=static_cast<std::uint32_t>(Pointer_Range_Count_RX(&input->Selection));
   bool cancel=count<2 || ((!input->Destination || input->Destination==input->Source) && command!=17);
   if(cancel){
    if(input->Source){float point[2];reimpl::original<void*(*)(void*)>(0x14002c400)(point);auto* position=Command_Pointer_AAY<0x1400478d0>(input->Source);auto* world=Command_Pointer_AAY<0x140047820>(engine::graphics::Galactic_Camera<void>());Project_World_Point_BW(world,position,&point[0],&point[1],nullptr);
     point[0]*=static_cast<float>(Read_First_Of_Zeroed_Pair());point[1]*=static_cast<float>(Read_Second_Of_Zeroed_Pair());float delta[2];reimpl::original<void*(*)(void*,void*,const void*)>(0x140046cc0)(point,delta,mouse);
     if(reimpl::original<float(*)(void*)>(0x140047a00)(point)>20000.0f)Command_Fail_AAY();
    }engine::ui::Clear_Targeting_HUD_Lines(self);
   }else{Submit_Selection_Move_ZY(self,&input->Selection,1);auto* story=Command_Pointer_AAY<0x140047910>(Command_Mode_AAY());Post_Generic_Story_Trigger_UR(story,"start_hyperspace");}
   Queue_Clear_Selection_Event(self);input->Dragging=0;
  }
  for(std::int32_t i=0;i<Command_Count_AAY(&input->Lines);++i){if(*Command_Element_AAY(&input->Lines,i)){auto* line=*Command_Element_AAY(&input->Lines,i);if(line)Delete_Line_Holder_PG(line,1);*Command_Element_AAY(&input->Lines,i)=nullptr;}}
  input->LineCount=0;break;
 }
 case 18:case 20:case 26:{
  if(input->SpecialKind<=0 || input->SpecialKind>=77 || Command_Count_AAY(&input->SpecialObjects)<=0)break;
  // Initialize_Object_Command_BU copies IDs synchronously. Its input is a
  // borrowed pointer list, with no dependency on an image-resident vtable.
  std::vector<void*> ready;
  for(std::int32_t i=0;i<Command_Count_AAY(&input->SpecialObjects);++i){auto* item=*Command_Element_AAY(&input->SpecialObjects,i);if(!item)break;
   if(static_cast<Command_Object_AAY*>(item)->Ability!=0xff){
    // 140042fcb GameObject slot2: rcx,edx=0x46; pointer return, signature from call site.
    auto* a=Combat_Virtual_AAY<void*>(item,2,std::uint32_t{0x46});if(!a)break;
    if(Slot_Value_Nonpositive(a,input->SpecialKind)==1)ready.push_back(item);
   }
  }
  if(ready.empty()){Command_Void_AAY<0x140036140>(self);break;}
  if(input->SpecialKind==19){auto* memory=game_stl::Game_New(0x268);auto* e=memory?Construct_SetUnitAbilityModeEvent_Entry(memory,1):nullptr;
   const int count=static_cast<int>(ready.size());
   DynamicVectorClass<void*> eligible{nullptr,ready.data(),count,count,0};
   auto id=Command_Dword_AAY<0x140047860>(object);auto* position=Command_Pointer_AAY<0x1400478d0>(object);float copy[4];auto* p=reimpl::original<float*(*)(float*,const void*)>(0x1400463e0)(copy,position);auto player=Command_Player_AAY();Initialize_Object_Command_BU(e,&eligible,input->SpecialKind,player,p,1,id);Command_Submit_AAY(e);
  }else{std::uint32_t flags=0;if(ability){flags=Command_Dword_AAY<0x1400478b0>(ability);auto* name=Command_Pointer_AAY<0x1400478a0>(ability);auto* story=Command_Pointer_AAY<0x140047910>(Command_Mode_AAY());Story_Attack_Hardpoint(story,static_cast<const std::string*>(name));reimpl::original<void(*)(void*,void*,void*)>(0x14003f800)(self,object,ability);}
   auto* e=Command_Construct_AAY(0x1404292e0,600);Capture_Command_Object_IDs_CR(e,&input->SpecialObjects,object,input->SpecialMode,input->SpecialKind,flags);Command_Submit_AAY(e);
  }
  Set_Group_Movement_State_CW(self,object);Play_Command_Feedback_XJ(self,command);Command_Void_AAY<0x140036140>(self);break;
 }
 case 22:{
  if(input->SpecialKind<=0 || input->SpecialKind>=77)break;
  void* selected=nullptr;bool found=false;
  for(std::int32_t i=0;i<Command_Count_AAY(&input->SpecialObjects);++i){
   selected=*Command_Element_AAY(&input->SpecialObjects,i);auto* candidate=static_cast<Command_Object_AAY*>(selected);
   if(candidate->Ability!=0xff){
    // 140043438/4ed/59f slot2: rcx,edx, pointer return (signature from call site).
    auto* a=Combat_Virtual_AAY<void*>(selected,2,std::uint32_t{0x46});if(!a)break;
    if(Slot_Value_Nonpositive(a,input->SpecialKind)){found=true;break;}
   }else if(candidate->Garrison!=0xff && !engine::ability::Flag2a(engine::ability::Table_As<void>(),input->SpecialKind)){
    auto* container=Combat_Virtual_AAY<void*>(selected,2,std::uint32_t{0x16});
    for(std::int32_t j=0;j<collision::Interface_Member_Count(container) && !found;++j){
     auto* child=collision::Interface_Member_At(container,j);
     if(child && static_cast<Command_Object_AAY*>(child)->Ability!=0xff){auto* a=Combat_Virtual_AAY<void*>(child,2,std::uint32_t{0x46});if(!a)break;if(Slot_Value_Nonpositive(a,input->SpecialKind)){found=true;break;}}
    }
   }
  }
  if(found && selected){
   float position[4];Screen_To_Ground_TX(self,position,mouse);if(input->SpecialKind!=42)Spawn_Map_Indicator_ZY(self,position,0,1,0);
   auto issue=[&](void* units){auto* memory=game_stl::Game_New(0x268);auto* e=memory?Construct_SetUnitAbilityModeEvent_Entry(memory,1):nullptr;float copy[4];auto* p=reimpl::original<float*(*)(float*,const float*)>(0x1400463e0)(copy,position);auto player=Command_Player_AAY();Initialize_Object_Command_BU(e,units,input->SpecialKind,player,p,1,0x3fffff);Command_Submit_AAY(e);};
   switch(input->SpecialKind){
    case 5:issue(&input->SpecialObjects);break;
    case 17:if(selected){issue(&input->SpecialObjects);Command_Void_AAY<0x140045080>(self);}break;
    case 26:case 28:case 42:{
     // The event takes the selected actor's ID before this view expires.
     DynamicVectorClass<void*> single{nullptr,&selected,1,1,0};
     if(input->SpecialKind==28)engine::application::Observe_Ping_Command(selected,position);
     issue(&single);
     break;
    }
    case 47:
     if(selected && static_cast<Command_Object_AAY*>(selected)->Station!=0xff){
      bool sent=false;auto* mode=Command_Mode_AAY();if(mode){for(std::int32_t i=0;i<reimpl::original<std::int32_t(*)(void*)>(0x14018ced0)(mode);++i){auto player=Command_Player_AAY();auto* unit=reimpl::original<void*(*)(void*,std::int32_t,std::int32_t)>(0x14035e4d0)(mode,player,i);if(!unit)continue;auto* a=Command_Pointer_AAY<0x140047900>(unit);if(!a)continue;
        if(static_cast<std::uint8_t>(Command_Dword_AAY<0x1400479f0>(a))==1){float point[4];Command_Zero_Position_AAY(point);Command_Screen_Position_AAY(point);Command_Transport_Event_AAY(unit,object,point,-1);sent=true;break;}
       }}if(!sent)Command_Fail_AAY();
     }break;
    case 50:case 64:case 67:case 71:case 73:case 74:{
     float point[4];Command_Zero_Position_AAY(point);
     if(Get_Active_Mode_LZ(engine::modes::Manager_Field<void,0x0>())==1)Screen_Terrain_Point_TA(Command_Mode_AAY(),engine::input::Mouse_Position()[0],engine::input::Mouse_Position()[1],point);
     else{
      float origin[4],direction[4];Command_Void_AAY<0x1400225e0>(origin);Command_Void_AAY<0x1400225e0>(direction);auto* camera=Command_Pointer_AAY<0x140047830>(Command_Mode_AAY());Camera_Pixel_Ray_RY(camera,engine::input::Mouse_Position()[0],engine::input::Mouse_Position()[1],origin,direction);
      float scaled[6],sum[3];auto* d=reimpl::original<float*(*)(const float*,float*,float)>(0x140046c50)(direction,scaled,10000.0f);auto* p=reimpl::original<float*(*)(const float*,float*,const float*)>(0x140046c80)(origin,sum,d);reimpl::original<void*(*)(void*,const void*)>(0x1400463e0)(direction,p);
      float x=reimpl::original<float(*)(float,const float*,const float*)>(0x140047950)(0.0f,origin,direction);float y=reimpl::original<float(*)(float,const float*,const float*)>(0x140047980)(0.0f,origin,direction);float temp[3];auto* xy=reimpl::original<float*(*)(float*,float,float,float)>(0x140046400)(temp,x,y,0.0f);reimpl::original<void*(*)(void*,const void*)>(0x1400463e0)(point,xy);
     }
     auto* memory=game_stl::Game_New(0x268);auto* e=memory?Construct_Tactical_Dummy_Target_Event(memory):nullptr;float copy[4];auto* player=Current_Pointer(::players::Primary_Field<void>());auto id=Command_Dword_AAY<0x140047870>(player);auto* p=reimpl::original<float*(*)(float*,const float*)>(0x1400463e0)(copy,point);Fill_Entry_Table_From_List(e,&input->SpecialObjects,input->SpecialMode,input->SpecialKind,reinterpret_cast<const std::uint32_t*>(p),id);Command_Submit_AAY(e);break;
    }
   }
   Play_Command_Feedback_XJ(self,command);
  }
  Command_Void_AAY<0x140036140>(self);break;
 }
 case 29:{
  reimpl::original<void(*)(void*,std::uint8_t,std::uint8_t)>(0x140048210)(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0);
  auto* player=Current_Pointer(::players::Primary_Field<void>());if(!player)break;auto* sounds=Command_Pointer_AAY<0x140047850>(player);if(!sounds)break;auto* owner=Command_Pointer_AAY<0x140047800>(sounds);if(!owner)break;
  float position[4],zero[4];Screen_To_Ground_TX(self,position,mouse);Command_Zero_Position_AAY(zero);auto* memory=game_stl::Game_New(0x68);auto* e=memory?Construct_Place_Beacon_Event(memory):nullptr;
  if(e){auto id=Command_Dword_AAY<0x140047870>(player);reimpl::original<void(*)(void*,void*,const float*,const float*,std::uint32_t)>(0x140436860)(e,owner,position,zero,id);Command_Submit_AAY(e);}break;
 }
 }
}
}

REIMPL_REPLACE(0x140041f70,leaf::Dispatch_Mouse_Command_AAY);
