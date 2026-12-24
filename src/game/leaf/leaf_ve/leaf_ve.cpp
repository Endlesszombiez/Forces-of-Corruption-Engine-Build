#include "game/ui/menu_dialogs.hpp"
#include "game/leaf/leaf_abe/leaf_api_abe.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/modes/land_search.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/ui/audio_options.hpp"
#include "game/ui/audio_options_text.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/modes/resources.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_sender.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Original names unknown; recovered from the assigned x64 routines.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <cstring>
#include <string>
#include <intrin.h>

namespace {
using game_stl::String;
using game_stl::WString;
void* GUI_VE() { return engine::ui::Primary_GUI_Field<void,0>(); }
const std::string* Key_VE(const String& text) { return reinterpret_cast<const std::string*>(&text); }
// Inlined literal string constructors: preserve allocation size and stored length,
// including the original's lengths which sometimes include the terminator.
String Literal_VE(std::uintptr_t address, std::uint64_t length, std::uint64_t capacity) {
    String result{};
    result.Size=length;
    result.Capacity=capacity;
    char* data=result.Buffer;
    if(capacity>=16) { result.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); data=result.Pointer; }
    std::memcpy(data,(engine::ui::Audio_Options_Text(address)?engine::ui::Audio_Options_Text(address):reimpl::at<const char>(address)),length);
    data[length]=0;
    return result;
}
String Assigned_Key_VE(std::uintptr_t address, std::uint64_t length) {
    String result{}; game_stl::Construct_Empty(&result);
    leaf::Assign_String_TA(&result,reimpl::at<const char>(address),length);
    return result;
}
void Visible_VE(std::int32_t id, std::uintptr_t address, std::uint64_t length, std::uint8_t flag) {
    auto key=Literal_VE(address,length,0x1f);
    leaf::Set_Gadget_Visible_NY(GUI_VE(),id,Key_VE(key),flag);
    game_stl::Tidy(&key);
}
void Limit_VE(std::int32_t id,std::uintptr_t address,std::uint64_t length,std::uint64_t capacity,float value) {
    auto key=Literal_VE(address,length,capacity);
    engine::ui::Set_Named_Slider_Steps(GUI_VE(),id,Key_VE(key),value);
    game_stl::Tidy(&key);
}
struct Property_Owner_VE { std::uint8_t Pad[0x138]; void* Parameters; };
static_assert(offsetof(Property_Owner_VE,Parameters)==0x138);
}
namespace leaf {
// ChunkReaderClass calls are direct in the original.
std::uint32_t Load_Saved_Property_Chunks_VE(void* self,ChunkReaderClass* reader) {
    if(!reader) return 0;
    std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        auto id=reader->Cur_Chunk_Id();
        if(id==0) result &= static_cast<std::uint8_t>(Read_Saved_Properties_UZ(self,reader));
        else if(id==1) result &= Load_Eleven_Parameter_Groups_CS(static_cast<Property_Owner_VE*>(self)->Parameters,reader);
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140380c30,leaf::Load_Saved_Property_Chunks_VE);

void Set_Skirmish_Timer_Slider_VE() {
    const auto difference=static_cast<std::int32_t>(*reimpl::at<std::uint32_t>(0x140a621f8)-10u);
    const auto product=static_cast<std::int32_t>(static_cast<std::uint32_t>(difference)*100u);
    const float value=static_cast<float>(product/240)/100.0f;
    float clamped=0.0f;
    if(!(0.0f>value)) clamped=value<1.0f ? value : (value!=value ? value : 1.0f);
    auto key=Literal_VE(0x1408171f8,0x1e,0x1f);
    Dispatch_Gadget_Float23_BS(GUI_VE(),*reimpl::at<std::int32_t>(0x140a11d60),Key_VE(key),clamped);
    game_stl::Tidy(&key);
    Update_Skirmish_Timer_Value_VA();
}
REIMPL_REPLACE(0x1400ecda0,leaf::Set_Skirmish_Timer_Slider_VE);

void Show_License_Dialog_VE() {
    if(*reimpl::at<std::uint8_t>(0x140a61f5c)==1) return;
    auto name=Literal_VE(0x140815330,0x18,0x1f);
    *reimpl::at<std::uint32_t>(0x140a117f8)=Create_Named_Dialog_UZ(GUI_VE(),&name,reimpl::at<void>(0x1400baec0),0,1,1.0f,1);
    game_stl::Tidy(&name);
    Visible_VE(*reimpl::at<std::int32_t>(0x140a117f8),0x1407ffb28,0x17,0);
    Load_License_Dialog_TL();
    *reimpl::at<std::uint8_t>(0x140a61f5c)=1;
}
REIMPL_REPLACE(0x1400bacb0,leaf::Show_License_Dialog_VE);

void Show_Auto_Resolve_Result_VE(void* text) {
    if(!engine::ui::Auto_Resolve_Result().Active) {
        auto name=Literal_VE(0x140804918,0x21,0x2f);
        engine::ui::Auto_Resolve_Result().Dialog=Create_Named_Dialog_UZ(GUI_VE(),&name,reimpl::at<void>(0x1400863b0),0,1,1.0f,1);
        game_stl::Tidy(&name);
    }
    Visible_VE(engine::ui::Auto_Resolve_Result().Dialog,0x1407ffb28,0x17,0);
    auto key=Literal_VE(0x140804940,0x10,0x1f);
    Set_Gadget_Text_NY(GUI_VE(),engine::ui::Auto_Resolve_Result().Dialog,Key_VE(key),text);
    game_stl::Tidy(&key);
    engine::ui::Auto_Resolve_Result().Active=1;
}
REIMPL_REPLACE(0x140086150,leaf::Show_Auto_Resolve_Result_VE);

void Close_Multiplayer_Dialog_VE() {
    auto& id = engine::ui::Multiplayer_Dialog_Id();
    if (id == -1) return;
    Disable_Entry_By_Id_BP(GUI_VE(), id, 1);
    id = -1;
}
REIMPL_REPLACE(0x1400cd510,leaf::Close_Multiplayer_Dialog_VE);

void Show_Multiplayer_Dialog_VE() {
    auto& id = engine::ui::Multiplayer_Dialog_Id();
    if (id != -1) return;
    reimpl::original<void(*)()>(0x14009da90)();
    const std::string name("IDD_MULTIPLAYER_DIALOG");
    id = static_cast<std::int32_t>(Create_Named_Dialog_UZ(
        GUI_VE(), &name, reinterpret_cast<void*>(&Multiplayer_Menu_Event_ABE), 2, 1, 1.0f, 1));
    if (id == -1) { Show_Main_Menu_AAY(); return; }
    const std::string close("IDC_DIALOG_CLOSE_BUTTON"), network("IDC_MAIN_OPTIONS_NETWORK"),
                      logo("IDC_MENU_PETRO_LOGO"), music("Main_Menu_Music_Event");
    Set_Gadget_Visible_NY(GUI_VE(), id, &close, 0);
    Invoke_Named_Control_Slot12_RD(GUI_VE(), id, &network);
    Take_Value_90_And_Mark_Q(GUI_VE(), id, &logo);
    Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(), &music, 13, 0, 0);
}
REIMPL_REPLACE(0x1400cd1c0,leaf::Show_Multiplayer_Dialog_VE);

