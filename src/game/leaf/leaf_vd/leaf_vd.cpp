#include "game/ui/menu_dialogs.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_acs/leaf_api_acs.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/modes/resources.hpp"
#include "game/maps/catalog.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/ui/control_notification.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/path.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/effect_state_manager.hpp"
#include "game/localization/database.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
// Leaf VD: original names unknown; names describe the recovered operations.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/io/file_class.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <cwchar>

namespace {
using String = game_stl::String;
using WString = game_stl::WString;
template<class F> F Slot_VD(void* object,std::size_t slot) {
    return (*reinterpret_cast<F* const*>(object))[slot];
}
// Literal construction emitted inline by MSVC; retain the original allocation,
// capacity and stored length (which sometimes includes the literal's terminator).
String Literal_VD(const char* text,std::size_t length,std::size_t capacity) {
    String s{}; s.Size=length; s.Capacity=capacity;
    char* data=s.Buffer;
    if(capacity>=16) { s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); data=s.Pointer; }
    std::memcpy(data,text,length); data[length]=0; return s;
}
const std::string* Key_VD(const String& s) { return reinterpret_cast<const std::string*>(&s); }
void* GUI_VD() { return engine::ui::Primary_GUI_Field<void,0>(); }
void Hide_VD(std::int32_t id,const char* text,std::size_t length,std::size_t capacity) {
    auto s=Literal_VD(text,length,capacity);
    leaf::Set_Gadget_Visible_NY(GUI_VD(),id,Key_VD(s),0); game_stl::Tidy(&s);
}
// Two MSVC hash maps, observed in 1402641c0. RTTI:
// EnumConversionClass<ModelClass::EmitterType>, vtable 140859798.
struct Hash_VD {
    std::uint8_t Flag; std::uint8_t Pad01[3]; float LoadFactor;
    game_stl::List List; game_stl::Vector<void*> Buckets;
    std::uint64_t Mask; std::uint64_t MaxIndex;
};
static_assert(offsetof(Hash_VD,Flag)==0);
static_assert(offsetof(Hash_VD,LoadFactor)==4);
static_assert(offsetof(Hash_VD,List)==8);
static_assert(offsetof(Hash_VD,Buckets)==0x18);
static_assert(offsetof(Hash_VD,Mask)==0x30);
static_assert(offsetof(Hash_VD,MaxIndex)==0x38);
struct Emitter_Conversion_VD { void* Vtable; Hash_VD Names; Hash_VD Values; void* Tail; };
static_assert(offsetof(Emitter_Conversion_VD,Names)==8);
static_assert(offsetof(Emitter_Conversion_VD,Values)==0x48);
static_assert(offsetof(Emitter_Conversion_VD,Tail)==0x88);
static_assert(sizeof(Emitter_Conversion_VD)==0x90);
void Construct_Hash_VD(Hash_VD& map) {
    map.LoadFactor=0; map.Flag=0; map.List.Head=nullptr; map.List.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));
    head->Next=head; head->Prev=head; map.List.Head=head;
    map.Buckets={nullptr,nullptr,nullptr}; map.Mask=7; map.MaxIndex=8; map.LoadFactor=1.0f;
    leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uintptr_t>(head));
}
// alD3dEffect (RTTI 14081d670, ctor 1401ae0f0): layout from
// 14018a530/14018ada0; embedded intrusive link at +10.
struct Shader_VD {
    void* Vtable; std::uint8_t Pad08[8]; std::uint8_t Link[0x58];
    void* Effect; std::uint8_t Pad70[0x118]; String Filename; std::uint64_t Timestamp;
};
static_assert(offsetof(Shader_VD,Link)==0x10);
static_assert(offsetof(Shader_VD,Effect)==0x68);
static_assert(offsetof(Shader_VD,Filename)==0x188);
static_assert(offsetof(Shader_VD,Timestamp)==0x1a8);
struct Shader_Node_VD { void* Prev; Shader_Node_VD* Next; void* Owner; void* Link; };
static_assert(offsetof(Shader_Node_VD,Next)==8);
static_assert(offsetof(Shader_Node_VD,Link)==0x18);
// Internet player records, stride 1d8; slot/color/group fields in 140071630.
struct Player_VD {
    std::uint8_t Pad00[0x90]; std::uint32_t Color; std::int32_t Group;
    std::uint8_t Pad98[4]; std::uint32_t Slot; std::uint8_t PadA0[0x138];
};
static_assert(offsetof(Player_VD,Color)==0x90);
static_assert(offsetof(Player_VD,Group)==0x94);
static_assert(offsetof(Player_VD,Slot)==0x9c);
static_assert(sizeof(Player_VD)==0x1d8);
struct Player_Owner_VD {
    std::uint8_t Pad00[0x224]; std::uint32_t Count; std::uint8_t Pad228[0x90];
    game_stl::Vector<Player_VD> Added; game_stl::Vector<Player_VD> Existing;
    std::uint8_t Pad2e8[0x5c]; std::uint8_t Enabled; std::uint8_t Pad345; std::uint8_t Dirty;
};
static_assert(offsetof(Player_Owner_VD,Count)==0x224);
static_assert(offsetof(Player_Owner_VD,Added)==0x2b8);
static_assert(offsetof(Player_Owner_VD,Existing)==0x2d0);
static_assert(offsetof(Player_Owner_VD,Enabled)==0x344);
static_assert(offsetof(Player_Owner_VD,Dirty)==0x346);
struct World_VD { std::uint8_t Pad00[0x1a0]; void* Fog; std::uint8_t Pad1a8[0x178]; void* Renderer; };
static_assert(offsetof(World_VD,Fog)==0x1a0);
static_assert(offsetof(World_VD,Renderer)==0x320);
struct Mode_VD { void* Vtable; std::uint8_t Pad08[0x10]; void* Objects; std::uint8_t Pad20[0x78]; std::uint8_t Active; };
static_assert(offsetof(Mode_VD,Objects)==0x18);
static_assert(offsetof(Mode_VD,Active)==0x98);
struct Planet_Type_VD { std::uint8_t Pad00[0x140]; WString Name; };
static_assert(offsetof(Planet_Type_VD,Name)==0x140);
struct Planet_VD { std::uint8_t Pad00[0x298]; Planet_Type_VD* Type; };
static_assert(offsetof(Planet_VD,Type)==0x298);
}
namespace leaf {
void Initialize_Retreat_Dialog_VD() {
    if(!engine::ui::Retreat_Dialog().Active) {
        auto name=Literal_VD("IDD_RETREAT_DIALOG",18,31);
        engine::ui::Retreat_Dialog().Dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(GUI_VD(),&name,reinterpret_cast<void*>(&leaf::Handle_Autoresolve_Event_YM),0,1,1.0f,1));
        game_stl::Tidy(&name);
        Hide_VD(engine::ui::Retreat_Dialog().Dialog,"IDC_DIALOG_CLOSE_BUTTON",23,31);
    }
    engine::ui::Retreat_Dialog().Active=1;
}
REIMPL_REPLACE(0x1400dc410,leaf::Initialize_Retreat_Dialog_VD);

