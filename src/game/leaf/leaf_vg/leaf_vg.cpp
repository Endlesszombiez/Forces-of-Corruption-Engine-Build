#include "game/modes/collision_grid.hpp"
#include "game/ui/land_auto_resolve.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/players/index_lookup.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/ime_locale_indicator.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_shadow_resources.hpp"
// Original names unknown. Layouts and call order recovered from the assigned disassembly.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include <cstddef>
#include <cstring>
#include <cmath>
#include <cwchar>
#include <bit>

namespace {
#define CHECK(T,F,O) static_assert(offsetof(T,F)==O)
using String=game_stl::String;
using WString=game_stl::WString;
const std::string* Key_VG(const String& s) { return reinterpret_cast<const std::string*>(&s); }
// Literal-copy constructors in the original sometimes deliberately use heap storage
// for names shorter than the allocation capacity. Preserve their sizes including
// an embedded trailing NUL counted in Size.
String Literal_VG(std::uintptr_t va, std::uint64_t size, bool heap=true) {
    String s;
    s.Size=size; s.Capacity=heap?31:15;
    if(heap) { s.Pointer=static_cast<char*>(game_stl::Game_New(32)); std::memcpy(s.Pointer,reimpl::at<const char>(va),size); s.Pointer[size]=0; }
    else { std::memcpy(s.Buffer,reimpl::at<const char>(va),size); s.Buffer[size]=0; }
    return s;
}
void* Dialog_Manager_VG() { return engine::ui::Primary_GUI_Field<void,0>(); }
void Hide_Close_VG(std::int32_t id) {
    auto key=Literal_VG(0x1407ffb28,23);
    leaf::Set_Gadget_Visible_NY(Dialog_Manager_VG(),id,Key_VG(key),0);
    game_stl::Tidy(&key);
}
struct Game_Mode_VG { void** Vtable; std::uint32_t Unknown08, Mode; void* Unknown10; void* Objects; };
CHECK(Game_Mode_VG,Vtable,0); CHECK(Game_Mode_VG,Mode,0xc); CHECK(Game_Mode_VG,Objects,0x18);
struct Story_Event_VG { std::uint8_t Unknown[0x18]; String Name; std::uint32_t Unknown38, Reward; std::uint8_t Unknown40[0x10]; String Parameter; };
CHECK(Story_Event_VG,Name,0x18); CHECK(Story_Event_VG,Reward,0x3c); CHECK(Story_Event_VG,Parameter,0x50);
struct Story_Source_VG { std::uint8_t Unknown[0x18]; String Name; std::uint8_t Unknown38[0x240]; String Goal; };
CHECK(Story_Source_VG,Name,0x18); CHECK(Story_Source_VG,Goal,0x278);
struct Registry_Node_VG { Registry_Node_VG *Left,*Parent,*Right; std::uint8_t Color,Nil,Unknown1a[6]; std::uint64_t Key; void* Value; };
CHECK(Registry_Node_VG,Left,0); CHECK(Registry_Node_VG,Parent,8); CHECK(Registry_Node_VG,Right,0x10); CHECK(Registry_Node_VG,Color,0x18); CHECK(Registry_Node_VG,Nil,0x19); CHECK(Registry_Node_VG,Value,0x28); static_assert(sizeof(Registry_Node_VG)==0x30);
struct Shadow_Registry_VG { Registry_Node_VG* Head; std::uint64_t Count; void* First; void* Last; std::uint64_t Unknown20; std::uint16_t Flags; std::uint8_t Unknown2a[6]; String Name; };
CHECK(Shadow_Registry_VG,Head,0); CHECK(Shadow_Registry_VG,Count,8); CHECK(Shadow_Registry_VG,First,0x10); CHECK(Shadow_Registry_VG,Last,0x18); CHECK(Shadow_Registry_VG,Flags,0x28); CHECK(Shadow_Registry_VG,Name,0x30);
CHECK(Shadow_Registry_VG,Unknown20,0x20);
struct Localization_Row_VG { std::uint32_t Checksum,Padding; String Key,Comment; std::uint64_t Index; WString Translations[11]; };
CHECK(Localization_Row_VG,Checksum,0); CHECK(Localization_Row_VG,Key,8); CHECK(Localization_Row_VG,Comment,0x28); CHECK(Localization_Row_VG,Index,0x48); CHECK(Localization_Row_VG,Translations,0x50); static_assert(sizeof(Localization_Row_VG)==0x1b0);
void Next_Line_VG(const wchar_t* text,std::int32_t length,std::int32_t& index) {
    if(text[index]==9) { do { ++index; if(index>=length)return; } while(text[index]==9); }
    while(text[index]!=13 && text[index]!=10) { ++index; if(index>=length)return; }
    if(text[index]==13)++index;
    if(text[index]==10)++index;
}
// Complete 0xb0-byte spatial query from constructor 0x140440be0; call sites
// modify only State, Position, Radius and the byte at +0x5e.
struct Spatial_Query_VG { std::uint8_t Unknown[0x20]; std::uint32_t State; float Position[3]; std::uint8_t Unknown30[0x18]; float Radius; std::uint8_t Unknown4c[0x12]; std::uint8_t Preview; std::uint8_t Unknown5f[0x51]; };
CHECK(Spatial_Query_VG,State,0x20); CHECK(Spatial_Query_VG,Position,0x24); CHECK(Spatial_Query_VG,Radius,0x48); CHECK(Spatial_Query_VG,Preview,0x5e); static_assert(sizeof(Spatial_Query_VG)==0xb0);
struct Spatial_Object_VG { std::uint8_t Unknown[0x84]; float Orientation[3]; };
CHECK(Spatial_Object_VG,Orientation,0x84);
}
namespace leaf {
void Initialize_Retry_Dialog_VG() {
    if(*reimpl::at<std::uint8_t>(0x140a62152)==1)return;
    auto name=Literal_VG(0x1408168d8,16);
    *reimpl::at<std::uint32_t>(0x140a11bc8)=Create_Named_Dialog_UZ(Dialog_Manager_VG(),&name,reimpl::at<void>(0x1400dcc40),0,1,1.0f,1);
    game_stl::Tidy(&name);
    Hide_Close_VG(*reimpl::at<std::int32_t>(0x140a11bc8));
    if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) Reset_State_Block(engine::camera::Motion_Field<void,0x0>());
    *reimpl::at<std::uint8_t>(0x140a62152)=1;
}
REIMPL_REPLACE(0x1400dca70,leaf::Initialize_Retry_Dialog_VG);
void Show_Internet_Wait_Dialog_VG(void* text,std::uint32_t delay,std::uint32_t mode) {
    auto* input=static_cast<WString*>(text);
    if(*reimpl::at<std::uint8_t>(0x140a61ed8)!=1 || !engine::ui::Find_Visible_Dialog_By_Id(Dialog_Manager_VG(),*reimpl::at<std::int32_t>(0x140a11510))) {
        auto name=Literal_VG(0x140806328,24);
        *reimpl::at<std::uint32_t>(0x140a11510)=Create_Named_Dialog_UZ(Dialog_Manager_VG(),&name,reimpl::at<void>(0x1400a78e0),0,1,1.0f,1);
        game_stl::Tidy(&name); Hide_Close_VG(*reimpl::at<std::int32_t>(0x140a11510));
        if(input->Size) {
            WString copy; copy.Pointer=nullptr;copy.Size=0;copy.Capacity=7;
            Assign_Wide_Text_TC(&copy,input->c_str(),std::wcslen(input->c_str()));
            auto key=Literal_VG(0x1408049a0,11,false);
            Set_Gadget_Text_NY(Dialog_Manager_VG(),*reimpl::at<std::int32_t>(0x140a11510),Key_VG(key),&copy);
            game_stl::Tidy(&key);game_stl::Tidy(&copy);
        }
        *reimpl::at<std::uint32_t>(0x140a61edc)=delay;*reimpl::at<std::uint32_t>(0x140a61ee4)=mode;
        // IAT 0x1407fd900: timeGetTime, no arguments, EAX consumed.
        *reimpl::at<std::uint32_t>(0x140a61ee0)=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
        *reimpl::at<std::uint8_t>(0x140a61ed8)=1;
    }
    leaf::Tidy_WString_Member_Entry(text);
}
REIMPL_REPLACE(0x1400a7570,leaf::Show_Internet_Wait_Dialog_VG);
void Show_Droid_Log_Dialog_VG() {
    if(engine::ui::Droid_Log().Active==1)return;
    auto* mode=*engine::modes::Manager_Field<Game_Mode_VG*,0x38>();if(!mode)return;
    // signature from call site 0x14009ca19: RCX receiver only; EAX tested, slot 28.
    if(reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode))return;
    auto name=Literal_VG(0x140805be8,13,false);
    engine::ui::Droid_Log().Dialog=Create_Named_Dialog_UZ(Dialog_Manager_VG(),&name,reimpl::at<void>(0x14009cfd0),0,1,1.0f,1);
    game_stl::Tidy(&name);Hide_Close_VG(engine::ui::Droid_Log().Dialog);
    engine::ui::Droid_Log().Active=1;*engine::ui::Panel_Phase_Field<std::uint32_t>()=0;
    const std::uintptr_t names[]={0x1408056e0,0x1408056f8,0x140805710,0x140805728};
    const std::uint64_t sizes[]={19,20,19,24};
    for(int i=0;i<4;++i) {
        auto key=Literal_VG(names[i],sizes[i]);
        engine::ui::Set_Named_Listbox_Visible_Count(Dialog_Manager_VG(),engine::ui::Droid_Log().Dialog,&key,1);
        game_stl::Tidy(&key);
    }
    auto key=Literal_VG(0x1408056e0,19);Dispatch_Gadget_Flag21_BS(Dialog_Manager_VG(),engine::ui::Droid_Log().Dialog,Key_VG(key),1);game_stl::Tidy(&key);
    Refresh_Droid_Dialog_UV();
    if((*engine::modes::Manager_Field<Game_Mode_VG*,0x38>())->Mode==0 && !*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) { *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1;*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0; }
}
REIMPL_REPLACE(0x14009c9f0,leaf::Show_Droid_Log_Dialog_VG);
// Callback pointer at 0x140850d58. Callee 0x1401d2fc0 ignores all inputs.
void Rebuild_Optional_Control_Text_VG(void* self,std::uintptr_t,const float* primary,const float* secondary) {engine::ui::Rebuild_IME_Locale_Text(self,0,primary,secondary);}

