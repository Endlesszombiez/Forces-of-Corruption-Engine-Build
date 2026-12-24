#include "vertical_scrollbar.hpp"
#include "dialog_storage.hpp"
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
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_mh/leaf_api_mh.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace leaf_eb {bool GUIGadgetVScrollbarClass_Point_In_Box(void*,const float*);}
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 8;}
void Detach(g::Draw_Primitive& p){g::Remove_Queued_Draw_Primitive(&p);if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);p.Owner=nullptr;}
void Clear_Tiles(Vertical_Scrollbar& p){while(p.Tiles.Last!=p.Tiles.First){g::Destroy_Texture_Rect(p.Tiles.Last-1);--p.Tiles.Last;}}
struct Delete{void operator()(void* p)const{Delete_Vertical_Scrollbar(p,1);}};
void Reserve(g::Scene2D& scene,unsigned extra){auto& layer=scene.Layers[4];const auto n=static_cast<std::uint64_t>(layer.ActiveCount)+extra;if(n>0x3fffffff)throw std::length_error("Scrollbar scene too large");if(n>static_cast<unsigned>(layer.VectorMax))foundation::resize_trivial_vector(&layer,static_cast<unsigned>(n),false,true);}
void Append(g::Scene2D& scene,g::Draw_Primitive& p){foundation::append_trivial_vector(&scene.Layers[4],static_cast<void*>(&p));p.Owner=&scene;}
}
void** Vertical_Scrollbar_Table(){static const auto table=[] {std::array<void*,25> t;std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
    E(0,Delete_Vertical_Scrollbar);E(4,leaf::GUIGadgetVScrollbarClass_Animate_MQ);E(7,Type);E(8,Clone_Vertical_Scrollbar);E(9,Rebuild_Vertical_Scrollbar);
    E(10,leaf::GUIGadgetVScrollbarClass_Set_Visible_MW);E(11,leaf::GUIGadgetVScrollbarClass_Update_Images_MH);E(12,leaf::GUIGadgetVScrollbarClass_Set_Inactive_Colors);
    E(14,leaf::Handle_Vertical_Scrollbar_YB);E(15,leaf::Update_Scrollbar_Mouse_SS);E(16,leaf_eb::GUIGadgetVScrollbarClass_Point_In_Box);E(24,Reset_Vertical_Scrollbar);
#undef E
    return t;}();return const_cast<void**>(table.data());}
void* Construct_Vertical_Scrollbar(void* raw){auto& p=*static_cast<Vertical_Scrollbar*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Vertical_Scrollbar_Table();p.Tiles={};unsigned rects=0;
    try{g::Construct_Texture_Rect(&p.Thumb);++rects;g::Construct_Texture_Rect(&p.Top);++rects;g::Construct_Texture_Rect(&p.Bottom);++rects;std::memset(p.Pixels,0,0xf8);Reset_Vertical_Scrollbar(raw);p.Fraction=0;p.Target=nullptr;p.UpdatingTarget=0;p.Active=1;}
    catch(...){if(rects>2)g::Destroy_Texture_Rect(&p.Bottom);if(rects>1)g::Destroy_Texture_Rect(&p.Top);if(rects)g::Destroy_Texture_Rect(&p.Thumb);leaf::Destroy_Gui_Gadget_KJ(raw);throw;}return raw;}
