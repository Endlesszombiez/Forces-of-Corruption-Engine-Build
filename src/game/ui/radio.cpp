#include "radio.hpp"
#include "control_notification.hpp"
#include "dialog_storage.hpp"
#include "gui_manager_runtime.hpp"
#include "ui_scenes.hpp"
#include "layout.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/draw_queue.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <xmmintrin.h>
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 4;}
void Detach(g::Draw_Primitive& p) {
    g::Remove_Queued_Draw_Primitive(&p);
    if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);
    p.Owner=nullptr;
}
g::Scene2D& Scene() {
    auto* p=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());
    if(!p)throw std::logic_error("Radio requires primary UI scene");return *p;
}
void Reserve(g::Scene2D& scene,unsigned count) {
    auto& layer=scene.Layers[4];const auto needed=static_cast<std::uint64_t>(layer.ActiveCount)+count;
    if(needed>0x3fffffff)throw std::length_error("Radio scene too large");
    if(needed>static_cast<std::uint32_t>(layer.VectorMax))foundation::resize_trivial_vector(&layer,static_cast<unsigned>(needed),false,true);
}
void Append(g::Scene2D& scene,g::Draw_Primitive& p) {
    foundation::append_trivial_vector(&scene.Layers[4],static_cast<void*>(&p));p.Owner=&scene;
}
void Pixels(Radio& p) {
    const auto* r=p.Selected==1?p.SelectedPixels:p.Normal;
    g::Set_Texture_Rect_Pixels(&p.Image,r[0],r[1],r[2],r[3]);
}
struct Delete {void operator()(void* p)const{Delete_Radio(p,1);}};

}
float& Radio_Caption_Gap(){static float value=14.f/1024.f;return value;}
void Initialize_Radio_Caption_Gap(){Radio_Caption_Gap()=14.f/1024.f;}
void** Radio_Table() {
    static const auto table=[] {
        std::array<void*,25> t;std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
        E(0,Delete_Radio);E(4,leaf::GUIGadgetRadiobuttonClass_Set_Depth_OI);E(7,Type);
        E(8,Clone_Radio);E(9,Rebuild_Radio);E(10,Set_Radio_Visible);
        E(11,Activate_Radio);E(12,Deactivate_Radio);
        E(14,Handle_Radio_Event);E(20,Set_Radio_Caption);E(24,Reset_Radio);
#undef E
        return t;
    }();return const_cast<void**>(table.data());
}
void* Construct_Radio(void* raw) {
    auto& p=*static_cast<Radio*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Radio_Table();
    bool image=false,caption=false;
    try {
        g::Construct_Texture_Rect(&p.Image);image=true;g::Construct_Draw_Text(&p.Caption);caption=true;
        std::memset(p.SelectedPixels,0,0x40);p.Selected=p.Centered=0;p.Group=0;
        leaf::Reset_File_State_LT(raw);
    } catch(...) {
        if(caption)g::Destroy_Draw_Text(&p.Caption);if(image)g::Destroy_Texture_Rect(&p.Image);
        leaf::Destroy_Gui_Gadget_KJ(raw);throw;
    }return raw;
}
void* Delete_Radio(void* raw,std::uint32_t flags) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Radio*>(raw);p.Base.Vtable=Radio_Table();
    Reset_Radio(raw);p.Selected=p.Centered=0;p.Group=0;
    g::Destroy_Draw_Text(&p.Caption);g::Destroy_Texture_Rect(&p.Image);leaf::Destroy_Gui_Gadget_KJ(raw);
    if(flags&1)game_stl::Game_Delete(raw,sizeof(Radio));return raw;
}
void* Clone_Radio(void* raw) {
    std::unique_ptr<void,decltype(&foundation::Deallocate)> storage(game_stl::Game_New(sizeof(Radio)),foundation::Deallocate);
    Construct_Radio(storage.get());std::unique_ptr<void,Delete> owned(storage.release());
    Copy_Gadget_Fields(owned.get(),raw);static_cast<Radio*>(owned.get())->Centered=static_cast<const Radio*>(raw)->Centered;return owned.release();
}
void Rebuild_Radio(void* raw) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Radio*>(raw);
    const auto& dialog=*static_cast<const Dialog*>(p.Base.Parent);auto& scene=Scene();
    const float width=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f;
    const float height=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;
    std::uint32_t pixels[4][4]{};constexpr int ids[4]={42,41,43,44};
    for(unsigned i=0;i<4;++i)leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,ids[i],pixels[i]);
    const float iw=1.f/width,ih=1.f/height;
    g::Texture_Rect staged;g::Construct_Texture_Rect_Resource(&staged,dialog.X+p.Base.Geometry[0],dialog.Y+p.Base.Geometry[1],pixels[1][2]*iw,pixels[1][3]*ih,*reinterpret_cast<void**>(static_cast<unsigned char*>(dialog.Owner)+0xb0));
    struct Cleanup{g::Texture_Rect& Value;~Cleanup(){g::Destroy_Texture_Rect(&Value);}} cleanup{staged};
    const auto* selected=p.Selected?pixels[0]:pixels[1];g::Set_Texture_Rect_Pixels(&staged,selected[0],selected[1],selected[2],selected[3]);
    Reserve(scene,1);g::Assign_Texture_Rect(&p.Image,&staged);Detach(p.Image.Base);Append(scene,p.Image.Base);
    std::memcpy(p.SelectedPixels,pixels,sizeof pixels);
    p.Base.Geometry[2]=pixels[1][2]*iw;p.Base.Geometry[3]=pixels[1][3]*ih;
    p.Base.Pixels[2]=_mm_cvttss_si32(_mm_set_ss(p.Base.Geometry[2]*1024.f));p.Base.Pixels[3]=_mm_cvttss_si32(_mm_set_ss(p.Base.Geometry[3]*768.f));
}
void Activate_Radio(void* raw) {
    auto& p=*static_cast<Radio*>(raw);Pixels(p);p.Base.Active=1;
}
void Deactivate_Radio(void* raw){auto& p=*static_cast<Radio*>(raw);g::Set_Texture_Rect_Pixels(&p.Image,p.Disabled[0],p.Disabled[1],p.Disabled[2],p.Disabled[3]);p.Base.Active=0;}
void Reset_Radio(void* raw){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Radio*>(raw);Detach(p.Caption.Base);Detach(p.Image.Base);leaf::Reset_File_State_LT(raw);}
void Set_Radio_Visible(void* raw,std::uint8_t value) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Radio*>(raw);p.Base.Enabled=value;if(!value)p.Base.Active=0;
    float color[4]={1,1,1,value?1.f:0.f};g::Set_Draw_Color(&p.Image,color);
    std::copy_n(p.Caption.Top_Color,4,color);color[3]=value?1.f:0.f;g::Set_Draw_Text_Top_Color(&p.Caption,color);
    std::copy_n(p.Caption.Bottom_Color,4,color);color[3]=value?1.f:0.f;g::Set_Draw_Text_Bottom_Color(&p.Caption,color);
}
void Set_Radio_Caption(void* raw,const void* text) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Radio*>(raw);
    const auto& dialog=*static_cast<const Dialog*>(p.Base.Parent);auto& scene=Scene();
    const auto& style=*static_cast<const Dialog_Style*>(leaf::Find_Override_Record_KW(dialog.Owner,dialog.Id,&p.Base.Name,p.Base.Style));
    g::Draw_Text staged;g::Construct_Draw_Text_Positioned(&staged,text,0,0,style.Foreground,style.Font,style.Flag4c,style.Flag4d);
    struct Cleanup{g::Draw_Text& Value;~Cleanup(){g::Destroy_Draw_Text(&Value);}} cleanup{staged};
    g::Set_Draw_Text_Top_Color(&staged,style.Foreground);g::Set_Draw_Text_Bottom_Color(&staged,style.Background);
    float x=dialog.X+p.Base.Geometry[0];
    if(p.Centered){x=x+p.Image.Base.Width*.5f;x=x+g::Draw_Text_Width(&staged)*-.5f;}else x=x+(p.Image.Base.Width+Radio_Caption_Gap());
    float y=dialog.Y+p.Base.Geometry[1];y=y+p.Image.Base.Height*.5f;y=y-g::Draw_Text_Height(&staged)*.5f;
    g::Set_Draw_Text_Position(&staged,x,y);
    Reserve(scene,1);
    auto* previous=static_cast<g::Scene2D*>(p.Caption.Base.Owner);
    if(previous && previous!=&scene)Reserve(*previous,1);
    try {g::Assign_Draw_Text(&p.Caption,&staged);}
    catch(...) {
        // DrawText assignment may commit the base before record allocation fails.
        // Keep the still-valid old record visible and owned for a same-object retry.
        if(previous && !p.Caption.Base.Owner)Append(*previous,p.Caption.Base);
        throw;
    }
    Detach(p.Caption.Base);Append(scene,p.Caption.Base);
}
#pragma pack(push,4)
struct Radio_Input {std::int32_t Type;std::uint32_t Position[2];std::uint8_t Flag,Paddingd[3];std::uint64_t Value10;std::uint32_t Value18,Padding1c;game_stl::WString Text;};
#pragma pack(pop)
static_assert(sizeof(Radio_Input)==0x40 && offsetof(Radio_Input,Flag)==0xc && offsetof(Radio_Input,Text)==0x20);
void Handle_Radio_Event(void* raw,const void* input) {
    auto& p=*static_cast<Radio*>(raw);const auto& e=*static_cast<const Radio_Input*>(input);
    if(e.Type==21)p.Selected=e.Flag;
    if(e.Type==14 || e.Type==21)Pixels(p);
    if(e.Type==1 && p.Base.Active==1){
        if((p.Base.State&0xff)==1 && !p.Selected){
            p.Selected=1;Pixels(p);Dialog_Close_Message message;Control_Message_Guard owned(message.Text,message.Wide);message.Type=2;message.Flag=p.Selected;
            leaf::Assign_String_TA(&message.Text,p.Base.Name.c_str(),p.Base.Name.Size);Notify_Control(p.Base.Parent,&message);
            // The callback may change the child list or parent;read them afterward.
            auto* parent=static_cast<Dialog*>(p.Base.Parent);auto* head=parent->Children.Head;auto* node=head->Next;
            while(node!=static_cast<Dialog*>(p.Base.Parent)->Children.Head){
                auto* sibling=*reinterpret_cast<Radio**>(reinterpret_cast<unsigned char*>(node)+0x10);
                if(sibling->Base.Style==4 && sibling->Base.Id!=p.Base.Id && sibling->Group==p.Group){
                    Radio_Input deselect{};deselect.Type=21;deselect.Text.Capacity=7;
                    struct Cleanup{Radio_Input& Value;~Cleanup(){game_stl::Tidy(&Value.Text);}} cleanup{deselect};
                    reinterpret_cast<void(*)(void*,const void*)>(sibling->Base.Vtable[14])(sibling,&deselect);
                }
                node=node->Next;
            }
        }
    }else if(e.Type==19 && p.Base.Active==1 && !p.Selected)g::Set_Texture_Rect_Pixels(&p.Image,p.Hover[0],p.Hover[1],p.Hover[2],p.Hover[3]);
    else if(e.Type!=15 && e.Type!=17 && p.Base.Active && !p.Selected)Pixels(p);
    if(e.Type==0 && p.Base.Active==1)Play_Control_Sound("GUI_Common_Dialog_Button_Press");
    if(e.Type==19 && p.Base.Active==1)Play_Control_Sound("GUI_Common_Dialog_Button_Hilight");
}
}