REIMPL_REPLACE(0x1401f85a0,leaf::Rebuild_Optional_Control_Text_VG);
void* Create_Remove_Story_Goal_Event_VG(void* self,void* source,std::int32_t trigger) {
    auto* event=static_cast<Story_Event_VG*>(Create_Story_Event_QH(0x22));auto* from=static_cast<Story_Source_VG*>(source);
    String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
    Assign_String_TA(&name,from->Name.c_str(),std::strlen(from->Name.c_str()));
    if(name.Capacity-name.Size>=1) {auto size=name.Size++;auto* data=const_cast<char*>(name.c_str());data[size]='a';data[size+1]=0;}
    else Grow_String_Append_SW(&name,1,0,"a",1);
    if(&event->Name!=&name)Assign_String_TA(&event->Name,name.c_str(),name.Size);
    leaf::Debug_Printf_RZ("___________ Event %s, Type STORY_TRIGGER\n",event->Name.c_str());
    Add_Random_Trigger_Prerequisite_UX(self,event,static_cast<std::int32_t>(static_cast<std::uint32_t>(trigger)+1));
    String goal;leaf::Copy_String_Construct(&goal,&from->Goal);event->Reward=0x2c;
    if(&event->Parameter!=&goal)Assign_String_TA(&event->Parameter,goal.c_str(),goal.Size);
    leaf::Debug_Printf_RZ("\t\t\tReward type REMOVE_STORY_GOAL, Param1 %s\n\n",goal.c_str());
    game_stl::Tidy(&goal);game_stl::Tidy(&name);return event;
}
REIMPL_REPLACE(0x1404be210,leaf::Create_Remove_Story_Goal_Event_VG);
std::int32_t Initialize_Shadow_Registry_VG() {
    engine::graphics::Clear_Shadow_Materials(*engine::graphics::Shadow_Materials());
    return 0;
}
REIMPL_REPLACE(0x140018440,leaf::Initialize_Shadow_Registry_VG);
std::uint32_t Load_Localization_Table_VG(void* self,const char* filename,void* output) {
    alignas(FileClass) std::uint8_t file_storage[sizeof(FileClass)];
    auto& file=*::new (static_cast<void*>(file_storage)) FileClass(filename);
    if(!file.FileClass::Open_Name(filename,0,false,false)){file.FileClass::~FileClass();return 0;}
    const auto bytes=static_cast<std::int64_t>(file.FileClass::Size());
    // Original Size uses movsxd on EAX (retain sign extension before SHR).
    const auto signed_bytes=static_cast<std::int64_t>(static_cast<std::int32_t>(bytes));
    const auto count=static_cast<std::uint64_t>(signed_bytes)>>1;
    auto* data=reimpl::original<wchar_t*(*)(std::uint64_t)>(0x140769c9c)(count+1>0x7fffffffffffffffULL?~std::uint64_t{0}:(count+1)*2);
    file.FileClass::Read(data,static_cast<std::uint32_t>(signed_bytes));file.FileClass::Close();
    std::int32_t cursor=1;std::uint8_t newline,quoted=0;WString field;field.Pointer=nullptr;field.Size=0;field.Capacity=7;
    for(int i=0;i<24;++i)Parse_Wide_Table_Field_SN(self,data,static_cast<std::int32_t>(count),&cursor,&field,&newline,&quoted);
    Next_Line_VG(data,static_cast<std::int32_t>(count),cursor);
    reimpl::original<void(*)(void*)>(0x1401fdcf0)(output);
    auto* rows=static_cast<game_stl::Vector<Localization_Row_VG>*>(output);
    bool more=true;
    do {
        Localization_Row_VG row;row.Checksum=0;row.Key.Pointer=nullptr;row.Key.Size=0;row.Key.Capacity=15;row.Comment.Pointer=nullptr;row.Comment.Size=0;row.Comment.Capacity=15;row.Index=0;
        for(auto& text:row.Translations){text.Pointer=nullptr;text.Size=0;text.Capacity=7;}
        Parse_Localization_Row_UX(self,data,static_cast<std::int32_t>(count),&cursor,&row);
        Next_Line_VG(data,static_cast<std::int32_t>(count),cursor);
        if(row.Key.Size) {
            if(rows->Last!=rows->End){Copy_Text_Record_KP(rows->Last,&row);rows->Last+=1;}
            else Insert_Text_Record_SI(rows,rows->Last,&row);
        }
        if(cursor>=static_cast<std::int32_t>(count))more=false;
        for(int i=10;i>=0;--i)game_stl::Tidy(&row.Translations[i]);
        game_stl::Tidy(&row.Comment);game_stl::Tidy(&row.Key);
    }while(more);
    game_stl::Game_Delete(data,0);game_stl::Tidy(&field);file.FileClass::~FileClass();return 1;
}
REIMPL_REPLACE(0x1401fc040,leaf::Load_Localization_Table_VG);
std::uint32_t Check_Spatial_Collision_Peers_VG(void* self,void* object,const float* start,const float* target,void* spatial,float* output) {
    Spatial_Query_VG query;Construct_Spatial_State_KL(&query,object);
    query.Position[0]=start[0];query.Position[1]=start[1];query.Position[2]=start[2];query.State=1;
    query.Radius=reimpl::original<float(*)(void*,void*)>(0x140440f30)(Get_Singleton_Token_TY(),object);query.Preview=1;Reset_Movement_Previews_UT(&query);
    bool result=false;
    if(Find_Ring_Position_NR(Get_Singleton_Token_TY(),&query,output)) {
        const float x=output[0]-start[0],y=output[1]-start[1],z=output[2]-start[2];
        if(!(foundation::Square_Root((x*x+y*y)+z*z)>*engine::config::Game_Constants_Field<float,0x14e8>())) {
            if(!spatial) {
                auto* mode=*engine::modes::Manager_Field<Game_Mode_VG*,0x38>();
                // signature from call site 0x140679b96: RCX receiver, slot 71; RAX pointer.
                void* manager=reinterpret_cast<void*(*)(void*)>(mode->Vtable[71])(mode);
                if(manager){auto* found=::leaf::Find_Element_By_Key_Int_20_Entry(manager,16);if(found)spatial=reimpl::original<void*(*)(void*)>(0x1405d7ee0)(found);}
            }
            game_stl::Vector<std::uint32_t> ids{};
            if(spatial) {
                float position[2]={output[0],output[1]},extent[2]={};
                reimpl::original<void(*)(void*,float*,float*)>(0x140396850)(object,&extent[0],&extent[1]);
                float direction[2]={output[0]-target[0],output[1]-target[1]};
                if(direction[0]*direction[0]+direction[1]*direction[1]==0.0f) {float fallback[2];auto* p=Degrees_To_Cos_Sin_LB_Entry(static_cast<Spatial_Object_VG*>(object)->Orientation,fallback);direction[0]=p[0];direction[1]=p[1];}
                const float length=foundation::Square_Root(direction[1]*direction[1]+direction[0]*direction[0]);
                if(static_cast<double>(length)>0.0){const float reciprocal=1.0f/length;direction[0]*=reciprocal;direction[1]*=reciprocal;}
                float perpendicular[2]={-direction[1],direction[0]};float shape[10];
                Construct_Four_Pairs_BS(shape,position,extent,direction,perpendicular);Find_Intersecting_Spatial_Ids_UM(spatial,shape,&ids);
            }
            result=true;
            for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids.Last-ids.First);++i) {
                auto* mode=*engine::modes::Manager_Field<Game_Mode_VG*,0x38>();
                void* peer=::collision::Find_Object_By_Id(mode->Objects,ids.First[i]);
                if(peer && !Reject_Collision_Peer_VA(self,peer,1)){result=false;break;}
            }
            if(ids.First)game_stl::Free_Storage(&ids);
        }
    }
    Destroy_Path_Storage_UP(&query);return result?1U:0U;
}
REIMPL_REPLACE(0x140679aa0,leaf::Check_Spatial_Collision_Peers_VG);
}

