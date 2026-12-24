#include "game/foundation/reference_fixups.hpp"
#include "game/render/draw_queue.hpp"
#include "game/ui/menu_background.hpp"
#include "game/ui/ui_scenes.hpp"
#include "texture_rect.hpp"
#include "texture_wrapper.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
struct Name_Stage {
 game_stl::String Value{};
 Name_Stage(){game_stl::Construct_Empty(&Value);}
 ~Name_Stage(){game_stl::Tidy(&Value);}
 void Commit(game_stl::String& target){game_stl::Tidy(&target);target=Value;game_stl::Construct_Empty(&Value);}
};
std::uint32_t Add_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::Release();}
void Destroy_Reference(void* self){
 try{Delete_Texture_Rect_Reference(self,1);}
 catch(...){auto& count=static_cast<RefCountClass*>(self)->RefCount;if(!count)count=1;throw;}
}
void* Texture(void* self){return static_cast<Texture_Rect*>(self)->Texture;}
void UV(void* self,float* l,float* r,float* t,float* b){const auto& p=*static_cast<Texture_Rect*>(self);*l=p.Left;*r=p.Right;*t=p.Top;*b=p.Bottom;}
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
void* references[]={ENTRY(Add_Reference),ENTRY(Release_Reference),ENTRY(Delete_Texture_Rect_Reference),ENTRY(Destroy_Reference)};
const std::array<void*,22>& Table(){
 static const auto table=[] {Draw_Primitive base{};Construct_Draw_Primitive(&base);std::array<void*,22> result;std::copy_n(base.Vtable,22,result.begin());result[0]=ENTRY(Delete_Texture_Rect);result[9]=ENTRY(Reload_Texture_Rect);result[18]=ENTRY(Texture);result[19]=ENTRY(UV);return result;}();return table;
}
#undef ENTRY
std::uintptr_t Replace(Texture_Rect& self,TextureClass* replacement){
 if(self.Texture==replacement)return reinterpret_cast<std::uintptr_t>(replacement);
 std::uintptr_t result=reinterpret_cast<std::uintptr_t>(replacement);
 // Retain first, and leave the current wrapper published if release fails.
 if(replacement)result=replacement->AddRef();
 try{if(self.Texture){const auto released=Release_Owned_Render_Reference(self.Texture);if(!replacement)result=released;}}
 catch(...){if(replacement)replacement->Release();throw;}
 self.Texture=replacement;return result;
}
float Floor(float value){const int integer=_mm_cvtt_ss2si(_mm_set_ss(value));if(integer!=INT32_MIN && static_cast<float>(integer)!=value)return static_cast<float>(integer-(std::signbit(value)?1:0));return value;}
void Snap(Texture_Rect& self,float x,float y,float w,float h){
 std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
 const auto sx=static_cast<float>(width),sy=static_cast<float>(height);
 const auto left=sx?(Floor(sx*x+.5f)-.5f)/sx:0,top=sy?(Floor(sy*y+.5f)-.5f)/sy:0;
 Set_Draw_Position(&self,left,top);
 Set_Draw_Extent(&self,sx?(Floor((x+w)*sx+.5f)-.5f)/sx-left:0,sy?(Floor((y+h)*sy+.5f)-.5f)/sy-top:0);
}
}
void Set_Texture_Rect_Geometry(void* self,float x,float y,float w,float h){Snap(*static_cast<Texture_Rect*>(self),x,y,w,h);}
void* Construct_Texture_Rect(void* self){auto& p=*static_cast<Texture_Rect*>(self);Construct_Draw_Primitive(self);p.Base.Vtable=const_cast<void**>(Table().data());p.Reference_Vtable=references;p.References=0;game_stl::Construct_Empty(&p.Name);p.Reload=0;p.Texture=nullptr;p.Left=p.Top=0;p.Right=p.Bottom=1;return self;}
void* Construct_Texture_Rect_Resource(void* self,float x,float y,float w,float h,void* texture){
 Construct_Texture_Rect(self);auto& p=*static_cast<Texture_Rect*>(self);Replace(p,static_cast<TextureClass*>(texture));
 try{Snap(p,x,y,w,h);}catch(...){Destroy_Texture_Rect(self);throw;}return self;
}
void* Construct_Texture_Rect_Name(void* self,float x,float y,float w,float h,const char* name){
 Construct_Texture_Rect(self);auto& p=*static_cast<Texture_Rect*>(self);
 try{leaf::Assign_String_TA(&p.Name,name,std::strlen(name));p.Reload=1;Reload_Texture_Rect(self);Snap(p,x,y,w,h);}catch(...){Destroy_Texture_Rect(self);throw;}return self;
}
void* Copy_Texture_Rect(void* self,const void* source){
 const auto& s=*static_cast<const Texture_Rect*>(source);Name_Stage name;leaf::Assign_String_TA(&name.Value,s.Name.c_str(),s.Name.Size);
 // All throwing storage preparation precedes the base owner attachment.
 Copy_Draw_Primitive(self,source);auto& p=*static_cast<Texture_Rect*>(self);p.Base.Vtable=const_cast<void**>(Table().data());p.Reference_Vtable=references;
 // Original copy contract copies this secondary count, unlike a fresh ctor.
 p.References=s.References;game_stl::Construct_Empty(&p.Name);name.Commit(p.Name);p.Reload=s.Reload;p.Texture=s.Texture;if(p.Texture)p.Texture->AddRef();p.Left=s.Left;p.Right=s.Right;p.Top=s.Top;p.Bottom=s.Bottom;return self;
}
void* Assign_Texture_Rect(void* self,const void* source){
 if(self==source)return self;
 const auto& s=*static_cast<const Texture_Rect*>(source);Name_Stage name;leaf::Assign_String_TA(&name.Value,s.Name.c_str(),s.Name.Size);
 // Name and membership allocation failures leave destination ownership intact.
 Assign_Draw_Primitive(self,source);auto& p=*static_cast<Texture_Rect*>(self);
 Replace(p,s.Texture);name.Commit(p.Name);p.References=s.References;p.Reload=s.Reload;p.Left=s.Left;p.Right=s.Right;p.Top=s.Top;p.Bottom=s.Bottom;return self;
}
bool Destroy_Texture_Rect(void* self){
 engine::ui::Menu_Rectangle_Destruction operation(self);Require_Draw_Queue_Mutation();
 auto& p=*static_cast<Texture_Rect*>(self);Replace(p,nullptr);
 if(p.Name.Capacity>=16)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(p.Name.Pointer),p.Name.Capacity+1);
 game_stl::Tidy(&p.Name);p.Reload=0;return Destroy_Draw_Primitive(self);
}
void* Delete_Texture_Rect(void* self,std::uint32_t flags){Destroy_Texture_Rect(self);engine::ui::Forget_Splash_Rectangle(self);engine::ui::Forget_Menu_Background(self);if(flags&1){foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(self),sizeof(Texture_Rect));game_stl::Game_Delete(self,sizeof(Texture_Rect));}return self;}
void* Delete_Texture_Rect_Reference(void* self,std::uint32_t flags){return Delete_Texture_Rect(static_cast<char*>(self)-0x40,flags);}
std::uintptr_t Reload_Texture_Rect(void* self){auto& p=*static_cast<Texture_Rect*>(self);return p.Reload?Replace(p,static_cast<TextureClass*>(leaf::Load_Texture_Wrapper_BT(p.Name.c_str(),1,0))):0;}
void Set_Texture_Rect_Name(void* self,const void* input){auto& p=*static_cast<Texture_Rect*>(self);const auto& source=*static_cast<const game_stl::String*>(input);Name_Stage name;leaf::Assign_String_TA(&name.Value,source.c_str(),source.Size);Replace(p,static_cast<TextureClass*>(leaf::Load_Texture_Wrapper_BT(name.Value.c_str(),1,0)));name.Commit(p.Name);}
std::uintptr_t Set_Texture_Rect_Resource(void* self,void* texture){return Replace(*static_cast<Texture_Rect*>(self),static_cast<TextureClass*>(texture));}
void Set_Texture_Rect_UV(void* self,float l,float r,float t,float b){auto& p=*static_cast<Texture_Rect*>(self);p.Left=l;p.Right=r;p.Top=t;p.Bottom=b;}
void Set_Texture_Rect_Pixels(void* self,std::uint32_t l,std::uint32_t t,std::uint32_t w,std::uint32_t h){auto& p=*static_cast<Texture_Rect*>(self);if(p.Texture){const auto width=static_cast<float>(p.Texture->Width),height=static_cast<float>(p.Texture->Height);p.Left=l/width;p.Right=w/width+p.Left;p.Top=t/height;p.Bottom=h/height+p.Top;}}
}