void Initialize_Single_Player_Menu_VD() {
    auto& menu = engine::ui::Single_Player();
    if(menu.Active) return;
    reimpl::original<void(*)()>(0x14009da90)();
    auto name=Literal_VD("IDD_SINGLE_PLAYER_GAMES_MENU_DIALOG",35,47);
    menu.Dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(GUI_VD(),&name,reinterpret_cast<void*>(&leaf::Process_Single_Player_Event_ACS),2,1,1.0f,1));
    game_stl::Tidy(&name);
    if (menu.Dialog == -1) { Show_Main_Menu_AAY(); return; }
    Hide_VD(menu.Dialog,"IDC_DIALOG_CLOSE_BUTTON",23,31);
    name=Literal_VD("IDC_CONTINUE_CAMPAIGN_BUTTON",28,31);
    Invoke_Named_Control_Slot12_RD(GUI_VD(),menu.Dialog,Key_VD(name)); game_stl::Tidy(&name);
    Hide_VD(menu.Dialog,"IDC_HINT_LIST",13,15);
    Hide_VD(menu.Dialog,"IDC_DEBUG_LOAD_SKIRMISH_MAP_BUTTON",34,47);
    name=Literal_VD("IDC_MENU_PETRO_LOGO",19,31);
    leaf::Take_Value_90_And_Mark_Q(GUI_VD(),menu.Dialog,Key_VD(name)); game_stl::Tidy(&name);
    name=Literal_VD("Main_Menu_Music_Event",21,31);
    Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&name,13,0,0); game_stl::Tidy(&name);
    menu.Active=1;
}
REIMPL_REPLACE(0x1400e9450,leaf::Initialize_Single_Player_Menu_VD);

void* Create_Emitter_Type_Conversion_VD() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Emitter_Type);}
REIMPL_REPLACE(0x1402641c0,leaf::Create_Emitter_Type_Conversion_VD);





void Add_Internet_Player_VD(void* self,void* player) {
    auto* owner=static_cast<Player_Owner_VD*>(self); auto* input=static_cast<Player_VD*>(player);
    if(!owner->Enabled) return;
    input->Slot=0xffffffff; bool used[9]{};
    const auto oldCount=static_cast<std::int32_t>(owner->Added.Last-owner->Added.First);
    for(std::int32_t i=0;i<oldCount;++i) if(owner->Added.First[i].Slot<9) used[owner->Added.First[i].Slot]=true;
    for(std::uint32_t i=0;i<9;++i) if(!used[i]) { input->Slot=i; break; }
    if(owner->Added.Last==owner->Added.End) Insert_Internet_Player_UX(&owner->Added,owner->Added.Last,input);
    else { Copy_Internet_Player_UP(owner->Added.Last,input); ++owner->Added.Last; }
    const auto count=static_cast<std::int32_t>(owner->Added.Last-owner->Added.First);
    std::memset(used,0,sizeof used); auto color=input->Color;
    if(color<9) {
        if(owner->Enabled) {
            const auto existingCount=static_cast<std::int32_t>(owner->Existing.Last-owner->Existing.First);
            for(std::int32_t i=0;i<existingCount;++i) if(owner->Existing.First[i].Color<9) used[owner->Existing.First[i].Color]=true;
            for(std::int32_t i=0;i<count;++i) if(i!=count-1 && owner->Added.First[i].Color<9) used[owner->Added.First[i].Color]=true;
        }
        if(used[color]) for(std::uint32_t i=0;i<9;++i) if(!used[i]) { color=i; break; }
    }
    owner->Added.Last[-1].Color=color;
    const auto index=static_cast<std::int32_t>(owner->Added.Last-owner->Added.First)-1;
    const auto group=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t,std::int32_t)>(0x140073c30)(self,input->Group,-1,index);
    owner->Added.Last[-1].Group=group;
    if(owner->Enabled) { owner->Dirty=1; owner->Count=static_cast<std::uint32_t>((owner->Added.Last-owner->Added.First)+(owner->Existing.Last-owner->Existing.First)); }
}
REIMPL_REPLACE(0x140071630,leaf::Add_Internet_Player_VD);

void Reset_World_Fog_VD(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    Initialize_World_Grids_UY(self,pass_rdx,pass_r8,pass_r9); auto* world=static_cast<World_VD*>(self);
    if(world->Fog) {
        leaf::Set_Fog_Sub_104_Reset_100_Entry(world->Fog,*engine::config::Game_Constants_Field<float,0x11bc>(),0.0f);
        auto* target=leaf::Get_Fog_Record_ACH(world->Fog);
        // Signature from call site 1404d7d5b: RCX=renderer; RDX is vtable scratch.
        auto* receiver=Slot_VD<void*(*)(void*)>(world->Renderer,15)(world->Renderer);
        // Signature from call site 1404d7d67: RCX=receiver, RDX=target; R8 is vtable scratch.
        Slot_VD<void(*)(void*,void*)>(receiver,21)(receiver,target);
    }
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()) {
        engine::visibility::Fog_Of_War_Enabled()=0;
        engine::graphics::Set_Fog_Of_War_Rendering(0);
    }
}
REIMPL_REPLACE(0x1404d7d10,leaf::Reset_World_Fog_VD);

