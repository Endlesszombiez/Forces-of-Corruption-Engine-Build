#include "game/application/tactical_controls.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/modes/space_entry_formations.hpp"
#include "game/application/campaign_commands.hpp"
#include "game/production/construction_record.hpp"
#include "game/signals/invasion_result.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/leaf/leaf_az/leaf_api_az.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/players/control_source_query.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/menu_state.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/runtime.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/model_access.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstring>

namespace {
using Byte=std::uint8_t;
using I32=std::int32_t;
using U32=std::uint32_t;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Dialog handle record: flag +c controls removal of the id at +4.
struct MenuEntry { Byte Unknown00[4]; I32 Id; Byte Unknown08[4]; Byte Open; };
FIELD(MenuEntry,Id,4); FIELD(MenuEntry,Open,0xc);
// StoryEventConquerCountClass, slot 3: counter and threshold at +360/+364.
struct ConquerEvent { Byte Unknown00[0x360]; U32 Count; I32 Threshold; };
FIELD(ConquerEvent,Count,0x360); FIELD(ConquerEvent,Threshold,0x364);
struct RegistryOwner { Byte Unknown00[0x18]; void* Objects; };
FIELD(RegistryOwner,Objects,0x18);
struct BattleEntry { U32 Object; U32 Unknown04; U32 Player; };
FIELD(BattleEntry,Object,0); FIELD(BattleEntry,Player,8);
struct ProjectileType { Byte Unknown00[0x1fe8]; I32 Motion; };
FIELD(ProjectileType,Motion,0x1fe8);
struct Projectile { Byte Unknown00[0x298]; ProjectileType* Type; };
FIELD(Projectile,Type,0x298);
// Query_Projectile_Hit_RR writes two packed 0x3c-byte ray results.
struct HitRecord { Byte Geometry[0x28]; const char* Component; void* Object; Byte Hit; Byte Unknown39[3]; };
FIELD(HitRecord,Geometry,0); FIELD(HitRecord,Component,0x28); FIELD(HitRecord,Object,0x30); FIELD(HitRecord,Hit,0x38);
#pragma pack(push,4)
struct HitResults { Byte Geometry[0x28]; const char* Component; void* Object; Byte Hit; Byte Unknown39[3]; Byte Terrain[0x24]; Byte TerrainHit; Byte Unknown61[0x17]; };
#pragma pack(pop)
FIELD(HitResults,Component,0x28); FIELD(HitResults,Object,0x30); FIELD(HitResults,Hit,0x38); FIELD(HitResults,Terrain,0x3c); FIELD(HitResults,TerrainHit,0x60); static_assert(sizeof(HitResults)==0x78);
struct BattleMode { Byte Unknown00[0x618]; I32 State; };
FIELD(BattleMode,State,0x618);
struct Mode { void** Vtable; Byte Unknown08[0x10]; BattleMode* Battle; };
FIELD(Mode,Vtable,0); FIELD(Mode,Battle,0x18);
struct ModeManager { Byte Unknown00[0x2c]; I32 Pending; Byte Unknown30[8]; Mode* Active; Byte Unknown40[8]; Mode** Modes; I32 Count; Byte Unknown54[0x9c]; Byte Switching; Byte Unknownf1[0x87]; Byte Ready; Byte Unknown179[0x6f]; U32 Time; };
FIELD(ModeManager,Pending,0x2c); FIELD(ModeManager,Active,0x38); FIELD(ModeManager,Modes,0x48); FIELD(ModeManager,Count,0x50); FIELD(ModeManager,Switching,0xf0); FIELD(ModeManager,Ready,0x178); FIELD(ModeManager,Time,0x1e8);
struct DialogEvent { I32 Kind; U32 Unknown04; game_stl::String Name; };
FIELD(DialogEvent,Kind,0); FIELD(DialogEvent,Name,8);
void Close_Combat_Dialog_ABD() {
    if(*reimpl::at<Byte>(0x140a6222c)) {
        leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11e20),1);
        *reimpl::at<I32>(0x140a11e20)=-1;
        *reimpl::at<Byte>(0x140a6222c)=0;
    }
}
}
namespace leaf {
void Close_Menu_Entry_ABD(void* value) {
    auto* self=static_cast<MenuEntry*>(value);
    if(self->Open) {
        Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),self->Id,1);
        self->Id=-1; self->Open=0;
    }
    if(!engine::ui::Main_Menu_Active()) Show_Main_Menu_AAY();
}
REIMPL_REPLACE(0x140027070,leaf::Close_Menu_Entry_ABD);
void Apply_Galactic_Key_Binding_ABD(I32 phase) {
    if(phase==3) {
        Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),*reimpl::at<I32>(0x140a11524),reimpl::at<void>(0x140a11528));
        Refresh_Galactic_Key_Bindings_AAY();
    }
}
REIMPL_REPLACE(0x1400ab790,leaf::Apply_Galactic_Key_Binding_ABD);
void Apply_Special_Key_Binding_ABD(I32 phase) {
    if(phase==3) {
        Set_Unique_Slot_Pair_KP(player_profile::Field<void>(&PlayerProfileClass::KeySettingsCopy),*reimpl::at<I32>(0x140a11614),reimpl::at<void>(0x140a11618));
        Refresh_Key_Binding_Controls_AAZ();
    }
}
REIMPL_REPLACE(0x1400afb70,leaf::Apply_Special_Key_Binding_ABD);
U32 Increment_Conquer_Count_ABD(void* value,void* context) {
    auto* self=static_cast<ConquerEvent*>(value);
    ++self->Count;
    if(static_cast<I32>(self->Count)<self->Threshold) return self->Count;
    Trigger_Story_Event_AAN(value,context,0);
    return 0; // The trigger returns no defined RAX (indirect rule 5).
}
REIMPL_REPLACE(0x140454390,leaf::Increment_Conquer_Count_ABD);
std::uintptr_t Auto_Resolve_Callback_ABD(I32 phase) {
    if(phase==1) { Show_Auto_Resolve_Dialog_VF(0); return 0; }
    if(phase==3) {
        void* objects=(*engine::modes::Manager_Field<RegistryOwner*,0x38>())->Objects;
        auto* battle=static_cast<BattleEntry*>(Get_Head_If_Count_Entry(objects));
        auto* planet=::collision::Find_Object_By_Id((*engine::modes::Manager_Field<RegistryOwner*,0x38>())->Objects,battle->Object);
        return Load_Tactical_Map_AAX(engine::modes::Manager_Field<void,0x0>(),1,planet,battle->Player,nullptr,1);
    }
    return 0;
}
REIMPL_REPLACE(0x1400a9840,leaf::Auto_Resolve_Callback_ABD);
void Update_Projectile_Hit_ABD(void* self,void* object,const float* position) {
    auto* projectile=static_cast<Projectile*>(object);
    if(!projectile->Type) return;
    Byte hit=0;
    if(projectile->Type->Motion!=8) {
        HitResults result;
        Query_Projectile_Hit_RR(self,&result,object,position);
        engine::application::Observe_Space_Player_Projectile_Collision(object,result.Object,result.Component,position,result.Hit,result.TerrainHit);
        if(result.TerrainHit==1) Apply_Projectile_Impact_ABA(self,object,result.Terrain);
        else if(result.Hit==1) Apply_Projectile_Impact_AAZ(self,object,&result,result.Object,result.Component);
        if(result.Object || result.TerrainHit==1)hit=1;
    }
    Update_Projectile_Effects_AAY(self,object,position,hit,0);
}
REIMPL_REPLACE(0x1404d0080,leaf::Update_Projectile_Hit_ABD);
void Reset_Mode_Visibility_ABD(void* value) {
    auto* self=static_cast<ModeManager*>(value);
    for(I32 i=0;i<self->Count;++i) {
        if(self->Modes[i]) {
            Refresh_List_Visibility_VZ(self->Modes[i]->Battle);
            Mode* mode=self->Modes[i];
            // Signature from call site 14028bcc1: only RCX is defined after the helper.
            reinterpret_cast<void(*)(void*)>(mode->Vtable[0x98/8])(mode);
        }
    }
    if(*engine::config::Game_Constants_Field<Byte,0x118a1>() && self->Active && self->Pending>0 && self->Active->Battle->State==0) {
        Begin_Pending_Battle_AAM(self,0x3fffff,0);
    } else if(self->Switching) {
        self->Ready=0; Begin_Ready_Battle_AAX(self);
    }
    self->Time=engine::timing::Clock_Ticks();
}
REIMPL_REPLACE(0x14028bc80,leaf::Reset_Mode_Visibility_ABD);
void Return_To_Main_Menu_ABD() {
    float black[4],white[4],copy[4];
    alignas(8) Byte rectangle[0x50]; // Original rsp+70..c0, constructor writes through +48.
    engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(black,0,0,0,255);
    Copy_Float4(copy,black);
    FillRect_Construct_JK(rectangle,0.0f,0.0f,1.0f,1.0f,copy);
    try {
    engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),rectangle);
    engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(white,255,255,255,255);
    } catch (...) { Destroy_Fill_Rect_QP(rectangle); throw; }

    Destroy_Fill_Rect_QP(rectangle);

    void* cursor=engine::input::Get_Cursor_Manager();
    Request_Cursor_Visibility_OS(cursor,1);
    Show_Main_Menu_AAY();
}
REIMPL_REPLACE(0x140065850,leaf::Return_To_Main_Menu_ABD);
void Load_Selected_Recording_ABD() {
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    game_stl::String name; name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=0x13; name.Capacity=0x1f;
    std::memcpy(name.Pointer,"IDC_SAVED_MAPS_LIST",0x14);
    I32 index=static_cast<I32>(Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11810),reinterpret_cast<const std::string*>(&name),&text,nullptr,nullptr,nullptr));
    game_stl::Tidy(&name);
    if(index!=-1) Load_Recording_Map_AAY((*reimpl::at<game_stl::String*>(0x140a11820))[index].c_str());
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400c1b60,leaf::Load_Selected_Recording_ABD);
void Combat_Mode_Dialog_Callback_ABD(void* value) {
    auto* event=static_cast<DialogEvent*>(value);
    if(event->Kind==0) { Close_Combat_Dialog_ABD(); Show_Main_Menu_AAY(); return; }
    if(event->Kind!=1)return;
    if(event->Name.Size==0x11 && std::memcmp(event->Name.c_str(),"IDC_CANCEL_BUTTON",0x11)==0) {
        Close_Combat_Dialog_ABD(); Show_Main_Menu_AAY();
    }
    if(event->Name.Size==0x18 && std::memcmp(event->Name.c_str(),"IDC_GROUND_COMBAT_BUTTON",0x18)==0 && !*reimpl::at<Byte>(0x140a61f80)) {
        reimpl::original<void(*)()>(0x1400f1030)();
        Open_Load_Map_Dialog_YD();
    }
    if(event->Name.Size==0x17 && std::memcmp(event->Name.c_str(),"IDC_SPACE_COMBAT_BUTTON",0x17)==0) {
        Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(),3,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));
        Start_Game_Mode_AAP(engine::modes::Manager_Field<void,0x0>(),2,nullptr);
        Close_Combat_Dialog_ABD();
    }
}
REIMPL_REPLACE(0x1400f1070,leaf::Combat_Mode_Dialog_Callback_ABD);
}
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
namespace {
using KeyPair=KeySetting;
FIELD(KeyPair,Keycode,0); FIELD(KeyPair,Modifier,4); static_assert(sizeof(KeyPair)==8);
// Explicit string records retain the original game allocator and capacities.
game_stl::String Heap_Name_ABD(const char* text,std::uint64_t size) {
    game_stl::String result;
    result.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); result.Size=size; result.Capacity=0x1f;
    std::memcpy(result.Pointer,text,static_cast<std::size_t>(size)); result.Pointer[size]=0;
    return result;
}
game_stl::WString Copy_Wide_ABD(const game_stl::WString& source) {
    game_stl::WString result;
    result.Pointer=nullptr; result.Size=0; result.Capacity=0;
    const auto size=source.Size;
    if(size<8) { std::memcpy(result.Buffer,source.c_str(),16); result.Capacity=7; }
    else {
        auto capacity=size|7;
        if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
        result.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&result,capacity+1));
        std::memcpy(result.Pointer,source.c_str(),static_cast<std::size_t>(size*2+2)); result.Capacity=capacity;
    }
    result.Size=size; return result;
}
// Common instruction-identical warning-dialog body; the two tables and globals differ.
void Confirm_Key_Binding_ABD(I32 index,const KeyPair* key,bool space) {
    auto* bindings=player_profile::Global().KeySettingsCopy.Storage();
    const I32 conflicting=profile_keys::Find_Conflict(bindings,index,key);
    if(conflicting==-1) {
        leaf::Set_Unique_Slot_Pair_KP(bindings,index,key);
        if(space)leaf::Refresh_Space_Key_Bindings_ABB(); else leaf::Refresh_Land_Key_Bindings_ABB();
        return;
    }
    auto lookup=[](const char* text) {return static_cast<const game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),text));};
    auto warning0=Copy_Wide_ABD(*lookup(reimpl::at<const char>(0x140809730)));
    auto warning1=Copy_Wide_ABD(*lookup(reimpl::at<const char>(0x140809748)));
    game_stl::WString formatted; formatted.Pointer=nullptr;formatted.Size=0;formatted.Capacity=7;
    leaf::Format_Key_Binding_AAS(key,&formatted);
    const char* table=reimpl::at<const char>(space?0x140813220:0x14080a730);
    auto selected=Copy_Wide_ABD(*lookup(table+static_cast<std::int64_t>(index)*0x40));
    auto existing=Copy_Wide_ABD(*lookup(table+static_cast<std::int64_t>(conflicting)*0x40));
    // R8 is a format index, passed through 140201290 to its variadic formatter.
    using Replace=U32(*)(void*,const void*,U32);
    auto replace=reimpl::original<Replace>(0x140201290);
    replace(&warning0,&formatted,0); replace(&warning1,&formatted,0);
    replace(&warning0,&existing,1); replace(&warning1,&selected,2);
    *reimpl::at<I32>(space?0x140a11664:0x140a11574)=index;
    *reimpl::at<KeyPair>(space?0x140a11668:0x140a11578)=*key;
    leaf::Append_WString_ST(&warning0,L"  ",2);
    leaf::Append_WString_ST(&warning0,warning1.c_str(),warning1.Size);
    game_stl::WString ok,empty,cancel,title;
    for(auto* text:{&ok,&empty,&cancel,&title}) {text->Pointer=nullptr;text->Size=0;text->Capacity=7;}
    leaf::Assign_Wide_Text_TC(&ok,reimpl::at<const wchar_t>(0x1407fff88),0xe);
    leaf::Assign_Wide_Text_TC(&empty,L"",0);
    leaf::Assign_Wide_Text_TC(&cancel,reimpl::at<const wchar_t>(0x140809760),0x12);
    leaf::Assign_Wide_Text_TC(&title,reimpl::at<const wchar_t>(0x140809788),0x15);
    leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(space?0x1400b1210:0x1400ace30)),&title,&cancel,&empty,&ok,&warning0,nullptr,nullptr,nullptr,0);
    game_stl::Tidy(&title);game_stl::Tidy(&cancel);game_stl::Tidy(&empty);game_stl::Tidy(&ok);
    game_stl::Tidy(&existing);game_stl::Tidy(&selected);game_stl::Tidy(&formatted);game_stl::Tidy(&warning1);game_stl::Tidy(&warning0);
}
}
namespace leaf {
void Confirm_Space_Key_Binding_ABD(I32 index,const void* key) {Confirm_Key_Binding_ABD(index,static_cast<const KeyPair*>(key),true);}
REIMPL_REPLACE(0x1400b0ab0,leaf::Confirm_Space_Key_Binding_ABD);
void Confirm_Land_Key_Binding_ABD(I32 index,const void* key) {Confirm_Key_Binding_ABD(index,static_cast<const KeyPair*>(key),false);}
REIMPL_REPLACE(0x1400ac6d0,leaf::Confirm_Land_Key_Binding_ABD);
void Open_Special_Key_Options_ABD() {
    void* manager=engine::ui::Primary_GUI_Field<void,0>();
    auto* id=reimpl::at<I32>(0x140a11610);
    if(*reimpl::at<Byte>(0x140a61f1b)==1 && engine::ui::Find_Visible_Dialog_By_Id(manager,*id))return;
    auto name=Heap_Name_ABD(reimpl::at<const char>(0x140812290),0x1d);
    *id=static_cast<I32>(Create_Named_Dialog_UZ(manager,&name,reimpl::at<void>(0x1400aeaa0),0,1,1.0f,0));
    game_stl::Tidy(&name);
    name=Heap_Name_ABD(reimpl::at<const char>(0x1407ffb28),0x17);
    Set_Gadget_Visible_NY(manager,*id,reinterpret_cast<const std::string*>(&name),0);
    game_stl::Tidy(&name);
    const std::uintptr_t names[]={0x140809210,0x140809228,0x140809240,0x140809258,0x140809270};
    for(auto va:names) {
        name=Heap_Name_ABD(reimpl::at<const char>(va),0x16);
        engine::ui::Set_Named_Listbox_Visible_Count(manager,*id,reinterpret_cast<std::string*>(&name),1);
        game_stl::Tidy(&name);
    }
    name=Heap_Name_ABD(reimpl::at<const char>(0x140809258),0x16);
    Dispatch_Gadget_Flag21_BS(manager,*id,reinterpret_cast<const std::string*>(&name),1);
    game_stl::Tidy(&name);
    Refresh_Key_Binding_Controls_AAZ();
    *reimpl::at<Byte>(0x140a61f1b)=1;
}
REIMPL_REPLACE(0x1400ae500,leaf::Open_Special_Key_Options_ABD);
}

