#include "teletype_text.hpp"
#include "texture_rect.hpp"
#include "texture_wrapper.hpp"
#include "draw_queue.hpp"
#include "render_thread.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class Fn> Fn Slot(void* self,unsigned n){return reinterpret_cast<Fn>((*static_cast<void***>(self))[n]);}
struct Dimensions{float W,H;Dimensions(){std::uint32_t w=0,h=0;leaf::Get_Render_Dimensions_LL(&w,&h,nullptr);W=static_cast<float>(w);H=static_cast<float>(h);}};
float Ratio(float n,float d){return d?n/d:0;}
float Countdown(float value){return std::isfinite(value) && value>0?value:0;}
float Width(const Teletype_Text& p,const game_stl::WString& words){return p.Label.Record.Font?static_cast<float>(text::Measure_Wide_Text(p.Label.Record.Font,&words)):0;}
float Marker_Advance(void* font){game_stl::WString letter{};letter.Capacity=7;letter.Buffer[0]=L'I';letter.Size=1;return font?static_cast<float>(text::Measure_Wide_Text(font,&letter)):0;}
float Marker_Width(const Teletype_Text& p){return Marker_Advance(p.Label.Record.Font);}
void Require(const Teletype_Text& p){text::Require_Text_Record_Observer_Mutation();if((p.Label.Shadow || p.Label.Record.Texture || p.Label.Record.Shadow) && !Is_Render_Thread())throw std::logic_error("Teletype resources require renderer thread");}
void Marker_Size(Teletype_Text& p){const Dimensions d;p.Marker.Width=Ratio(Marker_Width(p),d.W);p.Marker.Height=Ratio(static_cast<float>(p.Label.Record.Height),d.H);}
void Rebuilt(void* owner){Refresh_Draw_Text_Child(owner);Marker_Size(*static_cast<Teletype_Text*>(owner));}
void Prepare(void* owner){auto& p=*static_cast<Teletype_Text*>(owner);float l,r,t,b;Teletype_Text_Edges(owner,&l,&r,&t,&b);Marker_Size(p);
 // Renderer-owned geometry is resolved even when public producer setters reject
 // main-thread writes during a render pass. Marker opacity/color stay independent.
 p.Marker.X=r;p.Marker.Y=t;if(auto* child=p.Label.Shadow){child->Base.X=l;child->Base.Y=t;child->Base.Width=r-l;child->Base.Height=b-t;}
}
std::uint32_t Add_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::Release();}
void Destroy_Reference(void* self){try{Delete_Teletype_Text_Reference(self,1);}catch(...){auto& count=static_cast<RefCountClass*>(self)->RefCount;if(!count)count=1;throw;}}
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
void* references[]={ENTRY(Add_Reference),ENTRY(Release_Reference),ENTRY(Delete_Teletype_Text_Reference),ENTRY(Destroy_Reference)};
const std::array<void*,27>& Table(){static const auto table=[] {Draw_Text base{};Construct_Draw_Text(&base);std::array<void*,27> result{};std::copy_n(base.Base.Vtable,27,result.begin());result[0]=ENTRY(Delete_Teletype_Text);result[5]=ENTRY(Set_Teletype_Text_Color);result[10]=ENTRY(Tick_Teletype_Text);result[11]=ENTRY(Queue_Teletype_Text);result[19]=ENTRY(Teletype_Text_UV);result[20]=ENTRY(Teletype_Text_Edges);result[22]=ENTRY(Clone_Teletype_Text);result[23]=ENTRY(Reset_Teletype_Text);result[24]=ENTRY(Set_Teletype_Text_Top);result[25]=ENTRY(Set_Teletype_Text_Bottom);result[26]=ENTRY(Teletype_Text_Complete);return result;}();return table;}
#undef ENTRY
void Tables(Teletype_Text& p){p.Label.Base.Vtable=const_cast<void**>(Table().data());p.Label.Reference_Vtable=references;}
struct Words{game_stl::WString Value{};Words(){Value.Capacity=7;}~Words(){game_stl::Tidy(&Value);}};
using Block=std::unique_ptr<void,decltype(&foundation::Deallocate)>;
void Init(Teletype_Text& p){Construct_Draw_Text(&p.Label);p.Visible.Pointer=nullptr;p.Visible.Size=0;p.Visible.Capacity=7;Construct_Draw_Primitive(&p.Marker);p.Marker_Active=1;}
void Destroy(Teletype_Text& p){Require(p);Destroy_Draw_Primitive(&p.Marker);game_stl::Tidy(&p.Visible);Destroy_Draw_Text(&p.Label);}
void Copy_State(Teletype_Text& p,const Teletype_Text& s){p.Interval=s.Interval;p.Remaining=s.Remaining;p.White=s.White;p.Fade_Duration=s.Fade_Duration;p.Fade_Remaining=s.Fade_Remaining;p.Marker_Active=s.Marker_Active;std::memcpy(p.Target_Top,s.Target_Top,16);std::memcpy(p.Target_Bottom,s.Target_Bottom,16);}
}
bool Is_Teletype_Text(const Draw_Primitive* p){return p && p->Vtable==Table().data();}
void* Construct_Teletype_Text(void* self,const void* words,float x,float y,const float* color,void* font,std::uint8_t image,std::uint8_t expand,float interval,std::uint8_t white,float fade){auto& p=*static_cast<Teletype_Text*>(self);Init(p);
 try{text::Text_Record_Observation observer(&p.Label.Record,self,Rebuilt,Prepare);const auto marker=Marker_Advance(font);Construct_Draw_Text_Positioned(self,words,x,y,color,font,image,expand);p.Interval=interval;p.Remaining=Countdown(interval);p.White=white;p.Fade_Duration=fade;p.Fade_Remaining=Countdown(fade);std::memcpy(p.Target_Top,color,16);std::memcpy(p.Target_Bottom,color,16);const Dimensions dims;p.Marker.Width=Ratio(marker,dims.W);p.Marker.Height=Ratio(static_cast<float>(p.Label.Record.Height),dims.H);if(white){std::fill_n(p.Label.Top_Color,4,1.f);std::fill_n(p.Label.Bottom_Color,4,1.f);}else std::memcpy(p.Marker.Color,color,16);Tables(p);observer.Commit();}catch(...){Destroy(p);throw;}return self;
}
void* Copy_Teletype_Text(void* self,const void* source){const auto& s=*static_cast<const Teletype_Text*>(source);Require(s);auto& p=*static_cast<Teletype_Text*>(self);Init(p);
 try{text::Text_Record_Observation observer(&p.Label.Record,self,Rebuilt,Prepare);Words visible;foundation::Copy_Wide_String(&visible.Value,&s.Visible);Copy_Draw_Text(self,source);Copy_Draw_Primitive(&p.Marker,&s.Marker);p.Visible=visible.Value;visible.Value.Pointer=nullptr;visible.Value.Size=0;visible.Value.Capacity=7;Copy_State(p,s);Tables(p);observer.Commit();}catch(...){Destroy(p);throw;}return self;
}
void* Clone_Teletype_Text(void* self){Block block(game_stl::Game_New(sizeof(Teletype_Text)),foundation::Deallocate);Copy_Teletype_Text(block.get(),self);return block.release();}
void* Assign_Teletype_Text(void* self,const void* source){if(self==source)return self;auto& p=*static_cast<Teletype_Text*>(self);const auto& s=*static_cast<const Teletype_Text*>(source);Require(p);Require(s);Words visible;foundation::Copy_Wide_String(&visible.Value,&s.Visible);text::Text_Record_Observation observer(&p.Label.Record,self,Rebuilt,Prepare);
 // Visible allocation is staged. Base/marker owner attachment can still fail
 // after an earlier base assignment, retaining the documented partial contract.
 Assign_Draw_Text(self,source);Assign_Draw_Primitive(&p.Marker,&s.Marker);game_stl::Tidy(&p.Visible);p.Visible=visible.Value;visible.Value.Pointer=nullptr;visible.Value.Size=0;visible.Value.Capacity=7;Copy_State(p,s);observer.Commit();return self;
}
void* Delete_Teletype_Text(void* self,std::uint32_t flags){Destroy(*static_cast<Teletype_Text*>(self));if(flags&1)game_stl::Game_Delete(self,sizeof(Teletype_Text));return self;}
void* Delete_Teletype_Text_Reference(void* self,std::uint32_t flags){return Delete_Teletype_Text(static_cast<char*>(self)-0x40,flags);}
void Reset_Teletype_Text(void* self,const void* words,void* font,std::uint8_t image,std::uint8_t expand){auto& p=*static_cast<Teletype_Text*>(self);Require(p);text::Text_Record_Observation observer(&p.Label.Record,self,Rebuilt,Prepare);const auto marker=Marker_Advance(font);Set_Draw_Text(self,words,font,image,expand);const Dimensions dims;p.Marker.Width=Ratio(marker,dims.W);p.Marker.Height=Ratio(static_cast<float>(p.Label.Record.Height),dims.H);p.Remaining=Countdown(p.Interval);p.Fade_Remaining=Countdown(p.Fade_Duration);p.Visible.Size=0;auto* chars=p.Visible.Capacity>=8?p.Visible.Pointer:p.Visible.Buffer;*chars=0;p.Marker_Active=1;if(p.White){std::fill_n(p.Label.Top_Color,4,1.f);std::fill_n(p.Label.Bottom_Color,4,1.f);std::fill_n(p.Marker.Color,4,1.f);}observer.Commit();}
void Tick_Teletype_Text(void* self,float delta){auto& p=*static_cast<Teletype_Text*>(self);Require(p);if(!std::isfinite(delta) || delta<0)throw std::invalid_argument("Teletype timestep must be finite and nonnegative");const auto full=p.Label.Record.Text.Size;
 if(p.Visible.Size<full){float remaining=p.Remaining-delta;auto count=p.Visible.Size;
  if(!std::isfinite(p.Interval) || p.Interval<=0 || !std::isfinite(remaining)){count=full;remaining=0;}
  else while(remaining<0 && count<full){const auto next=remaining+p.Interval;++count;if(next==remaining){count=full;remaining=0;break;}remaining=next;}
  // Original kept adding intervals after the last character, possibly billions
  // of times. Normalize only that completed tail without rerasterizing/revealing.
  if(count==full && remaining<0){const auto tail=std::fmod(-remaining,p.Interval);remaining=tail==0?0:p.Interval-tail;}
  if(count!=p.Visible.Size){foundation::Assign_Wide_String(&p.Visible,p.Label.Record.Text.c_str(),count);text::Mark_Text_Record_Dirty(&p.Label.Record);}p.Remaining=remaining;return;
 }
 Remove_Queued_Draw_Primitive(&p.Marker);p.Marker_Active=0;
 if(p.White && p.Fade_Remaining>0){const auto amount=(std::min)(delta/p.Fade_Remaining,1.f);p.Fade_Remaining-=delta;for(int i=0;i<3;++i){p.Label.Top_Color[i]=(p.Target_Top[i]-p.Label.Top_Color[i])*amount+p.Label.Top_Color[i];p.Label.Bottom_Color[i]=(p.Target_Bottom[i]-p.Label.Bottom_Color[i])*amount+p.Label.Bottom_Color[i];}}
 else if(p.White){std::memcpy(p.Label.Top_Color,p.Target_Top,16);std::memcpy(p.Label.Bottom_Color,p.Target_Bottom,16);}
}
void Queue_Teletype_Text(void* self){auto& p=*static_cast<Teletype_Text*>(self);void* items[3];unsigned count=0;if(p.Label.Record.Texture){items[count++]=self;if(p.Label.Shadow)items[count++]=p.Label.Shadow;}if(p.Marker_Active)items[count++]=&p.Marker;Queue_Draw_Primitives(items,count);if(p.Label.Record.Texture && p.Label.Shadow)p.Label.Shadow->Base.Blend=1;}
bool Teletype_Text_Complete(const void* self){const auto& p=*static_cast<const Teletype_Text*>(self);return p.Visible.Size==p.Label.Record.Text.Size;}
float* Teletype_Text_UV(void* self,std::uint32_t* l,float* r,std::uint32_t* t,float* b){auto& p=*static_cast<Teletype_Text*>(self);auto* main=p.Label.Record.Texture;*l=*t=0;*r=Ratio(Width(p,p.Visible),main?static_cast<float>(main->Width):0);*b=Ratio(static_cast<float>(p.Label.Record.Height),main?static_cast<float>(main->Height):0);return b;}
std::uintptr_t Teletype_Text_Edges(void* self,float* l,float* r,float* t,float* b){auto& p=*static_cast<Teletype_Text*>(self);const Dimensions d;*l=Ratio(std::floor(d.W*p.Label.Base.X+.5f)-.5f,d.W);*r=*l+Ratio(Width(p,p.Visible),d.W);*t=Ratio(std::floor(d.H*p.Label.Base.Y+.5f)-.5f,d.H);*b=*t+Ratio(static_cast<float>(p.Label.Record.Height),d.H);if(auto* child=p.Label.Shadow){Set_Draw_Position(child,*l,*t);Set_Draw_Extent(child,*r-*l,*b-*t);}Set_Draw_Position(&p.Marker,*r,*t);return 0;}
std::uintptr_t Set_Teletype_Text_Color(void* self,const void* input){auto& p=*static_cast<Teletype_Text*>(self);const auto* color=static_cast<const float*>(input);if(p.White){p.Label.Top_Color[3]=color[3];p.Label.Bottom_Color[3]=color[3];std::memmove(p.Target_Top,color,16);std::memmove(p.Target_Bottom,color,16);if(p.Label.Shadow){const float shadow[]={1,1,1,color[3]};Set_Draw_Color(p.Label.Shadow,shadow);}}else{Set_Draw_Text_Color(self,color);Set_Draw_Color(&p.Marker,color);p.Target_Top[3]=color[3];p.Target_Bottom[3]=color[3];}return std::bit_cast<std::uint32_t>(color[3]);}
std::uintptr_t Set_Teletype_Text_Bottom(void* self,const float* color){auto& p=*static_cast<Teletype_Text*>(self);if(p.White){p.Label.Bottom_Color[3]=color[3];std::memmove(p.Target_Bottom,color,16);if(p.Label.Shadow){const float shadow[]={1,1,1,color[3]};Set_Draw_Color(p.Label.Shadow,shadow);}}else{Set_Draw_Text_Bottom_Color(self,color);Set_Draw_Color(&p.Marker,color);p.Target_Bottom[3]=color[3];}return std::bit_cast<std::uint32_t>(color[3]);}
void Set_Teletype_Text_Top(void* self,const void* input){auto& p=*static_cast<Teletype_Text*>(self);const auto* color=static_cast<const float*>(input);if(p.White){std::memmove(p.Target_Top,color,16);p.Label.Top_Color[3]=color[3];}else{std::memmove(p.Label.Top_Color,color,16);p.Target_Top[3]=color[3];}}
}