float Draw_Selection_Timers_VD(void* self) {
    Clear_Selection_Renderables_CW(self);
    auto mode=[] { return *engine::modes::Manager_Field<Mode_VD*,0x38>(); };
    if(!mode() || mode()->Active!=1) return 0;
    // Signatures from call sites 14003ca16/39/5a: RCX=mode only; AL read exactly.
    float y=0;
    if(Slot_VD<std::uint8_t(*)(void*)>(mode(),31)(mode())==1) y=*engine::config::Game_Constants_Field<float,0x1238>();
    else {
        if(!mode()) { if(!*engine::modes::Manager_Field<std::int32_t,0x1c>()) return Draw_Recharge_Timers_UK(self,y); return 0; }
        if(Slot_VD<std::uint8_t(*)(void*)>(mode(),30)(mode())==1) y=*engine::config::Game_Constants_Field<float,0x122c>();
    }
    if(mode() && Slot_VD<std::uint8_t(*)(void*)>(mode(),30)(mode())==1) {
        y=Draw_Object_Timer_Text_TO(reinterpret_cast<std::uintptr_t>(self),y,0,0); return Draw_Tactical_Timer_UZ(self,y);
    }
    // Signature from call site 14003ca93: RCX only, EAX read.
    const auto state=mode() ? Slot_VD<std::int32_t(*)(void*)>(mode(),28)(mode()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(state==0) return Draw_Recharge_Timers_UK(self,y); return 0;
}
REIMPL_REPLACE(0x14003c9e0,leaf::Draw_Selection_Timers_VD);
}

namespace leaf {
void Initialize_Auto_Resolve_Vote_VD(std::int32_t mode) {
    if(engine::ui::Auto_Resolve_Vote().Active==1) return;
    *engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=1;
    using Time=std::uint32_t(*)();
    const auto now=engine::timing::Clock_Ticks(); // timeGetTime import, 140086578.
    engine::ui::Auto_Resolve_Vote().Started=now-engine::timing::Clock_Origin();
    engine::ui::Auto_Resolve_Vote().Mode=mode;
    auto name=Literal_VD("IDD_MP_VOTE_DIALOG",18,31);
    engine::ui::Auto_Resolve_Vote().Dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(GUI_VD(),&name,reimpl::at<void>(0x140086d40),0,1,1.0f,1));
    game_stl::Tidy(&name);
    auto id=[] { return engine::ui::Auto_Resolve_Vote().Dialog; };
    Hide_VD(id(),"IDC_DIALOG_CLOSE_BUTTON",23,31);
    auto label=[&](std::uintptr_t key,std::uint64_t length,const char* control,std::size_t size,std::size_t capacity) {
        WString text{}; text.Capacity=7;
        reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&text,reimpl::at<const wchar_t>(key),length);
        auto controlName=Literal_VD(control,size,capacity);
        auto* value=Find_Or_Add_Wide_Text_UU(localization::Master_As<void>(),&text);
        Set_Gadget_Text_NY(GUI_VD(),id(),Key_VD(controlName),value);
        game_stl::Tidy(&controlName); game_stl::Tidy(&text);
    };
    label(0x140804970,21,"IDC_CAPTION",11,15);
    label(0x1408049b0,24,"IDC_DIALOG_BOX_BUTTON_LEFT",26,31);
    label(0x140804a08,28,"IDC_DIALOG_BOX_BUTTON_RIGHT",27,31);
    auto objects=[] { return (*engine::modes::Manager_Field<Mode_VD*,0x38>())->Objects; };
    auto* selection=engine::ui::Auto_Resolve_Vote().Mode==2
        ? reimpl::original<std::uint32_t*(*)(void*)>(0x1402ad0e0)(objects())
        : static_cast<std::uint32_t*>(Get_Head_If_Count_Entry(objects()));
    auto* planet=static_cast<Planet_VD*>(::collision::Find_Object_By_Id(objects(),*selection));
    WString text{}; text.Capacity=7;
    reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&text,reimpl::at<const wchar_t>(0x140804a68),20);
    const auto* planetName=planet->Type->Name.c_str();
    auto* format=static_cast<WString*>(Find_Or_Add_Wide_Text_UU(localization::Master_As<void>(),&text));
    wchar_t buffer[128]; Format_Wide_Counted_Flagged_IY(buffer,255,format->c_str(),planetName);
    game_stl::Tidy(&text); text={}; text.Capacity=7;
    reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&text,buffer,std::wcslen(buffer));
    name=Literal_VD("IDC_TEXT_MP_VOTE_PLANET_NAME",28,31);
    Set_Gadget_Text_NY(GUI_VD(),id(),Key_VD(name),&text); game_stl::Tidy(&name); game_stl::Tidy(&text);
    Set_Name_And_Player_Records_TZ(engine::modes::Global_Dialog_Votes(),reimpl::at<const char>(0x140804958));
    Update_Player_Ready_Dialog_VA(); engine::ui::Auto_Resolve_Vote().Active=1;
}
REIMPL_REPLACE(0x140086550,leaf::Initialize_Auto_Resolve_Vote_VD);
}