void* Reset_Vertical_Scrollbar(void* raw){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Vertical_Scrollbar*>(raw);Detach(p.Thumb.Base);Detach(p.Top.Base);Detach(p.Bottom.Base);for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Detach(at->Base);Clear_Tiles(p);p.Hover=0;std::fill_n(p.Track,4,0.f);std::fill_n(p.TopHit,4,0.f);std::fill_n(p.BottomHit,4,0.f);p.Repeat=-1;return leaf::Reset_File_State_LT(raw);}
void* Delete_Vertical_Scrollbar(void* raw,std::uint32_t flags){auto& p=*static_cast<Vertical_Scrollbar*>(raw);p.Base.Vtable=Vertical_Scrollbar_Table();Reset_Vertical_Scrollbar(raw);p.Active=1;p.Fraction=0;p.Target=nullptr;p.UpdatingTarget=0;g::Destroy_Texture_Rect(&p.Bottom);g::Destroy_Texture_Rect(&p.Top);g::Destroy_Texture_Rect(&p.Thumb);if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);leaf::Destroy_Gui_Gadget_KJ(raw);if(flags&1)game_stl::Game_Delete(raw,sizeof(Vertical_Scrollbar));return raw;}
void* Clone_Vertical_Scrollbar(void* raw){std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(Vertical_Scrollbar)),foundation::Deallocate);Construct_Vertical_Scrollbar(block.get());std::unique_ptr<void,Delete> owned(block.release());Copy_Gadget_Fields(owned.get(),raw);return owned.release();}
float Vertical_Scrollbar_Thumb_Y(void* raw){auto& p=*static_cast<Vertical_Scrollbar*>(raw);const float extent=p.Track[3]-p.Thumb.Base.Height;float delta=extent*p.Fraction;if(!(delta>0))delta=0;if(delta>=extent)delta=extent;return p.Top.Base.Y+p.Track[1]+delta;}
void Rebuild_Vertical_Scrollbar(void* raw){
    g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Vertical_Scrollbar*>(raw);if(!p.Base.Parent || !static_cast<Dialog*>(p.Base.Parent)->Owner)throw std::logic_error("Scrollbar requires GUI dialog");auto& dialog=*static_cast<Dialog*>(p.Base.Parent);auto* scene=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());if(!scene)throw std::logic_error("Scrollbar requires UI scene");
    std::unique_ptr<void,Delete> owned(Clone_Vertical_Scrollbar(raw));auto& stage=*static_cast<Vertical_Scrollbar*>(owned.get());stage.Fraction=p.Fraction;stage.Thumb.Base.Height=p.Thumb.Base.Height;std::copy_n(p.Track,4,stage.Track);
    const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f,sh=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;if(!std::isfinite(sw)||!std::isfinite(sh)||sw<=0||sh<=0)throw std::invalid_argument("Invalid scrollbar dimensions");const float sx=1.f/sw,sy=1.f/sh,x=dialog.X+p.Base.Geometry[0],y=dialog.Y+p.Base.Geometry[1];
    auto read=[&](int id,unsigned index){leaf::Read_Override_Values_KW(dialog.Owner,&p.Base.Name,id,stage.Pixels[index]);};auto* texture=*reinterpret_cast<void**>(static_cast<unsigned char*>(dialog.Owner)+0xb0);
    auto make=[&](g::Texture_Rect& rect,float tx,float ty,float width,float height,unsigned index){g::Construct_Texture_Rect_Resource(&rect,tx,ty,width,height,texture);const auto* r=stage.Pixels[index];g::Set_Texture_Rect_Pixels(&rect,r[0],r[1],r[2],r[3]);};
    read(0x32,0);make(stage.Top,x,y,stage.Pixels[0][2]*sx,stage.Pixels[0][3]*sy,0);float start=stage.Pixels[0][3]*sy+y;
    read(0x2d,3);const float bottomHeight=stage.Pixels[3][3]*sy,bottomY=y+(p.Base.Geometry[3]-bottomHeight);make(stage.Bottom,x,bottomY,stage.Pixels[3][2]*sx,bottomHeight,3);
    read(0x30,6);const float rawCount=((bottomY-start)*sh)/static_cast<float>(stage.Pixels[6][3]);if(!stage.Pixels[6][3] || !std::isfinite(rawCount) || rawCount>=static_cast<float>(INT32_MAX) || rawCount<static_cast<float>(INT32_MIN))throw std::invalid_argument("Invalid scrollbar tile extent");const auto count=std::max(static_cast<std::int32_t>(rawCount),1);if(count>0x3fffffff/static_cast<int>(sizeof(g::Texture_Rect)))throw std::length_error("Scrollbar tile count too large");
    auto* tiles=static_cast<g::Texture_Rect*>(game_stl::Allocate_Bytes(static_cast<std::size_t>(count)*sizeof(g::Texture_Rect)));stage.Tiles={tiles,tiles,tiles+count};const float step=(bottomY-start)/static_cast<float>(count);for(int i=0;i<count;++i){make(*stage.Tiles.Last,x,start,stage.Pixels[6][2]*sx,step,6);++stage.Tiles.Last;start+=step;}leaf::TextureRect_Align_Bottom_NY(stage.Tiles.Last-1,bottomY);
    read(0x31,7);const float thumbY=Vertical_Scrollbar_Thumb_Y(&stage);make(stage.Thumb,x,thumbY,stage.Pixels[7][2]*sx,stage.Pixels[7][3]*sy,7);const float width=p.Base.Geometry[2]>stage.Thumb.Base.Width?p.Base.Geometry[2]:stage.Thumb.Base.Width;
    stage.Track[0]=0;stage.Track[1]=stage.Top.Base.Height;stage.Track[2]=width;stage.Track[3]=(p.Base.Geometry[3]-stage.Top.Base.Height)-stage.Bottom.Base.Height;stage.TopHit[0]=stage.TopHit[1]=0;stage.TopHit[2]=stage.Top.Base.Width;stage.TopHit[3]=stage.Top.Base.Height;stage.BottomHit[0]=0;stage.BottomHit[1]=stage.Bottom.Base.Y-stage.Top.Base.Y;stage.BottomHit[2]=stage.Bottom.Base.Width;stage.BottomHit[3]=stage.Bottom.Base.Height;
    read(0x34,1);read(0x2f,4);read(0x33,2);read(0x2e,5);read(0x35,8);read(0x36,9);read(0x37,10);read(0x38,11);Reserve(*scene,static_cast<unsigned>(count)+3);
    g::Draw_Primitive* parts[]={&p.Thumb.Base,&p.Top.Base,&p.Bottom.Base};g::Scene2D* previous[3]{};for(unsigned i=0;i<3;++i){previous[i]=static_cast<g::Scene2D*>(parts[i]->Owner);if(previous[i] && previous[i]!=scene)Reserve(*previous[i],3);}
    // A throwing final texture release may commit a prefix;keep all live rectangles owned for retry.
    for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Detach(at->Base);Clear_Tiles(p);if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);for(auto* part:parts)Detach(*part);
    try{g::Assign_Texture_Rect(&p.Top,&stage.Top);g::Assign_Texture_Rect(&p.Bottom,&stage.Bottom);g::Assign_Texture_Rect(&p.Thumb,&stage.Thumb);}catch(...){for(unsigned i=0;i<3;++i)if(previous[i] && !parts[i]->Owner)Append(*previous[i],*parts[i]);throw;}
    p.Tiles=stage.Tiles;stage.Tiles={};std::memcpy(p.Pixels,stage.Pixels,sizeof p.Pixels);std::copy_n(stage.Track,4,p.Track);std::copy_n(stage.TopHit,4,p.TopHit);std::copy_n(stage.BottomHit,4,p.BottomHit);p.Base.Geometry[2]=width;Append(*scene,p.Top.Base);Append(*scene,p.Bottom.Base);for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Append(*scene,at->Base);Append(*scene,p.Thumb.Base);
}
}
