#include "editbox.hpp"
#include "game/localization/database.hpp"
#include "ui_scenes.hpp"
#include "layout.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/draw_queue.hpp"
#include "game/input/ime_locale.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_mb/leaf_api_mb.hpp"
#include "game/leaf/leaf_ma/leaf_api_ma.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_acw/leaf_api_acw.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <xmmintrin.h>
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 7;}
bool True(void*){return true;}
void* Text(void* raw){return &static_cast<Editbox*>(raw)->Text;}
struct Wide {game_stl::WString Value{};Wide(){Value.Capacity=7;}~Wide(){game_stl::Tidy(&Value);}void Assign(const wchar_t* p,std::size_t n){foundation::Assign_Wide_String(&Value,p,n);}};
void Detach(g::Draw_Primitive& p){g::Remove_Queued_Draw_Primitive(&p);if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);p.Owner=nullptr;}
void Clear_Tiles(Editbox& p){while(p.Tiles.Last!=p.Tiles.First){g::Destroy_Texture_Rect(p.Tiles.Last-1);--p.Tiles.Last;}}
struct Delete {void operator()(void* p)const{Delete_Editbox(p,1);}};
g::Scene2D& Scene(){auto* p=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());if(!p)throw std::logic_error("Editbox requires UI scene");return *p;}
void Reserve(g::Scene2D& scene,unsigned extra){auto& list=scene.Layers[4];const auto n=static_cast<std::uint64_t>(list.ActiveCount)+extra;if(n>0x3fffffff)throw std::length_error("Editbox scene too large");if(n>static_cast<unsigned>(list.VectorMax))foundation::resize_trivial_vector(&list,static_cast<unsigned>(n),false,true);}
void Append(g::Scene2D& scene,g::Draw_Primitive& p){foundation::append_trivial_vector(&scene.Layers[4],static_cast<void*>(&p));p.Owner=&scene;}
float Measure(Editbox& p,game_stl::WString& text){return leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&text),p.Style.Font,p.Style.Flag4d);}
void Layout_Ready(const Editbox& p){if(!p.Base.Parent || !static_cast<const Dialog*>(p.Base.Parent)->Owner || !p.Style.Font)throw std::logic_error("Editbox requires dialog and font layout");}
}
float& Edit_Caret_Width(){static float width=(1.f/1024.f)+(1.f/1024.f);return width;}
void Initialize_Edit_Caret_Width(){const float q=1.f/1024.f;Edit_Caret_Width()=q+q;}
void** Editbox_Table(){static const auto table=[] {std::array<void*,31> t{};std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
    E(0,Delete_Editbox);E(4,leaf::GUIGadgetEditboxClass_Animate_MQ);E(7,Type);E(8,Clone_Editbox);E(9,Rebuild_Editbox);E(10,Set_Gadget_Enabled);
    E(11,leaf::GUIGadgetEditboxClass_Reset_Colors_MB);E(12,leaf::GUIGadgetEditboxClass_Hide_MA);E(14,leaf::Handle_Edit_Event_ACW);E(15,leaf::Tick_Editbox_Cursor_SR);E(16,True);E(17,True);
    E(20,Set_Editbox_Text);E(22,Text);E(24,Reset_Editbox);E(25,leaf::GUIGadgetEditboxClass_Refresh_Caret_Color_LX);E(26,leaf::GUIGadgetEditboxClass_Reset_Selection_ML);
    E(27,Layout_Editbox_Text);E(28,leaf::Handle_Edit_Character_ACW);E(29,leaf::Handle_Edit_Key_ACW);E(30,leaf::Dispatch_Modified_Gui_Event_TP);
#undef E
    return t;}();return const_cast<void**>(table.data());}
