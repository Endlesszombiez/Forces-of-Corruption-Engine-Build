#include "game/ui/staging_menu.hpp"
#include "game/ui/tutorial_menu.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/saves/dialog_target.hpp"
#include "game/foundation/utf8.hpp"
#include "game/leaf/leaf_x/planet_progress.hpp"
#include "game/behaviors/planetary_update.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/menu_background.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/menu_state.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/runtime.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_context.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
// Leaf group abm. Original names unknown; layouts follow the assigned disassembly.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_abl/leaf_api_abl.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include <cwchar>
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include <xmmintrin.h>
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <cstring>

namespace {
using U8 = std::uint8_t;
using U32 = std::uint32_t;
using I32 = std::int32_t;
using U64 = std::uint64_t;
using UP = std::uintptr_t;
using S = game_stl::String;
using W = game_stl::WString;

template<class Fn> Fn Slot_ABM(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn**>(object))[slot];
}
// The lazy menu's record: the allocation is 16 bytes, with +8 left untouched.
struct Menu_Record_ABM { I32 Index; I32 Value; U8 Unknown08[4]; U8 Flag; U8 Unknown0d[3]; };
static_assert(sizeof(Menu_Record_ABM)==16);
static_assert(offsetof(Menu_Record_ABM,Index)==0);
static_assert(offsetof(Menu_Record_ABM,Value)==4);
static_assert(offsetof(Menu_Record_ABM,Flag)==0xc);
struct Story_Owner_ABM { U8 Unknown00[0xa0]; U8 Story; };
static_assert(offsetof(Story_Owner_ABM,Story)==0xa0);
struct Actor_ABM { U8 Unknown00[0x58]; I32 Owner; };
static_assert(offsetof(Actor_ABM,Owner)==0x58);
struct Load_Request_ABM {
    U8 Unknown00[0x28]; void* Planet; U32 Player; I32 Kind; U8 File_Load;
    U8 Unknown39[7]; S Filename; U32 Game_Kind;
};
static_assert(offsetof(Load_Request_ABM,Planet)==0x28);
static_assert(offsetof(Load_Request_ABM,Player)==0x30);
static_assert(offsetof(Load_Request_ABM,Kind)==0x34);
static_assert(offsetof(Load_Request_ABM,File_Load)==0x38);
static_assert(offsetof(Load_Request_ABM,Filename)==0x40);
static_assert(offsetof(Load_Request_ABM,Game_Kind)==0x60);
struct Menu_Event_ABM { I32 Kind; U8 Unknown04[4]; S Control; };
static_assert(offsetof(Menu_Event_ABM,Kind)==0);
static_assert(offsetof(Menu_Event_ABM,Control)==8);
struct Steam_Chat_Owner_ABM { U8 Unknown00[0x160]; U64 Lobby; };
static_assert(offsetof(Steam_Chat_Owner_ABM,Lobby)==0x160);
struct Steam_Chat_Event_ABM { U8 Unknown00[0x14]; U32 Index; };
static_assert(offsetof(Steam_Chat_Event_ABM,Index)==0x14);
struct Steam_Context_ABM { U8 Unknown00[0x20]; void* Matchmaking; };
static_assert(offsetof(Steam_Context_ABM,Matchmaking)==0x20);
// Original packet lives at rsp+0x40..0x78, before the 0x2000-byte read buffer.
struct Chat_Packet_ABM { U32 Kind; S Text; U64 Value; U64 Sender; };
static_assert(offsetof(Chat_Packet_ABM,Kind)==0);
static_assert(offsetof(Chat_Packet_ABM,Text)==8);
static_assert(offsetof(Chat_Packet_ABM,Value)==0x28);
static_assert(offsetof(Chat_Packet_ABM,Sender)==0x30);
static_assert(sizeof(Chat_Packet_ABM)==0x38);

