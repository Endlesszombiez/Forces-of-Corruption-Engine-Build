#include "draw_text.hpp"
#include "teletype_text.hpp"
#include "texture_rect.hpp"
#include "draw_queue.hpp"
#include "texture_wrapper.hpp"
#include "render_thread.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
template<class Fn> Fn Slot(void* self,unsigned n){return reinterpret_cast<Fn>((*static_cast<void***>(self))[n]);}
std::uint32_t Add_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::Release();}
void Destroy_Reference(void* self){try{Delete_Draw_Text_Reference(self,1);}catch(...){auto& count=static_cast<RefCountClass*>(self)->RefCount;if(!count)count=1;throw;}}
const float* Top(void* self){return static_cast<Draw_Text*>(self)->Top_Color;}
const float* Bottom(void* self){return static_cast<Draw_Text*>(self)->Bottom_Color;}
void* Main_Texture(void* self){return static_cast<Draw_Text*>(self)->Record.Texture;}
bool Is_Text(void*){return true;} // The reviewed DrawText slot26 contract.
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
void* references[]={ENTRY(Add_Reference),ENTRY(Release_Reference),ENTRY(Delete_Draw_Text_Reference),ENTRY(Destroy_Reference)};
const std::array<void*,27>& Table(){static const auto table=[] {Draw_Primitive base{};Construct_Draw_Primitive(&base);std::array<void*,27> result{};std::copy_n(base.Vtable,22,result.begin());result[0]=ENTRY(Delete_Draw_Text);result[2]=ENTRY(Set_Draw_Text_Position);result[3]=ENTRY(Offset_Draw_Text_Position);result[4]=ENTRY(Set_Draw_Text_Extent);result[5]=ENTRY(Set_Draw_Text_Color);result[6]=ENTRY(Top);result[7]=ENTRY(Bottom);result[8]=ENTRY(Set_Draw_Text_Opacity);result[11]=ENTRY(Queue_Draw_Text);result[16]=ENTRY(Draw_Text_Width);result[17]=ENTRY(Draw_Text_Height);result[18]=ENTRY(Main_Texture);result[19]=ENTRY(Draw_Text_UV);result[20]=ENTRY(Draw_Text_Edges);result[22]=ENTRY(Clone_Draw_Text);result[23]=ENTRY(Set_Draw_Text);result[24]=ENTRY(Set_Draw_Text_Top_Color);result[25]=ENTRY(Set_Draw_Text_Bottom_Color);result[26]=ENTRY(Is_Text);return result;}();return table;}
#undef ENTRY
struct Dimensions {float Width,Height;Dimensions(){std::uint32_t w=0,h=0;leaf::Get_Render_Dimensions_LL(&w,&h,nullptr);Width=static_cast<float>(w);Height=static_cast<float>(h);}};
float Ratio(float n,float d){return d?n/d:0;}
float Floor(float value){const auto integer=_mm_cvtt_ss2si(_mm_set_ss(value));return integer!=INT32_MIN && static_cast<float>(integer)!=value?static_cast<float>(integer-(std::signbit(value)?1:0)):value;}
void Require_Resources(const Draw_Text& p){text::Require_Text_Record_Observer_Mutation();if((p.Shadow || p.Record.Texture || p.Record.Shadow) && !Is_Render_Thread())throw std::logic_error("DrawText lifetime requires renderer thread");}
using Raw_Block=std::unique_ptr<void,decltype(&foundation::Deallocate)>;
struct Child_Delete {void operator()(Texture_Rect* value)const{if(value)Delete_Texture_Rect(value,1);}};
using Child=std::unique_ptr<Texture_Rect,Child_Delete>;
Child Copy_Child(const Texture_Rect* source){if(!source)return {};Raw_Block memory(game_stl::Game_New(sizeof(Texture_Rect)),foundation::Deallocate);Copy_Texture_Rect(memory.get(),source);return Child(static_cast<Texture_Rect*>(memory.release()));}
void Make_Child(Draw_Text& p,Raw_Block& storage){
 auto* child=static_cast<Texture_Rect*>(storage.get());Construct_Texture_Rect_Resource(child,p.Base.X,p.Base.Y,p.Base.Width,p.Base.Height,p.Record.Shadow);
 const auto* main=p.Record.Texture;Set_Texture_Rect_UV(child,0,Ratio(static_cast<float>(p.Record.Width),main?static_cast<float>(main->Width):0),0,Ratio(static_cast<float>(p.Record.Height),main?static_cast<float>(main->Height):0));child->Base.Opacity=p.Base.Opacity;p.Shadow=child;storage.release();
}
void Refresh_Child(void* owner){
 auto& p=*static_cast<Draw_Text*>(owner);
 if(!p.Record.Texture){Remove_Queued_Draw_Primitive(owner);if(p.Shadow)Remove_Queued_Draw_Primitive(p.Shadow);return;}
 // CU copies deliberately start with a main-only record and a deep child.
 // Only an actually published shadow can replace that child's retained pixels.
 if(!p.Shadow || !p.Record.Shadow)return;
 Set_Texture_Rect_Resource(p.Shadow,p.Record.Shadow);
 const auto* main=p.Record.Texture;Set_Texture_Rect_UV(p.Shadow,0,Ratio(static_cast<float>(p.Record.Width),main?static_cast<float>(main->Width):0),0,Ratio(static_cast<float>(p.Record.Height),main?static_cast<float>(main->Height):0));
}
void Prepare_Child(void* owner){
 auto* child=static_cast<Draw_Text*>(owner)->Shadow;if(!child)return;
 // Use derived bounds too: Teletype's visible prefix must not become full text.
 float l,r,t,b;Slot<void(*)(void*,float*,float*,float*,float*)>(owner,20)(owner,&l,&r,&t,&b);
 // Renderer preparation is allowed to resolve a child's draw geometry even
 // while the main-thread public setters reject mutations during a render pass.
 // This child is our native Texture_Rect; no reload/custom corners are skipped.
 child->Base.X=l;child->Base.Y=t;child->Base.Width=r-l;child->Base.Height=b-t;
}
void Child_Alpha(Draw_Text& p,float alpha){if(p.Shadow){const float color[]={alpha,alpha,alpha,alpha};Slot<void(*)(void*,const void*)>(p.Shadow,5)(p.Shadow,color);}}
}
void* Construct_Draw_Text(void* self){text::Require_Text_Record_Observer_Mutation();auto& p=*static_cast<Draw_Text*>(self);Construct_Draw_Primitive(self);text::Initialize_Text_Record(&p.Record);p.Base.Vtable=const_cast<void**>(Table().data());p.Reference_Vtable=references;p.References=0;std::fill_n(p.Top_Color,4,1.f);std::fill_n(p.Bottom_Color,4,1.f);p.Shadow=nullptr;return self;}
void* Construct_Draw_Text_Positioned(void* self,const void* words,float x,float y,const float* color,void* font,std::uint8_t image,std::uint8_t expand){
 Construct_Draw_Text(self);auto& p=*static_cast<Draw_Text*>(self);
 // Reserve child storage before publishing the embedded record/registry entry.
 Raw_Block child(image?game_stl::Game_New(sizeof(Texture_Rect)):nullptr,foundation::Deallocate);
 try{text::Text_Record_Observation observer(image?&p.Record:nullptr,self,Refresh_Child,Prepare_Child,false);text::Construct_Text_Record(&p.Record,words,font,image,expand,0);std::memmove(p.Top_Color,color,16);std::memmove(p.Bottom_Color,color,16);std::memmove(p.Base.Color,color,16);const Dimensions d;p.Base.X=Ratio(Floor(d.Width*x+.5f)-.5f,d.Width);p.Base.Y=Ratio(Floor(d.Height*y+.5f)-.5f,d.Height);p.Base.Width=Ratio(static_cast<float>(p.Record.Width),d.Width);p.Base.Height=Ratio(static_cast<float>(p.Record.Height),d.Height);if(image)Make_Child(p,child);observer.Commit();}catch(...){Destroy_Draw_Text(self);throw;}return self;
}
void* Copy_Draw_Text(void* self,const void* source){const auto& s=*static_cast<const Draw_Text*>(source);Require_Resources(s);auto child=Copy_Child(s.Shadow);Construct_Draw_Text(self);auto& p=*static_cast<Draw_Text*>(self);
 try{text::Text_Record_Observation observer(s.Shadow?&p.Record:nullptr,self,Refresh_Child,Prepare_Child,false);Copy_Draw_Primitive(self,source);p.Base.Vtable=const_cast<void**>(Table().data());text::Copy_Text_Record(&p.Record,&s.Record);std::memcpy(p.Top_Color,s.Top_Color,16);std::memcpy(p.Bottom_Color,s.Bottom_Color,16);p.Shadow=child.release();observer.Commit();}catch(...){Destroy_Draw_Text(self);throw;}return self;
}
void* Clone_Draw_Text(void* self){Raw_Block block(game_stl::Game_New(sizeof(Draw_Text)),foundation::Deallocate);Copy_Draw_Text(block.get(),self);return block.release();}
void* Assign_Draw_Text(void* self,const void* source){if(self==source)return self;auto& p=*static_cast<Draw_Text*>(self);const auto& s=*static_cast<const Draw_Text*>(source);Require_Resources(p);Require_Resources(s);auto child=Copy_Child(s.Shadow);text::Text_Record_Observation observer(s.Shadow?&p.Record:nullptr,self,Refresh_Child,Prepare_Child,false);
 // A later record allocation failure may leave the assigned base, as historically;
 // old record and child remain valid, and no owned child is discarded prematurely.
 Assign_Draw_Primitive(self,source);text::Assign_Text_Record(&p.Record,&s.Record);if(!p.Record.Texture)Remove_Queued_Draw_Primitive(self);if(p.Shadow)Delete_Texture_Rect(p.Shadow,1);p.Shadow=child.release();if(p.Shadow)observer.Commit();else if(p.Base.Vtable==Table().data())text::Stop_Observing_Text_Record(&p.Record);std::memcpy(p.Top_Color,s.Top_Color,16);std::memcpy(p.Bottom_Color,s.Bottom_Color,16);return self;
}
bool Destroy_Draw_Text(void* self){auto& p=*static_cast<Draw_Text*>(self);Require_Resources(p);if(p.Shadow){Delete_Texture_Rect(p.Shadow,1);p.Shadow=nullptr;}text::Destroy_Text_Record(&p.Record);const auto result=Destroy_Draw_Primitive(self);text::Stop_Observing_Text_Record(&p.Record);return result;}
void* Delete_Draw_Text(void* self,std::uint32_t flags){Destroy_Draw_Text(self);if(flags&1)game_stl::Game_Delete(self,sizeof(Draw_Text));return self;}
void* Delete_Draw_Text_Reference(void* self,std::uint32_t flags){return Delete_Draw_Text(static_cast<char*>(self)-0x40,flags);}
void Set_Draw_Text(void* self,const void* words,void* font,std::uint8_t image,std::uint8_t expand){auto& p=*static_cast<Draw_Text*>(self);Require_Resources(p);if(image && !Is_Render_Thread())throw std::logic_error("DrawText shadow requires renderer thread");Raw_Block child(image?game_stl::Game_New(sizeof(Texture_Rect)):nullptr,foundation::Deallocate);
 text::Text_Record_Observation observer(image?&p.Record:nullptr,self,Refresh_Child,Prepare_Child,false);text::Set_Text_Record(&p.Record,words,font,image,expand,0);if(!p.Record.Texture)Remove_Queued_Draw_Primitive(self);const Dimensions d;p.Base.Width=Ratio(static_cast<float>(p.Record.Width),d.Width);p.Base.Height=Ratio(static_cast<float>(p.Record.Height),d.Height);if(p.Record.Texture)Slot<void(*)(void*)>(self,9)(self);
 if(p.Shadow){Delete_Texture_Rect(p.Shadow,1);p.Shadow=nullptr;}if(image){Make_Child(p,child);observer.Commit();}else if(p.Base.Vtable==Table().data())text::Stop_Observing_Text_Record(&p.Record);
}
void Set_Draw_Text_Position(void* self,float x,float y){text::Mark_Text_Record_Dirty(&static_cast<Draw_Text*>(self)->Record);Set_Draw_Position(self,x,y);auto* child=static_cast<Draw_Text*>(self)->Shadow;if(child)Slot<void(*)(void*,float,float)>(child,2)(child,x,y);}
void Offset_Draw_Text_Position(void* self,float x,float y){text::Mark_Text_Record_Dirty(&static_cast<Draw_Text*>(self)->Record);Offset_Draw_Position(self,x,y);auto* child=static_cast<Draw_Text*>(self)->Shadow;if(child)Slot<void(*)(void*,float,float)>(child,3)(child,x,y);}
void Set_Draw_Text_Extent(void* self,float w,float h){text::Mark_Text_Record_Dirty(&static_cast<Draw_Text*>(self)->Record);Set_Draw_Extent(self,w,h);auto* child=static_cast<Draw_Text*>(self)->Shadow;if(child)Slot<void(*)(void*,float,float)>(child,4)(child,w,h);}
void Set_Draw_Text_Color(void* self,const void* color){auto& p=*static_cast<Draw_Text*>(self);std::memmove(p.Top_Color,color,16);std::memmove(p.Bottom_Color,color,16);std::memmove(p.Base.Color,color,16);Child_Alpha(p,static_cast<const float*>(color)[3]);}
void Set_Draw_Text_Top_Color(void* self,const void* color){std::memmove(static_cast<Draw_Text*>(self)->Top_Color,color,16);}
void Set_Draw_Text_Bottom_Color(void* self,const float* color){auto& p=*static_cast<Draw_Text*>(self);std::memmove(p.Bottom_Color,color,16);Child_Alpha(p,color[3]);}
void Set_Draw_Text_Opacity(void* self,float alpha){auto& p=*static_cast<Draw_Text*>(self);p.Base.Opacity=alpha;if(p.Shadow)Slot<void(*)(void*,float)>(p.Shadow,8)(p.Shadow,alpha);}
float Draw_Text_Width(void* self){const Dimensions d;return Ratio(static_cast<float>(static_cast<Draw_Text*>(self)->Record.Width),d.Width);}
float Draw_Text_Height(void* self){const Dimensions d;return Ratio(static_cast<float>(static_cast<Draw_Text*>(self)->Record.Height),d.Height);}
float* Draw_Text_UV(void* self,std::uint32_t* left,float* right,std::uint32_t* top,float* bottom){auto& p=*static_cast<Draw_Text*>(self);*left=*top=0;*right=Ratio(static_cast<float>(p.Record.Width),p.Record.Texture?static_cast<float>(p.Record.Texture->Width):0);*bottom=Ratio(static_cast<float>(p.Record.Height),p.Record.Texture?static_cast<float>(p.Record.Texture->Height):0);return bottom;}
std::uintptr_t Draw_Text_Edges(void* self,float* left,float* right,float* top,float* bottom){auto& p=*static_cast<Draw_Text*>(self);const Dimensions d;const auto x=Floor(d.Width*p.Base.X+.5f)-.5f,y=Floor(d.Height*p.Base.Y+.5f)-.5f;*left=Ratio(x,d.Width);*right=Ratio(x+p.Record.Width,d.Width);*top=Ratio(y,d.Height);*bottom=Ratio(y+p.Record.Height,d.Height);if(p.Shadow){Slot<void(*)(void*,float,float)>(p.Shadow,2)(p.Shadow,*left,*top);Slot<void(*)(void*,float,float)>(p.Shadow,4)(p.Shadow,*right-*left,*bottom-*top);}return static_cast<std::uintptr_t>(d.Height);}
void Refresh_Draw_Text_Child(void* self){Refresh_Child(self);}
bool Empty_Draw_Text(const Draw_Primitive* p){return p && (p->Vtable==Table().data() || Is_Teletype_Text(p)) && !reinterpret_cast<const Draw_Text*>(p)->Record.Texture;}
bool Queue_Draw_Text(void* self){auto& p=*static_cast<Draw_Text*>(self);
 // No glyph texture means no text draw. This prevents stale UC pixel extents
 // after empty/null-font replacement from submitting an untextured solid quad.
 if(!p.Record.Texture)return true;Queue_Draw_Primitive_Pair(self,p.Shadow);if(p.Shadow)p.Shadow->Base.Blend=1;return true;
}
}