void Show_Audio_Options_VE() {
    if(engine::ui::Audio_Options().Active==1 && engine::ui::Find_Visible_Dialog_By_Id(GUI_VE(),engine::ui::Audio_Options().Id)) return;
    if(!*audio::Primary_Audio_Field<std::uint8_t,0x0>()) return;
    auto name=Literal_VE(0x140804588,0x18,0x1f);
    engine::ui::Audio_Options().Id=Create_Named_Dialog_UZ(GUI_VE(),&name,reinterpret_cast<void*>(&leaf::Handle_Audio_Options_YB),0,1,1.0f,1);
    game_stl::Tidy(&name);
    engine::ui::Audio_Options().Active=1;
    for(std::uint32_t i=0;i<4;++i) engine::ui::Audio_Options().Saved_Scales[i]=Scale_Entry_Or_One_Entry(audio::Primary_Audio_Field<void,0x0>(),i);
    const std::uintptr_t addresses[]={0x1408045a8,0x1408045c8,0x1408045e8,0x140804608};
    const std::uint64_t lengths[]={0x18,0x1f,0x18,0x17};
    for(std::uint32_t i=0;i<4;++i) {
        auto key=Literal_VE(addresses[i],lengths[i],0x1f);
        float value=Scale_Entry_Or_One_Entry(audio::Primary_Audio_Field<void,0x0>(),i);
        Dispatch_Gadget_Float23_BS(GUI_VE(),engine::ui::Audio_Options().Id,Key_VE(key),value);
        game_stl::Tidy(&key);
    }
    auto key=Literal_VE(0x140804620,0x17,0x1f);
    Dispatch_Gadget_Flag22_BS(GUI_VE(),engine::ui::Audio_Options().Id,Key_VE(key),*player_profile::Field<std::uint8_t>(&PlayerProfileClass::Subtitles));
    game_stl::Tidy(&key);
    Visible_VE(engine::ui::Audio_Options().Id,0x1407ffb28,0x17,0);
    Hide_Audio_Technology_Controls_RK();
}
REIMPL_REPLACE(0x140081680,leaf::Show_Audio_Options_VE);

void Update_Sound_Selection_VE() {
    WString selected{}; selected.Capacity=7;
    WString text{}; text.Capacity=7;
    auto key=Literal_VE(0x140816dd0,0xe,0xf);
    const auto index=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(GUI_VE(),*reimpl::at<std::int32_t>(0x140a11c88),Key_VE(key),&selected,nullptr,nullptr,nullptr));
    game_stl::Tidy(&key);
    *reimpl::at<std::int32_t>(0x140a11c8c)=index;
    Assign_Wide_Text_TC(&text,reimpl::at<const wchar_t>(0x140816e20),0x10);
    if(index>=0) {
        auto* entry=static_cast<const std::string*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),index));
        if(entry) {
            WString wide;
            Construct_Wide_From_UTF8_BP(&wide,entry);
            auto count=foundation::Pointer_Vector_50_Size(audio::Primary_Sound_Manager_Field<void,0x0>());
            Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140816e68),wide.c_str(),index,static_cast<std::uint32_t>(count));
            game_stl::Tidy(&wide);
        }
    }
    key=Literal_VE(0x140816d60,0x13,0x1f);
    auto color=static_cast<const float*>(engine::graphics::Palette_Color(1));
    Set_Gadget_Text_Color_By_Name_BS(GUI_VE(),*reimpl::at<std::int32_t>(0x140a11c88),Key_VE(key),reinterpret_cast<const std::wstring*>(&text),color);
    game_stl::Tidy(&key);
    Assign_Wide_Text_TC(&text,reimpl::at<const wchar_t>(0x140816e80),0x12);
    const std::uintptr_t controls[]={0x140816d90,0x140816d40};
    const std::uint64_t lengths[]={0x18,0x16};
    for(unsigned i=0;i<2;++i) {
        key=Literal_VE(controls[i],lengths[i],0x1f);
        color=static_cast<const float*>(engine::graphics::Palette_Color(1));
        Set_Gadget_Text_Color_By_Name_BS(GUI_VE(),*reimpl::at<std::int32_t>(0x140a11c88),Key_VE(key),reinterpret_cast<const std::wstring*>(&text),color);
        game_stl::Tidy(&key);
    }
    Populate_English_Text_List_VA(); Refresh_Local_List_UX(); Populate_Sound_Samples_TQ();
    game_stl::Tidy(&text); game_stl::Tidy(&selected);
}
REIMPL_REPLACE(0x1400e8500,leaf::Update_Sound_Selection_VE);
} // namespace leaf