void Empty_Wide_ABM(W& text) { text.Pointer=nullptr; text.Size=0; text.Capacity=7; }
void Wide_ABM(W& text, UP address, U64 length) {
    Empty_Wide_ABM(text); leaf::Assign_Wide_Text_TC(&text,(engine::saves::Dialog_Wide_Text(address)?engine::saves::Dialog_Wide_Text(address):reimpl::at<const wchar_t>(address)),length);
}
// Inlined construction in the original allocates capacity 31 directly.
void Heap_Text_ABM(S& text, UP address, U64 length) {
    text.Pointer=static_cast<char*>(game_stl::Game_New(32));
    text.Size=length; text.Capacity=31;
    std::memcpy(text.Pointer,(engine::saves::Dialog_Text(address)?engine::saves::Dialog_Text(address):reimpl::at<const char>(address)),static_cast<std::size_t>(length));
    text.Pointer[length]=0;
}
bool Start_Staging_Map_ABM() {
    auto* selected = engine::ui::Tutorial_Menu().Selected();
    if (!selected) return false;
    engine::ui::Release_Menu_Background();
    if(*engine::application::Demo_Field<U8,0xc>())
        reimpl::original<void(*)(void*,U8)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
    *engine::modes::Manager_Field<I32,0x20>()=1;
    return leaf::Initialize_Campaign_ABH(engine::modes::Manager_Field<void,0x0>(),engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name),selected,0,1,nullptr)!=0;
}
void Dialog_ABM(UP callback, W& caption, W& left, W& center, W& right) {
    leaf::Show_Dialog_Box_VC(reinterpret_cast<UP>(reinterpret_cast<void*>(reimpl::original<void(*)(std::int32_t)>(callback))),&caption,&left,&center,&right,nullptr,nullptr,nullptr,nullptr,0);
}
}
namespace leaf {
void Handle_Internet_Menu_Lazy_ABM(void* event) {
    auto*& record=*reimpl::at<Menu_Record_ABM*>(0x1409cf0b0);
    if(!record) {
        record=static_cast<Menu_Record_ABM*>(game_stl::Game_New(16));
        if(record) { record->Index=0; record->Value=-1; record->Flag=0; }
        void* owner=reimpl::at<void>(0x1409cf0a8);
        auto* registrations=&foundation::Singleton_Registry();
        if(registrations->Last==registrations->End) foundation::Append_Singleton_Holder(owner);
        else *registrations->Last++=owner;
    }
    Handle_Internet_Menu_ABI(record,event);
}
REIMPL_REPLACE(0x1400270d0,leaf::Handle_Internet_Menu_Lazy_ABM);

void Capture_And_Auto_Save_ABM() {
    reimpl::original<void(*)()>(0x14007fa80)();
    Auto_Save_Game_ABH(&engine::saves::Metadata());
}
REIMPL_REPLACE(0x140057850,leaf::Capture_And_Auto_Save_ABM);

void Save_And_Show_Confirmation_ABM(I32 slot, void* title) {
    Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
    reimpl::original<void(*)()>(0x14007fa80)();
    const bool saved=Save_Game_ABH(&engine::saves::Metadata(),reinterpret_cast<void*>(static_cast<UP>(static_cast<U32>(slot))),title);
    W right,center,left,caption;
    Wide_ABM(right,0x1407ff7e8,0); Wide_ABM(center,0x1407ff7e8,0);
    Wide_ABM(left,0x1407fff88,14); Wide_ABM(caption,saved?0x140802768:0x140816a00,saved?13:16);
    Show_Dialog_Box_VC(reinterpret_cast<UP>(&engine::saves::Quick_Save_Acknowledged),
                       &caption,&left,&center,&right,nullptr,nullptr,nullptr,nullptr,0);
    game_stl::Tidy(&caption); game_stl::Tidy(&left); game_stl::Tidy(&center); game_stl::Tidy(&right);
}
REIMPL_REPLACE(0x140057600,leaf::Save_And_Show_Confirmation_ABM);

void Handle_Load_Game_ABM(void* self) {
    auto* request=static_cast<Load_Request_ABM*>(self);
    if(!request->File_Load && !engine::saves::Metadata().AutoSave) {
        if(!engine::saves::Invasion_Notification_Flag()) Auto_Save_Game_ABH(&engine::saves::Metadata());
        engine::saves::Invasion_Notification_Flag()=0;
    }
    if(request->File_Load) Load_Map_AAP(&request->Filename,1,0xffffffff,request->Game_Kind,0);
    else Load_Tactical_Map_AAX(engine::modes::Manager_Field<void,0x0>(),request->Kind,request->Planet,request->Player,request->Filename.Size?request->Filename.c_str():nullptr,0);
    engine::saves::Metadata().AutoSave=0;
}
REIMPL_REPLACE(0x140092940,leaf::Handle_Load_Game_ABM);

bool Start_Selected_Staging_Map_ABM() {
    return Start_Staging_Map_ABM();
}
REIMPL_REPLACE(0x1400e4e60,leaf::Start_Selected_Staging_Map_ABM);

void Handle_Staging_Map_Event_ABM(void* event) {
    auto* e=static_cast<Menu_Event_ABM*>(event);
    if(e->Kind==11) { Refresh_Staging_Map_Description_CW(); return; }
    if(e->Kind==0 || (e->Kind==1 && e->Control.Size==17 && std::memcmp(e->Control.c_str(),"IDC_CANCEL_BUTTON",17)==0)) {
        reimpl::original<void(*)()>(0x1400e4a40)();
        if(!engine::ui::Main_Menu_Active()) Show_Main_Menu_AAY();
        return;
    }
    if(e->Kind!=1 || e->Control.Size!=15 || std::memcmp(e->Control.c_str(),"IDC_PLAY_BUTTON",15)!=0) return;
    if(Start_Staging_Map_ABM()) reimpl::original<void(*)()>(0x1400e4a40)();
}
REIMPL_REPLACE(0x1400e4aa0,leaf::Handle_Staging_Map_Event_ABM);

void Receive_Steam_Chat_ABM(void* self, void* message) {
    Chat_Packet_ABM packet;
    packet.Kind=0; game_stl::Construct_Empty(&packet.Text); packet.Value=0; packet.Sender=0;
    // The three bitfield stores clear every bit of the final sender flags.
    U64 sender=0; I32 entry_type; U8 buffer[0x2000];
    auto* context=engine::steam::Context_Call<Steam_Context_ABM*(*)(void*)>();
    void* matchmaking=context->Matchmaking;
    // signature from call site 0x140072619: rcx interface, rdx lobby,
    // r8d index, r9 sender output, then buffer, capacity and type output.
    I32 bytes=Slot_ABM<I32(*)(void*,U64,U32,U64*,U8*,U32,I32*)>(matchmaking,27)(matchmaking,static_cast<Steam_Chat_Owner_ABM*>(self)->Lobby,static_cast<Steam_Chat_Event_ABM*>(message)->Index,&sender,buffer,0x2000,&entry_type);
    if(entry_type==1 && Decode_Steam_Chat_TI(&packet,buffer,static_cast<U64>(static_cast<std::int64_t>(bytes)))) {
        packet.Sender=sender; Receive_Lobby_Message_ABH(self,&packet);
    }
    game_stl::Tidy(&packet.Text);
}
REIMPL_REPLACE(0x140072570,leaf::Receive_Steam_Chat_ABM);

bool Hack_Planet_And_Notify_ABM(void* self,void* actor,void* planet) {
    // signature from call site 0x14061b53b: rcx, rdx and r8 are the
    // untouched parameters; slot 5's result is tested in AL.
    if(!Slot_ABM<bool(*)(void*,void*,void*)>(self,5)(self,actor,planet)) return false;
    if(!Try_Hack_Planet_ABI(self,actor,planet)) {
        if(static_cast<Actor_ABM*>(actor)->Owner==Current_Pointer_Field_4C(::players::Primary_Field<void>()) &&
            !*engine::ui::Command_Bar_At<void*,0x140b2a890>() && !*engine::ui::Command_Bar_At<void*,0x140b2a840>() && !*engine::ui::Command_Bar_At<void*,0x140b2a868>() && !*engine::ui::Command_Bar_At<U8,0x140b2aad0>())
            Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
        return false;
    }
    auto* owner=*engine::modes::Manager_Field<Story_Owner_ABM*,0x38>();
    Story_Hero_Landed_BT(&owner->Story,planet,actor);
    Apply_Named_Object_Effect(self,actor,planet,0,1);
    Apply_Effect_To_Two_Objects_CG(self,actor,planet);
    return true;
}
REIMPL_REPLACE(0x14061b520,leaf::Hack_Planet_And_Notify_ABM);
}

