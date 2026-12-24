#include "progressbar.hpp"
#include "dialog_storage.hpp"
#include "layout.hpp"
#include "ui_scenes.hpp"
#include "game/application/launch_display.hpp"
#include "game/render/draw_queue.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mr/leaf_api_mr.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <climits>
#include <memory>
#include <stdexcept>
namespace engine::ui {
namespace {
namespace g=graphics;
std::uint32_t Type(void*){return 6;}
void Detach(g::Draw_Primitive& p){g::Remove_Queued_Draw_Primitive(&p);if(p.Owner)leaf::Remove_From_Six_Render_Lists_CE(p.Owner,&p);p.Owner=nullptr;}
void Detach_All(Progressbar& p){for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Detach(at->Base);Detach(p.Left.Base);Detach(p.Right.Base);}
void Clear_Tiles(Progressbar& p){while(p.Tiles.Last!=p.Tiles.First){g::Destroy_Texture_Rect(p.Tiles.Last-1);--p.Tiles.Last;}}
struct Delete {void operator()(void* p)const{Delete_Progressbar(p,1);}};
g::Scene2D& Scene(){auto* scene=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());if(!scene)throw std::logic_error("Progressbar requires UI scene");return *scene;}
void Reserve(g::Scene2D& scene,std::size_t extra){auto& layer=scene.Layers[4];const auto count=static_cast<std::uint64_t>(layer.ActiveCount)+extra;if(count>0x3fffffff)throw std::length_error("Progressbar scene count");if(count>static_cast<unsigned>(layer.VectorMax))foundation::resize_trivial_vector(&layer,static_cast<unsigned>(count),false,true);}
void Append(g::Scene2D& scene,g::Draw_Primitive& p){foundation::append_trivial_vector(&scene.Layers[4],static_cast<void*>(&p));p.Owner=&scene;}
}
void** Progressbar_Table(){static const auto table=[] {std::array<void*,25> t;std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
 E(0,Delete_Progressbar);E(4,leaf::GUIGadgetProgressbarClass_Animate_MQ);E(7,Type);E(8,Clone_Progressbar);E(9,Rebuild_Progressbar);E(10,Set_Progressbar_Visible);E(11,leaf::GUIGadgetProgressbarClass_Reset_Color_MR);E(12,leaf::GUIGadgetProgressbarClass_Reset_MQ);E(14,leaf::GUIGadgetProgressbarClass_Handle_Event);E(24,Clear_Progressbar);
#undef E
 return t;}();return const_cast<void**>(table.data());}
void* Construct_Progressbar(void* raw){auto& p=*static_cast<Progressbar*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Progressbar_Table();p.Tiles={};unsigned made=0;
 try{g::Construct_Texture_Rect(&p.Left);++made;g::Construct_Texture_Rect(&p.Right);++made;std::fill_n(p.Empty,4,0u);std::fill_n(p.Filled,4,0u);p.Visible=1;Clear_Progressbar(raw);p.Fraction=0;}
 catch(...){if(made>1)g::Destroy_Texture_Rect(&p.Right);if(made)g::Destroy_Texture_Rect(&p.Left);leaf::Destroy_Gui_Gadget_KJ(raw);throw;}return raw;}
