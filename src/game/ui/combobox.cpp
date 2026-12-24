#include "listbox.hpp"
#include "rc_control_parser.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "combobox.hpp"
#include "dialog_storage.hpp"
#include "ui_scenes.hpp"
#include "layout.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/draw_queue.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <stdexcept>
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 10;}
void Detach(g::Draw_Primitive& p){g::Remove_Queued_Draw_Primitive(&p);if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);p.Owner=nullptr;}
g::Scene2D& Scene(){auto* p=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());if(!p)throw std::logic_error("Combobox requires UI scene");return *p;}
void Reserve(g::Scene2D& scene,unsigned extra){auto& list=scene.Layers[4];const auto n=static_cast<std::uint64_t>(list.ActiveCount)+extra;if(n>0x3fffffff)throw std::length_error("Combobox scene too large");if(n>static_cast<unsigned>(list.VectorMax))foundation::resize_trivial_vector(&list,static_cast<unsigned>(n),false,true);}
void Append(g::Scene2D& scene,g::Draw_Primitive& p){foundation::append_trivial_vector(&scene.Layers[4],static_cast<void*>(&p));p.Owner=&scene;}
struct Delete{void operator()(void* p)const{Delete_Combobox(p,1);}};
struct Wide{game_stl::WString Value{};Wide(){Value.Capacity=7;}~Wide(){game_stl::Tidy(&Value);}};
struct Style{Dialog_Style Value{};Style(){Value.Name.Capacity=7;}~Style(){game_stl::Tidy(&Value.Name);}};
Dialog& Parent(const Combobox& p){if(!p.Base.Parent || !static_cast<Dialog*>(p.Base.Parent)->Owner)throw std::logic_error("Combobox requires GUI dialog");return *static_cast<Dialog*>(p.Base.Parent);}
}
void** Combobox_Table(){static const auto table=[] {std::array<void*,25> t;std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
    E(0,Delete_Combobox);E(4,leaf::GUIGadgetComboboxClass_Set_Alpha_OZ);E(6,Attach_Combobox);E(7,Type);E(8,Clone_Combobox);E(9,Rebuild_Combobox);
    E(10,leaf::Set_Label_Visible_WJ);E(11,leaf::GUIGadgetComboboxClass_Reset_Colors_PB);E(12,leaf::GUIGadgetComboboxClass_Reset_OY);
    E(14,leaf::Dialog_Button_Input_YD);E(15,leaf::Update_Combo_Hover_SX);E(23,leaf::Clear_Pending_UI_Event_TQ);E(24,Reset_Combobox);
#undef E
    return t;}();return const_cast<void**>(table.data());}
void* Construct_Combobox(void* raw){auto& p=*static_cast<Combobox*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Combobox_Table();p.Caption={};p.Caption.Capacity=7;
    unsigned rectangles=0;bool text=false;try{std::fill_n(p.Color,4,1.f);std::fill_n(p.Shadow,4,1.f);g::Construct_Texture_Rect(&p.Left);++rectangles;g::Construct_Texture_Rect(&p.Middle);++rectangles;g::Construct_Texture_Rect(&p.Arrow);++rectangles;g::Construct_Draw_Text(&p.Renderer);text=true;
        std::fill_n(p.Normal,4,0u);std::fill_n(p.Pressed,4,0u);std::fill_n(p.Hover,4,0u);p.TextWidth=p.Zero=p.ArrowWidth=p.ArrowHeight=p.Margin=p.Extra=0;p.Child=nullptr;p.Selected=-1;p.Open=p.Hovered=p.AlignLeft=0;Reset_Combobox(raw);
    }catch(...){if(text)g::Destroy_Draw_Text(&p.Renderer);if(rectangles>2)g::Destroy_Texture_Rect(&p.Arrow);if(rectangles>1)g::Destroy_Texture_Rect(&p.Middle);if(rectangles)g::Destroy_Texture_Rect(&p.Left);game_stl::Tidy(&p.Caption);leaf::Destroy_Gui_Gadget_KJ(raw);throw;}return raw;}
void Reset_Combobox(void* raw){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Combobox*>(raw);Detach(p.Arrow.Base);Detach(p.Left.Base);Detach(p.Middle.Base);p.Hovered=0;leaf::Reset_File_State_LT(raw);}
void* Delete_Combobox(void* raw,std::uint32_t flags){auto& p=*static_cast<Combobox*>(raw);p.Base.Vtable=Combobox_Table();Reset_Combobox(raw);p.Child=nullptr;p.Caption.Size=0;const_cast<wchar_t*>(p.Caption.c_str())[0]=0;p.Open=p.AlignLeft=0;p.Selected=-1;
    g::Destroy_Draw_Text(&p.Renderer);g::Destroy_Texture_Rect(&p.Arrow);g::Destroy_Texture_Rect(&p.Middle);g::Destroy_Texture_Rect(&p.Left);game_stl::Tidy(&p.Caption);leaf::Destroy_Gui_Gadget_KJ(raw);if(flags&1)game_stl::Game_Delete(raw,sizeof(Combobox));return raw;}