namespace {
// Reloaded GameObjectTypeClass fields used by 0x140409190.
struct Reload_Type_ABM {
    U8 Unknown00[8]; U32 Index; U8 Unknown0c[0x5c]; U8 Valid;
    U8 Unknown69[0x87]; U32 Type_Id; U8 Unknownf4[0x1548];
    U32 Checksum; U8 Unknown1640[0x7e8]; void* Definition;
};
static_assert(offsetof(Reload_Type_ABM,Index)==8);
static_assert(offsetof(Reload_Type_ABM,Valid)==0x68);
static_assert(offsetof(Reload_Type_ABM,Type_Id)==0xf0);
static_assert(offsetof(Reload_Type_ABM,Checksum)==0x163c);
static_assert(offsetof(Reload_Type_ABM,Definition)==0x1e28);
struct Reload_Owner_ABM { U8 Unknown00[0xa0]; DynamicVectorClass<void*> Changed; };
static_assert(offsetof(Reload_Owner_ABM,Changed)==0xa0);
struct Mode_Manager_ABM { void** Vtable; U8 Unknown08[0x10]; void* Mode; U8 Unknown20[0x80]; U8 Story; };
static_assert(offsetof(Mode_Manager_ABM,Vtable)==0);
static_assert(offsetof(Mode_Manager_ABM,Mode)==0x18);
static_assert(offsetof(Mode_Manager_ABM,Story)==0xa0);
struct Terrain_Object_ABM { U8 Unknown00[0x346]; U8 Terrain_Interface; };
static_assert(offsetof(Terrain_Object_ABM,Terrain_Interface)==0x346);
void Terrain_Reload_ABM(void* type,bool before) {
    auto* manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
    if(!manager) return;
    // signature from call sites 0x1404091e4/0x140409331: rcx only;
    // the rdx used by the former is the vtable-address scratch.
    if(Slot_ABM<I32(*)(void*)>(manager,28)(manager)!=1) return;
    manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
    auto* objects=static_cast<DynamicVectorClass<void*>*>(leaf::Collect_Objects_Of_Type_BQ(manager->Mode,type,nullptr));
    if(!objects) return;
    for(I32 i=0;i<objects->ActiveCount;++i) {
        void* object=objects->Vector[i];
        if(!object || static_cast<Terrain_Object_ABM*>(object)->Terrain_Interface==0xff) continue;
        // signature from call sites 0x140409241/0x140409380:
        // rcx object, edx interface id 20, full RAX result.
        void* component=Slot_ABM<void*(*)(void*,I32)>(object,2)(object,20);
        if(component) {
            if(before) leaf::Remove_Object_From_Terrain_Grid_ZB(component,object);
            else reimpl::original<void(*)(void*)>(0x1404f8890)(component);
        }
    }
}
// Planet navigation records have the observed 0x188-byte stride.
struct Planet_Line_ABM { void* Object; void* Line; };
static_assert(sizeof(Planet_Line_ABM)==0x10);
static_assert(offsetof(Planet_Line_ABM,Line)==8);
struct Planet_Link_ABM { void** Holder; U32 Id; U8 Unknown0c[4]; };
static_assert(sizeof(Planet_Link_ABM)==0x10);
static_assert(offsetof(Planet_Link_ABM,Holder)==0);
static_assert(offsetof(Planet_Link_ABM,Id)==8);
struct Planet_Model_Source_ABM { U8 Unknown00[0x2a0]; void* Model; };
static_assert(offsetof(Planet_Model_Source_ABM,Model)==0x2a0);
struct Planet_Data_ABM {
    U8 Unknown00[0x40]; Planet_Line_ABM* Lines; I32 Line_Count; U8 Unknown4c[0x1c];
    float Control; U8 Unknown6c[4]; float Desired_Control; U8 Unknown74[0x12c];
    void* Owner_Target; U8 Unknown1a8[0x10]; void** Key_Lists; I32 Key_List_Count;
    U8 Unknown1c4[4]; U8 Label_State; U8 Unknown1c9[0x100]; U8 Selectable;
    U8 Unknown2ca[0x16]; U8 Light_On; U8 Light_Ready; U8 Fade_In; U8 Fade_Out;
    U8 Unknown2e4[0x10]; I32 Fade_Index; U8 Unknown2f8[8]; Planet_Model_Source_ABM* Model_Source;
    U8 Unknown308[0x30]; Planet_Link_ABM* Links; Planet_Link_ABM* Links_End;
};
static_assert(offsetof(Planet_Data_ABM,Lines)==0x40);
static_assert(offsetof(Planet_Data_ABM,Line_Count)==0x48);
static_assert(offsetof(Planet_Data_ABM,Control)==0x68);
static_assert(offsetof(Planet_Data_ABM,Desired_Control)==0x70);
static_assert(offsetof(Planet_Data_ABM,Owner_Target)==0x1a0);
static_assert(offsetof(Planet_Data_ABM,Key_Lists)==0x1b8);
static_assert(offsetof(Planet_Data_ABM,Key_List_Count)==0x1c0);
static_assert(offsetof(Planet_Data_ABM,Label_State)==0x1c8);
static_assert(offsetof(Planet_Data_ABM,Light_On)==0x2e0);
static_assert(offsetof(Planet_Data_ABM,Light_Ready)==0x2e1);
static_assert(offsetof(Planet_Data_ABM,Fade_In)==0x2e2);
static_assert(offsetof(Planet_Data_ABM,Fade_Out)==0x2e3);
static_assert(offsetof(Planet_Data_ABM,Fade_Index)==0x2f4);
static_assert(offsetof(Planet_Data_ABM,Model_Source)==0x300);
static_assert(offsetof(Planet_Data_ABM,Links)==0x338);
static_assert(offsetof(Planet_Data_ABM,Links_End)==0x340);
static_assert(offsetof(Planet_Data_ABM,Selectable)==0x2c9);
struct Planet_Type_ABM { U8 Unknown00[0x140]; W Display_Name; };
static_assert(offsetof(Planet_Type_ABM,Display_Name)==0x140);
struct Planet_ABM {
    U8 Unknown00[0x78]; float Position[3]; U8 Unknown84[0x34]; Planet_Data_ABM* Data;
    U8 Unknownc0[0x1d8]; Planet_Type_ABM* Type; U8 Unknown2a0[0x100]; U8 Flags;
};
static_assert(offsetof(Planet_ABM,Position)==0x78);
static_assert(offsetof(Planet_ABM,Data)==0xb8);
static_assert(offsetof(Planet_ABM,Type)==0x298);
static_assert(offsetof(Planet_ABM,Flags)==0x3a0);
struct Planet_Record_ABM { Planet_ABM* Object; U8 Unknown08[0x180]; };
static_assert(sizeof(Planet_Record_ABM)==0x188);
static_assert(offsetof(Planet_Record_ABM,Object)==0);
struct Planet_Selection_ABM {
    U8 Unknown00[0xde0]; Planet_Record_ABM* Planets; I32 Count; U8 Unknowndec[4];
    Planet_Record_ABM* Current_Record; I32 Index; U8 Unknowndfc[0x314];
    DynamicVectorClass<void*> Pending; U8 Dirty; U8 Unknown1129[0xff3]; I32 Mode;
    U8 Unknown2120[0x30]; Planet_ABM* Selected; U8 Unknown2158[0x788];
    void* Blocker_A; U8 Unknown28e8[0x20]; void* Blocker_B; U8 Unknown2910[0x20]; void* Blocker_C;
};
static_assert(offsetof(Planet_Selection_ABM,Planets)==0xde0);
static_assert(offsetof(Planet_Selection_ABM,Count)==0xde8);
static_assert(offsetof(Planet_Selection_ABM,Current_Record)==0xdf0);
static_assert(offsetof(Planet_Selection_ABM,Index)==0xdf8);
static_assert(offsetof(Planet_Selection_ABM,Pending)==0x1110);
static_assert(offsetof(Planet_Selection_ABM,Dirty)==0x1128);
static_assert(offsetof(Planet_Selection_ABM,Mode)==0x211c);
static_assert(offsetof(Planet_Selection_ABM,Selected)==0x2150);
static_assert(offsetof(Planet_Selection_ABM,Blocker_A)==0x28e0);
static_assert(offsetof(Planet_Selection_ABM,Blocker_B)==0x2908);
static_assert(offsetof(Planet_Selection_ABM,Blocker_C)==0x2930);
struct Owner_Record_ABM { U32 Unknown00; I32 Owner; };
static_assert(offsetof(Owner_Record_ABM,Owner)==4);
struct Camera_Mode_ABM { U8 Unknown00[0x44]; U32 Mode; };
static_assert(offsetof(Camera_Mode_ABM,Mode)==0x44);
void Select_Planet_ABM(Planet_Selection_ABM* self,Planet_ABM* planet) {
    self->Selected=planet; self->Current_Record=nullptr; self->Dirty=1;
    foundation::free_dynamic_vector_storage(&self->Pending);
    if(!self->Selected) leaf::Remove_Pending_Selection_OZ(self);
    else {
        W display; leaf::Copy_Construct_WString(&display,&self->Selected->Type->Display_Name);
        wchar_t upper[128];
        const wchar_t* from=display.c_str();
        std::size_t i=0; do { upper[i]=from[i]; } while(upper[i++]!=0);
        reimpl::original<wchar_t*(*)(wchar_t*)>(0x140781c2c)(upper);
        W text; Empty_Wide_ABM(text); leaf::Assign_Wide_Text_TC(&text,upper,std::wcslen(upper));
        leaf::Set_Component_Text_And_Tidy_MG(3,&text);
        // 0x140347b20 is an integer tail forward; RDX=0, R8/R9 are
        // volatile leftovers after the preceding call (rule 9).
        reimpl::original<UP(*)(I32,UP,UP,UP)>(0x140347b20)(3,0,0,0);
        Empty_Wide_ABM(text); leaf::Assign_Wide_Text_TC(&text,upper,std::wcslen(upper));
        leaf::Set_Component_Text_And_Tidy_MG(699,&text);
        leaf::Update_Selection_Marker_RS(self,self->Selected->Position);
        S sound; Heap_Text_ABM(sound,0x1408679b0,21);
        leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);
        game_stl::Tidy(&sound);
        const I32 count=self->Count;
        auto* records=self->Planets;
        for(I32 index=0;index<count;++index) if(records[index].Object==self->Selected) {
            self->Index=index; self->Current_Record=records+index; break;
        }
        auto* camera=engine::graphics::Galactic_Camera<Camera_Mode_ABM>();
        if(((camera->Mode-1)&0xfffffffd)==0) leaf::Set_Focused_Model_CL(camera,self->Selected);
        if(display.Capacity>=8) game_stl::Deallocate_Bytes(display.Pointer,display.Capacity*2+2);
    }
    leaf::Refresh_Campaign_Planet_ABL(self);
    leaf::Refresh_Production_Buttons_WP(self);
}
bool Navigate_Planet_ABM(void* object,bool forward) {
    auto* self=static_cast<Planet_Selection_ABM*>(object);
    if(self->Mode!=1) return false;
    I32 index=self->Index;
    std::int64_t wide_index=index;
    const I32 local=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    for(;;) {
        if(forward) {
            index=static_cast<I32>(static_cast<U32>(index)+1);
            ++wide_index;
            if(index>=self->Count) { index=0; wide_index=0; }
        } else {
            index=static_cast<I32>(static_cast<U32>(index)-1);
            if(index<0) index=static_cast<I32>(static_cast<U32>(self->Count)-1);
            wide_index=index;
        }
        Planet_ABM* planet=self->Planets[wide_index].Object;
        auto* owner=static_cast<Owner_Record_ABM*>(leaf::Get_Cached_Owner_Value_KR(planet));
        if(owner->Owner!=local && self->Mode==1 && !self->Blocker_A && !self->Blocker_C && !self->Blocker_B) {
            if(planet) {
                auto* manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
                reimpl::original<void(*)(void*,void*)>(0x14032f150)(&manager->Story,planet);
            }
            if(planet==self->Selected) {
                float position[3]; std::memcpy(position,planet->Position,sizeof position);
                leaf::Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),position); return true;
            }
            if(!planet || !planet->Data || planet->Data->Selectable) {
                Select_Planet_ABM(self,planet);
                float position[3]; std::memcpy(position,planet->Position,sizeof position);
                leaf::Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),position); return true;
            }
        }
        if(index==self->Index) {
            auto* manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
            leaf::Post_Generic_Story_Trigger_UR(&manager->Story,reimpl::at<const char>(forward?0x140867f18:0x140867f28)); return false;
        }
    }
}
}
namespace leaf {
bool Reload_Changed_Type_ABM(void* self,const void* name,void* cursor) {
    auto* type=static_cast<Reload_Type_ABM*>(Find_Name_Record_BX(self,static_cast<const S*>(name)->c_str()));
    if(!type) return false;
    Terrain_Reload_ABM(type,true);
    U32 checksum=Checksum_XML_Subtree_VN(type,cursor,0);
    if(checksum==type->Checksum) return false;
    U32 type_id=type->Type_Id;
    Reset_Mode_References_ZA(type);
    U32 index=type->Index;
    type=static_cast<Reload_Type_ABM*>(Construct_Game_Object_Type_ABL(type,cursor,type_id));
    type->Index=index; type->Checksum=checksum;
    auto& changed=static_cast<Reload_Owner_ABM*>(self)->Changed;
    if(changed.ActiveCount>=changed.VectorMax) {
        I32 capacity=changed.VectorMax;
        Resize_Pointer_Vector_BV(&changed,static_cast<U32>(capacity+(capacity/10<10?10:capacity/10)),0,1);
    }
    changed.Vector[changed.ActiveCount]=type; ++changed.ActiveCount;
    if(!type->Definition) type->Valid=1;
    else { Reparse_Referenced_Type_AAZ(self,type,cursor); if(!type->Valid) return true; }
    Terrain_Reload_ABM(type,false);
    return true;
}
REIMPL_REPLACE(0x140409190,leaf::Reload_Changed_Type_ABM);
bool Select_Next_Planet_ABM(void* self) { return Navigate_Planet_ABM(self,true); }
REIMPL_REPLACE(0x1403d6730,leaf::Select_Next_Planet_ABM);
bool Select_Previous_Planet_ABM(void* self) { return Navigate_Planet_ABM(self,false); }
REIMPL_REPLACE(0x1403dd020,leaf::Select_Previous_Planet_ABM);
}