void* Construct_Editbox(void* raw){
    auto& p=*static_cast<Editbox*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Editbox_Table();p.Style={};p.Style.Name.Capacity=7;p.Style.Scale=1;
    std::fill_n(p.Style.Foreground,4,1.f);std::fill_n(p.Style.Background,4,1.f);p.Text={};p.Text.Capacity=7;p.Display={};p.Display.Capacity=7;p.Tiles={};bool text=false,caret=false;
    try{g::Construct_Draw_Text(&p.Renderer);text=true;g::Construct_Draw_Primitive(&p.Caret);caret=true;p.MarginX=p.MarginY=0;Reset_Editbox(raw);p.Blink=0;p.BlinkFrame=0;p.Cursor=0;p.Password=0;p.Alignment=0;p.Filename=0;p.Maximum=256;p.UndefinedKey=p.Flag129=p.Flag12a=0;p.AllowScroll=1;p.FirstVisible=p.LastVisible=-1;}
    catch(...){if(caret)g::Destroy_Draw_Primitive(&p.Caret);if(text)g::Destroy_Draw_Text(&p.Renderer);game_stl::Tidy(&p.Display);game_stl::Tidy(&p.Text);game_stl::Tidy(&p.Style.Name);leaf::Destroy_Gui_Gadget_KJ(raw);throw;}return raw;
}
void* Reset_Editbox(void* raw){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Editbox*>(raw);Detach(p.Caret);for(auto* tile=p.Tiles.First;tile!=p.Tiles.Last;++tile)Detach(tile->Base);Clear_Tiles(p);return leaf::Reset_File_State_LT(raw);}
void* Delete_Editbox(void* raw,std::uint32_t flags){auto& p=*static_cast<Editbox*>(raw);p.Base.Vtable=Editbox_Table();Reset_Editbox(raw);p.Blink=0;p.BlinkFrame=0;p.Cursor=0;p.Maximum=-1;p.Text.Size=0;const_cast<wchar_t*>(p.Text.c_str())[0]=0;
    g::Destroy_Draw_Primitive(&p.Caret);g::Destroy_Draw_Text(&p.Renderer);if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);game_stl::Tidy(&p.Display);game_stl::Tidy(&p.Text);game_stl::Tidy(&p.Style.Name);leaf::Destroy_Gui_Gadget_KJ(raw);if(flags&1)game_stl::Game_Delete(raw,sizeof(Editbox));return raw;}