#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/collision/collision_common.hpp"
namespace {
// Position-reference record copied by 140414720, stride 0x68; only the
// first 0x64 bytes are copied, leaving the trailing alignment padding alone.
struct Position_Record_VE { std::uint32_t Data[25]; std::uint32_t Padding; };
static_assert(sizeof(Position_Record_VE)==0x68);
static_assert(offsetof(Position_Record_VE,Data)==0);
struct Movement_Owner_VE {
    std::uint8_t Pad00[0xe8]; Position_Record_VE* First; Position_Record_VE* Last;
    std::uint8_t Padf8[0xcc]; std::int32_t Region;
    std::uint8_t Pad1c8[0x44]; float Speed;
};
static_assert(offsetof(Movement_Owner_VE,First)==0xe8);
static_assert(offsetof(Movement_Owner_VE,Last)==0xf0);
static_assert(offsetof(Movement_Owner_VE,Region)==0x1c4);
static_assert(offsetof(Movement_Owner_VE,Speed)==0x20c);
struct Positioned_Object_VE { std::uint8_t Pad[0x78]; float Position[3]; };
static_assert(offsetof(Positioned_Object_VE,Position)==0x78);
}
namespace leaf {
void Update_Movement_Region_VE(void* self,void* target) {
    auto* owner=static_cast<Movement_Owner_VE*>(self);
    const auto count=owner->Last-owner->First;
    const auto* source=count ? owner->First+count-1 : static_cast<Position_Record_VE*>(foundation::Last_Formation_Order_Fallback());
    Position_Record_VE reference;
    std::memcpy(reference.Data,source->Data,sizeof reference.Data);
    float point[4]; // rsp+0x50..0x60 in the original.
    Clamp_Position_To_Mode_PT(&reference,point,target);
    float* position=static_cast<Positioned_Object_VE*>(target)->Position;
    auto singleton=[] { return foundation::Get_Movement_Class_Manager(); };
    auto region=static_cast<std::int32_t>(leaf::Movement_Best_Selected_Mask_JR(singleton(),self));
    if(region!=-1) {
        float result[4]; std::memcpy(result,point,12);
        auto query=[&](std::int32_t id) {
            auto* active=*engine::modes::Manager_Field<void*,0x38>();
            using Kind=std::int32_t(*)(void*);
            const auto kind=active?reinterpret_cast<Kind>((*static_cast<void***>(active))[28])(active):*engine::modes::Manager_Field<std::int32_t,0x1c>();
            // Same_Connectivity_Region_VY deliberately does not read a grid or
            // integer cell coordinates outside ground mode. Call that native
            // policy without resolving an original land-grid address first.
            if(kind!=1)return leaf::Same_Connectivity_Region_VY(nullptr,position,result,id,0);
            return reimpl::original<bool(*)(void*,const float*,const float*,std::uintptr_t,std::int32_t)>(0x14050ee10)(&engine::modes::Collision_Grid(),position,result,static_cast<std::uint32_t>(id),0);
        };
        if(query(region) || static_cast<std::uint8_t>(Find_Nearby_Region_Point_UX(&engine::modes::Collision_Grid(),point,position,0,region,30,result))) {
            auto mask=Find_I32_Value_By_Key_JL(singleton(),static_cast<std::uint32_t>(region));
            auto alternate=Find_Best_Mask_Value(singleton(),mask&0xffffffbfu);
            if(alternate!=-1 && query(alternate)) region=alternate;
        }
    }
    owner->Region=region;
    if(0.0f>owner->Speed) owner->Speed=Minimum_Selected_Speed_PC(self);
}
REIMPL_REPLACE(0x140414720,leaf::Update_Movement_Region_VE);
}
namespace {
// A* graph and work pools: inferred directly from 14067b8a0's loads/stores.
struct Graph_Edge_Data_VE { float Cost; std::uint32_t Flags,Mask; std::uint8_t Disabled; std::uint8_t Pad[3]; };
static_assert(sizeof(Graph_Edge_Data_VE)==0x10);
static_assert(offsetof(Graph_Edge_Data_VE,Cost)==0);
static_assert(offsetof(Graph_Edge_Data_VE,Flags)==4);
static_assert(offsetof(Graph_Edge_Data_VE,Mask)==8);
static_assert(offsetof(Graph_Edge_Data_VE,Disabled)==0xc);
struct Graph_Edge_VE { std::uint32_t Index; Graph_Edge_Data_VE Data; };
static_assert(sizeof(Graph_Edge_VE)==0x14);
static_assert(offsetof(Graph_Edge_VE,Index)==0);
static_assert(offsetof(Graph_Edge_VE,Data)==4);
struct Graph_Node_VE { float Position[3]; std::uint8_t Pad0c[0x2c]; Graph_Edge_VE* First; Graph_Edge_VE* Last; };
static_assert(offsetof(Graph_Node_VE,Position)==0);
static_assert(offsetof(Graph_Node_VE,First)==0x38);
static_assert(offsetof(Graph_Node_VE,Last)==0x40);
struct Path_Point_VE { float Position[3]; std::uint32_t Pad0c; Path_Point_VE* Parent; std::uint32_t Index,Steps,Flags,Mask; };
static_assert(sizeof(Path_Point_VE)==0x28);
static_assert(offsetof(Path_Point_VE,Position)==0);
static_assert(offsetof(Path_Point_VE,Parent)==0x10);
static_assert(offsetof(Path_Point_VE,Index)==0x18);
static_assert(offsetof(Path_Point_VE,Steps)==0x1c);
static_assert(offsetof(Path_Point_VE,Flags)==0x20);
static_assert(offsetof(Path_Point_VE,Mask)==0x24);
struct Path_Heap_Node_VE { Path_Point_VE* Point; float Cost,Priority; std::uint32_t Depth,Pad14; };
static_assert(sizeof(Path_Heap_Node_VE)==0x18);
static_assert(offsetof(Path_Heap_Node_VE,Point)==0);
static_assert(offsetof(Path_Heap_Node_VE,Cost)==8);
static_assert(offsetof(Path_Heap_Node_VE,Priority)==0xc);
static_assert(offsetof(Path_Heap_Node_VE,Depth)==0x10);
struct Path_Search_VE {
    std::uint8_t Pad00[8]; Graph_Node_VE** First; Graph_Node_VE** Last; std::uint8_t Pad18[8];
    Path_Heap_Node_VE* Work; std::uint8_t Pad28[0x10]; std::uint32_t WorkUsed; std::uint8_t Pad3c[4];
    Path_Heap_Node_VE** Heap; Path_Heap_Node_VE** HeapEnd; std::uint8_t Pad50[8]; std::uint32_t HeapUsed; std::uint8_t Pad5c[4];
    Path_Point_VE* Points; Path_Point_VE* PointsEnd; std::uint8_t Pad70[8]; std::uint32_t PointsUsed; std::uint8_t Pad7c[4];
    float* Costs; std::uint8_t Pad88[0x10]; std::uint32_t* Closed; std::uint8_t Pada0[0x18]; std::uint32_t* Epochs;
    std::uint8_t Padc0[0x60]; float Start[3]; float Goal[3]; std::uint32_t Epoch,Visits; std::uint8_t Pad140[3]; std::uint8_t AllowDisabled;
};
static_assert(offsetof(Path_Search_VE,First)==8); static_assert(offsetof(Path_Search_VE,Last)==0x10);
static_assert(offsetof(Path_Search_VE,Work)==0x20); static_assert(offsetof(Path_Search_VE,WorkUsed)==0x38);
static_assert(offsetof(Path_Search_VE,Heap)==0x40); static_assert(offsetof(Path_Search_VE,HeapEnd)==0x48); static_assert(offsetof(Path_Search_VE,HeapUsed)==0x58);
static_assert(offsetof(Path_Search_VE,Points)==0x60); static_assert(offsetof(Path_Search_VE,PointsEnd)==0x68); static_assert(offsetof(Path_Search_VE,PointsUsed)==0x78);
static_assert(offsetof(Path_Search_VE,Costs)==0x80); static_assert(offsetof(Path_Search_VE,Closed)==0x98); static_assert(offsetof(Path_Search_VE,Epochs)==0xb8);
static_assert(offsetof(Path_Search_VE,Start)==0x120); static_assert(offsetof(Path_Search_VE,Goal)==0x12c); static_assert(offsetof(Path_Search_VE,Epoch)==0x138);
static_assert(offsetof(Path_Search_VE,Visits)==0x13c); static_assert(offsetof(Path_Search_VE,AllowDisabled)==0x143);
struct Path_Object_VE { std::uint8_t Pad[0x298]; void* Type; };
static_assert(offsetof(Path_Object_VE,Type)==0x298);
float Distance_VE(const float* a,const float* b) {
    float x=a[0]-b[0], y=a[1]-b[1], z=a[2]-b[2];
    return foundation::Square_Root((x*x+y*y)+z*z);
}
bool Equal_Point_VE(const float* a,const float* b) { return a[0]==b[0] && a[1]==b[1] && a[2]==b[2]; }
void Push_Path_VE(Path_Search_VE* search,Path_Heap_Node_VE* value) {
    if(static_cast<std::uint64_t>(search->HeapUsed)>=static_cast<std::uint64_t>(search->HeapEnd-search->Heap)-1) return;
    std::uint32_t index=++search->HeapUsed;
    while(index>1) {
        auto* parent=search->Heap[index>>1];
        if(!(parent->Priority>value->Priority)) break; // jbe also stops for NaN.
        search->Heap[index]=parent;
        index>>=1;
    }
    search->Heap[index]=value;
}
}
namespace leaf {
bool Find_Terrain_Graph_Path_VE(void* self,void* /*unused*/,void* output) {
    auto* search=static_cast<Path_Search_VE*>(self);
    search->Visits+=static_cast<std::uint32_t>(search->Last-search->First);
    auto* object=static_cast<Path_Object_VE*>(engine::pathfinding::Query().Object);
    if(!object) return false;
    float speed=collision::Collision_Type_Speed(object->Type,object);
    if(speed==0.0f) return false;
    if(++search->Epoch==0) { Resize_Grid_Arrays_UP(self); search->Epoch=1; }
    search->WorkUsed=search->HeapUsed=search->PointsUsed=0;
    auto* initial=search->PointsEnd-search->Points ? search->Points : nullptr;
    if(!initial || !search->Work) return false;
    search->PointsUsed=1;
    auto* first=search->Work+search->WorkUsed++;
    std::memcpy(initial->Position,search->Start,12);
    initial->Parent=nullptr; initial->Steps=0;
    const auto count=static_cast<std::uint32_t>(search->Last-search->First);
    std::uint32_t index=0;
    while(index<count) {
        auto* node=search->First[index];
        if(node && Equal_Point_VE(node->Position,search->Start)) break;
        ++index;
    }
    if(index==count) return false;
    initial->Index=index; initial->Flags=0;
    search->Epochs[index]=search->Epoch;
    first->Point=initial; first->Cost=0.0f; first->Priority=0.0f; first->Depth=1;
    Push_Path_VE(search,first);
    while(search->HeapUsed) {
        auto* current=search->Heap[1];
        search->Heap[1]=search->Heap[search->HeapUsed];
        --search->HeapUsed;
        std::uint32_t hole=1;
        for(;;) {
            auto smallest=hole, left=hole*2, right=left+1;
            if(left<=search->HeapUsed && search->Heap[hole]->Priority>search->Heap[left]->Priority) smallest=left;
            if(right<=search->HeapUsed && search->Heap[smallest]->Priority>search->Heap[right]->Priority) smallest=right;
            if(smallest==hole) break;
            auto* saved=search->Heap[hole]; search->Heap[hole]=search->Heap[smallest]; search->Heap[smallest]=saved;
            hole=smallest;
        }
        if(!current || !current->Point) return false;
        auto* point=current->Point;
        const auto steps=point->Steps;
        if(Equal_Point_VE(point->Position,search->Goal)) return Build_Terrain_Path_UW(self,current,output);
        search->Closed[point->Index>>5] |= 1u<<(point->Index&31);
        if(static_cast<std::uint64_t>(point->Index)>=static_cast<std::uint64_t>(search->Last-search->First)) return false;
        auto* node=search->First[point->Index];
        if(!node) return false;
        const auto edges=static_cast<std::uint32_t>(node->Last-node->First);
        for(std::uint32_t edge=0;edge<edges;++edge) {
            const auto neighbor=node->First[edge].Index;
            if(neighbor>=count) continue;
            const auto* data=&node->First[edge].Data;
            const float weight=data->Cost;
            if(!search->AllowDisabled && data->Disabled) continue;
            const auto epoch=search->Epoch;
            const auto seen=search->Epochs[neighbor];
            if(seen==epoch && ((search->Closed[neighbor>>5]>>(neighbor&31))&1)) continue;
            auto* target=search->First[neighbor];
            if(!target) continue;
            float weighted=Distance_VE(point->Position,target->Position)*weight;
            float distance=Distance_VE(point->Position,target->Position);
            const float cost=weighted+current->Cost;
            const auto nextSteps=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(distance/speed)))+steps;
            // jae rejects ordered >=, but an unordered comparison continues.
            if(seen==epoch && cost>=search->Costs[neighbor]) continue;
            Path_Point_VE* next=nullptr;
            if(static_cast<std::uint64_t>(search->PointsUsed)<static_cast<std::uint64_t>(search->PointsEnd-search->Points)) next=search->Points+search->PointsUsed++;
            auto* work=search->Work+search->WorkUsed++;
            if(!work || !next) return false;
            std::memcpy(next->Position,target->Position,12);
            next->Parent=point; next->Index=neighbor; next->Steps=nextSteps; next->Flags=data->Flags; next->Mask=data->Mask;
            work->Point=next;
            work->Cost=weighted+current->Cost;
            work->Priority=Distance_VE(target->Position,engine::pathfinding::Query().End)+work->Cost;
            work->Depth=current->Depth+1;
            Push_Path_VE(search,work);
            search->Epochs[neighbor]=search->Epoch; search->Costs[neighbor]=cost;
            search->Closed[neighbor>>5] &= ~(1u<<(neighbor&31));
        }
    }
    return false;
}
REIMPL_REPLACE(0x14067b8a0,leaf::Find_Terrain_Graph_Path_VE);
}