namespace {
struct Staging_Faction_ABM {
    U8 Unknown00[0x378]; W Name; U8 Unknown398[0x2c18]; U32 Starting_Credits;
};
static_assert(offsetof(Staging_Faction_ABM,Name)==0x378);
static_assert(offsetof(Staging_Faction_ABM,Starting_Credits)==0x2fb0);
}
namespace leaf {
U32 Start_Staging_Faction_ABM(I32 faction_index) {
    auto& menu = engine::ui::Custom_Campaign();
    auto& objects = engine::factions::Primary().Objects;
    if (!menu.Scenario || faction_index != menu.Faction || faction_index < 0 ||
        faction_index >= objects.ActiveCount) return 0;
    auto* faction = reinterpret_cast<Staging_Faction_ABM**>(objects.Vector)[faction_index];
    if (!faction) return 0;
    auto settings = menu.Options;
    if (settings.Flags & 0x20) {
        settings.Start_Tech += faction->Starting_Credits;
        settings.Max_Tech += faction->Starting_Credits;
    }
    engine::ui::Release_Menu_Background();
    if (*engine::application::Demo_Field<U8,0xc>())
        reimpl::original<void(*)(void*,U8)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
    std::memcpy(engine::modes::Manager_Field<void,0xbc>(), &settings, sizeof(settings));
    *engine::modes::Manager_Field<U32,0x20>() = 1;
    return Initialize_Campaign_ABH(engine::modes::Manager_Field<void,0x0>(),
        engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name),
        menu.Scenario, 0, menu.Difficulty, nullptr);
}
REIMPL_REPLACE(0x1400957a0,leaf::Start_Staging_Faction_ABM);
}

