#include "slider.hpp"
#include "dialog_storage.hpp"
#include "layout.hpp"
#include "ui_scenes.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/draw_queue.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_mr/leaf_api_mr.hpp"
#include "game/leaf/leaf_nw/leaf_api_nw.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
namespace leaf_eb {bool GUIGadgetTrackbarSliderClass_Point_In_Box(void*,const float*);}
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 5;}
std::array<g::Texture_Rect*,5> Textures(Slider& p){return {&p.Thumb,&p.Right,&p.Left,&p.Top,&p.Bottom};}
void Detach(g::Texture_Rect& p){g::Remove_Queued_Draw_Primitive(&p);if(p.Base.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Base.Owner,&p);p.Base.Owner=nullptr;}
void Clear_Tiles(Slider& p){while(p.Tiles.Last!=p.Tiles.First){auto* last=p.Tiles.Last-1;g::Destroy_Texture_Rect(last);--p.Tiles.Last;}}
struct Delete {void operator()(void* p)const{Delete_Slider(p,1);}};
void Copy_Detached(g::Texture_Rect& destination,const g::Texture_Rect& source){auto borrowed=source;borrowed.Base.Owner=nullptr;borrowed.References=0;g::Assign_Texture_Rect(&destination,&borrowed);}
void Swap(g::Texture_Rect& a,g::Texture_Rect& b){std::swap(a,b);std::swap(a.References,b.References);}
void Reserve_Tiles(Slider& p,std::size_t count){
    if(count<=p.Tiles.capacity())return;
    if(count>std::numeric_limits<std::size_t>::max()/sizeof(g::Texture_Rect))throw std::length_error("Slider tile overflow");
    auto* memory=static_cast<g::Texture_Rect*>(game_stl::Allocate_Bytes(count*sizeof(g::Texture_Rect)));
    const auto size=p.Tiles.size();if(size)std::memcpy(memory,p.Tiles.First,size*sizeof(g::Texture_Rect));
    // Staging tiles are detached; their inline strings have no interior pointers.
    if(p.Tiles.First)game_stl::Deallocate_Bytes(p.Tiles.First,p.Tiles.capacity()*sizeof(g::Texture_Rect));
    p.Tiles={memory,memory+size,memory+count};
}
void Copy_Tile(Slider& p,const g::Texture_Rect& source){
    auto* value=p.Tiles.Last;g::Construct_Texture_Rect(value);
    try{Copy_Detached(*value,source);}catch(...){g::Destroy_Texture_Rect(value);throw;}++p.Tiles.Last;
}
void Build(g::Texture_Rect& p,float x,float y,float width,float height,void* texture,const Slider_Pixels& pixels){
    g::Texture_Rect staged;g::Construct_Texture_Rect_Resource(&staged,x,y,width,height,texture);
    struct Cleanup{g::Texture_Rect& Value;~Cleanup(){g::Destroy_Texture_Rect(&Value);}} cleanup{staged};
    g::Set_Texture_Rect_Pixels(&staged,pixels.X,pixels.Y,pixels.Width,pixels.Height);g::Assign_Texture_Rect(&p,&staged);
}
std::size_t Count(float span,float screen,std::uint32_t pixels){
    const float ratio=(span*screen)/static_cast<float>(pixels);
    if(!std::isfinite(ratio) || ratio>=2147483648.f || ratio< -2147483648.f)throw std::invalid_argument("Invalid slider tile span");
    return static_cast<std::size_t>(std::max(1,static_cast<std::int32_t>(ratio)));
}
void Append_Tile(Slider& p,float x,float y,float width,float height,void* texture,const Slider_Pixels& pixels){
    auto* value=p.Tiles.Last;g::Construct_Texture_Rect(value);
    try{Build(*value,x,y,width,height,texture,pixels);}catch(...){g::Destroy_Texture_Rect(value);throw;}++p.Tiles.Last;
}
void Reserve_Scene(g::Scene2D& scene,std::size_t extra){
    auto& layer=scene.Layers[4];const auto needed=static_cast<std::uint64_t>(layer.ActiveCount)+extra;
    if(needed>0x3fffffff)throw std::length_error("Slider scene too large");
    if(needed>static_cast<std::uint32_t>(layer.VectorMax))foundation::resize_trivial_vector(&layer,static_cast<unsigned>(needed),false,true);
}
void Append(g::Scene2D& scene,g::Texture_Rect& p){foundation::append_trivial_vector(&scene.Layers[4],static_cast<void*>(&p));p.Base.Owner=&scene;}
void Stage(Slider& stage,const Slider& p,const Dialog& dialog){
    const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f;
    const float sh=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;
    if(!std::isfinite(sw)||!std::isfinite(sh)||sw<=0||sh<=0)throw std::invalid_argument("Invalid slider layout dimensions");
    const float iw=1.f/sw,ih=1.f/sh;
    const float x=dialog.X+p.Base.Geometry[0],y=dialog.Y+p.Base.Geometry[1];
    void* texture=*reinterpret_cast<void* const*>(static_cast<const unsigned char*>(dialog.Owner)+0xb0);
    auto read=[&](int id,Slider_Pixels& output){leaf::Read_Override_Values_KW(dialog.Owner,&stage.Base.Name,id,&output.X);};
    if(p.Base.Style==6){
        read(0x14,stage.LeftNormal);read(0x11,stage.RightNormal);
        Slider_Pixels leftPixels{},rightPixels{},middlePixels{},thumbPixels{};
        read(0x0e,leftPixels);read(0x10,rightPixels);read(0x0f,middlePixels);read(0x17,thumbPixels);
        Build(stage.Left,x,y,stage.LeftNormal.Width*iw,stage.LeftNormal.Height*ih,texture,stage.LeftNormal);
        const float leftX=stage.LeftNormal.Width*iw+x;
        const float start=leftX+leftPixels.Width*iw;
        const float rightButton=(x+p.Base.Geometry[2])-stage.RightNormal.Width*iw;
        Build(stage.Right,rightButton,y,stage.RightNormal.Width*iw,stage.RightNormal.Height*ih,texture,stage.RightNormal);
        const float rightX=rightButton-rightPixels.Width*iw;
        const auto count=Count(rightX-start,sw,middlePixels.Width);
        if(count>0x3fffffffu-2 || p.Tiles.size()>0x3fffffffu-count-2)throw std::length_error("Slider tile count overflow");
        Reserve_Tiles(stage,p.Tiles.size()+count+2);
        for(auto* old=p.Tiles.First;old!=p.Tiles.Last;++old)Copy_Tile(stage,*old);
        const auto capIndex=stage.Tiles.size();
        Append_Tile(stage,leftX,y,leftPixels.Width*iw,leftPixels.Height*ih,texture,leftPixels);
        Append_Tile(stage,rightX,y,rightPixels.Width*iw,rightPixels.Height*ih,texture,rightPixels);
        const float step=(rightX-start)/static_cast<float>(count);float next=start;
        for(std::size_t i=0;i<count;++i){Append_Tile(stage,next,y,step,middlePixels.Height*ih,texture,middlePixels);next+=step;}
        auto& last=stage.Tiles.Last[-1];leaf::TextureRect_Align_Right_NY(&last,rightX);
        const auto& leftCap=stage.Tiles.First[capIndex];const auto& rightCap=stage.Tiles.First[capIndex+1];
        stage.Track.X=leftCap.Base.X-stage.Left.Base.X;stage.Track.Width=(rightCap.Base.X-leftCap.Base.X)+rightCap.Base.Width;
        // The recovered helper reads the previous thumb width and the new track/left.
        const float thumbX=leaf::Scaled_Clamped_Offset_A(&stage);
        Build(stage.Thumb,thumbX,y,thumbPixels.Width*iw,thumbPixels.Height*ih,texture,thumbPixels);
        stage.Base.Geometry[3]=stage.Thumb.Base.Height>p.Base.Geometry[3]?stage.Thumb.Base.Height:p.Base.Geometry[3];
        stage.Track.Y=0;stage.Track.Height=stage.Thumb.Base.Height;
        stage.LeftHit={0,stage.Left.Base.Y-stage.Thumb.Base.Y,stage.Left.Base.Width,stage.Left.Base.Height};
        stage.RightHit={stage.Right.Base.X-stage.Left.Base.X,stage.Right.Base.Y-stage.Thumb.Base.Y,stage.Right.Base.Width,stage.Right.Base.Height};
        read(0x12,stage.RightHover);read(0x13,stage.RightPressed);read(0x15,stage.LeftHover);read(0x16,stage.LeftPressed);
    }else{
        read(0x3e,stage.TopNormal);read(0x39,stage.BottomNormal);read(0x3c,stage.Middle);read(0x3d,stage.ThumbPixels);
        Build(stage.Top,x,y,stage.TopNormal.Width*iw,stage.TopNormal.Height*ih,texture,stage.TopNormal);
        const float start=stage.TopNormal.Height*ih+y;
        const float bottom=y+(p.Base.Geometry[3]-stage.BottomNormal.Height*ih);
        Build(stage.Bottom,x,bottom,stage.BottomNormal.Width*iw,stage.BottomNormal.Height*ih,texture,stage.BottomNormal);
        const auto count=Count(bottom-start,sh,stage.Middle.Height);if(count>0x3fffffffu)throw std::length_error("Slider tile count overflow");Reserve_Tiles(stage,count);
        const float step=(bottom-start)/static_cast<float>(count);float next=start;
        for(std::size_t i=0;i<count;++i){Append_Tile(stage,x,next,stage.Middle.Width*iw,step,texture,stage.Middle);next+=step;}
        auto& last=stage.Tiles.Last[-1];leaf::TextureRect_Align_Bottom_NY(&last,bottom);
        // Vertical placement uses the new top but the old track and thumb height.
        const float thumbY=leaf::Scaled_Offset_B(&stage);
        Build(stage.Thumb,x,thumbY,stage.ThumbPixels.Width*iw,stage.ThumbPixels.Height*ih,texture,stage.ThumbPixels);
        stage.Base.Geometry[2]=stage.Thumb.Base.Width>p.Base.Geometry[2]?stage.Thumb.Base.Width:p.Base.Geometry[2];
        stage.Track={0,stage.Top.Base.Height,stage.Base.Geometry[2],(p.Base.Geometry[3]-stage.Top.Base.Height)-stage.Bottom.Base.Height};
        stage.TopHit={0,0,stage.Top.Base.Width,stage.Top.Base.Height};
        stage.BottomHit={0,stage.Bottom.Base.Y-stage.Top.Base.Y,stage.Bottom.Base.Width,stage.Bottom.Base.Height};
        read(0x40,stage.TopHover);read(0x3b,stage.BottomHover);read(0x3f,stage.TopPressed);read(0x3a,stage.BottomPressed);
        for(unsigned i=0;i<4;++i)read(0x41+i,stage.Disabled[i]);
    }
}
}
void** Slider_Table(){
    static const auto table=[] {std::array<void*,25> t;std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
        E(0,Delete_Slider);E(4,leaf::GUIGadgetTrackbarSliderClass_Set_Opacity_MR);E(7,Type);E(8,Clone_Slider);E(9,Rebuild_Slider);
        E(10,leaf::GUIGadgetTrackbarSliderClass_Set_Visible_NW);E(11,leaf::GUIGadgetTrackbarSliderClass_Reset_Color_MW);E(12,leaf::GUIGadgetTrackbarSliderClass_Reset_MQ);
        E(14,leaf::Handle_Slider_Event_YO);E(15,leaf::Horizontal_Scrollbar_Input_YD);E(16,leaf_eb::GUIGadgetTrackbarSliderClass_Point_In_Box);E(24,Reset_Slider);
#undef E
        return t;}();return const_cast<void**>(table.data());
}
void* Construct_Slider(void* raw){
    auto& p=*static_cast<Slider*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Slider_Table();p.Tiles={};unsigned completed=0;
    try{for(auto* texture:Textures(p)){g::Construct_Texture_Rect(texture);++completed;}std::memset(&p.Track,0,3*sizeof(Slider_Rect));std::memset(&p.RightNormal,0,0x140);p.Hover=0;p.Repeat=-1;p.Progress=0;p.Steps=100;p.LeftHot=p.RightHot=0;p.Mode=1;}
    catch(...){auto textures=Textures(p);while(completed)g::Destroy_Texture_Rect(textures[--completed]);leaf::Destroy_Gui_Gadget_KJ(raw);throw;}return raw;
}
void* Reset_Slider(void* raw){
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Slider*>(raw);
    for(auto* texture:Textures(p))Detach(*texture);for(auto* tile=p.Tiles.First;tile!=p.Tiles.Last;++tile)Detach(*tile);
    Clear_Tiles(p);p.Hover=0;p.Repeat=-1;std::memset(&p.Track,0,3*sizeof(Slider_Rect));p.TopHit={};p.BottomHit={};return leaf::Reset_File_State_LT(raw);
}
void* Delete_Slider(void* raw,std::uint32_t flags){
    auto& p=*static_cast<Slider*>(raw);Reset_Slider(raw);p.Progress=0;p.Steps=100;p.LeftHot=p.RightHot=0;
    auto textures=Textures(p);for(unsigned i=5;i>0;--i)g::Destroy_Texture_Rect(textures[i-1]);
    if(p.Tiles.First)game_stl::Deallocate_Bytes(p.Tiles.First,p.Tiles.capacity()*sizeof(g::Texture_Rect));p.Tiles={};leaf::Destroy_Gui_Gadget_KJ(raw);
    if(flags&1)game_stl::Game_Delete(raw,sizeof(Slider));return raw;
}
void* Clone_Slider(void* raw){
    std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(Slider)),foundation::Deallocate);Construct_Slider(block.get());
    std::unique_ptr<void,Delete> owned(block.release());Copy_Gadget_Fields(owned.get(),raw);return owned.release();
}
void Rebuild_Slider(void* raw){
    g::Require_Draw_Queue_Mutation();if(!g::Is_Render_Thread())throw std::logic_error("Slider rebuild requires renderer thread");
    auto& p=*static_cast<Slider*>(raw);if(p.Base.Style!=6 && p.Base.Style!=7)return;
    const auto* dialog=static_cast<const Dialog*>(p.Base.Parent);auto* scene=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());
    if(!dialog||!dialog->Owner||!scene)throw std::logic_error("Slider requires dialog,GUI owner and primary scene");
    std::unique_ptr<void,Delete> owned(Clone_Slider(raw));auto& staged=*static_cast<Slider*>(owned.get());staged.Base.Parent=p.Base.Parent;
    staged.Progress=p.Progress;staged.Steps=p.Steps;staged.Track=p.Track;staged.LeftHit=p.LeftHit;staged.RightHit=p.RightHit;staged.TopHit=p.TopHit;staged.BottomHit=p.BottomHit;
    std::memcpy(&staged.RightNormal,&p.RightNormal,0x120);auto source=Textures(p),target=Textures(staged);for(unsigned i=0;i<5;++i)Copy_Detached(*target[i],*source[i]);
    Stage(staged,p,*dialog);Reserve_Scene(*scene,staged.Tiles.size()+3);
    for(auto* tile=p.Tiles.First;tile!=p.Tiles.Last;++tile)Detach(*tile);
    const unsigned first=p.Base.Style==6?2:3,second=p.Base.Style==6?1:4;
    for(unsigned i:{0u,first,second}){Detach(*source[i]);Swap(*source[i],*target[i]);}
    std::swap(p.Tiles,staged.Tiles);std::copy_n(staged.Base.Geometry,4,p.Base.Geometry);
    p.Track=staged.Track;p.LeftHit=staged.LeftHit;p.RightHit=staged.RightHit;p.TopHit=staged.TopHit;p.BottomHit=staged.BottomHit;std::memcpy(&p.RightNormal,&staged.RightNormal,0x120);
    Append(*scene,*source[first]);Append(*scene,*source[second]);for(auto* tile=p.Tiles.First;tile!=p.Tiles.Last;++tile)Append(*scene,*tile);Append(*scene,p.Thumb);
}
}
