#include "checkbox.hpp"
#include "pushbutton.hpp"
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
namespace leaf_dq {void GUIGadgetCheckboxClass_Unregister_Children_And_Reset(void*);}
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 3;}
void Detach(g::Draw_Primitive& p) {
    g::Remove_Queued_Draw_Primitive(&p);
    if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);
    p.Owner=nullptr;
}
g::Scene2D& Scene() {
    auto* p=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());
    if(!p)throw std::logic_error("Checkbox requires primary UI scene");return *p;
}
void Reserve(g::Scene2D& scene,unsigned count) {
    auto& layer=scene.Layers[4];const auto needed=static_cast<std::uint64_t>(layer.ActiveCount)+count;
    if(needed>0x3fffffff)throw std::length_error("Checkbox scene too large");
    if(needed>static_cast<std::uint32_t>(layer.VectorMax))foundation::resize_trivial_vector(&layer,static_cast<unsigned>(needed),false,true);
}
void Append(g::Scene2D& scene,g::Draw_Primitive& p) {
    foundation::append_trivial_vector(&scene.Layers[4],static_cast<void*>(&p));p.Owner=&scene;
}
void Pixels(Checkbox& p) {
    const auto* r=p.Checked==1?p.Selected:p.Normal;
    g::Set_Texture_Rect_Pixels(&p.Image,r[0],r[1],r[2],r[3]);
}
struct Delete {void operator()(void* p)const{Delete_Checkbox(p,1);}};
void Sound(const char* name) {
    const auto service=Pushbutton_Sound_Service();
    if(!service)throw std::logic_error("Checkbox sound service is not bound");
    game_stl::String text{};game_stl::Construct_Empty(&text);
    struct Cleanup{game_stl::String& Value;~Cleanup(){game_stl::Tidy(&Value);}} cleanup{text};
    leaf::Assign_String_TA(&text,name,std::strlen(name));service(text,0);
}
}
void** Checkbox_Table() {
    static const auto table=[] {
        std::array<void*,25> t;std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
        E(0,Delete_Checkbox);E(4,leaf::GUIGadgetCheckboxClass_Set_Depth_OI);E(7,Type);
        E(8,Clone_Checkbox);E(9,Rebuild_Checkbox);E(10,Set_Checkbox_Visible);
        E(11,Activate_Checkbox);E(12,leaf::GUIGadgetCheckboxClass_Reset_Colors_OI);
        E(14,Handle_Checkbox_Event);E(20,Set_Checkbox_Caption);E(24,leaf_dq::GUIGadgetCheckboxClass_Unregister_Children_And_Reset);
#undef E
        return t;
    }();return const_cast<void**>(table.data());
}
void* Construct_Checkbox(void* raw) {
    auto& p=*static_cast<Checkbox*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Checkbox_Table();
    bool image=false,caption=false;
    try {
        g::Construct_Texture_Rect(&p.Image);image=true;g::Construct_Draw_Text(&p.Caption);caption=true;
        std::fill_n(p.Selected,4,0);std::fill_n(p.Normal,4,0);p.Checked=0;
        leaf::Reset_File_State_LT(raw);
    } catch(...) {
        if(caption)g::Destroy_Draw_Text(&p.Caption);if(image)g::Destroy_Texture_Rect(&p.Image);
        leaf::Destroy_Gui_Gadget_KJ(raw);throw;
    }return raw;
}
void* Delete_Checkbox(void* raw,std::uint32_t flags) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Checkbox*>(raw);p.Base.Vtable=Checkbox_Table();
    Detach(p.Image.Base);Detach(p.Caption.Base);leaf::Reset_File_State_LT(raw);p.Checked=0;
    g::Destroy_Draw_Text(&p.Caption);g::Destroy_Texture_Rect(&p.Image);leaf::Destroy_Gui_Gadget_KJ(raw);
    if(flags&1)game_stl::Game_Delete(raw,sizeof(Checkbox));return raw;
}
void* Clone_Checkbox(void* raw) {
    std::unique_ptr<void,decltype(&foundation::Deallocate)> storage(game_stl::Game_New(sizeof(Checkbox)),foundation::Deallocate);
    Construct_Checkbox(storage.get());std::unique_ptr<void,Delete> owned(storage.release());
    Copy_Gadget_Fields(owned.get(),raw);return owned.release();
}
void Rebuild_Checkbox(void* raw) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Checkbox*>(raw);if(!p.Base.Enabled)return;
    const auto& dialog=*static_cast<const Dialog*>(p.Base.Parent);auto& scene=Scene();
    const float width=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f;
    const float height=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;
    leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,13,p.Selected);
    leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,12,p.Normal);
    g::Texture_Rect staged;
    g::Construct_Texture_Rect_Resource(&staged,dialog.X+p.Base.Geometry[0],dialog.Y+p.Base.Geometry[1],static_cast<float>(p.Normal[2])/width,static_cast<float>(p.Normal[3])/height,*reinterpret_cast<void**>(static_cast<unsigned char*>(dialog.Owner)+0xb0));
    struct Cleanup{g::Texture_Rect& Value;~Cleanup(){g::Destroy_Texture_Rect(&Value);}} cleanup{staged};
    const auto* pixels=p.Checked?p.Selected:p.Normal;g::Set_Texture_Rect_Pixels(&staged,pixels[0],pixels[1],pixels[2],pixels[3]);
    Reserve(scene,1);g::Assign_Texture_Rect(&p.Image,&staged);Detach(p.Image.Base);Append(scene,p.Image.Base);
    p.Base.Geometry[2]=static_cast<float>(p.Normal[2])/width;p.Base.Geometry[3]=static_cast<float>(p.Normal[3])/height;
    p.Base.Pixels[2]=static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(p.Base.Geometry[2]*1024.f)));
    p.Base.Pixels[3]=static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(p.Base.Geometry[3]*768.f)));
}
void Activate_Checkbox(void* raw) {
    auto& p=*static_cast<Checkbox*>(raw);const auto& dialog=*static_cast<const Dialog*>(p.Base.Parent);
    const auto& style=*static_cast<const Dialog_Style*>(leaf::Find_Override_Record_KW(dialog.Owner,dialog.Id,&p.Base.Name,5));
    const float white[4]={1,1,1,1};g::Set_Draw_Color(&p.Image,white);
    g::Set_Draw_Text_Top_Color(&p.Caption,style.Foreground);g::Set_Draw_Text_Bottom_Color(&p.Caption,style.Background);p.Base.Active=1;
}
void Set_Checkbox_Visible(void* raw,std::uint8_t value) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Checkbox*>(raw);
    if(!p.Base.Enabled && value) {
        auto& scene=Scene();Reserve(scene,2);Append(scene,p.Image.Base);Append(scene,p.Caption.Base);
    }else if(p.Base.Enabled && !value){Detach(p.Image.Base);Detach(p.Caption.Base);}
    p.Base.Enabled=value;
}
void Set_Checkbox_Caption(void* raw,const void* text) {
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Checkbox*>(raw);if(!p.Base.Enabled)return;
    const auto& dialog=*static_cast<const Dialog*>(p.Base.Parent);auto& scene=Scene();
    const auto& style=*static_cast<const Dialog_Style*>(leaf::Find_Override_Record_KW(dialog.Owner,dialog.Id,&p.Base.Name,5));
    g::Draw_Text staged;g::Construct_Draw_Text_Positioned(&staged,text,0,0,style.Foreground,style.Font,style.Flag4c,style.Flag4d);
    struct Cleanup{g::Draw_Text& Value;~Cleanup(){g::Destroy_Draw_Text(&Value);}} cleanup{staged};
    g::Set_Draw_Text_Top_Color(&staged,style.Foreground);g::Set_Draw_Text_Bottom_Color(&staged,style.Background);
    const float width=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f;
    g::Set_Draw_Text_Position(&staged,dialog.X+p.Base.Geometry[0]+p.Image.Base.Width+7.f/width,dialog.Y+p.Base.Geometry[1]+p.Image.Base.Height*.5f-g::Draw_Text_Height(&staged)*.5f);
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
void Handle_Checkbox_Event(void* raw,void* input) {
    auto& p=*static_cast<Checkbox*>(raw);const auto* words=static_cast<const std::int32_t*>(input);
    if(words[0]==0x16){p.Checked=*static_cast<const std::uint8_t*>(static_cast<const void*>(words+3));Pixels(p);}
    if(words[0]==1) {
        if(p.Base.Active!=1 || (p.Base.State&0xff)!=1)return;
        p.Checked^=1;Pixels(p);Sound("GUI_Common_Dialog_Button_Press");
        Dialog_Close_Message event;game_stl::Construct_Empty(&event.Text);event.Wide.Capacity=7;
        struct Cleanup{Dialog_Close_Message& Value;~Cleanup(){game_stl::Tidy(&Value.Text);game_stl::Tidy(&Value.Wide);}} cleanup{event};
        event.Type=3;event.Flag=p.Checked;leaf::Assign_String_TA(&event.Text,p.Base.Name.c_str(),p.Base.Name.Size);
        reinterpret_cast<void(*)(void*)>(static_cast<Dialog*>(p.Base.Parent)->Callback)(&event);
    }
    if(words[0]==0x13 && p.Base.Active==1 && (p.Base.State&0xff)==0)Sound("GUI_Common_Dialog_Button_Hilight");
}
}
