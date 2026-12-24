#include "game/foundation/reference_fixups.hpp"
#include "draw_primitive.hpp"
#include "draw_queue.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/render/transform_state.hpp"
#include <cstring>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
template<class Fn> Fn Slot(void* self,unsigned index){return reinterpret_cast<Fn>((*static_cast<void***>(self))[index]);}
void Remove_Memberships(Draw_Primitive& object) noexcept {
 if(!object.Owner)return;
 auto* lists=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(object.Owner)+0x10);
 for(int n=0;n<6;++n){auto& list=lists[n];int first=0;while(first<list.ActiveCount && list.Vector[first]!=&object)++first;
  if(first==list.ActiveCount)continue;
  foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(list.Vector+first),static_cast<std::size_t>(list.ActiveCount-first)*sizeof(void*));
  int out=first;for(int i=first;i<list.ActiveCount;++i)if(list.Vector[i]!=&object)list.Vector[out++]=list.Vector[i];
  for(int i=out;i<list.ActiveCount;++i)list.Vector[i]=nullptr;list.ActiveCount=out;
 }
 object.Owner=nullptr;
}
void Reserve_Membership(void* owner) {
 if(!owner)return;auto* list=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(owner)+0x10);
 if(list->ActiveCount>=list->VectorMax){const auto cap=static_cast<unsigned>(list->VectorMax);foundation::resize_trivial_vector(list,cap+(std::max)(cap/10,10u),false,true);}
}
void Attach(Draw_Primitive& object,void* owner) noexcept {
 object.Owner=owner;if(owner){auto* list=reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<char*>(owner)+0x10);list->Vector[list->ActiveCount++]=&object;}
}
bool Can_Set() {return !(GetCurrentThreadId()==*engine::threading::Main_Id_Field<std::uint32_t>() && *Render_Pass_Active_Field<std::uint8_t>());}
// These empty virtual contracts are present in the original base table: there
// is no reload, update or custom-corner work for an axis-aligned base primitive.
void Base_Unchanged(void*){}
const float* Color(void* self){return static_cast<Draw_Primitive*>(self)->Color;}
void Opacity(void* self,float value){static_cast<Draw_Primitive*>(self)->Opacity=value;}
void Blend(void* self,int value){static_cast<Draw_Primitive*>(self)->Blend=value;}
int Get_Blend(void* self){return static_cast<Draw_Primitive*>(self)->Blend;}
float X(void* self){return static_cast<Draw_Primitive*>(self)->X;}
float Y(void* self){return static_cast<Draw_Primitive*>(self)->Y;}
float Width(void* self){return static_cast<Draw_Primitive*>(self)->Width;}
float Height(void* self){return static_cast<Draw_Primitive*>(self)->Height;}
void* No_Texture(void*){return nullptr;}
void Default_UV(void*,float* left,float* right,float* top,float* bottom){*left=0;*right=1;*top=0;*bottom=1;}
void Edges(void* self,float* left,float* right,float* top,float* bottom){auto& p=*static_cast<Draw_Primitive*>(self);*left=p.X;*right=p.X+p.Width;*top=p.Y;*bottom=p.Y+p.Height;}
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
void* table[]={ENTRY(Delete_Draw_Primitive),ENTRY(Assign_Draw_Primitive),ENTRY(Set_Draw_Position),ENTRY(Offset_Draw_Position),ENTRY(Set_Draw_Extent),ENTRY(Set_Draw_Color),ENTRY(Color),ENTRY(Color),ENTRY(Opacity),ENTRY(Base_Unchanged),ENTRY(Base_Unchanged),ENTRY(Queue_Draw_Primitive),ENTRY(Blend),ENTRY(Get_Blend),ENTRY(X),ENTRY(Y),ENTRY(Width),ENTRY(Height),ENTRY(No_Texture),ENTRY(Default_UV),ENTRY(Edges),ENTRY(Base_Unchanged)};
#undef ENTRY
}
void* Construct_Draw_Primitive(void* self){auto& p=*static_cast<Draw_Primitive*>(self);p.Vtable=table;for(auto& c:p.Color)c=1;p.Blend=2;p.X=p.Y=p.Width=p.Height=0;p.Opacity=1;p.Rectangle=1;p.Owner=nullptr;return self;}
void* Construct_Draw_Primitive_Rect(void* self,float x,float y,float width,float height){Construct_Draw_Primitive(self);auto& p=*static_cast<Draw_Primitive*>(self);p.X=x;p.Y=y;p.Width=width;p.Height=height;return self;}
void* Copy_Draw_Primitive(void* self,const void* input){const auto& source=*static_cast<const Draw_Primitive*>(input);Reserve_Membership(source.Owner);auto& p=*static_cast<Draw_Primitive*>(self);p=source;p.Vtable=table;p.Rectangle=1;Attach(p,source.Owner);return self;}
void* Assign_Draw_Primitive(void* self,const void* input){if(self==input)return self;const auto& source=*static_cast<const Draw_Primitive*>(input);auto& p=*static_cast<Draw_Primitive*>(self);const bool changeOwner=p.Owner!=source.Owner;if(changeOwner){Reserve_Membership(source.Owner);Remove_Memberships(p);}auto* vtable=p.Vtable;p=source;p.Vtable=vtable;if(changeOwner)Attach(p,source.Owner);return self;}
bool Destroy_Draw_Primitive(void* self){auto& p=*static_cast<Draw_Primitive*>(self);const bool result=Remove_Queued_Draw_Primitive(self);Remove_Memberships(p);p.Vtable=table;return result;}
void* Delete_Draw_Primitive(void* self,std::uint32_t flags){Destroy_Draw_Primitive(self);if(flags&1)game_stl::Game_Delete(self,sizeof(Draw_Primitive));return self;}
void Set_Draw_Position(void* self,float x,float y){if(!Can_Set())return;auto& p=*static_cast<Draw_Primitive*>(self);p.X=x;p.Y=y;Slot<void(*)(void*)>(self,9)(self);}
void Offset_Draw_Position(void* self,float x,float y){if(!Can_Set())return;auto& p=*static_cast<Draw_Primitive*>(self);p.X+=x;p.Y+=y;Slot<void(*)(void*)>(self,9)(self);}
void Set_Draw_Extent(void* self,float w,float h){if(!Can_Set())return;auto& p=*static_cast<Draw_Primitive*>(self);p.Width=w;p.Height=h;Slot<void(*)(void*)>(self,9)(self);}
void Set_Draw_Color(void* self,const void* color){if(!Can_Set())return;std::memmove(static_cast<Draw_Primitive*>(self)->Color,color,16);Slot<void(*)(void*)>(self,9)(self);}
bool Draw_Primitive_Has_Color(void* self){if(!self)return false;auto& p=*static_cast<Draw_Primitive*>(self);auto byte=[](float value){return static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(value*255)));};auto* a=Slot<const float*(*)(void*)>(self,6)(self);auto* b=Slot<const float*(*)(void*)>(self,7)(self);if(p.Blend==1)return int(byte(a[0]))+byte(a[1])+byte(a[2])+byte(b[0])+byte(b[1])+byte(b[2])!=0;return p.Blend!=2 || byte(a[3]) || byte(b[3]);}
}