void* Clone_Editbox(void* raw){std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(Editbox)),foundation::Deallocate);Construct_Editbox(block.get());std::unique_ptr<void,Delete> owned(block.release());Copy_Gadget_Fields(owned.get(),raw);static_cast<Editbox*>(owned.get())->Alignment=static_cast<Editbox*>(raw)->Alignment;return owned.release();}
void Rebuild_Editbox(void* raw){
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Editbox*>(raw);if(!p.Base.Parent)throw std::logic_error("Editbox requires dialog");const auto& dialog=*static_cast<const Dialog*>(p.Base.Parent);if(!dialog.Owner)throw std::logic_error("Editbox requires GUI owner");auto& scene=Scene();
    std::unique_ptr<void,Delete> owned(Clone_Editbox(raw));auto& stage=*static_cast<Editbox*>(owned.get());stage.Base.Parent=p.Base.Parent;
    auto* style=leaf::Find_Override_Record_KW(dialog.Owner,dialog.Id,&p.Base.Name,p.Base.Style);Assign_Dialog_Style(&stage.Style,style);
    const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f,sh=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;
    if(!std::isfinite(sw)||!std::isfinite(sh)||sw<=0||sh<=0)throw std::invalid_argument("Invalid editbox dimensions");const float sx=1.f/sw,sy=1.f/sh;
    struct Pixels {std::uint32_t X,Y,Width,Height;} pixels{};auto read=[&](int id){leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,id,&pixels.X);};read(0x4a);
    stage.TextHeight=leaf::Field_Over_Probe_Ratio(stage.Style.Font,stage.Style.Flag4c,stage.Style.Flag4d);const float width=p.Base.Geometry[2],height=(pixels.Height*4.f)*sy+stage.TextHeight;
    stage.Base.Geometry[3]=height;stage.Base.Pixels[3]=_mm_cvttss_si32(_mm_set_ss(height*768.f));const float x=dialog.X+p.Base.Geometry[0],y=dialog.Y+p.Base.Geometry[1],right=width+x,bottom=height+y;
    auto* texture=*reinterpret_cast<void**>(static_cast<unsigned char*>(dialog.Owner)+0xb0);auto* memory=static_cast<g::Texture_Rect*>(game_stl::Allocate_Bytes(9*sizeof(g::Texture_Rect)));stage.Tiles={memory,memory,memory+9};
    auto append=[&](float tx,float ty,float w,float h){auto* tile=stage.Tiles.Last;g::Construct_Texture_Rect_Resource(tile,tx,ty,w,h,texture);++stage.Tiles.Last;g::Set_Texture_Rect_Pixels(tile,pixels.X,pixels.Y,pixels.Width,pixels.Height);};
    read(0x4d);append(x,y,width,height);read(0x4b);append(x,y,pixels.Width*sx,pixels.Height*sy);const float ltx=pixels.Width*sx+x,lty=pixels.Height*sy+y;
    read(0x46);append(x,bottom-pixels.Height*sy,pixels.Width*sx,pixels.Height*sy);const float lbx=pixels.Width*sx+x,lby=bottom-pixels.Height*sy;
    read(0x47);append(right-pixels.Width*sx,bottom-pixels.Height*sy,pixels.Width*sx,pixels.Height*sy);const float rbx=right-pixels.Width*sx,rby=bottom-pixels.Height*sy;
    read(0x4c);append(right-pixels.Width*sx,y,pixels.Width*sx,pixels.Height*sy);const float rtx=right-pixels.Width*sx,rty=pixels.Height*sy+y;
    read(0x4a);append(ltx,y,rtx-ltx,pixels.Height*sy);leaf::TextureRect_Align_Right_NY(stage.Tiles.Last-1,rtx);stage.MarginY=pixels.Height*sy;
    read(0x45);append(lbx,bottom-pixels.Height*sy,rbx-lbx,pixels.Height*sy);leaf::TextureRect_Align_Right_NY(stage.Tiles.Last-1,rbx);
    read(0x48);append(x,lty,pixels.Width*sx,lby-lty);leaf::TextureRect_Align_Bottom_NY(stage.Tiles.Last-1,lby);stage.MarginX=pixels.Width*sx;
    read(0x49);append(right-pixels.Width*sx,rty,pixels.Width*sx,rby-rty);leaf::TextureRect_Align_Bottom_NY(stage.Tiles.Last-1,rby);
    g::Set_Draw_Position(&stage.Caret,x+stage.MarginX,y+stage.MarginY);g::Set_Draw_Extent(&stage.Caret,Edit_Caret_Width(),stage.TextHeight);const float clear[4]={1,1,1,0};g::Set_Draw_Color(&stage.Caret,clear);Reserve(scene,10);
    Detach(p.Caret);for(auto* tile=p.Tiles.First;tile!=p.Tiles.Last;++tile)Detach(tile->Base);Clear_Tiles(p);if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);
    game_stl::Tidy(&p.Style.Name);p.Style=stage.Style;stage.Style.Name={};stage.Style.Name.Capacity=7;p.Tiles=stage.Tiles;stage.Tiles={};p.TextHeight=stage.TextHeight;p.MarginX=stage.MarginX;p.MarginY=stage.MarginY;p.Base.Geometry[3]=height;p.Base.Pixels[3]=stage.Base.Pixels[3];
    g::Assign_Draw_Primitive(&p.Caret,&stage.Caret);for(auto* tile=p.Tiles.First;tile!=p.Tiles.Last;++tile)Append(scene,tile->Base);Append(scene,p.Caret);
}
void* Prepare_Edit_Display(void* raw,void* input){auto& p=*static_cast<Editbox*>(raw);auto& text=*static_cast<game_stl::WString*>(input);
    if(p.Password){if(text.Size>static_cast<std::uint64_t>(INT32_MAX))throw std::length_error("Editbox password too long");const std::wstring masked(static_cast<std::size_t>(text.Size),L'*');foundation::Assign_Wide_String(&p.Display,masked.data(),masked.size());}
    else if(&p.Display!=&text)foundation::Assign_Wide_String(&p.Display,text.c_str(),text.Size);return &p.Display;
}
void Fit_Edit_Text(void* raw,void* input){
    auto& p=*static_cast<Editbox*>(raw);auto& text=*static_cast<game_stl::WString*>(input);if(text.Size>INT32_MAX)throw std::length_error("Editbox text too long");const auto n=static_cast<std::int32_t>(text.Size);
    if(p.Cursor<0 || p.Cursor>n)throw std::out_of_range("Editbox cursor outside text");
    const float available=p.Base.Geometry[2]-(p.MarginX+p.MarginX);if(!std::isfinite(available) || available<Edit_Caret_Width())throw std::invalid_argument("Editbox narrower than caret");
    auto* display=static_cast<game_stl::WString*>(Prepare_Edit_Display(raw,input));
    if(!(Measure(p,*display)+Edit_Caret_Width()>available)){p.FirstVisible=0;p.LastVisible=n;return;}
    // Prepare can overwrite Display while it is also the caller's input.
    const std::wstring full(text.c_str(),static_cast<std::size_t>(text.Size));
    Wide candidate;auto fits=[&](int first,int count){if(first<0 || first>n || count<0)throw std::out_of_range("Invalid editbox visible range");candidate.Assign(full.data()+first,static_cast<std::size_t>(std::min(count,n-first)));auto* view=static_cast<game_stl::WString*>(Prepare_Edit_Display(raw,&candidate.Value));return !(Measure(p,*view)+Edit_Caret_Width()>available);};
    if(p.FirstVisible<0 || p.LastVisible<0 || p.LastVisible<=p.FirstVisible){p.FirstVisible=0;p.LastVisible=n;while(!fits(0,p.LastVisible) && p.FirstVisible!=p.LastVisible)--p.LastVisible;}
    if(p.Cursor==0){p.FirstVisible=0;for(int count=n;;--count){p.LastVisible=count;if(fits(0,count)||!count)break;}}
    else if(p.Cursor==n){p.LastVisible=n;for(int first=0;first<=n;++first){p.FirstVisible=first;if(fits(first,n-first))break;}}
    else {
        bool shifted=false;
        while(p.LastVisible<p.Cursor){++p.FirstVisible;++p.LastVisible;shifted=true;}
        while(p.Cursor<p.FirstVisible){--p.FirstVisible;--p.LastVisible;shifted=true;}
        if(shifted){for(int count=n;;--count){p.LastVisible=p.FirstVisible+count;if(fits(p.FirstVisible,count)||!count)break;}}
        p.FirstVisible=std::max(p.FirstVisible,0);p.LastVisible=std::min(p.LastVisible,n);
    }
    foundation::Assign_Wide_String(&text,full.data(),full.size());
}
void Refresh_Edit_Caret(void* raw){
    auto& p=*static_cast<Editbox*>(raw);const auto length=p.Text.Size;Fit_Edit_Text(raw,&p.Text);float offset=0;
    if(length && p.Cursor!=p.FirstVisible){if(p.Cursor==p.LastVisible)offset=g::Draw_Text_Width(&p.Renderer);else {if(p.FirstVisible<0 || p.Cursor<p.FirstVisible || static_cast<std::uint64_t>(p.Cursor)>p.Text.Size)throw std::out_of_range("Invalid editbox caret range");Wide prefix;prefix.Assign(p.Text.c_str()+p.FirstVisible,p.Cursor-p.FirstVisible);offset=Measure(p,*static_cast<game_stl::WString*>(Prepare_Edit_Display(raw,&prefix.Value)));}}
    g::Set_Draw_Position(&p.Caret,p.Renderer.Base.X+offset,p.Caret.Y);
}
void Layout_Editbox_Text(void* raw){
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Editbox*>(raw);Layout_Ready(p);auto& dialog=*static_cast<Dialog*>(p.Base.Parent);auto& scene=Scene();
    if(!p.Tiles.size())throw std::logic_error("Editbox text requires constructed frame");
    float color[4];std::copy_n(p.Style.Foreground,4,color);
    if(p.UndefinedKey){auto* undefined=localization::Find_Name(&localization::Master_Text(),"TEXT_KEY_UNDEFINED");if(undefined && p.Text.Size==undefined->size() && std::equal(undefined->begin(),undefined->end(),p.Text.c_str())){color[0]=1;color[1]=color[2]=0;color[3]=1;}}
    auto* display=static_cast<game_stl::WString*>(Prepare_Edit_Display(raw,&p.Text));Fit_Edit_Text(raw,display);
    const auto first=static_cast<std::uint64_t>(std::max(p.FirstVisible,0));if(first>display->Size || p.LastVisible<p.FirstVisible)throw std::out_of_range("Invalid editbox visible range");Wide visible;visible.Assign(display->c_str()+first,std::min(display->Size-first,static_cast<std::uint64_t>(p.LastVisible-p.FirstVisible)));
    float x;if(p.Alignment==2){float extra=((p.Base.Geometry[2]-(p.MarginX+p.MarginX))-Measure(p,visible.Value))*.5f;if(!(extra>0))extra=0;x=(extra+p.Base.Geometry[0])+(p.MarginX+dialog.X);}
    else if(p.Alignment==1)x=(((dialog.X+p.Base.Geometry[0])+p.Base.Geometry[2])-p.MarginX)-Measure(p,visible.Value);
    else x=(p.MarginX+p.Base.Geometry[0])+dialog.X;
    g::Draw_Text stage;g::Construct_Draw_Text_Positioned(&stage,&visible.Value,0,0,color,p.Style.Font,p.Style.Flag4c,p.Style.Flag4d);struct Cleanup{g::Draw_Text& Value;~Cleanup(){g::Destroy_Draw_Text(&Value);}} cleanup{stage};
    const float y=(dialog.Y+p.Base.Geometry[1])+(p.Base.Geometry[3]*.5f)-g::Draw_Text_Height(&stage)*.5f;g::Set_Draw_Text_Position(&stage,x,y);g::Set_Draw_Text_Top_Color(&stage,color);g::Set_Draw_Text_Bottom_Color(&stage,p.Style.Background);g::Set_Draw_Text_Opacity(&stage,dialog.Scale);Reserve(scene,1);
    auto* previous=static_cast<g::Scene2D*>(p.Renderer.Base.Owner);if(previous && previous!=&scene)Reserve(*previous,1);
    try{g::Assign_Draw_Text(&p.Renderer,&stage);}catch(...){if(previous && !p.Renderer.Base.Owner)Append(*previous,p.Renderer.Base);throw;}
    Detach(p.Renderer.Base);Insert_UI_Primitive_After(&scene,&p.Renderer,p.Tiles.Last-1);
}
bool Insert_Edit_Character(void* raw,char character){auto& p=*static_cast<Editbox*>(raw);if(p.Text.Size>INT32_MAX)throw std::length_error("Editbox text too long");const auto previous=static_cast<std::int32_t>(p.Text.Size);if(p.Maximum!=-1 && previous>=p.Maximum)return false;
    const char input[2]={character,0};wchar_t converted[16]{};if(MultiByteToWideChar(engine::ime::Current_Codepage(),0,input,1,converted,10)!=1)return false;const auto code=static_cast<std::uint16_t>(converted[0]);
    if(!p.AllowScroll){Wide trial;trial.Assign(p.Text.c_str(),p.Text.Size);void* result;leaf::Insert_Wide_Character_UB(&trial.Value,&result,trial.Value.c_str()+trial.Value.Size,code);const auto width=Measure(p,*static_cast<game_stl::WString*>(Prepare_Edit_Display(raw,&trial.Value)))+Edit_Caret_Width();if(width>p.Base.Geometry[2]-(p.MarginX+p.MarginX))return false;}
    if(p.Cursor<0 || p.Cursor>previous)throw std::out_of_range("Invalid editbox insertion cursor");const bool empty=!p.Text.Size,atEnd=p.Cursor==previous;void* result;const auto position=empty||atEnd?p.Text.Size:static_cast<std::uint64_t>(p.Cursor);leaf::Insert_Wide_Character_UB(&p.Text,&result,p.Text.c_str()+position,code);p.Cursor=empty?1:atEnd?static_cast<std::int32_t>(p.Text.Size):p.Cursor+1;return true;
}
void Set_Editbox_Text(void* raw,void* input){auto& p=*static_cast<Editbox*>(raw);auto& text=*static_cast<game_stl::WString*>(input);
    if(!p.AllowScroll){auto* display=static_cast<game_stl::WString*>(Prepare_Edit_Display(raw,input));if(!(Measure(p,*display)+Edit_Caret_Width()>p.Base.Geometry[2]-(p.MarginX+p.MarginX)))foundation::Assign_Wide_String(&p.Text,text.c_str(),text.Size);}
    else {const auto size=p.Maximum==-1?text.Size:std::min(text.Size,static_cast<std::uint64_t>(std::max(p.Maximum,0)));foundation::Assign_Wide_String(&p.Text,text.c_str(),size);}
    p.Cursor=0;p.FirstVisible=p.LastVisible=-1;reinterpret_cast<void(*)(void*)>(p.Base.Vtable[27])(raw);Refresh_Edit_Caret(raw);
}
}