#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
namespace {
struct Battle_Ids_VG { std::int32_t Planet,Invader,Defender; };
CHECK(Battle_Ids_VG,Planet,0); CHECK(Battle_Ids_VG,Invader,4); CHECK(Battle_Ids_VG,Defender,8);
struct Faction_VG { std::uint8_t Unknown[0x68]; WString Name; std::uint8_t Unknown88[0xd0]; String Icon; };
CHECK(Faction_VG,Name,0x68);CHECK(Faction_VG,Icon,0x158);
struct Battle_Player_VG { std::uint8_t Unknown[0x68]; Faction_VG* Faction; };
CHECK(Battle_Player_VG,Faction,0x68);
struct Planet_Type_VG { std::uint8_t Unknown[0x140]; WString Name; };
CHECK(Planet_Type_VG,Name,0x140);
struct Battle_Planet_VG { std::uint8_t Unknown[0x298]; Planet_Type_VG* Type; };
CHECK(Battle_Planet_VG,Type,0x298);
}
namespace leaf {
void Show_Auto_Resolve_Dialog_VG(std::uint8_t defer) {
    auto objects=[](){return (*engine::modes::Manager_Field<Game_Mode_VG*,0x38>())->Objects;};
    if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {Activate_State_Six_SG(objects());return;}
    const bool lite=*reimpl::at<std::uint8_t>(0x140a10fec)!=0;
    auto name=Literal_VG(lite?0x1408046d0:0x1408046f0,lite?28:23);
    engine::ui::Land_Auto_Resolve().Dialog=Create_Named_Dialog_UZ(Dialog_Manager_VG(),&name,reimpl::at<void>(0x140083df0),0,1,1.0f,1);
    game_stl::Tidy(&name);Hide_Close_VG(engine::ui::Land_Auto_Resolve().Dialog);
    auto advanced=Literal_VG(0x140804708,25);
    Dispatch_Gadget_Flag22_BS(Dialog_Manager_VG(),engine::ui::Land_Auto_Resolve().Dialog,Key_VG(advanced),*reimpl::at<std::uint8_t>(0x140a10fec)==0);
    game_stl::Tidy(&advanced);
    *reimpl::at<std::uint32_t>(0x140a61c18)=0;*reimpl::at<std::uint32_t>(0x140a61c1c)=0;
    Refresh_Auto_Resolve_Forces_TT();
    auto* battle=static_cast<Battle_Ids_VG*>(Get_Item_470_If_Count_Positive_Entry(objects()));
    auto set_text=[](String& key,void* text) {Set_Gadget_Text_NY(Dialog_Manager_VG(),engine::ui::Land_Auto_Resolve().Dialog,Key_VG(key),text);};
    if(battle) {
        auto* defender=::players::Native_Index_Lookup<Battle_Player_VG*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),battle->Defender);
        auto* invader=::players::Native_Index_Lookup<Battle_Player_VG*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),battle->Invader);
        if(defender && invader) {
            if(Current_Pointer(::players::Primary_Field<void>())==defender || Current_Pointer(::players::Primary_Field<void>())==invader) {
                auto key=Literal_VG(0x140804728,22);
                auto* planet=static_cast<Battle_Planet_VG*>(::collision::Find_Object_By_Id(objects(),static_cast<std::uint32_t>(battle->Planet)));
                set_text(key,&planet->Type->Name);game_stl::Tidy(&key);
                auto* faction=defender->Faction;
                if(faction) {
                    float color[4];Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(faction,0)));color[3]=1.0f;
                    auto image=[&](Faction_VG* f,std::uintptr_t key_va,std::uint64_t size,bool direct) {
                        String icon;icon.Pointer=nullptr;icon.Size=0;icon.Capacity=15;
                        Assign_String_TA(&icon,f->Icon.c_str(),std::strlen(f->Icon.c_str()));
                        String image_key;
                        if(direct){image_key.Pointer=nullptr;image_key.Size=0;image_key.Capacity=15;Assign_String_TA(&image_key,reimpl::at<const char>(key_va),size);}
                        else image_key=Literal_VG(key_va,size);
                        Set_Gadget_Image_By_Name_BS(Dialog_Manager_VG(),engine::ui::Land_Auto_Resolve().Dialog,Key_VG(image_key),Key_VG(icon),color,2,1);
                        game_stl::Tidy(&image_key);game_stl::Tidy(&icon);
                    };
                    image(faction,0x140804740,17,false);
                    key=Literal_VG(0x140804758,25);set_text(key,&faction->Name);game_stl::Tidy(&key);
                    faction=invader->Faction;
                    if(faction) {
                        std::memcpy(color,Select_Field_By_Current(faction,0),16);color[3]=1.0f;
                        image(faction,0x140804778,16,true);
                        key.Pointer=nullptr;key.Size=0;key.Capacity=15;Assign_String_TA(&key,"IDC_TEXT_INVADING_FORCES",24);
                        set_text(key,&faction->Name);game_stl::Tidy(&key);
                    }

                }
            } else {
                const std::uintptr_t keys[]={0x140804728,0x140804758,0x140804790};
                const std::uint64_t sizes[]={22,25,24};
                for(int i=0;i<3;++i) {
                    WString empty;empty.Pointer=nullptr;empty.Size=0;empty.Capacity=7;
                    Assign_Wide_Text_TC(&empty,L"",0);
                    String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;Assign_String_TA(&key,reimpl::at<const char>(keys[i]),sizes[i]);
                    set_text(key,&empty);game_stl::Tidy(&key);game_stl::Tidy(&empty);
                }
                String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15;Assign_String_TA(&key,"IDC_WITHDRAW_BUTTON",19);
                Set_Gadget_Visible_NY(Dialog_Manager_VG(),engine::ui::Land_Auto_Resolve().Dialog,Key_VG(key),0);game_stl::Tidy(&key);
            }
        }
    }
    engine::ui::Land_Auto_Resolve().Active=1;if(!defer)Activate_State_Six_SG(objects());
}
REIMPL_REPLACE(0x140082fe0,leaf::Show_Auto_Resolve_Dialog_VG);
}