#include "game/events/ev_d/object_lookup_access.hpp"

#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct FactionPlayer { Byte Unknown00[0x68]; void* Faction; };
FIELD(FactionPlayer,Faction,0x68);
struct Planet { Byte Unknown00[0x50]; I32 Id; I32 Unknown54; I32 Player; Byte Unknown5c[0x5c]; void* PlanetData; Byte Unknownc0[0x40]; void* Effects; Byte Unknown108[0x190]; void* Type; };
FIELD(Planet,Id,0x50);FIELD(Planet,Player,0x58);FIELD(Planet,PlanetData,0xb8);FIELD(Planet,Effects,0x100);FIELD(Planet,Type,0x298);
struct EffectData { Byte Unknown00[8]; I32 Kind; };
FIELD(EffectData,Kind,8);
struct EffectOwner { Byte Unknown00[0x1c8]; EffectData* Data; };
FIELD(EffectOwner,Data,0x1c8);
struct EffectBehavior { void** Vtable; Byte Unknown08[0x20]; EffectOwner* Owner; };
FIELD(EffectBehavior,Vtable,0);FIELD(EffectBehavior,Owner,0x28);
struct EffectObject { void** Vtable; Byte Unknown08[0x30]; Byte Signal[0x18]; I32 Id; I32 Unknown54; I32 Player; Byte Unknown5c[0x114]; void* State; Byte Unknown178[0x1f3]; Byte Collision; };
FIELD(EffectObject,Vtable,0);FIELD(EffectObject,Signal,0x38);FIELD(EffectObject,Id,0x50);FIELD(EffectObject,Player,0x58);FIELD(EffectObject,State,0x170);FIELD(EffectObject,Collision,0x36b);
struct ListenerOwner { Byte Unknown00[0x18]; Byte Listener; };
FIELD(ListenerOwner,Listener,0x18);
I32 Player_Count_ABD() { return static_cast<I32>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); }
void* Player_At_ABD(I32 index) { return ::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),index); }
void* Type_Value_ABD(std::uintptr_t va,void* type,I32 kind) { return reimpl::original<void*(*)(void*,I32)>(va)(type,kind); }
void* Query_Behavior_ABD(void* object,U32 index) {
    // Signature from call sites: RCX receiver and EDX behavior selector; RAX is a pointer.
    return (*static_cast<void*(* const**)(void*,U32)>(object))[2](object,index);
}
}
namespace leaf {
void Change_Planet_Corruption_ABD(void* self,void* object,I32 oldKind,I32 newKind,void* owner) {
    auto* planet=static_cast<Planet*>(object);
    if(!planet || !planet->PlanetData)return;
    for(I32 i=0;i<Player_Count_ABD();++i) {
        auto* player=static_cast<FactionPlayer*>(Player_At_ABD(i));
        if(!player || !player->Faction)continue;
        if(oldKind!=-1)if(void* value=Type_Value_ABD(0x14033e310,player->Faction,oldKind))Add_Unique_Pair_KQ(player,planet->Id,value);
        if(newKind!=-1)if(void* value=Type_Value_ABD(0x14033e310,player->Faction,newKind))Player_Remove_Relation(player,planet->Id,value);
    }
    if(owner) {
        if(oldKind!=-1) {
            float credits=reimpl::original<float(*)(void*,I32)>(0x1403716b0)(planet->Type,oldKind);
            if(credits>0.0f)Player_Add_Credits_NF(owner,credits,0);
            if(void* value=Type_Value_ABD(0x1403715d0,planet->Type,oldKind))Add_Unique_Pair_KQ(owner,planet->Id,value);
        }
        if(newKind!=-1)if(void* value=Type_Value_ABD(0x1403715d0,planet->Type,newKind))Player_Remove_Relation(owner,planet->Id,value);
        if(oldKind!=-1)if(void* value=Type_Value_ABD(0x140371610,planet->Type,oldKind))if(static_cast<I32>(Get_Type_Cost_VS(value,nullptr))>0)Add_Unique_Owner_Entry_BZ(owner,value);
        if(newKind!=-1)if(void* value=Type_Value_ABD(0x140371610,planet->Type,newKind))reimpl::original<void(*)(void*,void*)>(0x140286150)(owner,value);
    }
    if(planet->Effects) {
        struct EffectContainer { Byte Unknown00[8]; Byte Dispatcher; };
        static_assert(offsetof(EffectContainer,Dispatcher)==8);
        Dispatch_Effect_Event_US(&static_cast<EffectContainer*>(planet->Effects)->Dispatcher,object,static_cast<U32>(newKind),static_cast<U32>(oldKind));
    }
    Check_Planetary_Revolt_AAV(self,object,newKind,oldKind);
}
REIMPL_REPLACE(0x1403f9690,leaf::Change_Planet_Corruption_ABD);
U32 Update_Surface_Effects_ABD(void* self,void* value,U32 frame) {
    auto* target=static_cast<EffectObject*>(value);
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(value), static_cast<std::int32_t>(frame));
    const I32 count=static_cast<DynamicVectorClass<void*>*>(gameobject::Update_Objects())->ActiveCount;
    if(count==0) {Resolve_Object_Effects_AAZ(self,value);return 0x650000;}
    for(I32 i=0;i<count;++i) {
        auto* source=static_cast<EffectObject*>(static_cast<DynamicVectorClass<void*>*>(gameobject::Update_Objects())->Vector[i]);
        if(!source || source->Collision==0xff)continue;
        auto* behavior=static_cast<EffectBehavior*>(Query_Behavior_ABD(source,0x39)); // GameObjectClass slot 2.
        if(!behavior || !Relate_Related_Owner_Pair_Entry(source,static_cast<U32>(target->Player),0))continue;
        if(!behavior->Owner || !behavior->Owner->Data || behavior->Owner->Data->Kind!=1) {Resolve_Object_Effects_AAZ(self,value);continue;}
        if(!Check_Surface_Range_AAZ(self,source,value)) {Clear_Object_Effects_AAS(self,source,value);continue;}
        void* state=target->State;
        if(!state)return 0x650000;
        auto getId=&::tiny::Get_Dword_Field<0x18>;
        if(getId(state)!=0x3fffff) {
            void* prior=collision::Find_Object_By_Id((*engine::modes::Manager_Field<RegistryOwner*,0x38>())->Objects,getId(state));
            if(prior!=source)Clear_Object_Effects_AAS(self,prior,value);
        }
        if(reimpl::original<bool(*)(void*,void*)>(0x14053e1a0)(state,source))return 0x650000;
        reimpl::original<void(*)(void*,void*)>(0x14053e180)(state,source);
        for(U32 kind:{9u,10u,11u,32u}) {
            if(void* b=Query_Behavior_ABD(value,kind)) {
                // Signature from call sites 1405030ed/10c/12b/14a: RCX only; RDX is vtable scratch.
                (*static_cast<void(* const**)(void*)>(b))[0xc0/8](b);
            }
        }
        void* listener=self?&static_cast<ListenerOwner*>(self)->Listener:nullptr;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),source->Signal,listener,0x28);
        return 0x650000;
    }
    return 0x650000;
}
REIMPL_REPLACE(0x140502f70,leaf::Update_Surface_Effects_ABD);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
namespace {
struct NamedDialogEvent { Byte Unknown00[0x20]; game_stl::WString Name; };
FIELD(NamedDialogEvent,Name,0x20);
struct LobbyPlayer { Byte Unknown00[0x20]; game_stl::WString Name; Byte Unknown40[0x84]; Byte Busy; };
FIELD(LobbyPlayer,Name,0x20);FIELD(LobbyPlayer,Busy,0xc4);
struct LobbySettings { U32 Values[4]; };
static_assert(sizeof(LobbySettings)==0x10);
struct DialogController {
    Byte Unknown00[0x28c0]; game_stl::Vector<void*> Inputs;
    float Duration; I32 Kind; void* Callback; Byte Unknown28e8[0x20]; void* Pending;
    Byte Unknown2910[0x20]; void* Other; Byte Labels[0x18];
    Byte Unknown2950[0xe4]; Byte Blocked2a34; Byte Unknown2a35[0xd3]; Byte Blocked2b08;
    Byte Unknown2b09[0x4f]; Byte Blocked2b58; Byte Unknown2b59[0x17]; Byte Blocked2b70;
};
FIELD(DialogController,Inputs,0x28c0);FIELD(DialogController,Duration,0x28d8);FIELD(DialogController,Kind,0x28dc);FIELD(DialogController,Callback,0x28e0);FIELD(DialogController,Pending,0x2908);FIELD(DialogController,Other,0x2930);FIELD(DialogController,Labels,0x2938);FIELD(DialogController,Blocked2a34,0x2a34);FIELD(DialogController,Blocked2b08,0x2b08);FIELD(DialogController,Blocked2b58,0x2b58);FIELD(DialogController,Blocked2b70,0x2b70);
struct Component { void** Vtable; };
FIELD(Component,Vtable,0);
struct Position3 { float X,Y,Z; };
FIELD(Position3,X,0);FIELD(Position3,Y,4);FIELD(Position3,Z,8);
void* Component_At_ABD(I32 index) {return engine::ui::Named_Binding(index);}
}
namespace leaf {
void Join_Selected_Lobby_ABD(void* value) {
    if(!value)return;
    const auto& name=static_cast<NamedDialogEvent*>(value)->Name;
    auto* expected=reimpl::at<game_stl::WString>(0x140a11760);
    if(name.Size!=expected->Size)return;
    for(std::uint64_t i=0;i<name.Size;++i)if(name.c_str()[i]!=expected->c_str()[i])return;
    auto* player=static_cast<LobbyPlayer*>(Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0)));
    if(!player || player->Busy)return;
    if(*engine::application::Demo_Field<Byte,0xc>())reimpl::original<void(*)(void*,U32)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
    Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(),1,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));
    *engine::modes::Manager_Field<U32,0xdc>()=*engine::net::Broadcaster_Field<U32>(0x194);
    *engine::modes::Manager_Field<LobbySettings,0xbc>()=*engine::net::Broadcaster_Field<LobbySettings>(0x174);
    *engine::modes::Manager_Field<U32,0x20>()=*reimpl::at<U32>(0x140a11754);
    *engine::modes::Manager_Field<LobbySettings,0xcc>()=*engine::net::Broadcaster_Field<LobbySettings>(0x184);
    Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);
    game_stl::WString copy;
    void* selected=Copy_Construct_WString(&copy,&player->Name);
    void* players=Collect_Internet_Players_WJ(engine::net::Broadcaster_Field<void>(0x0),selected);
    Assign_Internet_Players_WP(reimpl::at<void>(0x140a11780),players);
    ::players::Required_Players()=reimpl::at<void>(0x140a11780);
    Rebuild_Lobby_Players_UZ(::players::Primary_Field<void>());
    Connect_Player_Web_UW();
    Clear_Preview_Callbacks_QB();
    Open_Multiplayer_Connect_ABB(1,0);
}
REIMPL_REPLACE(0x1400b99c0,leaf::Join_Selected_Lobby_ABD);
void Open_Slice_Dialog_ABD(void* value,const void* inputs,I32 kind,float duration,void* callback) {
    auto* self=static_cast<DialogController*>(value);
    if(self->Blocked2b58 || self->Pending || self->Blocked2b08 || self->Callback || self->Other || self->Blocked2a34 || self->Blocked2b70)return;
    auto* dialog=static_cast<Component*>(Component_At_ABD(0x242));
    if(!dialog || !reimpl::original<bool(*)(void*)>(0x14034ce60)(dialog))return;
    // Signature from call sites 1403c9687/9696: RCX + EDX=0; R8 addresses the vtable.
    reinterpret_cast<void(*)(void*,U32)>(dialog->Vtable[0x80/8])(dialog,0);
    reinterpret_cast<void(*)(void*,U32)>(dialog->Vtable[0x78/8])(dialog,0);
    auto* source=static_cast<const game_stl::Vector<void*>*>(inputs);
    if(&self->Inputs!=source)Assign_Pair16_Vector_SQ(&self->Inputs,source->First,source->Last);
    self->Callback=callback;self->Duration=duration;self->Kind=kind;
    const I32 ids[]={0x243,0x244}; const char* const keys[]={"TEXT_SLICE_DIALOG_TITLE","TEXT_BUTTON_CANCEL"};
    for(unsigned i=0;i<2;++i)if(auto* component=static_cast<Component*>(Component_At_ABD(ids[i]))) {
        game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=7;
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),keys[i],&text);
        // Signature from 1403c971d/97ac: RCX, RDX text, R8B=1, R9D=0.
        reinterpret_cast<void(*)(void*,void*,Byte,U32)>(component->Vtable[0x148/8])(component,&text,1,0);
        game_stl::Tidy(&text);
    }
    void* description=Component_At_ABD(0x245);
    if(description) {
        game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=7;
        game_stl::Vector<game_stl::WString> lines{};
        Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),"TEXT_SLICE_DIALOG_DESCRIPTION",&text);
        const float* size=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(description));
        I32 width=static_cast<I32>(size[0]);
        if(localization::Current_As<I32>()==5)width=static_cast<I32>(static_cast<float>(width)* *engine::config::Game_Constants_Field<float,0x2b8>());
        Wrap_Wide_Text_TQ(self,&text,&lines,static_cast<U32>(width));
        Position3 position{0,0,0};
        for(std::uint64_t i=0;i<static_cast<std::uint64_t>(lines.Last-lines.First);++i) {
            auto* label=static_cast<Component*>(Clone_Component_YP(description,0,nullptr,nullptr));
            // Signature from 1403c98fe: RCX label, RDX line, R8B=1, R9D=0.
            reinterpret_cast<void(*)(void*,void*,Byte,U32)>(label->Vtable[0x148/8])(label,lines.First+i,1,0);
            // Signature from 1403c990f: RCX label + RDX position; R8 is vtable scratch.
            reinterpret_cast<void(*)(void*,const Position3*)>(label->Vtable[0x230/8])(label,&position);
            Attach_To_Named_Bone_CL(label,Component_At_ABD(0x242));
            Add_Vector_Pointer_BV(&self->Labels,&label);
            position.Y=position.Y-size[1];
        }
        if(lines.First) {
            for(auto* line=lines.First;line!=lines.Last;++line)game_stl::Tidy(line);
            game_stl::Free_Storage(&lines);
        }
        game_stl::Tidy(&text);
    }
    Refresh_Production_Panel_ABB(self);
}
REIMPL_REPLACE(0x1403c95d0,leaf::Open_Slice_Dialog_ABD);
}