namespace {
struct Key_Record_ABM { U32 Mask; U8 Unknown04[4]; void* Object; U64 Id; U32 Flags; U8 Unknown1c[4]; };
static_assert(sizeof(Key_Record_ABM)==0x20);
static_assert(offsetof(Key_Record_ABM,Mask)==0);
static_assert(offsetof(Key_Record_ABM,Object)==8);
static_assert(offsetof(Key_Record_ABM,Id)==0x10);
static_assert(offsetof(Key_Record_ABM,Flags)==0x18);
struct Timed_Node_ABM { Timed_Node_ABM* Next; Timed_Node_ABM* Previous; U8 Unknown10[0x10]; Key_Record_ABM Value; };
static_assert(sizeof(Timed_Node_ABM)==0x40);
static_assert(offsetof(Timed_Node_ABM,Next)==0);
static_assert(offsetof(Timed_Node_ABM,Previous)==8);
static_assert(offsetof(Timed_Node_ABM,Value)==0x20);
struct Slice_Action_ABM { U8 Unknown00[8]; float Cost; float Delay; };
static_assert(offsetof(Slice_Action_ABM,Cost)==8);
static_assert(offsetof(Slice_Action_ABM,Delay)==0xc);
struct Black_Market_Action_ABM { U8 Unknown00[8]; float Cost; U8 Unknown0c[4]; };
static_assert(offsetof(Black_Market_Action_ABM,Cost)==8);
struct Neutralize_Action_ABM { U8 Unknown00[0x18]; Timed_Node_ABM* Head; U64 Size; U8 Unknown28[0x10]; float Delay; float Duration; };
static_assert(offsetof(Neutralize_Action_ABM,Head)==0x18);
static_assert(offsetof(Neutralize_Action_ABM,Size)==0x20);
static_assert(offsetof(Neutralize_Action_ABM,Delay)==0x38);
static_assert(offsetof(Neutralize_Action_ABM,Duration)==0x3c);
struct Corruption_Action_ABM { U32 Kind; float Cost; };
static_assert(offsetof(Corruption_Action_ABM,Cost)==4);
// SpecialAbilityEventClass (vtable 0x140876698), fields consumed by Execute.
struct Ability_Event_ABM {
    U8 Unknown00[0x48]; Slice_Action_ABM Slice; Black_Market_Action_ABM Black_Market;
    Neutralize_Action_ABM Neutralize; U8 Unknowna8[0x28]; Corruption_Action_ABM Corruption;
    U8 Unknownd8[0x60]; U32 Kind; U32 Target; U32 Actor; float Effort; U32 Production_Entry; float Cost; U8 Advance;
};
static_assert(offsetof(Ability_Event_ABM,Slice)==0x48);
static_assert(offsetof(Ability_Event_ABM,Black_Market)==0x58);
static_assert(offsetof(Ability_Event_ABM,Neutralize)==0x68);
static_assert(offsetof(Ability_Event_ABM,Corruption)==0xd0);
static_assert(offsetof(Ability_Event_ABM,Kind)==0x138);
static_assert(offsetof(Ability_Event_ABM,Target)==0x13c);
static_assert(offsetof(Ability_Event_ABM,Actor)==0x140);
static_assert(offsetof(Ability_Event_ABM,Effort)==0x144);
static_assert(offsetof(Ability_Event_ABM,Production_Entry)==0x148);
static_assert(offsetof(Ability_Event_ABM,Cost)==0x14c);
static_assert(offsetof(Ability_Event_ABM,Advance)==0x150);
struct Ability_Object_ABM { U8 Unknown00[0x335]; U8 Ability; U8 Unknown336; U8 Deployed; };
static_assert(offsetof(Ability_Object_ABM,Ability)==0x335);
static_assert(offsetof(Ability_Object_ABM,Deployed)==0x337);
void* Ability_Object_By_Id_ABM(U32 id) {
    return collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>())->Mode,id);
}
float Quantize_ABM(float value,I32 index) {
    return net::Quantize_Range(net::Event_Quantizers().data(),value,index);
}
bool Campaign_Mode_ABM() {
    return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());
}
}
namespace leaf {
void Execute_Special_Ability_Event_ABM(void* self) {
    auto* event=static_cast<Ability_Event_ABM*>(self);
    auto* manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
    if(manager) {
        // signature from call site 0x1404b4d8b: rcx manager, EAX kind.
        bool blocked=Slot_ABM<I32(*)(void*)>(manager,28)(manager)==0 && *engine::modes::Manager_Field<I32,0x2c>()>0;
        if((*engine::modes::Manager_Field<U8,0xf0>() || static_cast<I32>((*audio::Speech_Field<UP,0x68>()-*audio::Speech_Field<UP,0x60>())>>3)!=0) && !Campaign_Mode_ABM()) {
            manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
            if(Has_Current_Owner_Record_BZ(manager->Mode)) return;
        }
        if(blocked) return;
    }
    // Switch RVAs at 0x1404b5300: 4e3c,4ef9,5031,4fa8,518c,522d,527c.
    switch(event->Kind) {
    case 1: {
        void* target=Ability_Object_By_Id_ABM(event->Target);
        void* actor=Ability_Object_By_Id_ABM(event->Actor);
        if(!actor || !target) break;
        bool activate=static_cast<Ability_Object_ABM*>(actor)->Deployed==0xff;
        if(!activate) {
            auto* children=gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(actor));
            if(children) for(I32 i=0;i<children->ActiveCount;++i) {
                actor=children->Vector[i];
                if(actor && Sub_Query_Greater_Than_Zero_Entry(actor,reinterpret_cast<UP>(target))) { activate=true;break; }
            }
        }
        if(activate) {
            manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
            Post_Generic_Story_Trigger_UR(&manager->Story,"activate_deployed_ability");
            Check_Target_100_Key_Entry(actor,reinterpret_cast<U64>(target));
        }
        break;
    }
    case 2: {
        event->Slice.Cost=Quantize_ABM(event->Slice.Cost,8);
        event->Slice.Delay=Quantize_ABM(event->Slice.Delay,5);
        event->Effort=Quantize_ABM(event->Effort,5);
        void* object=Ability_Object_By_Id_ABM(event->Target);
        if(object && static_cast<Ability_Object_ABM*>(object)->Ability!=0xff)
            Complete_Slice_Action_ZY(&event->Slice,event->Advance,static_cast<I32>(event->Actor),event->Effort,object);
        break;
    }
    case 3: {
        float value=Sum_Clamped_Float_List_BX(&event->Neutralize);
        auto& list=event->Neutralize;
        list.Head->Previous->Next=nullptr;
        for(auto* node=list.Head->Next;node;) {
            auto* next=node->Next; Clear_Object_Key_Record(&node->Value);game_stl::Game_Delete(node,0x40);node=next;
        }
        list.Head->Next=list.Head;list.Head->Previous=list.Head;list.Size=0;
        float quantized=Quantize_ABM(value,8);
        Key_Record_ABM record;
        void* initialized=Init_Key_Record_Mask_3fffff_Entry(&record);
        Append_Timed_Record_TB(&list.Head,reinterpret_cast<const U32*>(&quantized),initialized,reimpl::at<const char>(0x1407ff8a8),-1.0f);
        Clear_Object_Key_Record(&record);
        list.Delay=Quantize_ABM(list.Delay,5);
        list.Duration=Quantize_ABM(list.Duration,5);
        void* object=Ability_Object_By_Id_ABM(event->Target);
        if(object && static_cast<Ability_Object_ABM*>(object)->Ability!=0xff) Neutralize_Hero_ZU(&list,event->Actor,object);
        break;
    }
    case 4: {
        event->Black_Market.Cost=Quantize_ABM(event->Black_Market.Cost,8);
        event->Effort=Quantize_ABM(event->Effort,5);
        void* object=Ability_Object_By_Id_ABM(event->Target);
        if(object && static_cast<Ability_Object_ABM*>(object)->Ability!=0xff) Complete_Black_Market_Action_ZS(&event->Black_Market,event->Actor,event->Effort,object);
        break;
    }
    case 5: {
        event->Effort=Quantize_ABM(event->Effort,5);
        event->Cost=Quantize_ABM(event->Cost,8);
        void* target=Ability_Object_By_Id_ABM(event->Target);
        void* entry=Ability_Object_By_Id_ABM(event->Production_Entry);
        Purchase_Production_Entry_AAL(entry,event->Cost,event->Effort,event->Actor,target,0);break;
    }
    case 6: {
        void* target=Ability_Object_By_Id_ABM(event->Target);
        Complete_Corruption_Action_ABD(&event->Corruption,event->Actor,target);break;
    }
    case 7: {
        event->Cost=Quantize_ABM(event->Cost,8);
        void* actor=Ability_Object_By_Id_ABM(event->Actor);
        void* target=Ability_Object_By_Id_ABM(event->Target);
        Buy_Planet_Control_ABI(actor,target,event->Cost);break;
    }
    default:break;
    }
}
REIMPL_REPLACE(0x1404b4d70,leaf::Execute_Special_Ability_Event_ABM);
}