void* Clone_Combobox(void* raw){std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(Combobox)),foundation::Deallocate);Construct_Combobox(block.get());std::unique_ptr<void,Delete> owned(block.release());Copy_Gadget_Fields(owned.get(),raw);return owned.release();}
void Rebuild_Combobox(void* raw){
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Combobox*>(raw);auto& dialog=Parent(p);auto& scene=Scene();std::unique_ptr<void,Delete> owned(Clone_Combobox(raw));auto& stage=*static_cast<Combobox*>(owned.get());
    const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f,sh=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;if(!std::isfinite(sw)||!std::isfinite(sh)||sw<=0||sh<=0)throw std::invalid_argument("Invalid combobox dimensions");
    std::uint32_t pixels[4]{};auto read=[&](int id,std::uint32_t* out){leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,id,out);};auto* texture=*reinterpret_cast<void**>(static_cast<unsigned char*>(dialog.Owner)+0xb0);
    const float sx=1.f/sw,sy=1.f/sh,y=dialog.Y+p.Base.Geometry[1],right=dialog.X+p.Base.Geometry[0]+p.Base.Geometry[2];float x=dialog.X+p.Base.Geometry[0];
    read(0x4e,stage.Normal);g::Construct_Texture_Rect_Resource(&stage.Arrow,right-stage.Normal[2]*sx,y,stage.Normal[2]*sx,stage.Normal[3]*sy,texture);g::Set_Texture_Rect_Pixels(&stage.Arrow,stage.Normal[0],stage.Normal[1],stage.Normal[2],stage.Normal[3]);
    read(0x52,pixels);g::Construct_Texture_Rect_Resource(&stage.Left,x,y,pixels[2]*sx,pixels[3]*sy,texture);g::Set_Texture_Rect_Pixels(&stage.Left,pixels[0],pixels[1],pixels[2],pixels[3]);x+=pixels[2]*sx;
    read(0x51,pixels);g::Construct_Texture_Rect_Resource(&stage.Middle,x,y,pixels[2]*sx,pixels[3]*sy,texture);g::Set_Texture_Rect_Pixels(&stage.Middle,pixels[0],pixels[1],pixels[2],pixels[3]);leaf::TextureRect_Align_Right_NY(&stage.Left,stage.Middle.Base.X);leaf::TextureRect_Align_Right_NY(&stage.Middle,stage.Arrow.Base.X);
    read(0x4f,stage.Hover);read(0x50,stage.Pressed);stage.TextWidth=stage.Arrow.Base.X-x;stage.Zero=0;stage.ArrowWidth=stage.Arrow.Base.Width;stage.ArrowHeight=stage.Arrow.Base.Height;Reserve(scene,3);
    g::Draw_Primitive* parts[]={&p.Arrow.Base,&p.Left.Base,&p.Middle.Base};g::Scene2D* previous[3]{};
    for(unsigned i=0;i<3;++i){previous[i]=static_cast<g::Scene2D*>(parts[i]->Owner);if(previous[i] && previous[i]!=&scene)Reserve(*previous[i],3);}
    Detach(p.Arrow.Base);Detach(p.Left.Base);Detach(p.Middle.Base);
    try{g::Assign_Texture_Rect(&p.Arrow,&stage.Arrow);g::Assign_Texture_Rect(&p.Left,&stage.Left);g::Assign_Texture_Rect(&p.Middle,&stage.Middle);}catch(...){for(unsigned i=0;i<3;++i)if(previous[i] && !parts[i]->Owner)Append(*previous[i],*parts[i]);throw;}
    std::copy_n(stage.Normal,4,p.Normal);std::copy_n(stage.Hover,4,p.Hover);std::copy_n(stage.Pressed,4,p.Pressed);p.TextWidth=stage.TextWidth;p.Zero=0;p.ArrowWidth=stage.ArrowWidth;p.ArrowHeight=stage.ArrowHeight;Append(scene,p.Arrow.Base);Append(scene,p.Left.Base);Append(scene,p.Middle.Base);
}
void Layout_Combobox_Text(void* raw){
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Combobox*>(raw);auto& dialog=Parent(p);auto& scene=Scene();Style style;Assign_Dialog_Style(&style.Value,leaf::Find_Override_Record_KW(dialog.Owner,dialog.Id,&p.Base.Name,p.Base.Style));
    Wide text;foundation::Assign_Wide_String(&text.Value,p.Caption.c_str(),p.Caption.Size);auto measure=[&]{return leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&text.Value),style.Value.Font,style.Value.Flag4d);};
    float width=measure();const float available=(p.Base.Geometry[2]-(p.Margin+p.Margin))-p.Arrow.Base.Width;if(available>0)while(width>available && text.Value.Size){--text.Value.Size;const_cast<wchar_t*>(text.Value.c_str())[text.Value.Size]=0;width=measure();}
    float x=(p.Base.Geometry[2]-p.Arrow.Base.Width)*.5f+(dialog.X+p.Base.Geometry[0]);float y=dialog.Y+p.Base.Geometry[1]+p.Base.Geometry[3]*.5f;
    g::Draw_Text stage;g::Construct_Draw_Text_Positioned(&stage,&text.Value,0,0,p.Color,style.Value.Font,style.Value.Flag4c,style.Value.Flag4d);struct Cleanup{g::Draw_Text& Value;~Cleanup(){g::Destroy_Draw_Text(&Value);}} cleanup{stage};
    x-=measure()*.5f;if(p.AlignLeft)x=(dialog.X+p.Base.Geometry[0])+.005f;y-=g::Draw_Text_Height(&stage)*.5f;g::Set_Draw_Text_Position(&stage,x,y);g::Set_Draw_Text_Top_Color(&stage,p.Color);g::Set_Draw_Text_Bottom_Color(&stage,p.Shadow);g::Set_Draw_Text_Opacity(&stage,dialog.Scale);Reserve(scene,1);
    auto* previous=static_cast<g::Scene2D*>(p.Renderer.Base.Owner);if(previous && previous!=&scene)Reserve(*previous,1);try{g::Assign_Draw_Text(&p.Renderer,&stage);}catch(...){if(previous && !p.Renderer.Base.Owner)Append(*previous,p.Renderer.Base);throw;}Detach(p.Renderer.Base);Insert_UI_Primitive_After(&scene,&p.Renderer,&p.Middle);
}
void Attach_Combobox(void* raw,void* parent){
    auto& p=*static_cast<Combobox*>(raw);auto& dialog=*static_cast<Dialog*>(parent);if(!dialog.Owner)throw std::logic_error("Combobox attachment requires GUI owner");
    std::unique_ptr<void,decltype(&foundation::Deallocate)> memory(game_stl::Game_New(sizeof(Listbox)),foundation::Deallocate);Construct_Listbox(memory.get());std::unique_ptr<void,RC_Control_Delete> owned(memory.release());auto& child=*static_cast<Listbox*>(owned.get());child.Base.Style=11;child.Base.Id=0;leaf::Assign_String_TA(&child.Base.Name,"Child Listbox",13);child.Base.Geometry[0]=p.Base.Geometry[0];
    std::uint32_t pixels[4]{};leaf::Read_Override_Values_KW(dialog.Owner,&child.Base.Name,0x30,pixels);const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f;if(!std::isfinite(sw)||sw<=0)throw std::invalid_argument("Invalid combobox attachment dimensions");child.Base.Geometry[2]=pixels[2]/sw+p.Base.Geometry[2];child.Base.Pixels[0]=p.Base.Pixels[0];child.Base.Pixels[2]=static_cast<std::int32_t>(child.Base.Geometry[2]*1024.f);child.Flag1a0=0;child.Flag1a1=1;child.Combo=raw;
    leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,0x4e,pixels);const auto pixelHeight=static_cast<std::int32_t>(pixels[3]);const float height=pixels[3]/768.f;child.Base.Geometry[1]=height+p.Base.Geometry[1];child.Base.Pixels[1]=p.Base.Pixels[1]+pixelHeight;child.Base.Geometry[3]=p.Base.Geometry[3]-height;child.Base.Pixels[3]=static_cast<std::int32_t>(child.Base.Geometry[3]*768.f);
    // Start collapsed without disabling row input. Dialog refresh uses the
    // base visibility flag, while listbox slot 10 toggles only Listbox::Active.
    // The dialog still requires Base.Active to deliver the selection release.
    child.Base.Enabled=0;
    child.Active=0;
    Dialog_Child_Transaction transaction(dialog);Publish_RC_Control(dialog,&child);owned.release();reinterpret_cast<void(*)(void*,void*)>(child.Base.Vtable[6])(&child,parent);
    p.Child=&child;p.Base.Pixels[3]=pixelHeight;p.Base.Geometry[3]=height;leaf::Reset_Owner_Span_SG(raw,parent);transaction.Commit();
}

}