#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
namespace {
struct BallisticType { Byte Unknown00[0x4b]; Byte Attach; Byte Unknown4c[0x1e34]; float Gravity,GravityScale; };
FIELD(BallisticType,Attach,0x4b);FIELD(BallisticType,Gravity,0x1e80);FIELD(BallisticType,GravityScale,0x1e84);
struct BallisticMotion { Byte Unknown00[0x74]; float Angles[3]; float Origin[3]; I32 Start; float Speed; };
FIELD(BallisticMotion,Angles,0x74);FIELD(BallisticMotion,Origin,0x80);FIELD(BallisticMotion,Start,0x8c);FIELD(BallisticMotion,Speed,0x90);
struct BallisticObject { Byte Unknown00[0x78]; float Position[3]; Byte Unknown84[0x64]; BallisticMotion* Motion; Byte Unknownf0[0x1a8]; BallisticType* Type; void* Render; Byte Unknown2a8[0xdf]; Byte RenderState; };
FIELD(BallisticObject,Position,0x78);FIELD(BallisticObject,Motion,0xe8);FIELD(BallisticObject,Type,0x298);FIELD(BallisticObject,Render,0x2a0);FIELD(BallisticObject,RenderState,0x387);
#pragma pack(push,4)
struct BallisticHit { float Point[3]; float Normal[3]; float Contact[3]; Byte Unknown24[4]; const char* Component; BallisticObject* Object; Byte Hit; Byte Unknown39[3]; Byte Terrain[0x18]; float TerrainPoint[3]; Byte TerrainHit; Byte Unknown61[0x17]; };
#pragma pack(pop)
FIELD(BallisticHit,Point,0);FIELD(BallisticHit,Normal,0xc);FIELD(BallisticHit,Contact,0x18);FIELD(BallisticHit,Component,0x28);FIELD(BallisticHit,Object,0x30);FIELD(BallisticHit,Hit,0x38);FIELD(BallisticHit,Terrain,0x3c);FIELD(BallisticHit,TerrainPoint,0x54);FIELD(BallisticHit,TerrainHit,0x60);static_assert(sizeof(BallisticHit)==0x78);
}
namespace leaf {
void Update_Ballistic_Projectile_ABD(void* self,void* value,I32 frame) {
    auto* object=static_cast<BallisticObject*>(value);
    BallisticType* type=object->Type; BallisticMotion* motion=object->Motion;
    if(!type)return;
    float rotation[12]; Euler_Degrees_Matrix_CH(motion->Angles,rotation);
    const float elapsed=static_cast<float>(static_cast<I32>(static_cast<U32>(frame)-static_cast<U32>(motion->Start)));
    float position[3];
    position[0]=(elapsed*0.0f*0.5f+(rotation[1]*0.0f+rotation[0]+rotation[2]*0.0f)*motion->Speed)*elapsed+motion->Origin[0];
    position[1]=((rotation[5]*0.0f+rotation[4]+rotation[6]*0.0f)*motion->Speed+elapsed*0.0f*0.5f)*elapsed+motion->Origin[1];
    position[2]=((rotation[9]*0.0f+rotation[8]+rotation[10]*0.0f)*motion->Speed+(-type->Gravity)*type->GravityScale*elapsed*0.5f)*elapsed+motion->Origin[2];
    float direction[4]; Direction_To_Euler_BV(direction,object->Position,position);
    Set_Object_Position_Pair(object,direction);
    BallisticHit hit;Query_Projectile_Hit_RR(self,&hit,object,position);
    if((!hit.Hit && !hit.TerrainHit) || type->Attach!=1) {
        if(hit.TerrainHit==1)Apply_Projectile_Impact_ABA(self,object,hit.Terrain);
        else if(hit.Hit==1)Apply_Projectile_Impact_AAZ(self,object,&hit,hit.Object,hit.Component);
        Update_Projectile_Effects_AAY(self,object,position,static_cast<Byte>(hit.Object!=nullptr || hit.TerrainHit==1),0);
        return;
    }
    if(hit.Hit==1) {
        void* model=game::Get_Hierarchy_Model(hit.Object->Render);
        float zero[3]={0,0,0},angles[3];Direction_To_Euler_BV(angles,zero,hit.Normal);
        angles[0]=angles[0]+0.0f;angles[1]=angles[1]+90.0f;angles[2]=angles[2]+0.0f;
        float transform[12]={1,0,0,0,0,1,0,0,0,0,1,0};
        U32 bone=0;
        I32 index=static_cast<I32>(Find_Resource_Name_Index_BS(model,hit.Component));
        if(index!=-1)bone=engine::graphics::Hierarchy_Key_As<U32>(model,index);
        alHModel_Copy_Matrix_NF(model,static_cast<I32>(bone),transform);
        float inverse[12];Invert_Uniform_Scale_Transform_BW(transform,inverse);
        std::memcpy(transform,inverse,sizeof(transform));
        float rotation2[12];Euler_Degrees_Matrix_CH(angles,rotation2);
        rotation2[3]=hit.Contact[0];rotation2[7]=hit.Contact[1];rotation2[11]=hit.Contact[2];
        float output[52]; // Original rbp+c0..190; matrix consumes 0x30, dead tail is spill storage.
        for(unsigned row=0;row<3;++row) {
            const float* t=transform+row*4;float* out=output+row*4;
            out[0]=t[1]*rotation2[4]+t[0]*rotation2[0]+t[2]*rotation2[8];
            out[2]=t[1]*rotation2[6]+t[0]*rotation2[2]+t[2]*rotation2[10];
            out[1]=t[1]*rotation2[5]+t[0]*rotation2[1]+t[2]*rotation2[9];
            out[3]=hit.Contact[0]*t[0]+hit.Contact[1]*t[1]+hit.Contact[2]*t[2]+t[3];
        }
        void* render=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Render));
        Set_Parent_Transform_RO(render,output);
        Attach_To_Parent_XN(object,hit.Object,bone,zero);
        if(object->RenderState!=0xff) {
            Set_Flag_Pair(object->Render,1);
            leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(object->Render)),0);
        }
    } else if(hit.TerrainHit==1)Set_Position_Refresh(static_cast<GameObjectClass*>(value),hit.TerrainPoint,0);
    // Signature from call sites 1404cf397/3be: RCX self only; no defined argument after helper.
    (*static_cast<void(* const**)(void*)>(self))[0xc0/8](self);
}
REIMPL_REPLACE(0x1404ceea0,leaf::Update_Ballistic_Projectile_ABD);
}