namespace {
// GUI override record, copied at 1400a5814..5860; colors are unaligned.
#pragma pack(push,4)
struct Override_VD {
    WString Text; std::uint64_t Value; std::uint32_t Flags;
    float Foreground[4]; float Background[4]; std::uint8_t Flag4c; std::uint8_t Flag4d;
    std::uint8_t Pad4e[2]; float Scale; std::uint32_t Kind;
};
#pragma pack(pop)
static_assert(offsetof(Override_VD,Text)==0);
static_assert(offsetof(Override_VD,Value)==0x20);
static_assert(offsetof(Override_VD,Flags)==0x28);
static_assert(offsetof(Override_VD,Foreground)==0x2c);
static_assert(offsetof(Override_VD,Background)==0x3c);
static_assert(offsetof(Override_VD,Flag4c)==0x4c);
static_assert(offsetof(Override_VD,Flag4d)==0x4d);
static_assert(offsetof(Override_VD,Scale)==0x50);
static_assert(offsetof(Override_VD,Kind)==0x54);
static_assert(sizeof(Override_VD)==0x58);
String Assigned_Key_VD(std::uintptr_t address,std::uint64_t length) {
    String s{}; game_stl::Construct_Empty(&s); leaf::Assign_String_TA(&s,reimpl::at<const char>(address),length); return s;
}
void Copy_Override_Fields_VD(Override_VD& to,const Override_VD& from,bool construct) {
    if(construct) leaf::Copy_Construct_WString(&to.Text,&from.Text);
    else if(&to.Text!=&from.Text) leaf::Assign_Wide_Text_TC(&to.Text,from.Text.c_str(),from.Text.Size);
    to.Value=from.Value; to.Flags=from.Flags;
    if(construct) { leaf::Copy_Float4(to.Foreground,from.Foreground); leaf::Copy_Float4(to.Background,from.Background); }
    else { std::memcpy(to.Foreground,from.Foreground,16); std::memcpy(to.Background,from.Background,16); }
    to.Flag4c=from.Flag4c; to.Flag4d=from.Flag4d; to.Scale=from.Scale; to.Kind=from.Kind;
}
}
namespace leaf {
void Initialize_Host_Options_VD(std::uint8_t flag) {
    if(*reimpl::at<std::uint8_t>(0x140a61ed2)==1) return;
    auto name=Literal_VD("IDD_INTERNET_HOST_OPTIONS_DIALOG",32,47);
    *reimpl::at<std::int32_t>(0x140a114a8)=static_cast<std::int32_t>(Create_Named_Dialog_UZ(GUI_VD(),&name,reimpl::at<void>(0x1400a61c0),0,1,1.0f,1)); game_stl::Tidy(&name);
    *reimpl::at<std::uint8_t>(0x140a61ed4)=0; *reimpl::at<std::uint8_t>(0x140a61ed3)=flag;
    auto id=[] { return *reimpl::at<std::int32_t>(0x140a114a8); };
    Hide_VD(id(),"IDC_DIALOG_CLOSE_BUTTON",23,31);
    name=Literal_VD("IDC_GAME_TYPE_LIST",18,31);
    auto* source=static_cast<Override_VD*>(Find_Override_Record_KW(GUI_VD(),static_cast<std::uint32_t>(id()),&name,11));
    Override_VD style; Copy_Override_Fields_VD(style,*source,true); game_stl::Tidy(&name);
    for(std::uint32_t i=1;i<5;++i) {
        name=Literal_VD("IDC_GAME_TYPE_LIST",18,31);
        auto* text=Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char*>(0x140a11460)[i-1]);
        Dispatch_Named_Dialog_Entry_Thunk(GUI_VD(),id(),Key_VD(name),text,i,style.Foreground,style.Background,0,0,1,0); game_stl::Tidy(&name);
    }
    auto selected=*player_profile::Field<std::int32_t>(&PlayerProfileClass::LastInternetGameType);
    if(static_cast<std::uint32_t>(selected)-1>3) selected=0;
    name=Literal_VD("IDC_GAME_TYPE_LIST",18,31);
    engine::ui::Select_Named_Listbox_Id(GUI_VD(),id(),&name,static_cast<std::uint32_t>(selected)+1); game_stl::Tidy(&name);
    name=Literal_VD("IDC_INTERNET_GAME_NAME_EDIT",27,31);
    Set_Named_Control_Text_UC(GUI_VD(),id(),&name,player_profile::Field<void>(&PlayerProfileClass::LastInternetGameName)); game_stl::Tidy(&name);
    name=Literal_VD("IDC_INTERNET_GAME_NAME_EDIT",27,31);
    engine::ui::Set_Named_Control_Text_Limit(GUI_VD(),id(),&name,24); game_stl::Tidy(&name);
    name=Assigned_Key_VD(0x140806238,27);
    engine::ui::Set_Named_Editbox_Scrolling(GUI_VD(),id(),&name,0); game_stl::Tidy(&name);
    name=Assigned_Key_VD(0x140806030,31);
    Set_Named_Control_Flag_138(GUI_VD(),id(),&name,1); game_stl::Tidy(&name);
    name=Assigned_Key_VD(0x140806030,31);
    engine::ui::Set_Named_Control_Text_Limit(GUI_VD(),id(),&name,16); game_stl::Tidy(&name);
    Set_Game_Type_Description_UW(selected);
    name=Assigned_Key_VD(0x140806258,28);
    if(!*reimpl::at<std::uint8_t>(0x140a61ed2)) {
        Set_Gadget_Visible_NY(GUI_VD(),id(),Key_VD(name),0); game_stl::Tidy(&name);
        name=Assigned_Key_VD(0x140806278,18); Set_Gadget_Visible_NY(GUI_VD(),id(),Key_VD(name),0); game_stl::Tidy(&name);
    } else {
        engine::ui::Set_Named_Combobox_Left_Alignment(GUI_VD(),id(),&name,1); game_stl::Tidy(&name);
        name=Assigned_Key_VD(0x140806258,28);
        source=static_cast<Override_VD*>(Find_Override_Record_KW(GUI_VD(),static_cast<std::uint32_t>(id()),&name,11));
        Copy_Override_Fields_VD(style,*source,false); game_stl::Tidy(&name);
        name=Assigned_Key_VD(0x140806258,28);
        auto* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_NOT_A_CLAN_GAME");
        engine::ui::Add_Named_Combobox_Item(GUI_VD(),id(),Key_VD(name),text,0,style.Foreground,style.Background,0,0); game_stl::Tidy(&name);
        name=Assigned_Key_VD(0x140806258,28);
        engine::ui::Select_Named_Combobox_Item(GUI_VD(),id(),&name,0); game_stl::Tidy(&name);
    }
    name=Assigned_Key_VD(0x140806238,27); Select_Named_Gadget_PC(GUI_VD(),id(),&name,1); game_stl::Tidy(&name);
    *reimpl::at<std::uint8_t>(0x140a61ed2)=1;