void* Clear_Progressbar(void* raw){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Progressbar*>(raw);Detach_All(p);Clear_Tiles(p);return leaf::Reset_File_State_LT(raw);}
void* Delete_Progressbar(void* raw,std::uint32_t flags){auto& p=*static_cast<Progressbar*>(raw);p.Base.Vtable=Progressbar_Table();Clear_Progressbar(raw);p.Fraction=0;if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);g::Destroy_Texture_Rect(&p.Right);g::Destroy_Texture_Rect(&p.Left);leaf::Destroy_Gui_Gadget_KJ(raw);if(flags&1)game_stl::Game_Delete(raw,sizeof(p));return raw;}
void* Clone_Progressbar(void* raw){std::unique_ptr<void,decltype(&foundation::Deallocate)> block(game_stl::Game_New(sizeof(Progressbar)),foundation::Deallocate);Construct_Progressbar(block.get());std::unique_ptr<void,Delete> owned(block.release());Copy_Gadget_Fields(owned.get(),raw);return owned.release();}
void Set_Progressbar_Visible(void* raw,std::uint8_t visible){g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Progressbar*>(raw);if(p.Visible && !visible)Detach_All(p);else if(!p.Visible && visible){auto& scene=Scene();Reserve(scene,p.Tiles.size()+2);for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Append(scene,at->Base);Append(scene,p.Left.Base);Append(scene,p.Right.Base);}p.Visible=visible;}
void Rebuild_Progressbar(void* raw){
 g::Require_Draw_Queue_Mutation();auto& p=*static_cast<Progressbar*>(raw);if(!p.Visible){Detach_All(p);return;}auto* parent=static_cast<Dialog*>(p.Base.Parent);if(!parent || !parent->Owner)throw std::logic_error("Progressbar requires GUI dialog");auto& scene=Scene();
 const float sw=Layout_Mode()?static_cast<float>(Layout_Render_Width()):1024.f,sh=Layout_Mode()?static_cast<float>(Layout_Render_Height()):768.f;if(!std::isfinite(sw)||!std::isfinite(sh)||sw<=0||sh<=0)throw std::invalid_argument("Invalid progressbar dimensions");
 std::unique_ptr<void,Delete> owned(Clone_Progressbar(raw));auto& stage=*static_cast<Progressbar*>(owned.get());std::uint32_t pixels[4]{};auto read=[&](int id,std::uint32_t* out){leaf::Read_Override_Values_KW(parent->Owner,&p.Base.Name,id,out);};auto* texture=*reinterpret_cast<void**>(static_cast<unsigned char*>(parent->Owner)+0xb0);const float sx=1/sw,sy=1/sh,x=parent->X+p.Base.Geometry[0],y=parent->Y+p.Base.Geometry[1];
 auto make=[&](g::Texture_Rect& rect,float tx,float width,float height,const std::uint32_t* pixels){g::Construct_Texture_Rect_Resource(&rect,tx,y,width,height,texture);g::Set_Texture_Rect_Pixels(&rect,pixels[0],pixels[1],pixels[2],pixels[3]);};
 read(0x53,pixels);make(stage.Left,x,pixels[2]*sx,pixels[3]*sy,pixels);float start=x+pixels[2]*sx;read(0x56,pixels);const float right=x+(p.Base.Geometry[2]-pixels[2]*sx),tileHeight=pixels[3]*sy;make(stage.Right,right,pixels[2]*sx,pixels[3]*sy,pixels);read(0x54,stage.Empty);read(0x55,stage.Filled);
 const float span=right-start,rawCount=static_cast<float>(engine::application::Launch_Display().Mode.Width)*span/static_cast<float>(stage.Empty[2]);if(!stage.Empty[2] || !std::isfinite(rawCount) || rawCount>=static_cast<float>(INT32_MAX) || rawCount<static_cast<float>(INT32_MIN))throw std::invalid_argument("Invalid progressbar tile extent");const auto count=std::max(static_cast<std::int32_t>(rawCount),1);const auto total=p.Tiles.size()+static_cast<unsigned>(count);if(total>0x3fffffff/sizeof(g::Texture_Rect))throw std::length_error("Progressbar tile count");
 auto* tiles=static_cast<g::Texture_Rect*>(game_stl::Allocate_Bytes(total*sizeof(g::Texture_Rect)));stage.Tiles={tiles,tiles,tiles+total};
 // Native rebuild retains earlier segments and appends the new geometry. Copies are unpublished.
 for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at){auto copy=*at;copy.Base.Owner=nullptr;g::Copy_Texture_Rect(stage.Tiles.Last,&copy);++stage.Tiles.Last;}
 const float step=span/static_cast<float>(count);for(int i=0;i<count;++i){make(*stage.Tiles.Last,start,step,tileHeight,stage.Empty);++stage.Tiles.Last;start+=step;}leaf::TextureRect_Align_Right_NY(stage.Tiles.Last-1,right);Reserve(scene,total+2);
 auto* leftOwner=static_cast<g::Scene2D*>(p.Left.Base.Owner);auto* rightOwner=static_cast<g::Scene2D*>(p.Right.Base.Owner);if(leftOwner && leftOwner!=&scene)Reserve(*leftOwner,2);if(rightOwner && rightOwner!=&scene)Reserve(*rightOwner,2);
 Detach(p.Left.Base);Detach(p.Right.Base);
 try{g::Assign_Texture_Rect(&p.Left,&stage.Left);g::Assign_Texture_Rect(&p.Right,&stage.Right);}catch(...){if(leftOwner && !p.Left.Base.Owner)Append(*leftOwner,p.Left.Base);if(rightOwner && !p.Right.Base.Owner)Append(*rightOwner,p.Right.Base);throw;}
 // Preserve the live tile history until both cap replacements have succeeded.
 for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Detach(at->Base);Clear_Tiles(p);if(p.Tiles.First)game_stl::Free_Storage(&p.Tiles);
 p.Tiles=stage.Tiles;stage.Tiles={};std::copy_n(stage.Empty,4,p.Empty);std::copy_n(stage.Filled,4,p.Filled);for(auto* at=p.Tiles.First;at!=p.Tiles.Last;++at)Append(scene,at->Base);Append(scene,p.Left.Base);Append(scene,p.Right.Base);
}
}