#include "game/core/debug.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/net/float_quantizer.hpp"
#include <cmath>
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
namespace {
struct CorruptionAction { U32 Kind; float Cost; Byte Unknown08[0x18]; I32 RequiredCount; };
FIELD(CorruptionAction,Kind,0);FIELD(CorruptionAction,Cost,4);FIELD(CorruptionAction,RequiredCount,0x20);
struct CorruptionPlanetData { Byte Unknown00[0x2e2]; Byte Blocked,Blocked2,Notify; Byte Unknown2e5[0xf]; I32 Pending; };
FIELD(CorruptionPlanetData,Blocked,0x2e2);FIELD(CorruptionPlanetData,Blocked2,0x2e3);FIELD(CorruptionPlanetData,Notify,0x2e4);FIELD(CorruptionPlanetData,Pending,0x2f4);
struct CorruptionPlanet { Byte Unknown00[0x50]; I32 Id,Unknown54,Player; Byte Unknown5c[0x5c]; CorruptionPlanetData* Data; Byte Unknownc0[0x1d8]; void* Type; };
FIELD(CorruptionPlanet,Id,0x50);FIELD(CorruptionPlanet,Player,0x58);FIELD(CorruptionPlanet,Data,0xb8);FIELD(CorruptionPlanet,Type,0x298);
struct CorruptionPlayer { Byte Unknown00[0x4c]; I32 Id; Byte Unknown50[0x18]; game_stl::String* Faction; float Credits; };
FIELD(CorruptionPlayer,Id,0x4c);FIELD(CorruptionPlayer,Faction,0x68);FIELD(CorruptionPlayer,Credits,0x70);
struct PlanetTypeName { Byte Unknown00[0xf8]; game_stl::String Name; };
FIELD(PlanetTypeName,Name,0xf8);
struct RegistryStory { Byte Unknown00[0xa0]; Byte Story; };
FIELD(RegistryStory,Story,0xa0);
game_stl::String Copy_Narrow_ABD(const game_stl::String& source) {
    game_stl::String copy;
    if(source.Size<16) {std::memcpy(copy.Buffer,source.c_str(),16);copy.Capacity=15;}
    else {
        auto cap=source.Size|15;
        if(cap>0x7fffffffffffffffULL)cap=0x7fffffffffffffffULL;
        copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1));
        std::memcpy(copy.Pointer,source.c_str(),static_cast<std::size_t>(source.Size+1));copy.Capacity=cap;
    }
    copy.Size=source.Size;return copy;
}
void Corruption_Failure_Sound_ABD() {leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);}
}
namespace leaf {
// Field 8 on the wire can move the price by a fraction of a credit. Match the
// same encoded price before restoring the exact amount shown on the planet.
bool Resolve_Corruption_Price(void* choice,void* type) {
    auto* action=static_cast<CorruptionAction*>(choice);
    if(!action || action->Kind>=8 || !type || !std::isfinite(action->Cost) || action->Cost<0)return false;
    if(!reimpl::original<void*(*)(void*,U32)>(0x140371410)(type,action->Kind))return false;
    const float price=reimpl::original<float(*)(void*,U32)>(0x140371330)(type,action->Kind);
    if(!std::isfinite(price) || price<0)return false;
    if(action->Cost!=price && action->Cost!=net::Quantize_Range(net::Event_Quantizers().data(),price,8))return false;
    action->Cost=price;
    return true;
}
// A queued choice can outlive the units, mission progress or funds shown in the dialog.
bool Corruption_Requirements_Met(void* choice,void* player) {
    const auto* action=static_cast<const CorruptionAction*>(choice);
    if(!action || !player || action->Kind>=8 || !std::isfinite(action->Cost) || action->Cost<0.0f)return false;
    return reimpl::original<bool(*)(const void*,const void*)>(0x140523780)(choice,player)
        && reimpl::original<bool(*)(void*,void*,I32*)>(0x1405237b0)(choice,player,nullptr)
        && Collect_Group_Player_Objects_CM(choice,player,nullptr)
        && Check_Required_Object_Count_OO(choice,player,nullptr);
}
bool Complete_Corruption_Action_ABD(void* value,U32 defilerId,void* planetValue) {
    auto* action=static_cast<CorruptionAction*>(value);auto* planet=static_cast<CorruptionPlanet*>(planetValue);
    auto* campaign=*engine::modes::Manager_Field<RegistryOwner*,0x38>();
    if(!action || !planet || !campaign || !campaign->Objects)return false;
    auto* defiler=static_cast<Planet*>(collision::Find_Object_By_Id(campaign->Objects,defilerId));
    if(!defiler) {Log_Warn_Message_Popup("Error - Cannot complete corruption action because the defiler no longer exists!");return false;}
    auto* player=static_cast<CorruptionPlayer*>(Player_At_ABD(defiler->Player));
    if(!player || !planet->Data)return false;
    void* context=Query_Behavior_ABD(planet,3); // GameObjectClass slot 2, call site 14052bffa.
    if(!context || !planet->Type || planet->Data->Blocked || planet->Data->Blocked2 || planet->Data->Pending!=-1)return false;
    if(!Resolve_Corruption_Price(action,planet->Type) || !Corruption_Requirements_Met(action,player))return false;
    const float cost=action->Cost; const U32 kind=action->Kind;
    auto spend=[&] {
        if(cost>0.0f)Player_Add_Credits_NF(player,-cost,0);
        if(action->RequiredCount>0) {
            if(void* type=Select_Type_With_Objects_CD(action))
                Destroy_Weighted_Objects_ZS(action->RequiredCount,type,defiler->Player,planet);
        }
    };
    auto* manager=engine::modes::Manager_Field<void,0x0>();
    const bool tactical=reimpl::original<Byte(*)(void*)>(0x14052bdf0)(player)!=1 &&
                        reimpl::original<Byte(*)(void*)>(0x14028af30)(manager)!=1;
    const auto mode=reimpl::original<I32(*)(void*,U32)>(0x1403717c0)(planet->Type,kind);
    game_stl::String map;
    reimpl::original<game_stl::String*(*)(void*,void*,U32)>(0x140371730)(planet->Type,&map,kind);
    const bool hasMap=map.Size && (mode==1 || mode==2);
    auto finish=[&] {Schedule_Hero_Respawn_ZI(defiler,planet,0.0f,1);reimpl::original<void(*)(void*)>(0x14048cf20)(defiler);return true;};
    // The additional byte tested at 14052c169 sits in zero-initialized
    // storage (140b39070) with no writer in this version.
    if(!hasMap || !tactical) {
        game_stl::Tidy(&map);
        if(!Begin_Planet_Corruption_CL(context,planet,defiler,5.0f,static_cast<I32>(kind))) {
            if(player->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()))Corruption_Failure_Sound_ABD();
            return false;
        }
        spend();
        Player_Increment_Type_Counter(player,kind);
        Story_Hero_Landed_BT(&(*engine::modes::Manager_Field<RegistryStory*,0x38>())->Story,planet,defiler);
        if(planet->Data->Notify==1 && player->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
            void* first=Type_Value_ABD(0x140371650,planet->Type,static_cast<I32>(kind));
            void* second=Type_Value_ABD(0x1403716f0,planet->Type,static_cast<I32>(kind));
            reimpl::original<void(*)(void*,void*,void*)>(0x140362510)(*engine::modes::Manager_Field<void*,0x38>(),second,first);
        }
        Debug_Printf("Corruption underway at %s.\012",static_cast<PlanetTypeName*>(planet->Type)->Name.c_str());
        return finish();
    }
    auto* planetPlayer=static_cast<CorruptionPlayer*>(Player_At_ABD(planet->Player));
    bool accepted=false;
    if(planetPlayer && planetPlayer->Faction) {
        void* extra=Type_Value_ABD(0x140371800,planet->Type,static_cast<I32>(kind));
        // Set_Pending_Request_UP consumes the faction copy on both paths.
        auto faction=Copy_Narrow_ABD(*planetPlayer->Faction);
        accepted=Set_Pending_Request_UP(manager,planet->Id,mode,defiler->Player,&map,&faction,0,extra,0,0,1,0,0,1,0);
    }
    game_stl::Tidy(&map);
    if(!accepted) {
        if(player->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()))Corruption_Failure_Sound_ABD();
        return false;
    }
    spend();
    Begin_Ready_Battle_AAX(manager);
    Set_Two_Ids_And_Weight_RY(manager,static_cast<U32>(defiler->Player),kind,5.0f);
    return finish();
}
REIMPL_REPLACE(0x14052bf50,leaf::Complete_Corruption_Action_ABD);
}

#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include <bit>
namespace {
struct FormationObject;
struct FormationState { Byte Unknown00[8]; float Position[3]; Byte Unknown14[0x24]; float Angles[3]; Byte Unknown44[0x188]; I32 CellX,CellY; };
FIELD(FormationState,Position,8);FIELD(FormationState,Angles,0x38);FIELD(FormationState,CellX,0x1cc);FIELD(FormationState,CellY,0x1d0);
struct FormationMembers { Byte Unknown00[0x10]; FormationObject** Members; I32 Count; Byte Unknown1c[0x88]; float Goal[3],PreviousGoal[3]; };
FIELD(FormationMembers,Members,0x10);FIELD(FormationMembers,Count,0x18);FIELD(FormationMembers,Goal,0xa4);FIELD(FormationMembers,PreviousGoal,0xb0);
struct FormationObject { void** Vtable; Byte Unknown08[0x48]; I32 Id; Byte Unknown54[0x24]; float Position[3]; float Angles[3]; Byte Unknown90[0x18]; FormationState* State; Byte Unknownb0[0x60]; FormationMembers* Formation; Byte Unknown118[0x230]; Byte Subobject; };
FIELD(FormationObject,Vtable,0);FIELD(FormationObject,Id,0x50);FIELD(FormationObject,Position,0x78);FIELD(FormationObject,Angles,0x84);FIELD(FormationObject,State,0xa8);FIELD(FormationObject,Formation,0x110);FIELD(FormationObject,Subobject,0x348);
struct FormationType { Byte Unknown00[0x980]; I32 Count; };
FIELD(FormationType,Count,0x980);
using FormationOwner=engine::modes::Space_Entry_Formation_State;
struct IntDynamicVector { void* Vtable; I32* Data; I32 Count; U32 Capacity; };
FIELD(IntDynamicVector,Vtable,0);FIELD(IntDynamicVector,Data,8);FIELD(IntDynamicVector,Count,0x10);FIELD(IntDynamicVector,Capacity,0x14);
void Append_Int_ABD(IntDynamicVector& v,I32 value) {
    I32 capacity=static_cast<I32>(v.Capacity<<1)>>1;
    if(v.Count>=capacity) {
        I32 grow=capacity/10;if(grow<10)grow=10;
        I32 next=static_cast<I32>(static_cast<U32>(capacity)+static_cast<U32>(grow));
        I32* data=nullptr;
        if(next) {
            data=static_cast<I32*>(game_stl::Game_New(static_cast<std::uint64_t>(static_cast<std::int64_t>(next))*4));
            if(v.Data)for(I32 i=0;i<(next<capacity?next:capacity);++i)data[i]=v.Data[i];
        }
        if(v.Data)game_stl::Game_Delete(v.Data,0);
        v.Data=data;v.Capacity=(v.Capacity&0x80000000u)|(static_cast<U32>(next)&0x7fffffffu);
        if(v.Count>next)v.Count=next;
    }
    v.Data[v.Count++]=value;
}
void* Formation_Grid_ABD() {return engine::modes::fighter_cells::Get();}
float Angle_Cos_ABD(float angle) {return (std::bit_cast<U32>(angle)&0x7f800000u)>0x1d000000u?foundation::Cosine(angle):1.0f;}
float Angle_Sin_ABD(float angle) {return (std::bit_cast<U32>(angle)&0x7f800000u)>0x1d000000u?foundation::Sine(angle):angle;}
void Copy_Formation_State_ABD(FormationObject* object,const float* position,const float* angles) {
    for(unsigned i=0;i<3;++i)object->State->Position[i]=position[i];
    for(unsigned i=0;i<3;++i)object->State->Angles[i]=angles[i];
}
}
namespace leaf {
bool Set_Capital_Ship_Formation_ABD(void* value,I32 group,I32 count,float* spacing,void* referenceValue) {
    if(!count)return false;
    auto* self=static_cast<FormationOwner*>(value);auto* reference=static_cast<FormationObject*>(referenceValue);
    const U32 rows=count<3?1u:count<7?2u:count<10?3u:count<17?4u:count<26?5u:6u;
    IntDynamicVector distribution{nullptr,nullptr,0,0};
    engine::modes::Install_Vector_Table(&distribution,engine::modes::Vector_Kind::Indices);
    const I32 quotient=count/static_cast<I32>(rows);
    for(U32 i=0;i<rows;++i)Append_Int_ABD(distribution,quotient);
    const I32 filled=static_cast<I32>(rows)*quotient;
    if(filled<count)reimpl::original<void(*)(void*,void*,U32,I32)>(0x1404fb9c0)(self,&distribution,rows,count-filled);
    I32 maximum=0;for(U32 i=0;i<rows;++i)if(distribution.Data[i]>maximum)maximum=distribution.Data[i];
    float across=static_cast<float>(rows)*spacing[1]*0.5f-spacing[1]*0.5f;
    I32 prior=0;bool stagger=false;std::int64_t shipIndex=0;
    for(U32 row=0;row<rows;++row) {
        const I32 length=distribution.Data[row];
        float along=spacing[0]*0.5f-(static_cast<float>(length)*spacing[0]+static_cast<float>(length-1)*0.0f)/2.0f;
        if(prior) {
            if(prior==length) {stagger=!stagger;if(stagger)along=along+spacing[0];}
            else if(stagger) {along=along-spacing[0];stagger=false;}
        }
        prior=length;
        float originX=reference->Position[0],originY=reference->Position[1],heading=reference->Angles[2];
        void* registry=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 1404fce8b: RCX game only; RAX coordinator pointer.
        void* coordinator=(*static_cast<void*(* const**)(void*)>(registry))[0x228/8](registry);
        for(I32 column=0;column<length;++column,++shipIndex) {
            FormationObject* ship=static_cast<FormationObject*>(self->Categories[group].Vector[shipIndex]);
            float position[3]={ship->Position[0],ship->Position[1],ship->Position[2]};
            position[0]=(spacing[0]+0.0f)*static_cast<float>(column)+along;position[1]=across;
            float angle=heading+270.0f;if(angle>360.0f)angle=angle-360.0f;
            angle=angle*((3.1415927f*2.0f)/360.0f);
            float cosine=Angle_Cos_ABD(angle),sine=Angle_Sin_ABD(angle);
            const float rotatedY=sine*position[0];
            position[0]=originX+(cosine*position[0]-sine*position[1]);
            position[1]=originY+rotatedY+cosine*position[1];
            reimpl::original<void(*)(U32,const char*,...)>(0x14027d370)(0x10,"Set_Capital_Ship_Formation -- Ship %d - %.2f, %.2f\n",ship->Id,static_cast<double>(position[0]),static_cast<double>(position[1]));
            Set_Object_Position_Pair(ship,reference->Angles);
            Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(ship),position,1);
            Copy_Formation_State_ABD(ship,position,ship->Angles);
            if(coordinator)Remove_Object_From_Coordinators_NM(coordinator,ship);
            Ensure_Movement_Coordinator_UQ(ship);
            if(ship->Subobject==0xff)continue;
            auto* formation=ship->Formation;
            void* behavior=Query_Behavior_ABD(ship,0x16); // GameObjectClass slot 2, 1404fd0c6.
            auto* type=static_cast<FormationType*>(::leaf::Owner_Ext110_Ptr_50_Or_Null(behavior));
            if(type->Count<formation->Count) {
                if(::leaf::Owner_Ext110_Ptr_58_Or_Null(behavior)) {
                    auto* alternate=static_cast<FormationType*>(::leaf::Owner_Ext110_Ptr_58_Or_Null(behavior));
                    if(formation->Count<=alternate->Count)type=static_cast<FormationType*>(::leaf::Owner_Ext110_Ptr_58_Or_Null(behavior));
                }
            }
            reimpl::original<void*(*)(void*)>(0x140404c00)(behavior);
            Select_Grid_Position_TY(Formation_Grid_ABD(),ship);
            const I32 cellX=ship->State->CellX,cellY=ship->State->CellY;
            Add_Object_To_Member_Grid_RZ(Formation_Grid_ABD(),ship,cellX,cellY);
            for(unsigned i=0;i<3;++i)formation->Goal[i]=position[i];
            for(unsigned i=0;i<3;++i)formation->PreviousGoal[i]=position[i];
            gameobject::Set_Team_Destination(behavior,position);
            Update_Formation_Local_Positions_NX(behavior);
            const I32 members=formation->Count;
            for(I32 i=0;i<members;++i) {
                float childPosition[3];Int_Triple_Table_Get(type,childPosition,i);
                float childAngle=heading;if(childAngle>360.0f)childAngle=childAngle-360.0f;
                childAngle=childAngle*((3.1415927f*2.0f)/360.0f);
                const float c=Angle_Cos_ABD(childAngle),s=Angle_Sin_ABD(childAngle);
                const float x=childPosition[0]*c-childPosition[1]*s;
                childPosition[1]=childPosition[1]*c+childPosition[0]*s;
                FormationObject* child=i<formation->Count?formation->Members[i]:nullptr;
                childPosition[2]=child->Position[2];childPosition[0]=x+position[0];childPosition[1]=childPosition[1]+position[1];
                Set_Object_Position_Pair(child,reference->Angles);
                Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(child),childPosition,1);
                Copy_Formation_State_ABD(child,position,ship->Angles);
            }
        }
        across=across-spacing[1];
    }
    --maximum;
    const float extent=maximum==0?spacing[0]*0.5f:static_cast<float>(maximum)*0.5f*spacing[0]+static_cast<float>(maximum)*0.0f;
    spacing[1]=extent;spacing[0]=extent;
    if(distribution.Data)game_stl::Game_Delete(distribution.Data,0);
    return true;
}
REIMPL_REPLACE(0x1404fca30,leaf::Set_Capital_Ship_Formation_ABD);
}