#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
struct Movement_State_VG {
    std::uint8_t Unknown[0x48];std::uint32_t State;std::uint8_t Unknown4c[0xa0];float Speed;
    std::uint8_t Unknownf0[0x80];float DestinationX;std::uint8_t Unknown174[0xc];float DestinationY;
    std::uint8_t Unknown184[0x1c];float OriginX;std::uint8_t Unknown1a4[0xc];float OriginY;
    std::uint8_t Unknown1b4[0xb4];float Heading[3];std::uint8_t Unknown274[0x44];float TurnFraction;
};
CHECK(Movement_State_VG,State,0x48);CHECK(Movement_State_VG,Speed,0xec);CHECK(Movement_State_VG,DestinationX,0x170);CHECK(Movement_State_VG,DestinationY,0x180);CHECK(Movement_State_VG,OriginX,0x1a0);CHECK(Movement_State_VG,OriginY,0x1b0);CHECK(Movement_State_VG,Heading,0x268);CHECK(Movement_State_VG,TurnFraction,0x2b8);
struct Movement_Type_VG { std::uint8_t Unknown[0xd2];std::uint8_t Turning;std::uint8_t Unknownd3[0x15a1];float TurnScale,TurnMinimum,TurnMaximum; };
CHECK(Movement_Type_VG,Turning,0xd2);CHECK(Movement_Type_VG,TurnScale,0x1674);CHECK(Movement_Type_VG,TurnMinimum,0x1678);CHECK(Movement_Type_VG,TurnMaximum,0x167c);
struct Movement_Object_VG {std::uint8_t Unknown[0x78];float Position[3],Orientation[3];std::uint8_t Unknown90[0x18];Movement_State_VG* Movement;std::uint8_t Unknownb0[0x1e8];Movement_Type_VG* Type;};
CHECK(Movement_Object_VG,Position,0x78);CHECK(Movement_Object_VG,Orientation,0x84);CHECK(Movement_Object_VG,Movement,0xa8);CHECK(Movement_Object_VG,Type,0x298);
struct Movement_Controller_VG {void** Vtable;std::uint8_t Unknown08[0x20];Movement_Object_VG* Object;};
CHECK(Movement_Controller_VG,Vtable,0);CHECK(Movement_Controller_VG,Object,0x28);
struct Movement_Path_VG {std::uint8_t Unknown[0x18];std::uint8_t Lengths[0x44];std::uint8_t IgnoreGrid;std::uint8_t Unknown5d[3];std::uint32_t Index;std::uint8_t Unknown64[8];std::uint8_t Turning,Active;};
CHECK(Movement_Path_VG,Lengths,0x18);CHECK(Movement_Path_VG,IgnoreGrid,0x5c);CHECK(Movement_Path_VG,Index,0x60);CHECK(Movement_Path_VG,Turning,0x6c);CHECK(Movement_Path_VG,Active,0x6d);
float Sqrt_VG(float value){return foundation::Square_Root(value);}
double Abs_VG(double value){return foundation::Absolute(value);}
// Two Newton iterations, preserving the original multiply/subtract order.
void Normalize_Fast_VG(float* v, bool y_first=false) {
    float squared=y_first?(v[1]*v[1]+v[0]*v[0])+v[2]*v[2]:(v[0]*v[0]+v[1]*v[1])+v[2]*v[2];
    if(squared>0.0f) {
        const float half=squared*0.5f;
        float estimate=std::bit_cast<float>(0x5f375a86U-static_cast<std::uint32_t>(std::bit_cast<std::int32_t>(squared)>>1));
        float product=half*estimate;product*=estimate;estimate*=1.5f-product;
        product=half*estimate;product*=estimate;estimate=(1.5f-product)*estimate;
        v[0]*=estimate;v[1]*=estimate;v[2]*=estimate;
    }
}
}
namespace leaf {
bool Advance_Movement_Along_Path_VG(void* self) {
    auto* controller=static_cast<Movement_Controller_VG*>(self);
    auto* movement=controller->Object->Movement;auto* type=controller->Object->Type;
    auto* path=static_cast<Movement_Path_VG*>(collision::Collision_Last_Ticket(movement));
    movement->TurnFraction=0;
    const float base_speed=collision::Collision_Type_Speed(type,controller->Object);
    const float time=Scaled_Field_38C_By_Mode(type);
    // signature from call site 0x1406208d3: RCX receiver, slot 92, XMM0 read.
    const float acceleration=reinterpret_cast<float(*)(void*)>(controller->Vtable[92])(self);
    if(base_speed==0.0f)return true;
    auto set_state=[&](){tiny::Set_Dword_Field<0x48>(movement,20);};
    if(path && !path->Active)set_state();
    if(Update_Path_Speed_VA(self))return true;
    const float initial_speed=movement->Speed;const float ratio=initial_speed/base_speed;
    auto kind=[&](){return ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(controller->Object));};
    if(kind()==2 || kind()==0x42 || kind()==0x43) {
        float value=0;
        if(ratio>0.0f)value=Movement_Time_Factor_PT(type,controller->Object)*ratio;
        else if(movement->State==20)value=1.0f;
        reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b70)(controller->Object,value,0);
    }
    float secondary_budget=0,primary_budget=time;
    if(controller->Object->Type->Turning) {
        float heading[3]={movement->Heading[0],movement->Heading[1],movement->Heading[2]},current[4],difference[4];
        Subtract_Euler_Once_CE(Compute_Current_Path_Heading_UR(self,current,0),difference,heading);
        const float angle=::Wrap_Degrees_180(difference[2]);
        const float scale=type->TurnScale,minimum=type->TurnMinimum,maximum=type->TurnMaximum;
        const float value=(static_cast<float>(Abs_VG(static_cast<double>(angle)))/scale)*ratio;
        const float limited=minimum>value?minimum:(maximum<value?maximum:value);
        secondary_budget=limited*time;
    }
    const std::uint32_t state=movement->State;
    if(((state-18U)&0xfffffffdU)==0)primary_budget=ratio*time;
    reimpl::original<void(*)(void*)>(0x14042c270)(controller->Object);
    bool exhausted=false,first_path=true;
    float remaining=initial_speed;
    auto blocked=[&](){
        auto* mode=*engine::modes::Manager_Field<Game_Mode_VG*,0x38>();
        // signature from call site 0x1406210fa: RCX receiver, slot 70, RAX read.
        void* grid=reinterpret_cast<void*(*)(void*)>(mode->Vtable[70])(mode);
        if(grid)Create_Indexed_Collision_UC(grid,controller->Object);
    };
    auto move=[&](const float* position){
        // signature from call sites 0x14062104d/1075/1202: RCX receiver,
        // RDX position; slot 95, no result consumed.
        reinterpret_cast<void(*)(void*,const float*)>(controller->Vtable[95])(self,position);
    };
    for(;;) {
        if(initial_speed==0.0f)return true;
        float position[3]={controller->Object->Position[0],controller->Object->Position[1],controller->Object->Position[2]};
        const float x=position[0],y=position[1];
        if(!path || reimpl::original<bool(*)(void*)>(0x1405c5910)(path) || !path->Active) {
            auto* previous=reimpl::original<Movement_Path_VG*(*)(void*)>(0x140556960)(movement);
            if(!previous || !previous->Active || state==20) {
                set_state();float direction[3]={movement->DestinationX-movement->OriginX,movement->DestinationY-movement->OriginY,0};
                Normalize_Vector3_Fast_BP(direction);
                position[0]+=direction[0]*remaining;position[1]+=direction[1]*remaining;position[2]+=direction[2]*remaining;
                if((path && path->IgnoreGrid) || Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),controller->Object,position,0))move(position);
                else blocked();return true;
            }
            first_path=false;
            reimpl::original<void(*)(void*,void*)>(0x140557b10)(movement,controller->Object);path=previous;
        }
        float delta[3]={};if(!Get_Path_Segment_Delta(path,path->Index,delta))return true;
        delta[2]=0;Normalize_Fast_VG(delta,true);
        float bisector[4];behaviors::Locomotor_Path_Bisector(path,bisector,controller->Object);
        const float dot=bisector[2]*(x-bisector[0])+bisector[3]*(y-bisector[1]);
        if(!((-0x1.0624dd2f1a9fcp-10)>static_cast<double>(dot))) {Advance_Progress_SG(path);continue;}
        if(primary_budget>0.0f && first_path) {
            float heading[4];Compute_Current_Path_Heading_UR(self,heading,0);Turn_Object_Using_Angle_Budget_CS(self,heading,&primary_budget);
            if(primary_budget>0.0f && !path->Turning)path->Turning=1;
            if(time>0.0f)movement->TurnFraction=(time-primary_budget)/time;
        }
        if(secondary_budget>0.0f && first_path) {float heading[4];Compute_Current_Path_Heading_UR(self,heading,1);Turn_Controller_Using_Angle_Budget_CS(self,heading,&secondary_budget);}
        float orientation[3]={controller->Object->Orientation[0],controller->Object->Orientation[1],controller->Object->Orientation[2]};
        float direction[3],flat_delta[3]={delta[0],delta[1],0};
        // signature from call site 0x140620d69: RCX receiver, RDX output,
        // R8 Euler triple, R9 direction triple; slot 81, output read.
        reinterpret_cast<void(*)(void*,float*,const float*,const float*)>(controller->Vtable[81])(self,direction,orientation,flat_delta);
        Normalize_Fast_VG(direction);
        float dx=delta[0],dy=delta[1];const float length=Sqrt_VG(dy*dy+dx*dx);
        if(static_cast<double>(length)>0.0){float reciprocal=1.0f/length;dx*=reciprocal;dy*=reciprocal;}
        const float perpendicular_x=-bisector[3],perpendicular_y=bisector[2];
        const float parallel=static_cast<float>(Abs_VG(static_cast<double>(perpendicular_y*dy+dx*perpendicular_x)));
        if(parallel==1.0f) {Advance_Progress_SG(path);continue;}
        const float cross=dx*perpendicular_y-dy*perpendicular_x;
        if(cross==0.0f){Advance_Progress_SG(path);continue;}
        const float t=((bisector[0]-x)*dy-(bisector[1]-y)*dx)/cross;
        const float distance_x=x-(bisector[0]+t*perpendicular_x),distance_y=y-(bisector[1]+t*perpendicular_y);
        const float distance=Sqrt_VG(distance_y*distance_y+distance_x*distance_x);
        const float projected=(direction[1]*delta[1]+direction[0]*delta[0])+direction[2]*delta[2];
        if(projected==0.0f){Advance_Progress_SG(path);continue;}
        const float segment=static_cast<float>(Abs_VG(static_cast<double>(distance/projected)));
        const float step=remaining>segment?segment:remaining;
        position[0]+=direction[0]*step;position[1]+=direction[1]*step;position[2]+=direction[2]*step;
        if(!path->IgnoreGrid && !Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),controller->Object,position,0)) {blocked();return true;}
        if(remaining>segment) {Advance_Progress_SG(path);remaining-=segment;move(position);}
        else {
            const float residue=segment-remaining;exhausted=true;remaining=0;move(position);
            const double after=static_cast<double>(Path_Length_After_CD(path->Lengths,path->Index+1))+static_cast<double>(residue);
            const float denominator=acceleration*2.0f;const float stopping=(initial_speed*initial_speed)/denominator;
            auto* previous=reimpl::original<Movement_Path_VG*(*)(void*)>(0x140556960)(movement);
            if(!(static_cast<double>(stopping)>after))return true;
            if(!previous || !previous->Active){set_state();return true;}
        }
        if(exhausted)return true;
    }
}
REIMPL_REPLACE(0x140620820,leaf::Advance_Movement_Along_Path_VG);
}