namespace {
struct Planet_Behavior_ABM { U8 Unknown00[0x28]; Planet_ABM* Owner; };
static_assert(offsetof(Planet_Behavior_ABM,Owner)==0x28);
struct Runtime_Class_ABM { void* Name; Runtime_Class_ABM* Parent; };
static_assert(offsetof(Runtime_Class_ABM,Parent)==8);
struct Planet_Render_ABM { U8 Unknown00[0xd0]; void* Parameters; };
static_assert(offsetof(Planet_Render_ABM,Parameters)==0xd0);
struct Particle_Dirty_ABM { U8 Unknown00[0x338]; U8 Dirty; };
static_assert(offsetof(Particle_Dirty_ABM,Dirty)==0x338);
U8 Scaled_Color_ABM(float channel,float factor) {
    const U8 byte=static_cast<U8>(_mm_cvttss_si32(_mm_set_ss(channel*255.0f)));
    return static_cast<U8>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(byte)*factor)));
}
}
namespace leaf {
U32 Update_Planetary_Behavior_ABM(void* self,void* object,I32 frame) {
    auto* behavior=static_cast<Planet_Behavior_ABM*>(self);
    auto* planet=static_cast<Planet_ABM*>(object);
    if(!planet || planet!=behavior->Owner || !planet->Data) return 0x650000;
    auto* data=planet->Data;
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
    for(I32 i=0;i<data->Key_List_Count;++i) {
        if(Prune_Key_Record_List_JK(data->Key_Lists[i])) {
            void* player=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),i);
            if(player) {
                // PlanetaryBehaviorClass slot 21; signature from call site
                // 0x1403fe250: rcx behavior, rdx player; r8 is vtable scratch.
                Slot_ABM<void(*)(void*,void*)>(self,21)(self,player);
            }
        }
    }
    Commit_Planet_Corruption_ABH(self,planet,data,static_cast<U32>(frame));
    if(data->Model_Source && data->Model_Source->Model) {
        void* renderer=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(data->Model_Source->Model));
        if(renderer) {
            // signature from call site 0x1403fe2b3: rcx renderer, RAX
            // runtime-class chain; rdx contains only the vtable scratch.
            auto* type=Slot_ABM<Runtime_Class_ABM*(*)(void*)>(renderer,4)(renderer);
            while(type && type!=engine::graphics::Emitter_Type<Runtime_Class_ABM>()) type=type->Parent;
            if(type) {
                float scale[4];
                scale[0]=leaf::Lerp_Planet_Transition_X(data,0x308,static_cast<U32>(frame));
                scale[1]=scale[0];scale[2]=scale[0];scale[3]=scale[0];
                float value_a[4],value_b[4];
                value_a[0]=leaf::Lerp_Planet_Transition_X(data,0x310,static_cast<U32>(frame));
                value_b[0]=leaf::Lerp_Planet_Transition_X(data,0x318,static_cast<U32>(frame));
                auto* render=static_cast<Planet_Render_ABM*>(renderer);
                Set_Particle_Transition_YV(render->Parameters,4,scale,0.0f);
                Set_Particle_Transition_YV(render->Parameters,1,value_a,0.0f);
                Set_Particle_Transition_YV(render->Parameters,0,value_b,0.0f);
                if(reinterpret_cast<void*>(::tiny::Get_Qword_Field<0xd0>(renderer))) {
                    auto* dirty=static_cast<Particle_Dirty_ABM*>(reinterpret_cast<void*>(::tiny::Get_Qword_Field<0xd0>(renderer)));dirty->Dirty=1;
                }
            }
        }
    }
    Update_Emitter_Links_NU(self,planet,data);
    float fade=1.0f;
    if(data->Fade_In && data->Fade_Index==-1) fade=leaf::Planet_Transition_Progress_X(data,0);
    if(data->Fade_Out && data->Fade_Index!=-1) fade=1.0f-leaf::Planet_Transition_Progress_X(data,0);
    float color[4];Copy_Float4(color,engine::config::Game_Constants_Field<const float,0x11f5c>());
    const U8 red=Scaled_Color_ABM(color[0],fade),green=Scaled_Color_ABM(color[1],fade),blue=Scaled_Color_ABM(color[2],fade);
    leaf_f::Float4_From_Byte_Args(color,red,green,blue,255);
    for(U32 i=0;static_cast<U64>(i)<static_cast<U64>(data->Links_End-data->Links);++i) {
        if(!data->Links[i].Holder) Create_Object_Link_Line_SP(self,data->Links[i].Id,i);
        auto** holder=data->Links[i].Holder;
        if(holder && *holder) Set_Quad_SD(*holder,color);
    }

    I32 owner=-1;
    U32 control=Update_Trade_Route_Modifier_UP(self,planet,data,&owner);
    Update_Planet_Control_AAV(self,planet,owner,static_cast<float>(static_cast<I32>(control)));
    if(Find_Object_Owner_Target(self,planet)!=data->Owner_Target) {
        Refresh_Planet_Conflict_Labels_YZ();
        behaviors::Refresh_Planet_Owner(self,planet,data);
        planet->Flags|=1;
    }
    behaviors::Propagate_Planet_State(self,static_cast<GameObjectClass*>(object),true);
    if(data->Control!=data->Desired_Control) {
        const I32 period=data->Desired_Control>data->Control?4:8;
        if(*engine::simulation::Synchronizer_Field<I32,0x0>()%period==0) {
            U8 state=data->Label_State;
            engine::ui::Set_Planet_Target_Flag(engine::ui::Command_Bar_At<void,0x140b27f60>(),reinterpret_cast<U64>(planet),static_cast<U8>(state==1));
            data->Label_State=static_cast<U8>(state!=1);
        }
    } else if(!data->Label_State) {
        engine::ui::Set_Planet_Target_Flag(engine::ui::Command_Bar_At<void,0x140b27f60>(),reinterpret_cast<U64>(planet),0);data->Label_State=1;
    }
    float amount=leaf::Float_3c_If_Int_44_Nonzero_AD(engine::graphics::Galactic_Camera<void>());
    auto* camera=engine::graphics::Galactic_Camera<Camera_Mode_ABM>();
    if(camera->Mode==2) amount=1.0f-amount;
    else if(camera->Mode==3) amount=1.0f;
    for(I32 i=0;i<data->Line_Count;++i) {
        Blend_Line_Color_UA(data->Lines[i].Line,amount);
        engine::graphics::Step_Link_Line_Child(data->Lines[i].Line);
    }
    auto* game_object=static_cast<GameObjectClass*>(object);
    if(data->Light_On && data->Light_Ready) {
        gameobject::Set_Light_Effect_State(game_object,1);
        gameobject::Set_Light_Effect_Float_24(game_object,1.0f);
        I32 position[3]{0x3f800000,0,0};
        gameobject::Set_Light_Effect_Chunk1(game_object,position);
        Ensure_Holder_And_Set_Ratio_Entry(game_object);
    } else gameobject::Set_Light_Effect_State(game_object,0);
    return 0x650000;
}
REIMPL_REPLACE(0x1403fe1b0,leaf::Update_Planetary_Behavior_ABM);
}