#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include <cmath>
namespace {
// Movement order copied from the group's +40 record, same layout as 140423c10.
struct ServiceOrder {float Position[3];U32 ZeroC;std::uint64_t Zero10,Sentinel18;U32 Sentinel20,Kind;void* Target;std::uint64_t Zero30;U32 Intercept;float Value3c,Value40,Value44;U32 Value48,Mask,Zero50,Sentinel54,Frame,Zero5c;Byte Flags[4];Byte Tail[4];};
FIELD(ServiceOrder,Position,0);FIELD(ServiceOrder,ZeroC,0xc);FIELD(ServiceOrder,Zero10,0x10);FIELD(ServiceOrder,Sentinel18,0x18);FIELD(ServiceOrder,Sentinel20,0x20);FIELD(ServiceOrder,Kind,0x24);FIELD(ServiceOrder,Target,0x28);FIELD(ServiceOrder,Zero30,0x30);FIELD(ServiceOrder,Intercept,0x38);FIELD(ServiceOrder,Value3c,0x3c);FIELD(ServiceOrder,Value40,0x40);FIELD(ServiceOrder,Value44,0x44);FIELD(ServiceOrder,Value48,0x48);FIELD(ServiceOrder,Mask,0x4c);FIELD(ServiceOrder,Zero50,0x50);FIELD(ServiceOrder,Sentinel54,0x54);FIELD(ServiceOrder,Frame,0x58);FIELD(ServiceOrder,Zero5c,0x5c);FIELD(ServiceOrder,Flags,0x60);FIELD(ServiceOrder,Tail,0x64);static_assert(sizeof(ServiceOrder)==0x68);
struct ServiceGroup {void** Vtable;Byte Unknown08[0x20];game_stl::Vector<FormationObject*> Objects;ServiceOrder Order;U32 State;};
FIELD(ServiceGroup,Vtable,0);FIELD(ServiceGroup,Objects,0x28);FIELD(ServiceGroup,Order,0x40);FIELD(ServiceGroup,State,0xa8);
struct FormationIdentity {Byte Unknown00[0x288];U32 Id;};FIELD(FormationIdentity,Id,0x288);
struct Bounds {float Center[3],Half[3];};FIELD(Bounds,Center,0);FIELD(Bounds,Half,0xc);
void Append_Pointer_ABD(game_stl::Vector<void*>& vector,void* pointer) {
    if(vector.Last==vector.End)leaf::Insert_Qword_SV(&vector,vector.Last,&pointer);else *vector.Last++=pointer;
}
I32 Locomotion_Kind_ABD(FormationObject* object) {return static_cast<I32>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));}
U32 Locomotor_Group_ABD(void* locomotor) {
    // Signature from 1405d5c5f/62ff/630e: only RCX; RDX addresses the vtable; EAX group.
    return (*static_cast<U32(* const**)(void*)>(locomotor))[0x238/8](locomotor);
}
float Object_Speed_ABD(void* type,void* object) {return collision::Collision_Type_Speed(type,object);}
float Distance_ABD(const float* a,const float* b) {
    const float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];
    return foundation::Square_Root(x*x+y*y+z*z);
}
}
namespace leaf {
U32 Service_State_Composition_Changed_ABD(void* value) {
    auto* self=static_cast<ServiceGroup*>(value);
    game_stl::Vector<FormationObject*> remaining{};
    for(U32 i=0;i<static_cast<std::uint64_t>(self->Objects.Last-self->Objects.First);++i) {
        FormationObject* object=self->Objects.First[i];
        if(!Any_Pointer_Entry_Accepts_Entry(self,reinterpret_cast<std::uint64_t>(object))) {
            if(remaining.Last==remaining.End)Insert_Qword_Vector_TB(&remaining,remaining.Last,reinterpret_cast<const std::uint64_t*>(&object));
            else *remaining.Last++=object;
        }
    }
    game_stl::Vector<void*> ground{},walkers{},air{},space{},immobile{};
    float duration=0.0f;
    U32 result=0;
    while(remaining.First!=remaining.Last) {
        float destination[3];Clamp_Position_To_Mode_PT(&self->Order,destination,*remaining.First);
        FormationObject** closest=remaining.Last;float nearest=0.0f;
        const I32 count=static_cast<I32>(remaining.Last-remaining.First);
        for(I32 i=0;i<count;++i) {
            const float distance=Distance_ABD(destination,remaining.First[i]->Position);
            if(closest==remaining.Last || distance<nearest) {closest=remaining.First+i;nearest=distance;}
        }
        FormationObject* object=*closest;
        if(!object) {result=1;break;}
        const bool disabled=Is_Unit_Ability_Enabled_VU(object,5,1);
        const Byte stop=static_cast<Byte>(!disabled && (self->Order.Kind!=3 || Has_Mask_Bits_SD(&self->Order,2)));
        void* type=GameObject_Get_Effective_Type_OV(object);
        if(!type) {result=1;break;}
        void* locomotor=Query_Behavior_ABD(object,1); // GameObjectClass slot 2, 1405d5b86.
        if(!locomotor) {result=1;break;}
        const float speed=Object_Speed_ABD(type,object);
        const float modeScale=Object_Type_Mode_Scale_OQ(type,object);
        if(speed==0.0f) {result=1;break;}
        float oldPosition[3];std::memcpy(oldPosition,object->Position,sizeof(oldPosition));
        std::memmove(closest,closest+1,static_cast<std::size_t>(remaining.Last-(closest+1))*sizeof(void*));--remaining.Last;
        float goal[3];Clamp_Position_To_Mode_PT(&self->Order,goal,object);
        const I32 kind=Locomotion_Kind_ABD(object);
        void* formation=Create_Indexed_Formation_CC(self);
        if(!formation) {result=1;break;}
        leaf_f::Log_Masked_Formatted(0x10,"Service_State_Composition_Changed, FID: %u, COID: %d\n",static_cast<FormationIdentity*>(formation)->Id,object->Id);
        Add_Formation_Object_ZH(formation,object,stop);
        tiny::Set_Dword_Field<0x228>(formation,Locomotor_Group_ABD(locomotor));
        ServiceOrder order;
        if(self->Order.Kind==1) {
            order=self->Order;std::memcpy(order.Position,goal,12);order.Kind=1;
            if(kind==0)order.Mask=0;
            Set_Unit_Order_UU(formation,&order,0);
        } else if(self->Order.Kind==0) {
            order=self->Order;std::memcpy(order.Position,object->Position,12);order.Kind=1;
            Set_Unit_Order_UU(formation,&order,0);
        } else if(kind==0) {
            order=self->Order;order.Mask=0;
            Set_Unit_Order_UU(formation,&order,0);
        } else Set_Unit_Order_UU(formation,&self->Order,0);
        if(self->Order.Kind==4)continue;
        if(kind!=0) {
            const float travel=Estimate_Travel_Time_QM(self,object,&self->Order);
            if(duration<=travel)duration=Estimate_Travel_Time_QM(self,object,&self->Order);
            if(kind==1)Append_Pointer_ABD(ground,formation);
            else if(kind==0x20)Append_Pointer_ABD(walkers,formation);
            else if(kind==2)Append_Pointer_ABD(air,formation);
            else if(kind==4)Append_Pointer_ABD(space,formation);
            continue;
        }
        Append_Pointer_ABD(immobile,formation);
        if(GameObject_Has_Active_Locomotion_PF(object))continue;
        auto* bounds=static_cast<Bounds*>(GameObject_Get_Bounds_PA(object));
        const Bounds box=*bounds;
        const float distance=Distance_ABD(goal,oldPosition)*0.33f;
        float halfX=box.Half[0]*2.0f;if(halfX<=distance)halfX=distance;
        float halfY=box.Half[1]*2.0f;if(halfY<=distance)halfY=distance;
        float halfZ=box.Half[2]*2.0f;if(halfZ<=1e18f)halfZ=1e18f;
        game_stl::Vector<FormationObject**> removals{};
        for(auto** entry=remaining.First;entry!=remaining.Last;++entry) {
            FormationObject* candidate=*entry;
            if(!candidate)continue;
            void* candidateType=GameObject_Get_Effective_Type_OV(candidate);if(!candidateType)continue;
            void* candidateLocomotor=Query_Behavior_ABD(candidate,1); // GameObjectClass slot 2, 1405d62ec.
            if(!candidateLocomotor || Locomotor_Group_ABD(candidateLocomotor)!=Locomotor_Group_ABD(locomotor))continue;
            auto* other=static_cast<Bounds*>(GameObject_Get_Bounds_PA(candidate));
            if(!(std::fabs(other->Center[0]-box.Center[0])<=halfX+other->Half[0]) || !(std::fabs(other->Center[1]-box.Center[1])<=halfY+other->Half[1]) || !(std::fabs(other->Center[2]-box.Center[2])<=halfZ+other->Half[2]) || Locomotion_Kind_ABD(candidate)!=0)continue;
            const float candidateSpeed=Object_Speed_ABD(candidateType,candidate);
            const float candidateScale=Object_Type_Mode_Scale_OQ(candidateType,candidate);
            if(candidateSpeed==0.0f || !(candidateScale/speed<=0.9f) || !(modeScale/candidateSpeed<=0.9f))continue;
            Add_Formation_Object_ZH(formation,candidate,stop);
            if(removals.Last==removals.End)Insert_Qword_SU(&removals,removals.First,&entry);
            else if(removals.First==removals.Last)*removals.Last++=entry;
            else {
                *removals.Last=removals.Last[-1];++removals.Last;
                std::memmove(removals.First+1,removals.First,static_cast<std::size_t>(removals.Last-removals.First-2)*sizeof(void*));
                *removals.First=entry;
            }
        }
        for(I32 i=0;i<static_cast<I32>(removals.Last-removals.First);++i) {
            auto** at=removals.First[i];std::memmove(at,at+1,static_cast<std::size_t>(remaining.Last-(at+1))*sizeof(void*));--remaining.Last;
        }
        if(removals.First)game_stl::Free_Storage(&removals);
    }
    if(!result) {
        if(!Has_Mask_Bits_SD(&self->Order,2) && (self->Order.Zero5c & 0xff00u)==0) {
            const auto count=immobile.Last-immobile.First;
            for(std::uint64_t i=0;i<static_cast<std::uint64_t>(count);++i) {
                ServiceOrder order;
                std::memset(&order,0,sizeof(order));
                order.Sentinel18=0x5d5e0b6b5d5e0b6bULL;order.Sentinel20=0x5d5e0b6b;order.Kind=3;order.Value48=6;order.Mask=0x3f;order.Sentinel54=self->Order.Sentinel54;
                order.Flags[0]=1;order.Flags[3]=1;
                // Signature from 1405d6633: RCX self, RDX formation, R8 order. XMM1 was stored (rule 14).
                if(reinterpret_cast<bool(*)(void*,void*,void*)>(self->Vtable[7])(self,immobile.First[i],&order))Queue_Formation_Command_ZJ(immobile.First[i],&order);
            }
        }
        Issue_Group_Movement_ABA(self,&ground,&self->Order,duration);
        Issue_Group_Movement_ABA(self,&air,&self->Order,duration);
        Issue_Group_Movement_ABA(self,&space,&self->Order,duration);
        Issue_Group_Movement_ABA(self,&walkers,&self->Order,duration);
        self->State=0;
    }
    if(immobile.First)game_stl::Free_Storage(&immobile);
    if(space.First)game_stl::Free_Storage(&space);
    if(air.First)game_stl::Free_Storage(&air);
    if(walkers.First)game_stl::Free_Storage(&walkers);
    if(ground.First)game_stl::Free_Storage(&ground);
    if(remaining.First)game_stl::Free_Storage(&remaining);
    return result;
}
REIMPL_REPLACE(0x1405d58f0,leaf::Service_State_Composition_Changed_ABD);
}