namespace {
WString Copy_Wide_VE(const WString* source) {
    WString value{};
    const auto length=source->Size;
    const auto* data=source->c_str();
    if(length<8) { std::memcpy(value.Buffer,data,16); value.Capacity=7; }
    else {
        auto capacity=length|7;
        if(capacity>0x7ffffffffffffffeull) capacity=0x7ffffffffffffffeull;
        value.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&value,capacity+1));
        std::memmove(value.Pointer,data,length*2+2); value.Capacity=capacity;
    }
    value.Size=length; return value;
}
struct Skirmish_Settings_VE { std::uint8_t Pad[0x22c]; std::int32_t MinTech,MaxTech,MinCredits,MaxCredits; };
static_assert(offsetof(Skirmish_Settings_VE,MinTech)==0x22c); static_assert(offsetof(Skirmish_Settings_VE,MaxTech)==0x230);
static_assert(offsetof(Skirmish_Settings_VE,MinCredits)==0x234); static_assert(offsetof(Skirmish_Settings_VE,MaxCredits)==0x238);
struct Tech_Adjustment_VE { std::uint8_t Pad[0x2fb0]; std::int32_t Adjustment; };
static_assert(offsetof(Tech_Adjustment_VE,Adjustment)==0x2fb0);
std::int32_t Skirmish_Id_VE() { return *reimpl::at<std::int32_t>(0x140a11d60); }
void Skirmish_Flag_VE(std::uintptr_t address,std::uint64_t length,std::uint8_t value,bool literal=false,std::uint64_t capacity=0x1f) {
    auto key=literal ? Literal_VE(address,length,capacity) : Assigned_Key_VE(address,length);
    leaf::Dispatch_Gadget_Flag22_BS(GUI_VE(),Skirmish_Id_VE(),Key_VE(key),value);
    game_stl::Tidy(&key);
}
void Skirmish_Action_VE(std::uintptr_t address,std::uint64_t length,unsigned action) {
    auto key=Assigned_Key_VE(address,length);
    if(action==0) leaf::Invoke_Named_Control_Slot12_RD(GUI_VE(),Skirmish_Id_VE(),Key_VE(key));
    else if(action==1) leaf::Named_Control_Slot11_RA(GUI_VE(),Skirmish_Id_VE(),Key_VE(key));
    else leaf::Set_Gadget_Visible_NY(GUI_VE(),Skirmish_Id_VE(),Key_VE(key),0);
    game_stl::Tidy(&key);
}
}
namespace leaf {
void Refresh_Skirmish_Options_VE() {
    if(*reimpl::at<std::int32_t>(0x140a621d4)==0) {
        auto* localized=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_ALLOW_AUTORESOLVE_ALWAYS"));
        auto text=Copy_Wide_VE(localized);
        if(*reimpl::at<std::int32_t>(0x140a621f4)!=0) {
            localized=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_ALLOW_AUTORESOLVE_ASK"));
            if(&text!=localized) Assign_Wide_Text_TC(&text,localized->c_str(),localized->Size);
        }
        auto key=Literal_VE(0x140817018,0x1b,0x1f);
        engine::ui::Select_Named_Combobox_Text(GUI_VE(),Skirmish_Id_VE(),Key_VE(key),&text);
        game_stl::Tidy(&key); game_stl::Tidy(&text);
    }
    auto* settings=*reimpl::at<Skirmish_Settings_VE*>(0x140a621e0);
    std::int32_t low=settings ? settings->MinCredits : *engine::config::Game_Constants_Field<std::int32_t,0x1172c>();
    std::int32_t high=settings ? settings->MaxCredits : *engine::config::Game_Constants_Field<std::int32_t,0x11730>();
    const auto span=static_cast<std::int32_t>(static_cast<std::uint32_t>(high)-static_cast<std::uint32_t>(low));
    Limit_VE(Skirmish_Id_VE(),0x1408170a8,0x1b,0x1f,static_cast<float>(span/1000)+1.0f);
    auto& credits=*reimpl::at<std::int32_t>(0x140a621e8);
    if(credits<high) high=credits;
    if(high>low) low=high;
    credits=low;
    Set_Skirmish_Credits_Slider_CW();
    settings=*reimpl::at<Skirmish_Settings_VE*>(0x140a621e0);
    if(settings) {
        low=settings->MinTech; high=settings->MaxTech;
        const auto selection=*reimpl::at<std::int32_t>(0x140a11d64);
        if(selection!=-1) {
            auto* adjustment=(reinterpret_cast<Tech_Adjustment_VE**>(engine::factions::Primary().Objects.Vector))[selection];
            if(adjustment) { low-=adjustment->Adjustment; high-=adjustment->Adjustment; }
        }
        const float count=static_cast<float>(high-low+1);
        auto& start=*reimpl::at<std::int32_t>(0x140a621ec);
        if(start>=low) { low=start; if(start>high) low=high; }
        start=low;
        auto& maximum=*reimpl::at<std::int32_t>(0x140a621f0);
        if(maximum>=low) { low=maximum; if(maximum>high) low=high; }
        maximum=low;
        Limit_VE(Skirmish_Id_VE(),0x1408170c8,0x27,0x2f,count);
        Limit_VE(Skirmish_Id_VE(),0x1408170f0,0x22,0x2f,count);
        Update_Tech_Sliders_TY();
    }
    const auto condition=Find_Type_In_Category_CR(*reimpl::at<std::int32_t>(0x140a621fc),*reimpl::at<std::int32_t>(0x140a621d8));
    auto key=Literal_VE(0x140817090,0x17,0x1f);
    engine::ui::Select_Named_Combobox_Item(GUI_VE(),Skirmish_Id_VE(),Key_VE(key),condition);
    game_stl::Tidy(&key);
    Skirmish_Flag_VE(0x140817118,0x10,*reimpl::at<std::uint8_t>(0x140a62208)&1,true);
    if(*reimpl::at<std::int32_t>(0x140a621d4)==0) {
        Skirmish_Flag_VE(0x1408171c0,0x17,0);
        Skirmish_Action_VE(0x1408171c0,0x17,2);
        Skirmish_Action_VE(0x1408171c0,0x17,0);
    } else {
        Skirmish_Flag_VE(0x140817130,0x20,(*reimpl::at<std::uint8_t>(0x140a62208)>>1)&1,true,0x2f);
        Skirmish_Flag_VE(0x140817158,0x17,(*reimpl::at<std::uint8_t>(0x140a62208)>>2)&1);
        Skirmish_Flag_VE(0x140817078,0x12,(*reimpl::at<std::uint8_t>(0x140a62208)>>3)&1);
        const std::uintptr_t controls[]={0x140817170,0x140817198};
        const std::uint64_t lengths[]={0x26,0x21};
        for(unsigned i=0;i<2;++i) {
            WString text{}; text.Capacity=7;
            Assign_Wide_Text_TC(&text,L"0",1);
            key=Assigned_Key_VE(controls[i],lengths[i]);
            Set_Gadget_Text_NY(GUI_VE(),Skirmish_Id_VE(),Key_VE(key),&text);
            game_stl::Tidy(&key); game_stl::Tidy(&text);
        }
        const bool enabled=reimpl::original<bool(*)(std::int32_t,std::uint32_t)>(0x1404aceb0)(condition,*reimpl::at<std::uint32_t>(0x140a621d8));
        if(!enabled) {
            key=Assigned_Key_VE(0x140817078,0x12);
            const auto checked=engine::ui::Named_Checkbox_State(GUI_VE(),Skirmish_Id_VE(),Key_VE(key));
            game_stl::Tidy(&key);
            if(!checked) {
                Skirmish_Flag_VE(0x140817078,0x12,1);
                *reimpl::at<std::uint8_t>(0x140a62208)|=8;
                Skirmish_Action_VE(0x140817078,0x12,0);
            }
            Skirmish_Action_VE(0x140817078,0x12,0);
        } else Skirmish_Action_VE(0x140817078,0x12,1);
    }
    if(!(*reimpl::at<std::uint8_t>(0x140a62208)&0x20) && *reimpl::at<void*>(0x140a621e0)) Reset_Skirmish_Options_VA();
    else {
        *reimpl::at<std::int32_t>(0x140a621ec)=Starting_Tech_Level_CN();
        *reimpl::at<std::int32_t>(0x140a621f0)=Maximum_Tech_Level_CN();
    }
    if(*reimpl::at<std::int32_t>(0x140a621d8)==3) {
        Skirmish_Flag_VE(0x140817078,0x12,0);
        Skirmish_Action_VE(0x140817078,0x12,0);
        Skirmish_Action_VE(0x140817078,0x12,2);
    }
}
REIMPL_REPLACE(0x1400eba10,leaf::Refresh_Skirmish_Options_VE);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
// PlayerClass fields used by the disconnect dialog.
struct Disconnect_Player_VE { std::uint8_t Pad00[0x28]; std::uint8_t Name[0x24]; std::int32_t Id; std::uint8_t Pad50[0x12]; std::uint8_t Connected; std::uint8_t Pad63[0x11d]; std::uint8_t Active; };
static_assert(offsetof(Disconnect_Player_VE,Name)==0x28); static_assert(offsetof(Disconnect_Player_VE,Id)==0x4c);
static_assert(offsetof(Disconnect_Player_VE,Connected)==0x62); static_assert(offsetof(Disconnect_Player_VE,Active)==0x180);
std::int32_t Disconnect_Id_VE() { return *reimpl::at<std::int32_t>(0x140a112c0); }
std::int32_t Player_Count_VE() { return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3); }
void* Account_Service_VE() { return engine::steam::Get_Lobby(); }
}
namespace leaf {
std::uintptr_t Show_Disconnect_Dialog_VE() {
    if(engine::ui::Dialog_Activity().Disconnect==1) {
        auto* dialog=engine::ui::Find_Visible_Dialog_By_Id(GUI_VE(),Disconnect_Id_VE());
        if(dialog) return reinterpret_cast<std::uintptr_t>(dialog);
    }
    net::Packet_Trace_Flag()=1;
    if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) Reset_State_Block(engine::camera::Motion_Field<void,0x0>());
    reimpl::original<void(*)()>(0x140086370)();
    auto name=Literal_VE(0x140805b08,0x15,0x1f);
    *reimpl::at<std::uint32_t>(0x140a112c0)=Create_Named_Dialog_UZ(GUI_VE(),&name,reimpl::at<void>(0x14009bba0),0,1,1.0f,1);
    game_stl::Tidy(&name);
    WString empty{}; empty.Capacity=7;
    Assign_Wide_Text_TC(&empty,L"",0);
    auto key=Literal_VE(0x140805b20,0x18,0x1f);
    Set_Named_Control_Text_UC(GUI_VE(),Disconnect_Id_VE(),&key,&empty);
    game_stl::Tidy(&key); game_stl::Tidy(&empty);
    key=Literal_VE(0x140805b20,0x18,0x1f);
    Select_Named_Gadget_PC(GUI_VE(),Disconnect_Id_VE(),&key,1); game_stl::Tidy(&key);
    key=Literal_VE(0x140805b40,0x18,0x1f);
    engine::ui::Set_Named_Control_Active_By_Id(static_cast<std::uint8_t*>(GUI_VE()),Disconnect_Id_VE(),Key_VE(key),0);
    game_stl::Tidy(&key);
    Visible_VE(Disconnect_Id_VE(),0x1407ffb28,0x17,0);
    auto& attempts=*reimpl::at<std::uint32_t>(0x140a61e7c); ++attempts;
    key=Literal_VE(0x140805b60,0x14,0x1f);
    if(static_cast<std::int32_t>(attempts)>=3) Named_Control_Slot11_RA(GUI_VE(),Disconnect_Id_VE(),Key_VE(key));
    else Invoke_Named_Control_Slot12_RD(GUI_VE(),Disconnect_Id_VE(),Key_VE(key));
    game_stl::Tidy(&key);
    const auto first=static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(Count_Flagged62_And_180(::players::Primary_Field<void>()))-1));
    for(auto i=first;i<9;++i) {
        const std::uintptr_t tables[]={0x140a112d0,0x140a11320,0x140a11370};
        for(auto table:tables) {
            const char* text=reimpl::at<const char*>(table)[i];
            String control{}; game_stl::Construct_Empty(&control);
            Assign_String_TA(&control,text,std::strlen(text));
            Set_Gadget_Visible_NY(GUI_VE(),Disconnect_Id_VE(),Key_VE(control),0);
            game_stl::Tidy(&control);
        }
    }
    *reimpl::at<std::int32_t*>(0x140a61e80)=reimpl::call<std::int32_t*>(0x140769c9c,std::uint64_t{0x24});
    for(unsigned i=0;i<9;++i) (*reimpl::at<std::int32_t*>(0x140a61e80))[i]=-1;
    std::uint32_t slot=0;
    for(std::int32_t i=0;i<Player_Count_VE();++i) {
        auto* player=static_cast<Disconnect_Player_VE*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        auto* current=Current_Pointer(::players::Primary_Field<void>());
        if(player!=current && player->Active && player->Connected) {
            const char* text=reimpl::at<const char*>(0x140a112d0)[slot];
            String control{}; game_stl::Construct_Empty(&control); Assign_String_TA(&control,text,std::strlen(text));
            void* display=Get_Account_Display_Name_TZ(Account_Service_VE(),*engine::modes::Manager_Field<std::int32_t,0x18>(),player->Name);
            Set_Gadget_Text_NY(GUI_VE(),Disconnect_Id_VE(),Key_VE(control),display);
            game_stl::Tidy(&control);
            (*reimpl::at<std::int32_t*>(0x140a61e80))[slot++]=player->Id;
        }
    }
    Update_Connection_Quality_TX();
    const auto playerId=*engine::simulation::Synchronizer_Field<std::int32_t,0xc84>();
    *reimpl::at<std::uint32_t>(0x140a61e74)=0;
    auto* player=static_cast<Disconnect_Player_VE*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),playerId));
    if(player) {
        auto* localized=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_WAITING_FOR_PLAYER"));
        auto text=Copy_Wide_VE(localized);
        Append_WString_ST(&text,L" ",1);
        void* service=static_cast<void*>(engine::steam::Get_Lobby());
        auto* display=static_cast<WString*>(Get_Account_Display_Name_TZ(service,*engine::modes::Manager_Field<std::int32_t,0x18>(),player->Name));
        Append_WString_ST(&text,display->c_str(),display->Size);
        float color[4]; Copy_Float4(color,static_cast<const float*>(engine::graphics::Palette_Color(10)));
        key=Assigned_Key_VE(0x140805b40,0x18);
        auto& line=*reimpl::at<std::uint32_t>(0x140a61e74); const auto index=line++;
        Dispatch_Named_Dialog_Entry_Thunk(GUI_VE(),Disconnect_Id_VE(),Key_VE(key),&text,index,color,color,0,0,1,0);
        game_stl::Tidy(&key);

        game_stl::Tidy(&text);
    }
    Set_Name_And_Player_Records_TZ(engine::modes::Global_Dialog_Votes(),reimpl::at<const char>(0x140805b08));
    Set_Disconnect_Kick_Buttons_CW(0);
    // IAT 0x1407fd900: WINMM!timeGetTime, no arguments, DWORD result.
    const auto elapsed=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    *reimpl::at<std::uint32_t>(0x140a61e78)=0;
    *reimpl::at<std::uint32_t>(0x140a61e88)=elapsed;
    engine::ui::Dialog_Activity().Disconnect=1;
    return elapsed;
}
REIMPL_REPLACE(0x14009ae00,leaf::Show_Disconnect_Dialog_VE);
}