namespace {
struct Camera_Flash_ABM { S Name; I32 Kind; U32 Index; };
static_assert(sizeof(Camera_Flash_ABM)==0x28);
static_assert(offsetof(Camera_Flash_ABM,Name)==0);
static_assert(offsetof(Camera_Flash_ABM,Kind)==0x20);
static_assert(offsetof(Camera_Flash_ABM,Index)==0x24);
struct Camera_Update_ABM {
    U8 Unknown00[8]; void* Callback; U8 Unknown10[0x34];
    float Destination[3]; float Position[3]; float Direction[3]; float Speed; float Remaining;
    U8 Moving; U8 Unknown71[3]; float Last_Time; void* Window; void* Pending_Map;
    U32 Difficulty; U32 Technology; U8 Unknown90[0xe8]; Camera_Flash_ABM Flash[2];
    I32 Flash_Mode; I32 Flash_Index; U8 Flashing; U8 Unknown1d1[3];
    float Flash_Timer; float Flash_Remaining; float Flash_Interval; U8 Unknown1e0[4];
    float Initial_Distance; U32 Move_Start; U8 Fade_Started; U8 Unknown1ed[3]; U32 Fade_Time;
};
static_assert(offsetof(Camera_Update_ABM,Callback)==8);
static_assert(offsetof(Camera_Update_ABM,Destination)==0x44);
static_assert(offsetof(Camera_Update_ABM,Position)==0x50);
static_assert(offsetof(Camera_Update_ABM,Direction)==0x5c);
static_assert(offsetof(Camera_Update_ABM,Speed)==0x68);
static_assert(offsetof(Camera_Update_ABM,Remaining)==0x6c);
static_assert(offsetof(Camera_Update_ABM,Moving)==0x70);
static_assert(offsetof(Camera_Update_ABM,Last_Time)==0x74);
static_assert(offsetof(Camera_Update_ABM,Window)==0x78);
static_assert(offsetof(Camera_Update_ABM,Pending_Map)==0x80);
static_assert(offsetof(Camera_Update_ABM,Difficulty)==0x88);
static_assert(offsetof(Camera_Update_ABM,Technology)==0x8c);
static_assert(offsetof(Camera_Update_ABM,Flash)==0x178);
static_assert(offsetof(Camera_Update_ABM,Flash_Mode)==0x1c8);
static_assert(offsetof(Camera_Update_ABM,Flash_Index)==0x1cc);
static_assert(offsetof(Camera_Update_ABM,Flashing)==0x1d0);
static_assert(offsetof(Camera_Update_ABM,Flash_Timer)==0x1d4);
static_assert(offsetof(Camera_Update_ABM,Flash_Remaining)==0x1d8);
static_assert(offsetof(Camera_Update_ABM,Flash_Interval)==0x1dc);
static_assert(offsetof(Camera_Update_ABM,Initial_Distance)==0x1e4);
static_assert(offsetof(Camera_Update_ABM,Move_Start)==0x1e8);
static_assert(offsetof(Camera_Update_ABM,Fade_Started)==0x1ec);
static_assert(offsetof(Camera_Update_ABM,Fade_Time)==0x1f0);
struct Camera_Game_Mode_ABM { U8 Unknown00[0x618]; U32 Kind; };
static_assert(offsetof(Camera_Game_Mode_ABM,Kind)==0x618);
// The private 0x1402d03d0 callee copies the pair as two dwords.
struct Camera_Pair_ABM { U32 First; U32 Second; };
static_assert(sizeof(Camera_Pair_ABM)==8);
static_assert(offsetof(Camera_Pair_ABM,First)==0);
static_assert(offsetof(Camera_Pair_ABM,Second)==4);
struct Camera_Position_ABM { U8 Unknown00[0xc]; float Position[3]; };
static_assert(offsetof(Camera_Position_ABM,Position)==0xc);
U32 Time_ABM() { return engine::timing::Clock_Ticks(); }
float Min_SS_ABM(float lhs,float rhs) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(lhs),_mm_set_ss(rhs))); }
float Camera_Ease_ABM(float progress) {
    const float epsilon=0.00001f; // 0x140852504
    const float rise=1.0f-0.75f;
    float span=rise+1.0f;span-=0.0f;
    const float denominator=epsilon>span?epsilon:Min_SS_ABM(2.0f,span);
    const float speed=2.0f/denominator;
    if(0.0f>progress) {
        float bottom=2.0f*0.0f;
        bottom=epsilon>bottom?epsilon:Min_SS_ABM(2.0f,bottom);
        float result=speed*progress;result*=progress;return result/bottom;
    }
    float base=speed*0.0f;base/=2.0f;
    if(progress<=rise) { progress-=0.0f;progress*=speed;return base+progress; }
    float value=rise-0.0f;value*=speed;base+=value;
    float fall=1.0f-rise;
    fall=epsilon>fall?epsilon:Min_SS_ABM(2.0f,fall);
    value=progress*progress;value/=2.0f;progress-=value;progress-=rise;
    value=(rise*rise)/2.0f;progress+=value;progress*=speed;progress/=fall;
    return base+progress;
}
I32 Camera_Player_Count_ABM() {
    return static_cast<I32>(static_cast<std::int64_t>(*::players::Primary_Field<UP, 0x8>()-*::players::Primary_Field<UP>())>>3);
}
}
namespace leaf {
void Update_Camera_And_Pending_Start_ABM(void* self,float time) {
    auto* state=static_cast<Camera_Update_ABM*>(self);
    if(state->Pending_Map) {
        if(state->Callback) {
            // Leaving consumes CL only. Pending state remains live across reset.
            reinterpret_cast<void(*)(U8)>(state->Callback)(1);
        }
        Initialize_Campaign_ABH(engine::modes::Manager_Field<void,0x0>(),state->Window,state->Pending_Map,0,1,nullptr);
        if(state->Difficulty<=2) GameMode_Set_Difficulty(engine::modes::Manager_Field<void,0x0>(),static_cast<I32>(state->Difficulty));
        if(state->Technology<=5) for(I32 i=0;i<Camera_Player_Count_ABM();++i) {
            void* player=::players::Native_Index_Lookup<void*(*)(void*,I32)>()(::players::Primary_Field<void>(),i);
            if(player) Set_Technology_Level_YD(player,static_cast<I32>(state->Technology),1,1);
        }
        state->Difficulty=0xffffffff;state->Technology=0xffffffff;state->Pending_Map=nullptr;return;
    }
    const float previous=state->Last_Time;
    if(previous==-1.0f) { state->Last_Time=time;return; }
    state->Last_Time=time;
    const float delta=time-previous;
    auto* manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
    U32 mode=static_cast<Camera_Game_Mode_ABM*>(manager->Mode)->Kind;
    float initial_zoom=*engine::config::Game_Constants_Field<float,0x1a4>();
    float initial_pitch=*engine::config::Game_Constants_Field<float,0x19c>();
    float final_zoom=initial_zoom*0.25f,final_pitch=initial_pitch*0.25f;
    if(state->Moving) {
        if(mode-2<=1) {
            U32 now=Time_ABM()-engine::timing::Clock_Origin();
            float elapsed=static_cast<float>(static_cast<U64>(now-state->Move_Start))/1000.0f;
            float duration=*engine::config::Game_Constants_Field<float,0x1bc>();
            float lead=*engine::config::Game_Constants_Field<float,0x1c0>();
            float progress=elapsed/duration;
            progress=0.0f>progress?0.0f:Min_SS_ABM(1.0f,progress);
            if(elapsed+lead>=duration) {
                if(!state->Fade_Started) {
                    state->Fade_Started=1;state->Fade_Time=now;
                    Start_Fade_RG(engine::ui::Modal_State(),lead*0.75f);
                } else {
                    Update_Modal_Effects_XN(engine::ui::Modal_State(),static_cast<float>(static_cast<U64>(now-state->Fade_Time))/1000.0f);
                    state->Fade_Time=now;
                }
            }
            float ease=Camera_Ease_ABM(progress);
            float remaining=(1.0f-ease)*state->Initial_Distance;
            float zoom=(1.0f-ease)*(initial_zoom-final_zoom)+final_zoom;
            state->Remaining=remaining;
            float z=state->Destination[2]-remaining*state->Direction[2];
            float y=state->Destination[1]-remaining*state->Direction[1];
            float x=state->Destination[0]-remaining*state->Direction[0];
            state->Position[2]=z;state->Position[1]=y;state->Position[0]=x;
            ::tiny::Set_Float_Field<0x4c>(engine::graphics::Galactic_Camera<void>(),zoom);
            float pitch=(final_pitch-initial_pitch)*ease+initial_pitch;
            ::tiny::Set_Float_Field<0x50>(engine::graphics::Galactic_Camera<void>(),pitch);
        } else {
            float distance=delta*state->Speed;
            float x=distance*state->Direction[0]+state->Position[0];
            float z=distance*state->Direction[2]+state->Position[2];
            float y=distance*state->Direction[1]+state->Position[1];
            state->Position[0]=x;state->Position[2]=z;state->Position[1]=y;
            state->Remaining-=distance;
        }
        // COMISS 5,remaining; JB skips on unordered, too.
        if(state->Remaining<=5.0f) { std::memcpy(state->Position,state->Destination,12);state->Moving=0; }
        manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
        if(manager) {
            // signature from call site 0x14044a862: rcx manager, EAX kind.
            if(Slot_ABM<I32(*)(void*)>(manager,28)(manager)==0) {
                auto* camera=engine::graphics::Galactic_Camera<Camera_Position_ABM>();
                std::memcpy(camera->Position,state->Position,12);
                reimpl::original<void(*)(void*)>(0x1403c2be0)(camera);
                Update_Camera_Transform_LS(engine::graphics::Galactic_Camera<void>());
            } else {
                manager=*engine::modes::Manager_Field<Mode_Manager_ABM*,0x38>();
                float position[2]{state->Position[0],state->Position[1]};
                // signature from call site 0x14044a8be: rcx manager,
                // XMM1 holds the Y temporary stored at rsp+0xe4; RDX is volatile.
                void* camera=Slot_ABM<void*(*)(void*,float)>(manager,61)(manager,position[1]);
                reimpl::original<void(*)(void*,const Camera_Pair_ABM*)>(0x1402d03d0)(camera,reinterpret_cast<const Camera_Pair_ABM*>(position));
            }
        } else {
            // The original also dereferences the null manager on this path.
            float position[2]{state->Position[0],state->Position[1]};
            void* camera=Slot_ABM<void*(*)(void*,float)>(manager,61)(manager,position[1]);
            reimpl::original<void(*)(void*,const Camera_Pair_ABM*)>(0x1402d03d0)(camera,reinterpret_cast<const Camera_Pair_ABM*>(position));
        }
    }
    if(delta!=0.0f && state->Flashing && state->Flash_Mode==2) {
        state->Flash_Remaining-=delta;
        if(state->Flash_Remaining<=0.0f) { state->Flashing=0;state->Flash_Mode=0;return; }
        state->Flash_Timer-=delta;
        if(state->Flash_Timer<=0.0f) {
            state->Flash_Index=static_cast<I32>(static_cast<U32>(state->Flash_Index)+1);
            state->Flash_Timer+=state->Flash_Interval;
            if(state->Flash_Index>=2) state->Flash_Index=0;
            auto& flash=state->Flash[state->Flash_Index];
            if(flash.Kind==0) Dispatch_Named_Action_CO(engine::ui::Command_Bar_At<void,0x140b27f60>(),flash.Name.c_str(),1,0.5f,3,nullptr);
            else Flash_Command_Component_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),flash.Name.c_str(),flash.Kind,flash.Index,nullptr,1,0);
        }
    }
}
REIMPL_REPLACE(0x14044a3f0,leaf::Update_Camera_And_Pending_Start_ABM);
}