namespace {
// Galactic invasion queue records, reconstructed from 1402b76a0.
struct InvasionIds {void* Vtable;U32* Data;I32 Count;U32 Capacity;};
FIELD(InvasionIds,Vtable,0);FIELD(InvasionIds,Data,8);FIELD(InvasionIds,Count,0x10);FIELD(InvasionIds,Capacity,0x14);
struct InvasionRecord {U32 PlanetId,From,To;Byte UnknownC[4];InvasionIds Ids;Byte Unknown28[0x28];Byte ExplicitForce;Byte Tail[7];};
FIELD(InvasionRecord,PlanetId,0);FIELD(InvasionRecord,From,4);FIELD(InvasionRecord,To,8);FIELD(InvasionRecord,Ids,0x10);FIELD(InvasionRecord,ExplicitForce,0x50);static_assert(sizeof(InvasionRecord)==0x58);
struct InvasionRegistry {Byte Unknown0[0x28];std::uint64_t TimerBase;std::uint64_t TimerPair[2];Byte Unknown40[0x448];InvasionRecord* Pending;I32 Count;U32 Capacity;Byte Unknown498[0x180];I32 State;Byte Unknown61c[0x18];Byte Fast,Overrun;Byte Unknown636[2];I32 OverrunOwner;};
FIELD(InvasionRegistry,TimerBase,0x28);FIELD(InvasionRegistry,TimerPair,0x30);FIELD(InvasionRegistry,Pending,0x488);FIELD(InvasionRegistry,Count,0x490);FIELD(InvasionRegistry,Capacity,0x494);FIELD(InvasionRegistry,State,0x618);FIELD(InvasionRegistry,Fast,0x634);FIELD(InvasionRegistry,Overrun,0x635);FIELD(InvasionRegistry,OverrunOwner,0x638);
struct InvasionType {Byte Unknown0[0x13];Byte Hero;Byte Unknown14[0xe4];game_stl::String Name;Byte Unknown118[0x28];game_stl::WString LocalizedName;};
FIELD(InvasionType,Hero,0x13);FIELD(InvasionType,Name,0xf8);FIELD(InvasionType,LocalizedName,0x140);
struct InvasionObjects {void* Vtable;void** Data;I32 Count;U32 Capacity;};
FIELD(InvasionObjects,Vtable,0);FIELD(InvasionObjects,Data,8);FIELD(InvasionObjects,Count,0x10);FIELD(InvasionObjects,Capacity,0x14);
struct InvasionPlanetData {Byte Unknown0[0xe0];void** Objects;I32 Count;};
FIELD(InvasionPlanetData,Objects,0xe0);FIELD(InvasionPlanetData,Count,0xe8);
struct InvasionObject {void** Vtable;Byte Unknown8[0x30];Byte Signal[0x18];U32 Id;Byte Unknown54[4];I32 Player;Byte Unknown5c[0x5c];InvasionPlanetData* PlanetData;Byte Unknownc0[0x1d8];InvasionType* Type;Byte Unknown2a0[0x10];InvasionObject* Parent;Byte Unknown2b8[0x7e];Byte ParentActive,ContainedActive;Byte Unknown338[0x68];U32 Flags;};
FIELD(InvasionObject,Vtable,0);FIELD(InvasionObject,Signal,0x38);FIELD(InvasionObject,Id,0x50);FIELD(InvasionObject,Player,0x58);FIELD(InvasionObject,PlanetData,0xb8);FIELD(InvasionObject,Type,0x298);FIELD(InvasionObject,Parent,0x2b0);FIELD(InvasionObject,ParentActive,0x336);FIELD(InvasionObject,ContainedActive,0x337);FIELD(InvasionObject,Flags,0x3a0);
struct InvasionPlayer {Byte Unknown0[0x4c];I32 Id,Color;Byte Unknown54[0xe];Byte Human;Byte Unknown63[5];void* Faction;Byte Unknown70[0x110];Byte Ready;};
FIELD(InvasionPlayer,Id,0x4c);FIELD(InvasionPlayer,Color,0x50);FIELD(InvasionPlayer,Human,0x62);FIELD(InvasionPlayer,Faction,0x68);FIELD(InvasionPlayer,Ready,0x180);
struct InvasionFaction {Byte Unknown0[0x68];game_stl::WString Name;};FIELD(InvasionFaction,Name,0x68);
struct InvasionBehavior {void** Vtable;Byte Unknown8[0x20];void* Owner;};FIELD(InvasionBehavior,Vtable,0);FIELD(InvasionBehavior,Owner,0x28);
struct InvasionSignal {void* Vtable;Byte Won;Byte Unknown9[0xf];};FIELD(InvasionSignal,Vtable,0);FIELD(InvasionSignal,Won,8);
struct InvasionVisibility {void* Vtable;U32 Mask;U32 Padding;void* Player;};FIELD(InvasionVisibility,Vtable,0);FIELD(InvasionVisibility,Mask,8);FIELD(InvasionVisibility,Player,0x10);
struct InvasionLoss {InvasionType* Type;I32 Owner;U32 Padding;};FIELD(InvasionLoss,Type,0);FIELD(InvasionLoss,Owner,8);static_assert(sizeof(InvasionLoss)==0x10);
struct InvasionLosses {void* Vtable;InvasionLoss* First;InvasionLoss* Last;};FIELD(InvasionLosses,First,8);FIELD(InvasionLosses,Last,0x10);
// Signature from call site 1402b7a18/37, 1402b7b16/7f/a1,
// 1402b80eb, 1402b8558, 1402b887e, 1402b8914/3b, 1402b8a11/88,
// 1402b8b6b: GameObject slot 2 receives RCX object and EDX selector;
// RAX is the returned behavior pointer. 1402b7a2a/48 and 1402b80fc
// retain via slot 0 with RCX only; 1402b7a8c/95 and 1402b8114/8186
// release via slot 1 with RCX only. No additional argument is defined.
// Signature from call site 1402b84e8 (slot 2), 1402b8641/8797 (slot 7):
// RCX solver only, no return used. 1402b84f8/85c7/8611 (slot 3):
// RCX solver, RDX object, no return used. 1402b8630 (slot 4):
// RCX solver, EDX owner, signed EAX result. 1402b870a (slot 5):
// RCX solver, EDX owner, no return used. 1402b871f (slot 6):
// RCX solver, DL fast flag, EAX status. 1402b876f/8c96/8cd4 (slot 10)
// and 1402b86c1/87ac (slot 21): RCX solver, signed EAX result.
// 1402b8d24/91e6 (slot 29): RCX solver, EAX selector;
// 1402b8d2f/91f1 (slot 30): RCX solver, EDX selector, RAX summary.
// All invasion virtual signatures below are from their call sites in 1402b76a0:
// GameObject slot 2: RCX object, EDX selector, RAX behavior. Behavior slots
// 0/1 retain/release take RCX only; autoresolver slots use the explicit args.
template<class R,class... A> R Invasion_Virtual_ABD(void* object,U32 slot,A... args) {
    return reinterpret_cast<R(*)(void*,A...)>((*static_cast<void***>(object))[slot])(object,args...);
}
InvasionBehavior* Invasion_Behavior_ABD(void* object,U32 selector) {return Invasion_Virtual_ABD<InvasionBehavior*>(object,2,selector);}
InvasionObject* Invasion_Find_ABD(void* registry,U32 id) {return static_cast<InvasionObject*>(::collision::Find_Object_By_Id(registry,id));}
InvasionObjects* Invasion_List_ABD(InvasionObject* object,bool fleets) {
    if(fleets)return static_cast<InvasionObjects*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));
    return static_cast<InvasionObjects*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
}
void Invasion_Notify_ABD(std::uintptr_t callback) {
    engine::ui::Notify_Space_Battle_Callback(callback);
}
bool Invasion_Multiplayer_ABD() {return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());}
void Invasion_Erase_ABD(InvasionRegistry* self) {
    if(self->Count>0) {
        I32 count=self->Count-1;
        if(count) {
            if(self->Capacity&0x80000000u)std::memmove(self->Pending,self->Pending+1,static_cast<std::size_t>(count)*sizeof(InvasionRecord));
            else for(I32 i=0;i<count;++i)reimpl::original<void(*)(void*,void*)>(0x14029b350)(self->Pending+i,self->Pending+i+1);
        }
        --self->Count;
    }
}
void Invasion_Result_ABD(InvasionObject* planet,Byte won) {
    engine::signals::Invasion_Result signal;engine::signals::Install_Invasion_Result(&signal);signal.Won=won;
    void* dispatcher=statics::Signal_Generator();
    leaf::Dispatch_Optional_Signal_UB(dispatcher,planet?planet->Signal:nullptr,15,reinterpret_cast<std::uintptr_t>(&signal));
    engine::production::Install_Signal_Data_Table(&signal);
}
void Invasion_Production_ABD(InvasionObject* planet,U32 from) {
    if(auto* production=Invasion_Behavior_ABD(planet,3)) {
        leaf::Update_Production_Owner_VX(production,planet,0,nullptr);
        leaf::Process_Owner_Pending_RW(production,planet);
        leaf::Remove_Contained_From_Object_AAS(production,planet);
        reimpl::original<void(*)(void*,U32)>(0x1404b7d90)(planet->PlanetData,from);
    }
}
void Invasion_Attach_ABD(InvasionBehavior* unit,InvasionBehavior* fleet,InvasionObject* object,InvasionObject* planet) {
    const bool attached=leaf::Attach_Unowned_Object_WI(unit,unit->Owner,planet);
    if(!attached && fleet)leaf::Attach_Team_Member_WE(fleet,fleet->Owner,object);
}
void Invasion_Remove_ABD(InvasionBehavior* fleet,InvasionObject* object) {leaf::Remove_Fleet_Contained_Object_AAF(fleet,fleet->Owner,object);}
void* Invasion_Fleet_Planet_ABD(InvasionBehavior* fleet) {return reimpl::original<void*(*)(void*,void*)>(0x140432c50)(fleet,fleet->Owner);}
void Invasion_Launch_ABD(InvasionObject* planet,U32 owner) {
    auto callback=*engine::ui::Game_Callback_Field<void(*)(U32,U32,void*,U32,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x140b15648);
    // Signature from call sites 1402b7d97 and 1402b8409: ECX context,
    // EDX=1, R8 planet, R9D owner, three zero stack qwords.
    if(callback)callback(*engine::modes::Manager_Field<U32,0x18>(),1,planet,owner,0,0,0);
    else leaf::Load_Tactical_Map_AAX(engine::modes::Manager_Field<void,0x0>(),1,planet,owner,nullptr,1);
}
void Invasion_Free_Objects_ABD(InvasionObjects& objects) {
    if(objects.Data) {
        if(objects.Capacity&0x80000000u) {
            void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<I32(*)(void*,U32,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,objects.Data);
        } else game_stl::Game_Delete(objects.Data,0);
    }
}
void Invasion_Append_Heap_ABD(InvasionObjects& objects,void* value) {
    I32 capacity=static_cast<I32>(objects.Capacity<<1)>>1;
    if(capacity<=objects.Count) {
        I32 growth=capacity/10;if(growth<10)growth=10;
        const I32 next=capacity+growth;
        void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        if(objects.Data)objects.Data=static_cast<void**>((*reimpl::at<void*(*)(void*,U32,void*,std::size_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,objects.Data,static_cast<std::size_t>(next)*8));
        else objects.Data=static_cast<void**>((*reimpl::at<void*(*)(void*,U32,std::size_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,static_cast<std::size_t>(next)*8));
        objects.Capacity=static_cast<U32>(next)|0x80000000u;
    }
    objects.Data[objects.Count++]=value;
}
void Invasion_Invalid_Force_ABD(InvasionRegistry* self,InvasionRecord* record,InvasionObject* planet) {
    self->State=-1;
    if(*engine::modes::Manager_Field<I32,0x2c>()>0)leaf::Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(),1);
    Invasion_Notify_ABD(0x140b15620);
    if(record->Ids.Count<1)return;
    InvasionObjects valid{nullptr,nullptr,0,0x80000000u};
    for(I32 i=0;i<record->Ids.Count;++i) {
        auto* object=Invasion_Find_ABD(self,record->Ids.Data[i]);
        if(object && !(object->Flags&0x40))Invasion_Append_Heap_ABD(valid,object);
    }
    if(valid.Count>0) {
        if(record->From!=record->To) {
            auto* data=planet->PlanetData;
            for(I32 i=0;i<data->Count;++i) {
                auto* object=static_cast<InvasionObject*>(data->Objects[i]);
                if(!object || (object->Flags&0x40) || object->Player==-1)continue;
                if(!static_cast<Byte>(leaf::Get_Object_Gate(object)) && !static_cast<Byte>(leaf::Is_Noncombat_Hero_VT(object)))continue;
                void* fleetObject=leaf::Create_Galactic_Fleet_ZY(self,object->Player);
                auto* fleet=fleetObject?Invasion_Behavior_ABD(fleetObject,4):nullptr;
                if(fleet)Invasion_Virtual_ABD<void>(fleet,0);
                auto* unit=Invasion_Behavior_ABD(object,5);if(unit)Invasion_Virtual_ABD<void>(unit,0);
                leaf::Detach_Unit_Effect_WL(unit,unit->Owner,planet);
                leaf::Attach_Team_Member_WE(fleet,fleet->Owner,object);
                leaf::Attach_Fleet_To_Planet_XL(fleet,fleet->Owner,planet,-2,0);
                Invasion_Virtual_ABD<void>(unit,1);Invasion_Virtual_ABD<void>(fleet,1);
            }
            auto* objects=Invasion_List_ABD(planet,false);
            for(I32 i=objects->Count-1;i>=0;--i) {
                auto* object=static_cast<InvasionObject*>(objects->Data[i]);
                if(object && object->Player!=static_cast<I32>(record->To))leaf::Destroy_Object_ZI(object,1);
            }
            Invasion_Production_ABD(planet,record->From);
        }
        for(I32 i=0;i<valid.Count;++i) {
            auto* object=static_cast<InvasionObject*>(valid.Data[i]);
            if(auto* unit=Invasion_Behavior_ABD(object,5)) {
                auto* fleet=object->Parent?Invasion_Behavior_ABD(object->Parent,4):nullptr;
                if(fleet)Invasion_Remove_ABD(fleet,object);
                Invasion_Attach_ABD(unit,fleet,object,planet);
            }
        }
    }
    leaf::Record_Command_Bar_Object_LX(engine::ui::Command_Bar_At<void,0x140b27f60>(),planet);
    if(record->Ids.Count>0) {
        if(record->Ids.Count>1)std::memmove(record->Ids.Data,record->Ids.Data+1,static_cast<std::size_t>(record->Ids.Count-1)*4);
        --record->Ids.Count;
    }
    Invasion_Erase_ABD(self);Invasion_Result_ABD(planet,1);Invasion_Free_Objects_ABD(valid);
}
}
namespace {
bool Invasion_Overrun_Blocked_ABD(InvasionRegistry* self,InvasionObject* planet,InvasionRecord* record) {
    bool blocked=false;
    auto* surface=Invasion_List_ABD(planet,false);
    for(I32 i=0;i<surface->Count;++i) {
        auto* object=static_cast<InvasionObject*>(surface->Data[i]);
        if(object->Player==self->OverrunOwner && leaf::Find_Selectable_In_Hierarchy_VM(object,nullptr)) {blocked=true;break;}
    }
    if(self->OverrunOwner==static_cast<I32>(record->From)) {
        auto* fleets=Invasion_List_ABD(planet,true);
        for(I32 i=0;!blocked && i<fleets->Count;++i) {
            auto* object=static_cast<InvasionObject*>(fleets->Data[i]);
            if(object->Player!=self->OverrunOwner)continue;
            InvasionObjects contained{reimpl::at<void>(0x140800488),nullptr,0,0};
            leaf::Append_Contained_Objects_CF(object,&contained,0);
            for(I32 j=0;j<contained.Count;++j) {
                auto* type=static_cast<InvasionType*>(leaf::GameObject_Get_Effective_Type_OV(contained.Data[j]));
                if(!type->Hero)continue;
                auto* hero=contained.Data[j]?Invasion_Behavior_ABD(contained.Data[j],0x13):nullptr;
                if(hero)Invasion_Virtual_ABD<void>(hero,0);
                // Signature from 1402b8104: RCX hero; AL predicate, slot 39.
                if(Invasion_Virtual_ABD<bool>(hero,39)) {
                    blocked=true;
                    auto* present=static_cast<InvasionType*>(leaf::GameObject_Get_Effective_Type_OV(contained.Data[j]));
                    leaf::Debug_Printf_RZ("Planet %s - Overrun autoresolve not possible because %s is present.",planet->Type->Name.c_str(),present->Name.c_str());
                    Invasion_Virtual_ABD<void>(hero,1);break;
                }
                Invasion_Virtual_ABD<void>(hero,1);
            }
            contained.Vtable=reimpl::at<void>(0x140800488);Invasion_Free_Objects_ABD(contained);
        }
    }
    return blocked;
}
void Invasion_Pause_ABD() {reimpl::original<void(*)(void*)>(0x14028bb80)(engine::modes::Manager_Field<void,0x0>());}
void Invasion_Prepare_ABD(InvasionRegistry* self) {leaf::Prepare_Persistent_Battle_Units_AAL(self,0,nullptr);}
void Invasion_Fast_ABD(InvasionRegistry* self) {
    self->State=6;self->Fast=1;
    leaf::Store_Pair_With_Global_Base(self->TimerPair,0);
}
bool Invasion_Initialize_ABD(InvasionRegistry* self,InvasionRecord* record,InvasionObject* planet) {
    void* from=Player_At_ABD(static_cast<I32>(record->From));
    if( ::players::Control_Source_Present<bool, void*>(from)) {
        InvasionVisibility signal;engine::signals::Install_Visibility_Data(&signal);signal.Mask=0x180;signal.Player=from;
        void* dispatcher=statics::Signal_Generator();
        leaf::Dispatch_Optional_Signal_UB(dispatcher,planet->Signal,14,reinterpret_cast<std::uintptr_t>(&signal));
    }
    bool force=false,explicitAuto=false,preventOverrun=false;
    bool normal=true;
    if(Invasion_Multiplayer_ABD()) {
        auto* to=static_cast<InvasionPlayer*>(Player_At_ABD(static_cast<I32>(self->Pending->To)));
        auto* attacker=static_cast<InvasionPlayer*>(Player_At_ABD(static_cast<I32>(self->Pending->From)));
        if(attacker && to && (!attacker->Human || !to->Human)) {force=true;normal=false;}
    }
    if(normal) {
        bool planetAuto=reimpl::original<bool(*)(void*,void*)>(0x1404472a0)(engine::tutorial::Field<void>(0x0),planet);
        if(planetAuto || ((*engine::modes::Manager_Field<Byte,0xdc>()&0x20) && *engine::modes::Manager_Field<I32,0xc8>()==1)) {explicitAuto=true;preventOverrun=true;}
        if(*engine::modes::Manager_Field<Byte,0xdc>()&0x20)force=*engine::modes::Manager_Field<I32,0xc8>()==0;
    }
    self->Fast=0;
    if(!Invasion_Multiplayer_ABD()) {
        I32 current=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
        bool participant=current==static_cast<I32>(self->Pending->To);
        if(!participant)participant=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>())==static_cast<I32>(self->Pending->From);
        self->Overrun=0;
        const float ratio=*engine::config::Game_Constants_Field<float,0x1588>();
        if(ratio!=0.0f) {
            const float defense=leaf::Sum_Owner_Fleet_Values_VR(self,reinterpret_cast<const I32*>(self->Pending),1,0);
            const float attack=leaf::Sum_Owner_Fleet_Values_VR(self,reinterpret_cast<const I32*>(self->Pending),0,0);
            float smaller=attack<defense?attack:defense; // MINSS returns its source for unordered inputs.
            float larger=attack>defense?attack:defense;
            if(smaller*ratio<larger && !preventOverrun) {
                self->OverrunOwner=static_cast<I32>(!(defense>attack)?self->Pending->To:self->Pending->From);
                if(Invasion_Overrun_Blocked_ABD(self,planet,record)) {self->OverrunOwner=-1;self->Overrun=0;}
                else self->Overrun=1;
            }
        }
        if(!participant || self->Overrun || *player_profile::Field<Byte>(&PlayerProfileClass::AutoResolve))Invasion_Fast_ABD(self);
    } else {
        if(*engine::modes::Manager_Field<I32,0xc8>()==0)self->Fast=1;
        if(force || self->Fast)Invasion_Fast_ABD(self);
    }
    if(!self->Fast) {
        if(force) {
            auto predicate=*engine::ui::Game_Callback_Field<bool(*)()>(0x140b15618);
            if(predicate && !predicate()) {
                if(auto callback=*engine::ui::Game_Callback_Field<void(*)(U32)>(0x140b15628))callback(record->From);
                leaf::Set_Registry_Value_And_Scaled(&self->TimerBase,*engine::config::Game_Constants_Field<float,0x11c>());
            }
        } else if(explicitAuto || !(*engine::modes::Manager_Field<Byte,0xdc>()&0x20) || *engine::modes::Manager_Field<I32,0xc8>()==2) {
            Invasion_Prepare_ABD(self);
            if((!(*engine::modes::Manager_Field<Byte,0xdc>()&0x20) || *engine::modes::Manager_Field<I32,0xc8>()!=0) && *engine::config::Game_Constants_Field<Byte,0x118a1>() && self->Count>0) {
                if(Invasion_Multiplayer_ABD()) {
                    auto* to=static_cast<InvasionPlayer*>(Player_At_ABD(static_cast<I32>(self->Pending->To)));
                    auto* attacker=static_cast<InvasionPlayer*>(Player_At_ABD(static_cast<I32>(self->Pending->From)));
                    if(!to || !attacker || !to->Human || !to->Ready || !attacker->Human || !attacker->Ready) {Invasion_Launch_ABD(planet,record->To);return true;}
                }
                self->State=0;Invasion_Pause_ABD();
                leaf::Begin_Pending_Battle_AAM(engine::modes::Manager_Field<void,0x0>(),0x3fffff,0);
                leaf::GameMode_Initialize_Vote(engine::modes::Manager_Field<void,0x0>(),"PENDING_TACTICAL_BATTLE_VOTE");
                return true;
            }
        } else {
            auto predicate=*engine::ui::Game_Callback_Field<bool(*)()>(0x140b15640);
            if(predicate && !predicate()) {
                if(auto callback=*engine::ui::Game_Callback_Field<void(*)(U32)>(0x140b15638)) {
                    callback(1);Invasion_Prepare_ABD(self);
                    if(*engine::modes::Manager_Field<I32,0x2c>()<1)Invasion_Pause_ABD();
                }
            }
        }
    }
    return false;
}
void* Invasion_Solver_ABD() {return *engine::simulation::Auto_Resolve_Field<void*,0x0>();}
// Native owner for the land autoresolve round counter (original b15688).
U32& Invasion_Round_Count_ABD() {static U32 count=0;return count;}
void Invasion_Begin_ABD(InvasionRegistry* self,InvasionRecord* record,InvasionObject* planet) {
    if(*engine::modes::Manager_Field<I32,0x2c>()<1)Invasion_Pause_ABD();
    self->State=7;Invasion_Round_Count_ABD()=0;
    // Autoresolver slot 2/3, 1402b84e8/1402b84f8: RCX solver, RDX object.
    Invasion_Virtual_ABD<void>(Invasion_Solver_ABD(),2);
    Invasion_Virtual_ABD<void>(Invasion_Solver_ABD(),3,static_cast<void*>(planet));
    bool queued=record->ExplicitForce!=0;
    if(!queued && self->Count!=0) {
        auto* first=self->Pending;
        auto* target=Invasion_Find_ABD(self,first->PlanetId);
        if(first->Ids.Count!=0) {
            auto* unit=Invasion_Find_ABD(self,first->Ids.Data[0]);
            if(unit && unit->Parent && unit->Parent->ParentActive!=0xff) {
                auto* fleet=Invasion_Behavior_ABD(unit->Parent,4);
                if(static_cast<Byte>(leaf::Selection_Matches_Masks_OW(fleet,fleet->Owner)) && Invasion_Fleet_Planet_ABD(fleet)==target)queued=true;
            }
        }
    }
    if(queued) {
        for(I32 i=0;i<record->Ids.Count;++i) {
            if(auto* unit=Invasion_Find_ABD(self,record->Ids.Data[i]))Invasion_Virtual_ABD<void>(Invasion_Solver_ABD(),3,static_cast<void*>(unit));
        }
    } else {
        auto* fleets=Invasion_List_ABD(planet,true);
        if(fleets)for(I32 i=0;i<fleets->Count;++i) {
            auto* object=static_cast<InvasionObject*>(fleets->Data[i]);
            if(object && (object->Player==static_cast<I32>(record->From) || object->Player==static_cast<I32>(record->To)))Invasion_Virtual_ABD<void>(Invasion_Solver_ABD(),3,static_cast<void*>(object));
        }
    }
    if(Invasion_Virtual_ABD<I32>(Invasion_Solver_ABD(),4,record->From)<0) {
        Invasion_Virtual_ABD<void>(Invasion_Solver_ABD(),7);Invasion_Notify_ABD(0x140b15620);self->State=-1;
        void* player=Player_At_ABD(static_cast<I32>(record->From));
        if( ::players::Control_Source_Present<bool, void*>(player))leaf::Notify_Owner_Visibility_VR(planet,player);
    }
}
}
namespace {
void Invasion_Conquer_ABD(InvasionRegistry* self,InvasionRecord* record,InvasionObject* planet) {
    const I32 owner=static_cast<I32>(record->From);
    auto* surface=Invasion_List_ABD(planet,false);
    for(I32 i=surface->Count-1;i>=0;--i) {
        auto* object=static_cast<InvasionObject*>(surface->Data[i]);
        if(object && object->Player!=owner)leaf::Take_Damage_ZT(object,1,1e18f,nullptr,nullptr,nullptr,nullptr,0,0,0,-1,nullptr,0,nullptr);
    }
    Invasion_Production_ABD(planet,record->From);
    bool moved=false,terminated=false;
    for(I32 i=0;i<record->Ids.Count;++i) {
        auto* object=Invasion_Find_ABD(self,record->Ids.Data[i]);
        if(!object || (object->Flags&0x40))continue;
        auto* unit=Invasion_Behavior_ABD(object,5);
        auto* parent=object->Parent;
        InvasionBehavior* fleet=nullptr;
        if(parent && parent->ParentActive!=0xff) {fleet=Invasion_Behavior_ABD(parent,4);Invasion_Remove_ABD(fleet,object);}
        const bool attached=leaf::Attach_Unowned_Object_WI(unit,unit->Owner,planet);
        if(!fleet) {terminated=true;break;}
        if(!attached)leaf::Attach_Team_Member_WE(fleet,fleet->Owner,object);
        moved=true;
        if(Invasion_Fleet_Planet_ABD(fleet)!=planet) {terminated=true;break;}
    }
    if(!terminated && !moved) {
        auto* fleets=Invasion_List_ABD(planet,true);
        if(fleets)for(I32 i=0;i<fleets->Count && !moved;++i) {
            auto* object=static_cast<InvasionObject*>(fleets->Data[i]);
            if(!object || object->Player!=owner)continue;
            auto* fleet=Invasion_Behavior_ABD(object,4);if(!fleet)continue;
            if(!static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleet->Owner)))continue;
            U32 index=0;
            do {
                auto* unitObject=reimpl::original<InvasionObject*(*)(void*,void*,U32)>(0x140432710)(fleet,fleet->Owner,index);
                if(unitObject && unitObject->ContainedActive!=0xff && !(unitObject->Flags&0x40)) {
                    auto* unit=Invasion_Behavior_ABD(unitObject,5);
                    Invasion_Remove_ABD(fleet,unitObject);Invasion_Attach_ABD(unit,fleet,unitObject,planet);moved=true;break;
                }
                ++index;
            } while(index<static_cast<std::uint32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(fleet,fleet->Owner)));
        }
    }
    Invasion_Result_ABD(planet,1);
}
void Invasion_Defeat_ABD(InvasionRegistry* self,InvasionRecord* record,InvasionObject* planet) {
    for(I32 i=0;i<record->Ids.Count;++i) {
        auto* object=Invasion_Find_ABD(self,record->Ids.Data[i]);
        if(!object || (object->Flags&0x40) || !object->Parent || object->Parent->ParentActive==0xff)continue;
        auto* fleet=Invasion_Behavior_ABD(object->Parent,4);
        if(fleet && Invasion_Fleet_Planet_ABD(fleet)==planet) {
            leaf::Evacuate_Owner_Fleets_AAM(self,planet,static_cast<I32>(record->From));break;
        }
    }
    Invasion_Result_ABD(planet,0);
}
void Invasion_Replace_ABD(game_stl::WString* text,const void* value,U32 index) {
    // 140201290 reads R8D: the older leaf_uq declaration omits this marker index.
    reimpl::original<U32(*)(void*,const void*,U32)>(0x140201290)(text,value,index);
}
game_stl::WString* Invasion_Text_ABD(const char* key) {
    return static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),key));
}
void Invasion_Message_ABD(game_stl::WString* text) {
    float color[4];
    const float* result=engine::graphics::Color_Constructor<const float*(*)(void*,U32,U32,U32,U32)>(color,255,24,39,255);
    leaf::Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),text,result,0,nullptr);

}
void Invasion_Summary_ABD(InvasionRegistry* self,InvasionObject* planet) {
    I32 winnerId=Invasion_Virtual_ABD<I32>(Invasion_Solver_ABD(),10);
    auto* winner=static_cast<InvasionPlayer*>(Player_At_ABD(winnerId));
    struct StoryGame {Byte Unknown0[0xa0];Byte Story[8];};FIELD(StoryGame,Story,0xa0);
    auto* game=*engine::modes::Manager_Field<StoryGame*,0x38>();
    leaf::Story_Won_Land_Battle(game->Story,planet,winner);
    InvasionRecord* record=self->Pending;
    winnerId=Invasion_Virtual_ABD<I32>(Invasion_Solver_ABD(),10);
    U32 loserId=winnerId==static_cast<I32>(record->To)?self->Pending->From:self->Pending->To;
    auto* loser=static_cast<InvasionPlayer*>(Player_At_ABD(static_cast<I32>(loserId)));
    leaf::Story_Lost_Land_Battle((*engine::modes::Manager_Field<StoryGame*,0x38>())->Story,planet,loser);
    void* solver=Invasion_Solver_ABD();
    // Slots 29/30, 1402b8d24/1402b8d2f: RCX solver; EDX selector; RAX summary.
    U32 selector=Invasion_Virtual_ABD<U32>(solver,29);
    auto* losses=Invasion_Virtual_ABD<InvasionLosses*>(solver,30,selector);
    auto* current=static_cast<InvasionPlayer*>(leaf::Current_Pointer(::players::Primary_Field<void>()));
    record=self->Pending;
    bool participant=false;
    I32 perspective=current->Id,opponent=static_cast<I32>(record->To);
    if(perspective==opponent) {participant=true;opponent=static_cast<I32>(record->From);}
    else if(perspective==static_cast<I32>(record->From))participant=true;
    else {perspective=winner->Id;opponent=loser->Id;}
    const I32 losingOwner=loser->Id;
    Invasion_Erase_ABD(self);
    U32 ownLoss=0,otherLoss=0;
    for(std::size_t i=0;i<static_cast<std::size_t>(losses->Last-losses->First);++i) {
        const auto& loss=losses->First[i];
        U32 nextOwn=ownLoss+(loss.Owner==perspective?1u:0u);
        U32 nextOther=otherLoss+(loss.Owner==opponent?1u:0u);
        if(loss.Type && loss.Type->Hero) {
            auto message=Copy_Wide_ABD(*Invasion_Text_ABD("TEXT_AR_HERO_LOSS"));
            Invasion_Replace_ABD(&message,&losses->First[i].Type->LocalizedName,0);
            Invasion_Replace_ABD(&message,&planet->Type->LocalizedName,1);
            Invasion_Message_ABD(&message);game_stl::Tidy(&message);
        }
        ownLoss=nextOwn;otherLoss=nextOther;
    }
    const char* key;
    if(losingOwner==perspective) {
        if(static_cast<I32>(ownLoss)>static_cast<I32>(otherLoss*3))key="TEXT_AR_LAND_LOSS_MAJOR";
        else key=(static_cast<I32>(ownLoss)>static_cast<I32>(otherLoss)?"TEXT_AR_LAND_LOSS_REGULAR":"TEXT_AR_LAND_LOSS_MINOR");
    } else {
        if(static_cast<I32>(otherLoss)>static_cast<I32>(ownLoss*3))key="TEXT_AR_LAND_WIN_MAJOR";
        else key=(static_cast<I32>(otherLoss)>static_cast<I32>(ownLoss)?"TEXT_AR_LAND_WIN_REGULAR":"TEXT_AR_LAND_WIN_MINOR");
    }
    char keyBuffer[280];leaf::Format_Narrow_Unbounded_Flagged_IY(keyBuffer,key);
    const bool visible=participant || leaf::Can_Produce_Space_Fallback_QL(planet,-1);
    auto* player=static_cast<InvasionPlayer*>(Player_At_ABD(perspective));
    auto* localized=Invasion_Text_ABD(keyBuffer);
    game_stl::WString message;message.Buffer[0]=0;message.Size=0;message.Capacity=7;
    leaf::Assign_Wide_Text_TC(&message,localized->c_str(),std::wcslen(localized->c_str()));
    game_stl::WString count;count.Buffer[0]=0;count.Size=0;count.Capacity=7;
    leaf::Format_Wide_String_TZ(&count,L"%d",ownLoss);
    Invasion_Replace_ABD(&message,&static_cast<InvasionFaction*>(player->Faction)->Name,0);
    Invasion_Replace_ABD(&message,&planet->Type->LocalizedName,1);
    Invasion_Replace_ABD(&message,&count,2);
    if(visible) {
        Invasion_Message_ABD(&message);
        if(participant) {
            if(Invasion_Multiplayer_ABD())(*engine::ui::Game_Callback_Field<void(*)(void*)>(0x140b15660))(&message);
            if(!self->Overrun && !Invasion_Multiplayer_ABD()) {
                selector=Invasion_Virtual_ABD<U32>(solver,29);
                void* result=Invasion_Virtual_ABD<void*>(solver,30,selector);
                (*engine::ui::Game_Callback_Field<void(*)(void*)>(0x140b15658))(result);
            }
        }
    }
    game_stl::Tidy(&count);game_stl::Tidy(&message);
}
}
namespace leaf {
void Service_Pending_Invasion_ABD(void* value) {
    auto* self=static_cast<InvasionRegistry*>(value);
    InvasionRecord* record=self->Pending;
    if(record->Ids.Count==0)return;
    auto* planet=Invasion_Find_ABD(self,record->PlanetId);
    if(!leaf::Has_Active_Force_After_Owner_Change_OO(self,record)) {Invasion_Invalid_Force_ABD(self,record,planet);return;}
    if(self->State==0)return;
    if(self->State==3) {Invasion_Launch_ABD(planet,record->To);return;}
    if(!planet)return;
    if(self->State==-1 && Invasion_Initialize_ABD(self,record,planet))return;
    if(self->State==5)return;
    if(self->State==6)Invasion_Begin_ABD(self,record,planet);
    if(self->State!=7 || !reimpl::original<bool(*)(void*)>(0x1404ad350)(&self->TimerBase))return;
    const I32 retreatOwner=Invasion_Virtual_ABD<I32>(Invasion_Solver_ABD(),21);
    float interval=*engine::config::Game_Constants_Field<float,0x11c>();if(retreatOwner!=-1)interval/=3.0f;
    Set_Registry_Value_And_Scaled(&self->TimerBase,interval);++Invasion_Round_Count_ABD();
    U32 status;
    for(;;) {
        if(self->Overrun)Invasion_Virtual_ABD<void>(Invasion_Solver_ABD(),5,static_cast<U32>(self->OverrunOwner));
        status=Invasion_Virtual_ABD<U32>(Invasion_Solver_ABD(),6,self->Fast);
        Invasion_Notify_ABD(0x140b15630);
        if(status>0x670000 && static_cast<I32>(status)<0x670003)break;
        if(!self->Fast)return;
    }
    const I32 from=static_cast<I32>(record->From);
    const I32 winner=Invasion_Virtual_ABD<I32>(Invasion_Solver_ABD(),10);
    engine::application::Observe_Fork_Land_Resolution(record->PlanetId,from,static_cast<I32>(record->To),winner,status,self->Overrun!=0);
    void* fromPlayer=Player_At_ABD(from);
    Invasion_Virtual_ABD<void>(Invasion_Solver_ABD(),7);
    if(status==0x670002) {
        const I32 retreat=Invasion_Virtual_ABD<I32>(Invasion_Solver_ABD(),21);
        leaf::Retreat_Surface_Objects_AAD(self,planet,retreat,0);
    }
    I32 displayOwner=from;
    if(from==winner)Invasion_Conquer_ABD(self,record,planet);
    else {Invasion_Defeat_ABD(self,record,planet);displayOwner=static_cast<I32>(record->To);}
    float color[4];::Float4_Set_One(color);
    const void* source;
    if(!Invasion_Multiplayer_ABD()) {
        auto* player=static_cast<InvasionPlayer*>(Player_At_ABD(displayOwner));
        source=leaf::Select_Field_By_Current(player->Faction,0);
    } else {
        auto* player=static_cast<InvasionPlayer*>(Player_At_ABD(displayOwner));
        source=engine::graphics::Palette_Color(player->Color);
    }
    std::memcpy(color,source,sizeof(color));
    leaf::Rebalance_Transport_Groups_AAU(self);
    if( ::players::Control_Source_Present<bool, void*>(fromPlayer))leaf::Notify_Owner_Visibility_VR(planet,fromPlayer);
    leaf::Decrement_Pause_Count_BT(engine::modes::Manager_Field<void,0x0>(),1);
    self->State=-1;Invasion_Notify_ABD(0x140b15620);Invasion_Summary_ABD(self,planet);
}
REIMPL_REPLACE(0x1402b76a0,leaf::Service_Pending_Invasion_ABD);
}