#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
namespace {
template<class Fn> Fn Slot_VE(void* object,std::size_t index) { return (*reinterpret_cast<Fn* const*>(object))[index]; }
// LuaNetworkDebuggerClass receiver and connection fields from 14024cf20.
struct Debug_Owner_VE { std::uint8_t Pad[0x30]; void* Receiver; };
static_assert(offsetof(Debug_Owner_VE,Receiver)==0x30);
struct Debug_Connection_VE { std::uint8_t Pad00[8]; void* Connection; std::uint32_t State; std::uint8_t Local; std::uint8_t Pad15[3]; std::int32_t Id; };
static_assert(offsetof(Debug_Connection_VE,Connection)==8); static_assert(offsetof(Debug_Connection_VE,State)==0x10);
static_assert(offsetof(Debug_Connection_VE,Local)==0x14); static_assert(offsetof(Debug_Connection_VE,Id)==0x18);
struct Debug_Script_VE { std::uint8_t Pad[0x88]; String Name; };
static_assert(offsetof(Debug_Script_VE,Name)==0x88);
struct Debug_Node_VE { Debug_Node_VE* Next; Debug_Node_VE* Prev; std::int32_t Id; std::uint32_t Pad14; Debug_Script_VE* Script; };
static_assert(offsetof(Debug_Node_VE,Next)==0); static_assert(offsetof(Debug_Node_VE,Prev)==8);
static_assert(offsetof(Debug_Node_VE,Id)==0x10); static_assert(offsetof(Debug_Node_VE,Script)==0x18);
struct Debug_Bucket_VE { Debug_Node_VE* First; Debug_Node_VE* Last; };
static_assert(sizeof(Debug_Bucket_VE)==16);
static_assert(offsetof(Debug_Bucket_VE,First)==0); static_assert(offsetof(Debug_Bucket_VE,Last)==8);
struct Debug_Lookup_VE { Debug_Node_VE* Node; std::uint32_t Remainder; };
Debug_Lookup_VE Find_Debug_Script_VE(std::uint32_t id) {
    const auto value=(id^0xdeadbeefu)&0x7fffffffu;
    const auto remainder=value%0x1f31d;
    const auto mixed=static_cast<std::int32_t>(remainder*0x41a7u-(value/0x1f31d)*0xb14u);
    const auto hash=static_cast<std::uint32_t>(mixed<0 ? mixed+0x7fffffff : mixed);
    auto* buckets=*engine::lua::Instance_Registry_Field<Debug_Bucket_VE*,0x18>();
    auto* head=*engine::lua::Instance_Registry_Field<Debug_Node_VE*,0x8>();
    const auto& bucket=buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)))&*engine::lua::Instance_Registry_Field<std::uint64_t,0x30>()];
    auto* node=bucket.Last;
    if(node!=head) {
        while(node->Id>static_cast<std::int32_t>(id)) {
            if(node==bucket.First) return {head,remainder};
            node=node->Prev;
        }
        if(node->Id>=static_cast<std::int32_t>(id)) return {node,remainder};
    }
    return {head,remainder};
}
}
namespace leaf {
// Jump table 14024d7cc has 35 image-relative dwords, selector 1..35.
void Process_Lua_Debug_Message_VE(void* self,void* connection,void* input) {
    auto* owner=static_cast<Debug_Owner_VE*>(self);
    auto* peer=static_cast<Debug_Connection_VE*>(connection);
    auto* stream=static_cast<BitStreamClass*>(input);
    auto read=[&] { return stream->Read_Bits(32); };
    switch(read()) {
    case 1: {
        auto local=peer->Local;
        if(local) { Send_Connection_State_Packet_PT(self,connection); local=peer->Local; }
        peer->State=7;
        if(local) { Notify_Global_Receiver_TE(0,0,0,0); if(peer->Local) break; }
        if(void* receiver=owner->Receiver) {
            // signature from call site 14024cfb9: RCX receiver, EDX peer id;
            // other volatile registers are undefined after the preceding call.
            Slot_VE<void(*)(void*,std::int32_t)>(receiver,9)(receiver,peer->Id);
        }
        break;
    }
    case 2: Remove_Connection_Record_SJ(self,peer->Id); break;
    case 3: {
        auto* node=(*engine::lua::Instance_Registry_Field<Debug_Node_VE*,0x8>())->Next;
        const auto bytes=static_cast<std::int32_t>((*engine::lua::Instance_Registry_Field<std::uint32_t,0x10>()+2)*128);
        auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),bytes));
        if(!packet) break;
        // signature from call site 14024d005: RCX packet; RDX is only the
        // vtable scratch. BitStreamClass slot 0 is Reset.
        packet->Reset();
        net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
        packet->Write_Bits(24,32);
        packet->Write_Bits(*engine::lua::Instance_Registry_Field<std::uint32_t,0x10>(),32);
        while(node!=*engine::lua::Instance_Registry_Field<Debug_Node_VE*,0x8>()) {
            packet->Write_Bits(static_cast<std::uint32_t>(node->Id),32);
            auto* name=reimpl::original<const std::string*(*)(void*)>(0x140245690)(node->Script);
            reimpl::original<bool(*)(BitStreamClass*,const std::string&)>(0x140204e20)(packet,*name);
            node=node->Next;
        }
        leaf::Query_Connection_Reliable(peer->Connection,packet,nullptr);
        break;
    }
    case 4: Send_State_Records_PQ(self,connection,input); break;
    case 7: Process_Add_Breakpoint_UB(self,connection,input); break;
    case 8: Process_Remove_Breakpoint_Request_SN(self,connection,input); break;
    case 9: reimpl::original<void(*)()>(0x140251720)(); break;
    case 10: reimpl::original<void(*)()>(0x140253620)(); break;
    case 11: reimpl::original<void(*)()>(0x1402535e0)(); break;
    case 12: reimpl::original<void(*)()>(0x140253600)(); break;
    case 14: {
        const auto id=read(); auto found=Find_Debug_Script_VE(id); auto* node=found.Node;
        if(node!=*engine::lua::Instance_Registry_Field<Debug_Node_VE*,0x8>() && node->Script) {
            Enable_Lua_Debug_Hooks_CU(node->Script,0);
        }
        Send_Loaded_Script_Filenames_US(self,connection,node->Script);
        break;
    }
    case 15: {
        const auto id=read(); const auto found=Find_Debug_Script_VE(id); auto* node=found.Node;
        if(node!=*engine::lua::Instance_Registry_Field<Debug_Node_VE*,0x8>() && node->Script)
            Change_Selection_UU(node->Script,reinterpret_cast<std::uintptr_t>(*engine::lua::Instance_Registry_Field<Debug_Node_VE*,0x8>()),found.Remainder,id);
        break;
    }
    case 16: reimpl::original<void(*)(std::int32_t)>(0x140251740)(static_cast<std::int32_t>(read())); break;
    case 17: reimpl::original<void(*)()>(0x140251790)(); break;
    case 19: Process_Lua_Dump_Request_UW(self,connection,input); break;
    case 20: Process_Dump_Table_Request_UY(self,connection,input); break;
    case 21: {
        auto id=read(); auto frame=read(); auto* node=Find_Debug_Script_VE(id).Node;
        if(node!=*engine::lua::Instance_Registry_Field<Debug_Node_VE*,0x8>() && node->Script) Select_Lua_Debug_Frame_TK(node->Script,static_cast<std::int32_t>(frame));
        break;
    }
    case 24: Process_Scripts_Response_SR(self,connection,input); break;
    case 25: Process_Thread_Names_SQ(self,connection,input); break;
    case 27: {
        const auto script=read(); String name{}; game_stl::Construct_Empty(&name);
        stream->Read_String(*reinterpret_cast<std::string*>(&name));
        Debug_Printf("LuaNetworkDebuggerClass::Process_Script_Added_Response -- Script: %d, File: %s\012",script,name.c_str());
        if(void* receiver=owner->Receiver) {
            // signature from call site 14024d352: RCX receiver, EDX peer id,
            // R8D script id, R9 address of the std::string; return ignored.
            Slot_VE<void(*)(void*,std::int32_t,std::uint32_t,void*)>(receiver,12)(receiver,peer->Id,script,&name);
        }
        game_stl::Tidy(&name); break;
    }
    case 28: {
        const auto script=read();
        if(void* receiver=owner->Receiver) {
            // signature from call site 14024d3bb: RCX receiver, EDX peer id,
            // R8D script id. R9 holds the vtable scratch, not an argument.
            Slot_VE<void(*)(void*,std::int32_t,std::uint32_t)>(receiver,13)(receiver,peer->Id,script);
        }
        break;
    }
    case 29: Process_Script_Suspended_TS(self,connection,input); break;
    case 30: {
        const auto script=read(); String name{},result{};
        game_stl::Construct_Empty(&name); game_stl::Construct_Empty(&result);
        stream->Read_String(*reinterpret_cast<std::string*>(&name));
        const auto type=read(); stream->Read_String(*reinterpret_cast<std::string*>(&result));
        Debug_Printf("LuaNetworkDebuggerClass::Process_Dump_Var_Response -- Script: %d, Name: %s, Type: %d, Result: %s\012",script,name.c_str(),type,result.c_str());
        if(void* receiver=owner->Receiver) {
            // signature from call site 14024d490: RCX receiver, EDX peer id,
            // R8D script id, R9 name; stack +20 type dword, +28 result pointer.
            Slot_VE<void(*)(void*,std::int32_t,std::uint32_t,void*,std::uint32_t,void*)>(receiver,5)(receiver,peer->Id,script,&name,type,&result);
        }
        game_stl::Tidy(&result); game_stl::Tidy(&name); break;
    }
    case 31: Read_Two_Name_Records_ST(self,connection,input); break;
    case 32: Process_Child_Script_List_TR(self,connection,input); break;
    case 33: {
        String text{}; game_stl::Construct_Empty(&text);
        const auto script=read(); stream->Read_String(*reinterpret_cast<std::string*>(&text));
        Debug_Printf("LuaNetworkDebuggerClass::Process_Output_To_Debugger -- Message: %s\012",text.c_str());
        if(void* receiver=owner->Receiver) {
            // signature from call site 14024d685: RCX receiver, RDX text,
            // R8D script id, all explicitly assigned after Debug_Printf.
            Slot_VE<void(*)(void*,void*,std::uint32_t)>(receiver,11)(receiver,&text,script);
        }
        game_stl::Tidy(&text); break;
    }
    case 34: Process_Execute_Text_Request_UN(self,connection,input); break;
    case 35: {
        const auto script=read(); String name{}; game_stl::Construct_Empty(&name);
        stream->Read_String(*reinterpret_cast<std::string*>(&name));
        if(void* receiver=owner->Receiver) {
            // signature from call site 14024d770: RCX receiver, EDX peer id,
            // R8D script id, R9 string pointer; return ignored.
            Slot_VE<void(*)(void*,std::int32_t,std::uint32_t,void*)>(receiver,14)(receiver,peer->Id,script,&name);
        }
        game_stl::Tidy(&name); break;
    }
    default: break;
    }
}
REIMPL_REPLACE(0x14024cf20,leaf::Process_Lua_Debug_Message_VE);
}