namespace {
void Save_Dialog_ABM(UP callback,UP caption_key,U64 caption_length,UP left_key,U64 left_length,UP right_key,U64 right_length) {
    W right,center,left,caption;
    Wide_ABM(right,right_key,right_length);Wide_ABM(center,0x1407ff7e8,0);
    Wide_ABM(left,left_key,left_length);Wide_ABM(caption,caption_key,caption_length);
    Dialog_ABM(callback,caption,left,center,right);
    game_stl::Tidy(&caption);game_stl::Tidy(&left);game_stl::Tidy(&center);game_stl::Tidy(&right);
}
bool Reserved_Save_Name_ABM(const W& name) {
    if(name.Size==10 && std::memcmp(name.c_str(),L"[AutoSave]",20)==0) return true;
    return name.Size==11 && std::memcmp(name.c_str(),L"[QuickSave]",22)==0;
}
}
namespace engine::saves {
std::wstring Listed_Save_Basename(std::int32_t slot) {
    // Same registered accessor and UTF-8 conversion as Refresh_Save_Dialog_List_YB.
    game_stl::String basename;
    reimpl::original<void*(*)(void*,void*,int)>(0x140054c60)(&Metadata(),&basename,slot);
    struct Cleanup { game_stl::String* Text; ~Cleanup(){game_stl::Tidy(Text);} } cleanup{&basename};
    return foundation::UTF8_To_Wide({basename.c_str(),basename.Size});
}
bool Prepare_Manual_Save(const game_stl::WString& name) {
    const std::wstring_view edited(name.c_str(),name.Size);
    if(Reserved_Manual_Name(edited)) {
        leaf::Save_From_Name_Dialog_ABM(0); // use the normal reserved-name edit reset
        return false;
    }
    auto& state=Save_Dialog();
    const auto count=Metadata().Records.ActiveCount;
    if(count!=state.New_Slot || count<0) {
        Save_Dialog_ABM(0x1400e0aa0,0x140816a00,16,0x1407fff88,14,0x1407ff7e8,0);
        return false;
    }
    const auto target=Resolve_Dialog_Target(edited,count,Listed_Save_Basename);
    state.Replace_Slot=target.Slot;
    leaf::Assign_Wide_Text_TC(&Pending_Title(),target.Name.c_str(),target.Name.size());
    if(target.Slot==state.New_Slot) return true;
    Save_Dialog_ABM(0x1400df8c0,0x140816a28,17,0x1408030a0,15,0x140803080,14);
    return false;
}
}
namespace leaf {
void Save_From_Name_Dialog_ABM(U8 confirmed) {
    W title;Empty_Wide_ABM(title);
    S key;
    if(confirmed && engine::saves::Save_Dialog().Confirmation && !Campaign_Mode_ABM()) {
        // Bind the deferred write to the requested target even if the edit control changes.
        const auto& pending=engine::saves::Pending_Title();
        Assign_Wide_Text_TC(&title,pending.c_str(),pending.Size);
    } else {
        Heap_Text_ABM(key,0x140816908,23);
        Get_Gadget_Wide_Name_TY(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Save_Dialog().Dialog,reinterpret_cast<const std::string*>(&key),&title);
        game_stl::Tidy(&key);
    }
    if(Reserved_Save_Name_ABM(title) || (!Campaign_Mode_ABM() && engine::saves::Reserved_Manual_Name({title.c_str(),title.Size}))) {
        W blank;Wide_ABM(blank,0x1407ff7e8,0);
        Heap_Text_ABM(key,0x140816908,23);
        Set_Named_Control_Text_UC(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Save_Dialog().Dialog,&key,&blank);
        game_stl::Tidy(&key);game_stl::Tidy(&blank);
        game_stl::Tidy(&title);return;
    }
    if(title.Size==0) {
        Heap_Text_ABM(key,0x140816908,23);
        Select_Named_Gadget_PC(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Save_Dialog().Dialog,&key,1);
        game_stl::Tidy(&key);
        Save_Dialog_ABM(0x1400e0aa0,0x1408169d0,20,0x1407fff88,14,0x1407ff7e8,0);
        game_stl::Tidy(&title);return;
    }
    Heap_Text_ABM(key,0x1408153e8,18);
    I32 selected=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Save_Dialog().Dialog,&key);
    game_stl::Tidy(&key);
    if(!engine::saves::Save_Dialog().Confirmation) engine::saves::Save_Dialog().Replace_Slot=selected;
    Assign_Wide_Text_TC(&engine::saves::Pending_Title(),title.c_str(),title.Size);
    if(!confirmed && engine::saves::Save_Dialog().Replace_Slot!=engine::saves::Save_Dialog().New_Slot) {
        Save_Dialog_ABM(0x1400df8c0,0x140816a28,17,0x1408030a0,15,0x140803080,14);
        game_stl::Tidy(&title);return;
    }
    if(Campaign_Mode_ABM()) {
        reimpl::original<void(*)()>(0x1400dd690)();
        void* event=nullptr;
        if(void* memory=game_stl::Game_New(0x70)) event=reimpl::original<void*(*)(void*)>(0x14048fa80)(memory);
        reimpl::original<U64(*)(void*,I32,void*)>(0x14048fc50)(event,engine::saves::Save_Dialog().Replace_Slot,&engine::saves::Pending_Title());
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
        game_stl::Tidy(&title);return;
    }
    reimpl::original<void(*)()>(0x1400dd690)();
    U8 saved=Save_Game_ABH(&engine::saves::Metadata(),reinterpret_cast<void*>(static_cast<UP>(static_cast<U32>(engine::saves::Save_Dialog().Replace_Slot))),&engine::saves::Pending_Title());
    if(engine::ui::Deferred_Dialog().Active) Cancel_Deferred_Entry_QX();
    Save_Dialog_ABM(0x1400e0aa0,saved?0x140802768:0x140816a00,saved?13:16,0x1407fff88,14,0x1407ff7e8,0);
    S sound;
    if(saved) Heap_Text_ABM(sound,0x1408054b8,17);
    else { sound.Pointer=nullptr;sound.Size=0;sound.Capacity=15;Assign_String_TA(&sound,"GUI_Text_Hint_SFX",17); }
    Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);
    game_stl::Tidy(&sound);
    U32 now=Time_ABM();
    Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),now-engine::timing::Clock_Origin(),*engine::simulation::Synchronizer_Field<U32,0x0>(),3);
    game_stl::Tidy(&title);
}
REIMPL_REPLACE(0x1400dfcd0,leaf::Save_From_Name_Dialog_ABM);
}