    leaf::Tidy_WString_Member_Entry(&style.Text);
}
REIMPL_REPLACE(0x1400a5640,leaf::Initialize_Host_Options_VD);
}

namespace {
struct Cell_VD { std::uint8_t Pad00[0x20]; float Foreground[4]; float Background[4]; std::uint8_t Pad40[8]; void* Text; };
static_assert(offsetof(Cell_VD,Foreground)==0x20);
static_assert(offsetof(Cell_VD,Background)==0x30);
static_assert(offsetof(Cell_VD,Text)==0x48);
static_assert(sizeof(Cell_VD)==0x50);
struct Row_VD { std::uint8_t Pad00[8]; std::uint8_t Icon[0x90]; Cell_VD* First; Cell_VD* Last; };
static_assert(offsetof(Row_VD,Icon)==8);
static_assert(offsetof(Row_VD,First)==0x98);
static_assert(offsetof(Row_VD,Last)==0xa0);
struct Window_VD { std::int32_t Id; std::uint8_t Pad04[0xb8]; float Y; };
static_assert(offsetof(Window_VD,Id)==0);
static_assert(offsetof(Window_VD,Y)==0xbc);
struct List_Control_VD {
    std::uint8_t Pad00[0x10]; String Name; std::uint8_t Pad30[0x18]; float Y;
    std::uint8_t Pad4c[0x34]; Window_VD* Window; std::uint8_t Pad88[0x10];
    std::int32_t FirstVisible; std::int32_t VisibleCount; float RowHeight; std::uint8_t PadA4[4]; Row_VD** Rows;
    std::uint8_t PadB0[0x10]; std::uint8_t Active; std::uint8_t SelectedEnabled; std::uint8_t PadC2[2];
    std::int32_t Selected; std::uint8_t PadC8; std::uint8_t HoverEnabled; std::uint8_t PadCA[0x1e];
    float InsetY; std::uint8_t PadEC[0xc]; std::uint8_t* RenderLink; std::uint8_t Pad100[8];
    std::uint8_t SelectionRect[0x40]; std::uint8_t HoverRect[0x40]; std::uint8_t Pad188[0x10]; std::int32_t Count;
};
static_assert(offsetof(List_Control_VD,Name)==0x10);
static_assert(offsetof(List_Control_VD,Y)==0x48);
static_assert(offsetof(List_Control_VD,Window)==0x80);
static_assert(offsetof(List_Control_VD,FirstVisible)==0x98);
static_assert(offsetof(List_Control_VD,VisibleCount)==0x9c);
static_assert(offsetof(List_Control_VD,RowHeight)==0xa0);
static_assert(offsetof(List_Control_VD,Rows)==0xa8);
static_assert(offsetof(List_Control_VD,Active)==0xc0);
static_assert(offsetof(List_Control_VD,SelectedEnabled)==0xc1);
static_assert(offsetof(List_Control_VD,Selected)==0xc4);
static_assert(offsetof(List_Control_VD,HoverEnabled)==0xc9);
static_assert(offsetof(List_Control_VD,InsetY)==0xe8);
static_assert(offsetof(List_Control_VD,RenderLink)==0xf8);
static_assert(offsetof(List_Control_VD,SelectionRect)==0x108);
static_assert(offsetof(List_Control_VD,HoverRect)==0x148);
static_assert(offsetof(List_Control_VD,Count)==0x198);

float* Color_Make_VD(float* out,const float* color,float alpha) {
    return engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(out,color[0],color[1],color[2],alpha);
}
void Rect_Alpha_VD(void* rect,float alpha) {
    float color[4],temporary[4];
    leaf::Copy_Float4(color,static_cast<engine::graphics::Draw_Primitive*>(rect)->Color);
    const auto fn=Slot_VD<void(*)(void*,float*)>(rect,5);
    auto* value=Color_Make_VD(temporary,color,alpha);
    // Signature from call sites 1401d0763/0842/0a3c/0aa2/0b79/0bfd: RCX=rect, RDX=color, result ignored.
    fn(rect,value);
}
void Position_VD(void* object,float y,void* xSource=nullptr) {
    const auto fn=Slot_VD<void(*)(void*,float,float)>(object,2);
    void* source=xSource ? xSource : object;
    // Signature from call sites 1401d0651/06e2/0713/07f2: RCX only, XMM0 read as float.
    const float x=Slot_VD<float(*)(void*)>(source,14)(source);
    // Signature from call sites 1401d065d/06ee/071f/07fe: RCX, XMM1=x, XMM2=y.
    fn(object,x,y);
}
}
namespace leaf {
void Update_List_Row_Rendering_VD(void* self) {
    auto* control=static_cast<List_Control_VD*>(self); if(!control->Active) return;
    auto reparent=[&](void* object) {
        Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),object);
        Insert_Child_After_BW(engine::ui::Primary_UI_Scene<void*>(),object,control->RenderLink-0x90);
    };
    for(std::int32_t i=0;i<control->Count;++i) {
        // Signature from call site 1401d0310: RCX=row icon, pointer result tested.
        auto* icon=control->Rows[i]->Icon;
        if(Slot_VD<void*(*)(void*)>(icon,18)(icon)) reparent(control->Rows[i]->Icon);
        std::uint32_t j=0;
        if(control->Rows[i]->Last-control->Rows[i]->First!=0) do {
            Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),control->Rows[i]->First[j].Text);
            Insert_Child_After_BW(engine::ui::Primary_UI_Scene<void*>(),control->Rows[i]->First[j].Text,control->RenderLink-0x90);
            ++j;
        } while(static_cast<std::uint64_t>(j)<static_cast<std::uint64_t>(control->Rows[i]->Last-control->Rows[i]->First));
    }
    reparent(control->SelectionRect); reparent(control->HoverRect);
    WString hoveredText{}; hoveredText.Capacity=7;engine::ui::Control_Wide_Guard owned(hoveredText);
    const auto hover=static_cast<std::int32_t>(Get_Hovered_Control_Row_UV(reinterpret_cast<engine::ui::Dialog*>(control->Window)->Owner,control->Window->Id,&control->Name,&hoveredText));
    const auto hoverIndex=static_cast<std::uint64_t>(static_cast<std::int64_t>(hover));
    for(std::int32_t i=0;i<control->Count;++i) {
        const auto rowIndex=static_cast<std::uint64_t>(static_cast<std::uint32_t>(i));
        if(i<control->FirstVisible || i>=control->FirstVisible+control->VisibleCount) {
            std::uint32_t j=0;
            if(control->Rows[i]->Last-control->Rows[i]->First!=0) do {
                auto* row=control->Rows[i]; auto* object=row->First[j].Text;
                // Signature from call site 1401d08b8: RCX=text, RDX=cell count,
                // R8=row, R9=cell index; pointer result copied as four floats.
                auto* value=Slot_VD<const float*(*)(void*,std::uint64_t,void*,std::uint64_t)>(object,6)(object,static_cast<std::uint64_t>(row->Last-row->First),row,j);
                float color[4],temporary[4]; Copy_Float4(color,value);
                object=control->Rows[i]->First[j].Text;
                auto set=Slot_VD<void(*)(void*,float*)>(object,24);
                value=Color_Make_VD(temporary,color,0);
                // Signature from call site 1401d090a: RCX=text, RDX=color; no other defined args.
                set(object,const_cast<float*>(value));
                object=control->Rows[i]->First[j].Text;
                // Signature from call site 1401d0933: RCX=text only, RAX points to color.
                value=Slot_VD<const float*(*)(void*)>(object,7)(object); std::memcpy(color,value,16);
                object=control->Rows[i]->First[j].Text; set=Slot_VD<void(*)(void*,float*)>(object,25);
                value=Color_Make_VD(temporary,color,0);
                // Signature from call site 1401d097c: RCX=text, RDX=color.
                set(object,const_cast<float*>(value));   ++j;
            } while(static_cast<std::uint64_t>(j)<static_cast<std::uint64_t>(control->Rows[i]->Last-control->Rows[i]->First));
            if(control->SelectedEnabled && i==control->Selected) Rect_Alpha_VD(control->SelectionRect,0);
            if(control->HoverEnabled && rowIndex==hoverIndex) Rect_Alpha_VD(control->HoverRect,0);
        } else {
            float height=control->RowHeight;
            const float parentOffset=control->InsetY+control->Window->Y;
            const float y=(static_cast<float>(i-control->FirstVisible)*height+control->Y)+parentOffset;
            std::uint32_t j=0;
            if(control->Rows[i]->Last-control->Rows[i]->First!=0) {
                do {
                    auto* first=control->Rows[i]->First; auto* object=first[j].Text;
                    // Signature from call site 1401d0607: RCX=text, RDX=foreground,
                    // R8=cell array and R9=cell index; result ignored.
                    Slot_VD<void(*)(void*,float*,void*,std::uint64_t)>(object,24)(object,first[j].Foreground,first,j);
                    first=control->Rows[i]->First; object=first[j].Text;
                    // Signature from call site 1401d062e: RCX=text, RDX=background.
                    Slot_VD<void(*)(void*,float*)>(object,25)(object,first[j].Background);
                    Position_VD(control->Rows[i]->First[j].Text,y); ++j;
                } while(static_cast<std::uint64_t>(j)<static_cast<std::uint64_t>(control->Rows[i]->Last-control->Rows[i]->First));
                height=control->RowHeight;
            }
            auto* icon=control->Rows[i]->Icon;
            const auto set=Slot_VD<void(*)(void*,float,float)>(icon,2);
            const float middle=height*0.5f+y; // 1408007c0 = 0.5f.
            // Signature from call site 1401d06cd: RCX=icon; XMM0 is float height.
            const float iconHeight=Slot_VD<float(*)(void*)>(icon,17)(icon);
            const float iconY=middle-iconHeight*0.5f;
            const float x=Slot_VD<float(*)(void*)>(icon,14)(icon);
            set(icon,x,iconY);
            if(control->SelectedEnabled && i==control->Selected) {
                Position_VD(control->SelectionRect,y);
                float color[4],temporary[4]; Copy_Float4(color,reinterpret_cast<engine::graphics::Draw_Primitive*>(control->SelectionRect)->Color);
                auto colorSet=Slot_VD<void(*)(void*,float*)>(control->SelectionRect,5);
                colorSet(control->SelectionRect,Color_Make_VD(temporary,color,0.3f)); // 140800908 = 0.30000001192092896f.

                if(rowIndex==hoverIndex) {
                    std::memcpy(color,reinterpret_cast<engine::graphics::Draw_Primitive*>(control->HoverRect)->Color,16);
                    colorSet=Slot_VD<void(*)(void*,float*)>(control->HoverRect,5);
                    colorSet(control->HoverRect,Color_Make_VD(temporary,color,0));
                }

            } else if(control->HoverEnabled && rowIndex==hoverIndex) {
                Position_VD(control->HoverRect,y,control->SelectionRect); Rect_Alpha_VD(control->HoverRect,0.3f);
            }
        }
    }
    if(control->Selected<control->FirstVisible || control->Selected>=control->FirstVisible+control->VisibleCount || control->Selected>=control->Count) Rect_Alpha_VD(control->SelectionRect,0);
    if(hover<control->FirstVisible || hover>=control->FirstVisible+control->VisibleCount || hover>=control->Count) Rect_Alpha_VD(control->HoverRect,0);

}
REIMPL_REPLACE(0x1401d02a0,leaf::Update_List_Row_Rendering_VD);
}

