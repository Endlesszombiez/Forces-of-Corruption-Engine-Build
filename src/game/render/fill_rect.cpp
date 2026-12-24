#include "game/leaf/leaf_mr/leaf_api_mr.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "fill_rect.hpp"
#include "game/statics/tiny_templates.hpp"
#include "ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include <algorithm>
#include <array>
#include <cstring>
namespace engine::graphics {
namespace {
std::uint32_t Add_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::AddRef();}
std::uint32_t Release_Reference(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::Release();}
void Destroy_Reference(void* self){Delete_Fill_Rect_Reference(self,1);}
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
void* references[]={ENTRY(Add_Reference),ENTRY(Release_Reference),ENTRY(Delete_Fill_Rect_Reference),ENTRY(Destroy_Reference)};
const std::array<void*,22>& Table(){
 static const auto table=[] {Draw_Primitive base;Construct_Draw_Primitive(&base);std::array<void*,22> result;std::copy_n(base.Vtable,22,result.begin());result[0]=ENTRY(Delete_Fill_Rect);result[2]=ENTRY(Set_Fill_Rect_Position);result[3]=ENTRY(Translate_Fill_Rect);result[4]=ENTRY(Set_Fill_Rect_Extent);return result;}();return table;
}
void* Delete_Rect_Reference(void* self,std::uint32_t flags){return leaf::DrawRectClass_Delete_MR(static_cast<char*>(self)-0x40,flags);}
void Destroy_Rect_Reference(void* self){Delete_Rect_Reference(self,1);}
void* rect_references[]={ENTRY(Add_Reference),ENTRY(Release_Reference),ENTRY(Delete_Rect_Reference),ENTRY(Destroy_Rect_Reference)};
const std::array<void*,23>& Rect_Table(){
 // Shipped DrawRect inherits the unchanged base slots and adds thickness at22.
 static const auto table=[] {Draw_Primitive base;Construct_Draw_Primitive(&base);std::array<void*,23> result;std::copy_n(base.Vtable,22,result.begin());
 result[0]=ENTRY(leaf::DrawRectClass_Delete_MR);result[2]=ENTRY(leaf::DrawRectClass_Set_Position_MR);result[3]=ENTRY(leaf::DrawRectClass_Move_MQ);result[4]=ENTRY(leaf::DrawRectClass_Set_Size_MW);
 result[5]=ENTRY(leaf::DrawRectClass_Set_Tint_PE);result[8]=ENTRY(leaf::DrawRectClass_Set_Alpha_OZ);result[9]=ENTRY(leaf::DrawRectClass_Refresh_OZ);result[11]=ENTRY(leaf::DrawRectClass_Queue_OY);result[22]=ENTRY(tiny::Set_Float_Field<0x70>);return result;}();return table;
}
#undef ENTRY
std::uintptr_t Refresh(Fill_Rect& self){auto* table=self.Base.Vtable;reinterpret_cast<void(*)(void*)>(table[9])(&self);return reinterpret_cast<std::uintptr_t>(table);}
}
void Bind_Draw_Rect(void* self){*static_cast<void***>(self)=const_cast<void**>(Rect_Table().data());*reinterpret_cast<void***>(static_cast<char*>(self)+0x40)=rect_references;}
void* Construct_Fill_Rect(void* self,float x,float y,float width,float height,const void* color){
 auto& p=*static_cast<Fill_Rect*>(self);Construct_Draw_Primitive_Rect(self,x,y,width,height);
 p.Base.Vtable=const_cast<void**>(Table().data());p.Reference_Vtable=references;p.References=0;
 std::memcpy(p.Base.Color,color,sizeof p.Base.Color);return self;
}
bool Destroy_Fill_Rect(void* self){
 auto& p=*static_cast<Fill_Rect*>(self);p.Base.Vtable=const_cast<void**>(Table().data());
 // Restore the native reference base table without changing the count/padding.
 reinterpret_cast<RefCountClass*>(&p.Reference_Vtable)->RefCountClass::~RefCountClass();
 return Destroy_Draw_Primitive(self);
}
void* Delete_Fill_Rect(void* self,std::uint32_t flags){Destroy_Fill_Rect(self);if(flags&1)game_stl::Game_Delete(self,sizeof(Fill_Rect));return self;}
void* Delete_Fill_Rect_Reference(void* self,std::uint32_t flags){return Delete_Fill_Rect(static_cast<char*>(self)-0x40,flags);}
std::uintptr_t Set_Fill_Rect_Position(void* self,float x,float y){auto& p=*static_cast<Fill_Rect*>(self);p.Base.X=x;p.Base.Y=y;return Refresh(p);}
std::uintptr_t Translate_Fill_Rect(void* self,float x,float y){auto& p=*static_cast<Fill_Rect*>(self);p.Base.X=x+p.Base.X;p.Base.Y=y+p.Base.Y;return Refresh(p);}
std::uintptr_t Set_Fill_Rect_Extent(void* self,float w,float h){auto& p=*static_cast<Fill_Rect*>(self);p.Base.Width=w;p.Base.Height=h;return Refresh(p);}
}
