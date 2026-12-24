#include "text_gadget.hpp"
#include "dialog_styles.hpp"
#include "ui_scenes.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/render_thread.hpp"
#include "game/text/line_wrap.hpp"
#include "game/text/raster_font.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include <array>
#include <bit>
#include <memory>
#include <utility>
#include <xmmintrin.h>
namespace engine::ui {
namespace {
namespace g=graphics;
template<class F>F Slot(void* p,unsigned n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
void Clear_Lines(DynamicVectorClass<void*>& v){for(int i=0;i<v.ActiveCount;++i)if(auto* p=v.Vector[i]){Slot<void*(*)(void*,std::uint32_t)>(p,0)(p,1);if(i<v.ActiveCount && v.Vector[i]==p)v.Vector[i]=nullptr;}v.ActiveCount=0;}
void Tidy_Vector(void* p){foundation::resize_trivial_vector(static_cast<DynamicVectorClass<void*>*>(p),0,false,false);}
void* Delete_Vector(void* p,std::uint32_t flags){Tidy_Vector(p);if(flags&1)game_stl::Game_Delete(p,0x18);return p;}
void* vector_table[]={reinterpret_cast<void*>(&Delete_Vector)};
void Empty_Event(void*,void*){} // Actual concrete text event behavior.
std::uint32_t Text_Type(void*){return 1;}
const std::array<void*,25>& Table(){static const auto result=[] {
 std::array<void*,25> t{};std::copy_n(Gadget_Base_Table(),25,t.begin());
#define E(n,fn) t[n]=reinterpret_cast<void*>(&fn)
 E(0,Delete_Text_Gadget);E(4,Set_Text_Gadget_Opacity);E(7,Text_Type);E(8,Clone_Text_Gadget);
 E(10,Set_Text_Gadget_Render_Enabled);E(11,Refresh_Text_Gadget_Colors);E(12,Reset_Text_Gadget_Colors);
 E(14,Empty_Event);E(18,Rebuild_Text_Gadget);E(20,Set_Text_Gadget_Text);E(21,Set_Text_Gadget_Color);E(24,Clear_Text_Gadget);
#undef E
 return t;}();return result;}
Dialog_Style& Style(Text_Gadget& p){auto& dialog=*static_cast<Dialog*>(p.Base.Parent);return *static_cast<Dialog_Style*>(leaf::Find_Override_Record_KW(dialog.Owner,dialog.Id,&p.Base.Name,p.Base.Style));}
struct Cache {
 game_stl::WString Value{};Cache(const game_stl::WString& input){Value.Capacity=7;foundation::Assign_Wide_String(&Value,input.c_str(),input.Size);}
 ~Cache(){game_stl::Tidy(&Value);}Cache(const Cache&)=delete;Cache& operator=(const Cache&)=delete;
};
struct Draw_Delete {void operator()(g::Draw_Text* p)const{if(p)g::Delete_Draw_Text(p,1);}};
struct Gadget_Delete {void operator()(Text_Gadget* p)const{if(p)Delete_Text_Gadget(p,1);}};
struct Lines {
 DynamicVectorClass<void*> Value{vector_table,nullptr,0,0,0};
 ~Lines(){Clear_Lines(Value);Tidy_Vector(&Value);}Lines()=default;Lines(const Lines&)=delete;Lines& operator=(const Lines&)=delete;
};
void Require_Mutation(const Text_Gadget& p){text::Require_Text_Record_Observer_Mutation();if(p.Draws.ActiveCount && !g::Is_Render_Thread())throw std::logic_error("Text gadget lifetime requires renderer thread");}
}
void** Text_Gadget_Table(){return const_cast<void**>(Table().data());}
void* Construct_Text_Gadget(void* raw){auto& p=*static_cast<Text_Gadget*>(raw);leaf::Construct_GUI_Gadget_LL(raw);p.Base.Vtable=Text_Gadget_Table();p.Draws={vector_table,nullptr,0,0,0};p.RenderEnabled=1;p.Cached.Pointer=nullptr;p.Cached.Size=0;p.Cached.Capacity=7;leaf::Reset_File_State_LT(raw);return raw;}
void* Clear_Text_Gadget(void* raw){auto& p=*static_cast<Text_Gadget*>(raw);Require_Mutation(p);Clear_Lines(p.Draws);return leaf::Reset_File_State_LT(raw);}
void Destroy_Text_Gadget(void* raw){auto& p=*static_cast<Text_Gadget*>(raw);Require_Mutation(p);p.Base.Vtable=Text_Gadget_Table();Clear_Text_Gadget(raw);game_stl::Tidy(&p.Cached);Tidy_Vector(&p.Draws);leaf::Destroy_Gui_Gadget_KJ(raw);}
void* Delete_Text_Gadget(void* raw,std::uint32_t flags){Destroy_Text_Gadget(raw);if(flags&1)game_stl::Game_Delete(raw,sizeof(Text_Gadget));return raw;}
void* Clone_Text_Gadget(void* raw){auto* p=static_cast<Text_Gadget*>(game_stl::Game_New(sizeof(Text_Gadget)));Construct_Text_Gadget(p);std::unique_ptr<Text_Gadget,Gadget_Delete> guard(p);Copy_Gadget_Fields(p,raw);return guard.release();}
void Set_Text_Gadget_Opacity(void* raw,float value){auto& p=*static_cast<Text_Gadget*>(raw);for(int i=0;i<p.Draws.ActiveCount;++i)Slot<void(*)(void*,float)>(p.Draws.Vector[i],8)(p.Draws.Vector[i],value);}
void Set_Text_Gadget_Color(void* raw,const void* color){auto& p=*static_cast<Text_Gadget*>(raw);for(int i=0;i<p.Draws.ActiveCount;++i)Slot<void(*)(void*,const void*)>(p.Draws.Vector[i],5)(p.Draws.Vector[i],color);}
void Refresh_Text_Gadget_Colors(void* raw){auto& p=*static_cast<Text_Gadget*>(raw);auto& format=Style(p);for(int i=0;i<p.Draws.ActiveCount;++i){Slot<void(*)(void*,const void*)>(p.Draws.Vector[i],24)(p.Draws.Vector[i],format.Foreground);Slot<void(*)(void*,const float*)>(p.Draws.Vector[i],25)(p.Draws.Vector[i],format.Background);}p.Base.Active=1;}
void Reset_Text_Gadget_Colors(void* raw){auto& p=*static_cast<Text_Gadget*>(raw);Set_Text_Gadget_Color(raw,g::Global_Color_Data(g::Global_Color::Gadget_Shade));p.Base.Active=0;}
void Set_Text_Gadget_Render_Enabled(void* raw,std::uint8_t value){auto& p=*static_cast<Text_Gadget*>(raw);const auto old=p.RenderEnabled;p.RenderEnabled=value;try{Slot<void(*)(void*,const void*,const float*,const float*)>(raw,18)(raw,&p.Cached,nullptr,nullptr);}catch(...){p.RenderEnabled=old;throw;}}
void Set_Text_Gadget_Text(void* raw,const void* words){auto& format=Style(*static_cast<Text_Gadget*>(raw));Slot<void(*)(void*,const void*,const float*,const float*)>(raw,18)(raw,words,format.Foreground,format.Background);}
void Rebuild_Text_Gadget(void* raw,const void* words,const float* primary,const float* secondary){
 auto& p=*static_cast<Text_Gadget*>(raw);Require_Mutation(p);Cache cache(*static_cast<const game_stl::WString*>(words));Lines staged;
 staged.Value.IsAllocated=p.Draws.IsAllocated;
 auto* scene=static_cast<g::Scene2D*>(Primary_UI_Scene_Pointer());
 if(p.RenderEnabled && cache.Value.Size){
  auto& dialog=*static_cast<Dialog*>(p.Base.Parent);auto& format=Style(p);text::Owned_Wide_Lines wrapped;
  leaf::Wrap_Text_Lines_UT(&cache.Value,p.Base.Geometry[2],format.Font,format.Flag4d,wrapped.Storage(),0);
  if(wrapped.ActiveCount && !scene)throw std::logic_error("Text gadget requires primary UI scene");
  if(p.Draws.VectorMax)foundation::resize_trivial_vector(&staged.Value,p.Draws.VectorMax,false,false);
  float offset=0;
  for(int i=0;i<wrapped.ActiveCount;++i){
   std::unique_ptr<void,decltype(&foundation::Deallocate)> memory(game_stl::Game_New(sizeof(g::Draw_Text)),foundation::Deallocate);
   g::Construct_Draw_Text_Positioned(memory.get(),wrapped.Vector+i,dialog.X+p.Base.Geometry[0],(dialog.Y+p.Base.Geometry[1])+offset,format.Foreground,format.Font,format.Flag4c,format.Flag4d);
   std::unique_ptr<g::Draw_Text,Draw_Delete> draw(static_cast<g::Draw_Text*>(memory.release()));
   g::Set_Draw_Text_Top_Color(draw.get(),primary?primary:format.Foreground);g::Set_Draw_Text_Bottom_Color(draw.get(),secondary?secondary:format.Background);g::Set_Draw_Text_Opacity(draw.get(),dialog.Fade);
   if(p.Base.Style==1 || p.Base.Style==2){float x=dialog.X+p.Base.Geometry[0];x+=p.Base.Style==1?p.Base.Geometry[2]:p.Base.Geometry[2]*.5f;float width=g::Draw_Text_Width(draw.get());if(p.Base.Style==2)width*=.5f;g::Set_Draw_Text_Position(draw.get(),x-width,(dialog.Y+p.Base.Geometry[1])+offset);}
   foundation::append_trivial_vector(&staged.Value,static_cast<void*>(draw.get()));draw.release();offset+=leaf::Field_Over_Probe_Ratio(format.Font,format.Flag4c,format.Flag4d)*1.0499999523162842f;
  }
 }
 if(staged.Value.ActiveCount){auto& layer=scene->Layers[4];const auto needed=static_cast<std::uint64_t>(layer.ActiveCount)+staged.Value.ActiveCount;if(needed>0x3fffffffu)throw std::length_error("Text scene capacity exceeded");if(needed>static_cast<std::uint32_t>(layer.VectorMax))foundation::resize_trivial_vector(&layer,static_cast<std::uint32_t>(needed),false,true);}
 // Retain the old cache and owning vector until old children release. If a
 // release throws, successful deletions are retired and the remaining old
 // children stay on this gadget for explicit retry. Staged lines never own
 // those fallible old children during unwinding.
 Clear_Lines(p.Draws);
 std::swap(p.Cached,cache.Value);
 if(staged.Value.ActiveCount){std::swap(p.Draws,staged.Value);for(int i=0;i<p.Draws.ActiveCount;++i){auto* draw=static_cast<g::Draw_Text*>(p.Draws.Vector[i]);scene->Layers[4].Vector[scene->Layers[4].ActiveCount++]=draw;draw->Base.Owner=scene;}}
}
}
namespace leaf {
void* Construct_GUI_Gadget_Text_MC(void* p){return engine::ui::Construct_Text_Gadget(p);}
void* Clone_Text_Gadget_TU(void* p){return engine::ui::Clone_Text_Gadget(p);}
void* GUIGadgetText_Destroy_RA(void* p,std::uint32_t f){return engine::ui::Delete_Text_Gadget(p,f);}
void Destroy_Gadget_Text_QP(void* p){engine::ui::Destroy_Text_Gadget(p);}
void* GUIGadgetTextClass_Clear_NA(void* p){return engine::ui::Clear_Text_Gadget(p);}
std::uintptr_t GUIGadgetTextClass_Set_Depth_NA(void* p,float a){engine::ui::Set_Text_Gadget_Opacity(p,a);return 0;}
std::uintptr_t GUIGadgetTextClass_Set_Color_NA(void* p,const void* c){engine::ui::Set_Text_Gadget_Color(p,c);return 0;}
std::uintptr_t GUIGadgetTextClass_Refresh_Colors_NC(void* p){engine::ui::Refresh_Text_Gadget_Colors(p);return 0;}
std::uintptr_t GUIGadgetTextClass_Reset_Colors_NM(void* p){engine::ui::Reset_Text_Gadget_Colors(p);return 0;}
void Rebuild_Wrapped_Control_Text_UV(void* p,const void* s,const float* a,const float* b){engine::ui::Rebuild_Text_Gadget(p,s,a,b);}
float Field_Over_Probe_Ratio(void* font,std::uint8_t image,std::uint8_t extra){if(!font)return 0;std::uint32_t w=0,h=0;Get_Render_Dimensions_LL(&w,&h,nullptr);const auto height=std::bit_cast<std::int32_t>(h);auto value=static_cast<engine::text::Raster_Font*>(font)->Height;if(image || extra){const auto add=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(height)/600.f+.5f));value=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(value)+static_cast<std::uint32_t>(add));}return static_cast<float>(value)/static_cast<float>(height);}
}
namespace leaf_dq {
void GUIGadgetTextClass_Set_Byte_B0_Then_Slot18(void* p,std::uint8_t value){engine::ui::Set_Text_Gadget_Render_Enabled(p,value);}
void GUIGadgetTextClass_Lookup_Then_Slot18(void* p,std::uint64_t words){engine::ui::Set_Text_Gadget_Text(p,reinterpret_cast<const void*>(words));}
}
REIMPL_REPLACE(0x1401edda0,leaf::Construct_GUI_Gadget_Text_MC);
REIMPL_REPLACE(0x1401edf00,leaf::Clone_Text_Gadget_TU);
REIMPL_REPLACE(0x1401edea0,leaf::GUIGadgetText_Destroy_RA);
REIMPL_REPLACE(0x1401ede60,leaf::Destroy_Gadget_Text_QP);
REIMPL_REPLACE(0x1401ee2f0,leaf::GUIGadgetTextClass_Clear_NA);
REIMPL_REPLACE(0x1401ee360,leaf::GUIGadgetTextClass_Set_Depth_NA);
REIMPL_REPLACE(0x1401ee8e0,leaf::GUIGadgetTextClass_Set_Color_NA);
REIMPL_REPLACE(0x1401ee0e0,leaf::GUIGadgetTextClass_Refresh_Colors_NC);
REIMPL_REPLACE(0x1401ee070,leaf::GUIGadgetTextClass_Reset_Colors_NM);
REIMPL_REPLACE(0x1401ee440,leaf::Rebuild_Wrapped_Control_Text_UV);
REIMPL_REPLACE(0x1401ee3d0,leaf_dq::GUIGadgetTextClass_Set_Byte_B0_Then_Slot18);
REIMPL_REPLACE(0x1401ee3f0,leaf_dq::GUIGadgetTextClass_Lookup_Then_Slot18);
REIMPL_REPLACE(0x14025b880,leaf::Field_Over_Probe_Ratio);