namespace {
struct Transfer_VD { std::uint8_t Pad00[0xe0]; String Filename; String Directory; };
static_assert(offsetof(Transfer_VD,Filename)==0xe0);
static_assert(offsetof(Transfer_VD,Directory)==0x100);
struct Transfer_Player_VD {
    std::uint8_t Pad00[0x28]; WString Name; std::uint8_t Pad48[4]; std::int32_t Id;
    std::uint8_t Pad50[0x11]; std::uint8_t NeedsMap; std::uint8_t Connected;
    std::uint8_t Pad63[0x3a5]; std::uint8_t HasMap; std::uint8_t Pad409[0x1f]; Transfer_VD* Transfer;
};
static_assert(offsetof(Transfer_Player_VD,Name)==0x28);
static_assert(offsetof(Transfer_Player_VD,Id)==0x4c);
static_assert(offsetof(Transfer_Player_VD,NeedsMap)==0x61);
static_assert(offsetof(Transfer_Player_VD,Connected)==0x62);
static_assert(offsetof(Transfer_Player_VD,HasMap)==0x408);
static_assert(offsetof(Transfer_Player_VD,Transfer)==0x428);
struct Map_Record_VD { String Name; std::uint8_t Pad20[0x94]; std::uint8_t Transferable; };
static_assert(offsetof(Map_Record_VD,Name)==0);
static_assert(offsetof(Map_Record_VD,Transferable)==0xb4);
struct Player_List_VD { Transfer_Player_VD** First; Transfer_Player_VD** Last; };
static_assert(offsetof(Player_List_VD,First)==0);
static_assert(offsetof(Player_List_VD,Last)==8);
std::int32_t Transfer_Player_Count_VD() {
    const auto* list=::players::Primary_Field<Player_List_VD>();
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(list->Last)-reinterpret_cast<std::intptr_t>(list->First))>>3);
}
Transfer_Player_VD* Transfer_Player_At_VD(std::int32_t index) {
    return ::players::Native_Index_Lookup<Transfer_Player_VD*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),index);
}
void Transfer_Progress_Row_VD(void* label,float* first,float* second) {
    auto name=Literal_VD("IDC_PLAYER_LIST",15,15);
    const auto index=*reimpl::at<std::uint32_t>(0x140a6201c);
    *reimpl::at<std::uint32_t>(0x140a6201c)=index+1;
    leaf::Dispatch_Named_Dialog_Entry_Thunk(GUI_VD(),*reimpl::at<std::int32_t>(0x140a118f8),Key_VD(name),label,index,first,second,0,0,1,0);
    game_stl::Tidy(&name);
}
void Finish_Transfer_Progress_VD() {
    *reimpl::at<std::uint32_t>(0x140a62020)=*reimpl::at<std::uint32_t>(0x140a6201c);
    *reimpl::at<std::int32_t>(0x140a62034)=-1; leaf::Update_Transfer_Progress_UY();
}
}
namespace leaf {
std::uint32_t Start_Map_Transfers_VD() {
    using CreateDirectory=BOOL(WINAPI*)(LPCSTR,LPSECURITY_ATTRIBUTES);
    (*reimpl::at<CreateDirectory>(reimpl::Import::KERNEL32_CreateDirectoryA))(*reimpl::at<const char*>(0x140a11ad0),nullptr); // import at 1400cb351.
    WString mapName; Copy_Construct_WString(&mapName,reimpl::at<void>(0x140a11948));
    auto state=*reimpl::at<std::int32_t>(0x140a62024);
    const auto mode=*reimpl::at<std::int32_t>(0x140a118fc);
    if(mode==1) {
        const auto* source=engine::net::Broadcaster_Field<WString>(0x78);
        Assign_Wide_Text_TC(&mapName,source->c_str(),source->Size); state=*reimpl::at<std::int32_t>(0x140a61f30);
    } else if(mode==4) {
        const auto* source=reimpl::at<WString>(0x140a11948);
        Assign_Wide_Text_TC(&mapName,source->c_str(),source->Size); state=*reimpl::at<std::int32_t>(0x140a62024);
    }
    std::uint32_t any=0;
    if(*reimpl::at<std::uint8_t>(0x140a62012)) {
        if(state!=0) {
            String path; Construct_Utf8_From_Wide_BV(&path,mapName.c_str());
            auto* map=static_cast<Map_Record_VD*>(Find_Named_Record_KL(engine::maps::Get(),&path));
            if(map && map->Transferable) {
                for(std::int32_t i=0;i<Transfer_Player_Count_VD();++i) {
                    auto* player=Transfer_Player_At_VD(i);
                    if(player && player->Connected) {
                        const auto id=player->Id;
                        const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());
                        if(id!=current && player->HasMap) {
                            const auto owner=net::Manager_By_Id_Value(net::Primary_Connections(),id);
                            void* memory=game_stl::Game_New(0x120);
                            auto* transfer=memory ? static_cast<Transfer_VD*>(Construct_File_Record_LT(memory,owner,0)) : nullptr;
                            player->Transfer=transfer; const bool sent=Compress_And_Send_UL(transfer,map);
                            Debug_Printf("Transmitting map %s to %ls\012",map->Name.c_str(),player->Name.c_str());
                            auto* localized=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_UPLOADING_MAP_TO_PLAYER"));
                            WString label; Copy_Construct_WString(&label,localized);
                            Append_WString_ST(&label,L" ",1);
                            const wchar_t* playerName=player->Name.c_str(); Append_WString_ST(&label,playerName,std::wcslen(playerName));
                            float first[4],second[4]; Copy_Float4(first,static_cast<float*>(engine::graphics::Palette_Color(14)));
                            Copy_Float4(second,static_cast<float*>(engine::graphics::Palette_Color(15)));
                            Transfer_Progress_Row_VD(&label,first,second);
                            if(!sent) { if(transfer) Destroy_Object_120(transfer,1); player->Transfer=nullptr; }
                            any=1;
                            if(label.Capacity>=8) game_stl::Deallocate_Bytes(label.Pointer,label.Capacity*2+2);
                        }
                    }
                }
                Finish_Transfer_Progress_VD();
            }
            if(path.Capacity>=16) game_stl::Deallocate_Bytes(path.Pointer,path.Capacity+1);
        }
    } else {
        auto* current=static_cast<Transfer_Player_VD*>(Current_Pointer(::players::Primary_Field<void>()));
        if(current && current->HasMap) {
            for(std::int32_t i=0;i<Transfer_Player_Count_VD();++i) {
                auto* player=Transfer_Player_At_VD(i);
                if(!player || !player->Connected || player==current || !player->NeedsMap) continue;
                const auto owner=net::Manager_By_Id_Value(net::Primary_Connections(),player->Id);
                void* memory=game_stl::Game_New(0x120);
                auto* transfer=memory ? static_cast<Transfer_VD*>(Construct_File_Record_LT(memory,owner,0)) : nullptr;
                player->Transfer=transfer;
                String base; auto* built=static_cast<String*>(Build_User_Data_Path_UA(&base,nullptr));
                String* appended=built;
                if(built->Capacity-built->Size<9) appended=static_cast<String*>(Grow_String_Append_SW(built,9,0,"\\temp.ted",9));
                else {
                    const auto oldSize=built->Size; built->Size=oldSize+9;
                    char* data=built->Capacity>=16 ? built->Pointer : built->Buffer;
                    std::memmove(data+oldSize,"\\temp.ted",9); data[oldSize+9]=0;
                }
                String temporary=*appended; game_stl::Construct_Empty(appended); game_stl::Tidy(&base);
                reimpl::original<bool(*)(void*)>(0x14022eed0)(transfer);
                WString display{},filename{}; display.Capacity=7; filename.Capacity=7;
                const auto selectedMode=*reimpl::at<std::int32_t>(0x140a118fc);
                if(selectedMode==1 || selectedMode==4) {
                    const auto* a=(selectedMode==1 ? engine::net::Broadcaster_Field<WString>(0x78) : reimpl::at<WString>(0x140a11948));
                    Assign_Wide_Text_TC(&display,a->c_str(),a->Size);
                    const auto* b=(selectedMode==1 ? engine::net::Broadcaster_Field<WString>(0x98) : reimpl::at<WString>(0x140a119c0));
                    Assign_Wide_Text_TC(&filename,b->c_str(),b->Size);
                }
                String requested; Construct_Utf8_From_Wide_BV(&requested,display.c_str());
                auto* map=Find_Named_Record_KL(engine::maps::Get(),&requested);
                String narrow; Construct_Utf8_From_Wide_BV(&narrow,filename.c_str());
                char stem[272],extension[272];
                foundation::Split_Path(narrow.c_str(),nullptr,nullptr,stem,extension);
                game_stl::Tidy(&narrow);
                if(map) {
                    Assign_String_TA(&transfer->Filename,temporary.c_str(),temporary.Size);
                    String empty{}; game_stl::Construct_Empty(&empty); Assign_String_TA(&transfer->Directory,empty.c_str(),0); game_stl::Tidy(&empty);
                    Debug_Printf("Receiving file transfer for map %s\012",temporary.c_str());
                } else {
                    String empty{}; game_stl::Construct_Empty(&empty); Assign_String_TA(&transfer->Filename,empty.c_str(),0); game_stl::Tidy(&empty);
                    const char* customMaps=*reimpl::at<const char*>(0x140a11ad0);
                    String directory{}; game_stl::Construct_Empty(&directory); Assign_String_TA(&directory,customMaps,std::strlen(customMaps));
                    Assign_String_TA(&transfer->Directory,directory.c_str(),directory.Size); game_stl::Tidy(&directory);
                    FileClass file(*reinterpret_cast<const std::string*>(&requested));
                    if(file.FileClass::Open(1,false)) {
                        file.FileClass::Close();
                        Debug_Printf("Receiving file transfer for map in path %s\012",*reimpl::at<const char*>(0x140a11ad0));
                    } else {
                        Assign_String_TA(&transfer->Filename,temporary.c_str(),temporary.Size);
                        game_stl::Construct_Empty(&empty); Assign_String_TA(&transfer->Directory,empty.c_str(),0); game_stl::Tidy(&empty);
                        Debug_Printf("Receiving file transfer for map %s\012",temporary.c_str());
                    }
                }
                float first[4],second[4]; Copy_Float4(first,static_cast<float*>(engine::graphics::Palette_Color(14)));
                Copy_Float4(second,static_cast<float*>(engine::graphics::Palette_Color(15)));
                // The original increments the row index before looking up this label.
                const auto index=*reimpl::at<std::uint32_t>(0x140a6201c); *reimpl::at<std::uint32_t>(0x140a6201c)=index+1;
                auto name=Literal_VD("IDC_PLAYER_LIST",15,15);
                auto* label=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_DOWNLOADING_MAP");
                Dispatch_Named_Dialog_Entry_Thunk(GUI_VD(),*reimpl::at<std::int32_t>(0x140a118f8),Key_VD(name),label,index,first,second,0,0,1,0); game_stl::Tidy(&name);
                Finish_Transfer_Progress_VD(); any=1;
                game_stl::Tidy(&requested); game_stl::Tidy(&display); game_stl::Tidy(&filename);
                if(temporary.Capacity>=16) game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity+1);
            }
        }
    }
    if(mapName.Capacity>=8) game_stl::Deallocate_Bytes(mapName.Pointer,mapName.Capacity*2+2);
    return any;
}
REIMPL_REPLACE(0x1400cb330,leaf::Start_Map_Transfers_VD);
}
