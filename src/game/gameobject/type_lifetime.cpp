#include "game/foundation/type_value_vectors.hpp"
#include "type_lifetime.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
#include <limits>
namespace gameobject {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
std::uint32_t Add(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::AddRef();}
std::uint32_t Release(void* self){return static_cast<RefCountClass*>(self)->RefCountClass::Release();}
void Destroy(void* self){if(self)(*reinterpret_cast<Delete**>(self))[2](self,1);}
void* Delete_Type(void* self,std::uint32_t flags){leaf::Destroy_Game_Object_Type_ZC(self);if(flags&1)foundation::Deallocate_Sized(self,0x2950);return self;}
void* Delete_Base(void* self,std::uint32_t flags){Install_Type_Base_Table(self);if(flags&1)foundation::Deallocate_Sized(self,0x10);return self;}
void* Type_Table[]={reinterpret_cast<void*>(Add),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(Delete_Type),reinterpret_cast<void*>(Destroy)};
void* Base_Table[]={reinterpret_cast<void*>(Add),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(Delete_Base),reinterpret_cast<void*>(Destroy)};
void* Delete_Vector(void* self,std::uint32_t flags,Type_Vector_Kind kind){Destroy_Type_Vector(self,kind);if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;}
void* Delete_Floats(void* self,std::uint32_t flags){return Delete_Vector(self,flags,Type_Vector_Kind::Floats);}
void* Delete_Hard_Point_Data(void* self,std::uint32_t flags){return Delete_Vector(self,flags,Type_Vector_Kind::Hard_Point_Data);}
void* Delete_Hard_Point_Types(void* self,std::uint32_t flags){return Delete_Vector(self,flags,Type_Vector_Kind::Hard_Point_Types);}
const Delete Vector_Tables[][1]={{Delete_Floats},{Delete_Hard_Point_Data},{Delete_Hard_Point_Types}};
void Destroy_Floats(void* self){Destroy_Type_Vector(self,Type_Vector_Kind::Floats);}
void Destroy_Hard_Point_Data(void* self){Destroy_Type_Vector(self,Type_Vector_Kind::Hard_Point_Data);}
void Destroy_Hard_Point_Types(void* self){Destroy_Type_Vector(self,Type_Vector_Kind::Hard_Point_Types);}
void* Construct_Vector(void* self,bool heap,std::int32_t capacity,std::uint32_t stride,bool pointers,bool floats=false){
 auto* v=static_cast<::DynamicVectorClass<void*>*>(self);
 if(pointers)foundation::Install_Type_Pointer_Vector_Table(self);else if(floats)Install_Type_Vector_Table(self,Type_Vector_Kind::Floats);else engine::modes::Install_Vector_Table(self,engine::modes::Vector_Kind::Indices);
 v->Vector=nullptr;v->ActiveCount=0;v->VectorMax=0;v->IsAllocated=heap?-1:0;
 if(capacity){const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));constexpr auto maximum=(std::numeric_limits<std::uint64_t>::max)();const auto bytes=count>maximum/stride?maximum:count*stride;
  v->Vector=static_cast<void**>(heap?HeapAlloc(GetProcessHeap(),0,count*stride):foundation::Allocate(bytes));v->VectorMax=capacity&0x7fffffff;}
 return self;
}
}
void Install_Type_Table(void* self) noexcept {*static_cast<void**>(self)=Type_Table;}
void Install_Type_Base_Table(void* self) noexcept {*static_cast<void**>(self)=Base_Table;}
void Install_Type_Vector_Table(void* vector,Type_Vector_Kind kind) noexcept {*static_cast<const Delete**>(vector)=Vector_Tables[static_cast<unsigned>(kind)];}
void Destroy_Type_Vector(void* vector,Type_Vector_Kind kind){Install_Type_Vector_Table(vector,kind);foundation::free_dynamic_vector_storage(vector);}
void* Construct_Type_Floats(void* self,bool heap,std::int32_t capacity){return Construct_Vector(self,heap,capacity,4,false,true);}
void* Construct_Type_Indices(void* self,bool heap,std::int32_t capacity){return Construct_Vector(self,heap,capacity,4,false);}
void* Construct_Type_Pointers(void* self,bool heap,std::int32_t capacity){return Construct_Vector(self,heap,capacity,8,true);}
REIMPL_REPLACE(0x14001e520,Construct_Type_Indices);
REIMPL_REPLACE(0x14001e5d0,Construct_Type_Floats);
REIMPL_REPLACE(0x1400cc820,Construct_Type_Pointers);
REIMPL_REPLACE(0x140367050,Construct_Type_Pointers);
REIMPL_REPLACE(0x1403701f0,Delete_Type);
REIMPL_REPLACE(0x14001e8e0,Destroy_Floats);
REIMPL_REPLACE(0x14001f630,Delete_Floats);
REIMPL_REPLACE(0x140369a20,Destroy_Hard_Point_Data);
REIMPL_REPLACE(0x140370170,Delete_Hard_Point_Data);
REIMPL_REPLACE(0x140369b70,Destroy_Hard_Point_Types);
REIMPL_REPLACE(0x1403701b0,Delete_Hard_Point_Types);
void Destroy_Type_String_Records(void* object,std::uint32_t stride,std::uint32_t offset){
 auto** v=static_cast<std::uint8_t**>(object);if(!v[0])return;auto* end=v[1];for(auto* p=v[0];p!=end;p+=stride)game_stl::Tidy(reinterpret_cast<game_stl::String*>(p+offset));
 const auto bytes=static_cast<std::uint64_t>(v[2]-v[0])/stride*stride;game_stl::Deallocate_Bytes(v[0],bytes);v[0]=v[1]=v[2]=nullptr;
}
void Destroy_Type_Two_String_Records(void* object){
 auto** v=static_cast<std::uint8_t**>(object);if(!v[0])return;auto* end=v[1];for(auto* p=v[0];p!=end;p+=0x50){game_stl::Tidy(reinterpret_cast<game_stl::String*>(p+0x20));game_stl::Tidy(reinterpret_cast<game_stl::String*>(p));}
 const auto bytes=static_cast<std::uint64_t>(v[2]-v[0])/0x50*0x50;game_stl::Deallocate_Bytes(v[0],bytes);v[0]=v[1]=v[2]=nullptr;
}
void Destroy_Type_Raw_Records(void* object,std::uint32_t stride){auto** v=static_cast<std::uint8_t**>(object);if(!v[0])return;const auto bytes=static_cast<std::uint64_t>(v[2]-v[0])/stride*stride;game_stl::Deallocate_Bytes(v[0],bytes);v[0]=v[1]=v[2]=nullptr;}
void Destroy_Type_Byte_Buffer(void* object){Destroy_Type_Raw_Records(object,4);}
void Release_Type_Secondary_Range(void** first,void** last){
 bool before=true;
 for(;first!=last;++first)if(*first){
  auto* face=static_cast<std::uint8_t*>(*first)+8;auto** table=*reinterpret_cast<void***>(face);
  if(before)reinterpret_cast<void(*)(void*,void**)>(table[1])(face,last);else reinterpret_cast<void(*)(void*)>(table[1])(face);
  before=false;*first=nullptr;
 }
}
void Destroy_Type_Secondary_References(void* object){auto* v=static_cast<game_stl::Vector<void*>*>(object);if(!v->First)return;Release_Type_Secondary_Range(v->First,v->Last);game_stl::Free_Storage(v);}
void Destroy_Type_List(void* object){auto* list=static_cast<game_stl::List*>(object);auto* head=list->Head;if(!head)return;head->Prev->Next=nullptr;for(auto* node=head->Next;node;){auto* next=node->Next;foundation::Deallocate_Sized(node,0x20);node=next;}foundation::Deallocate_Sized(list->Head,0x20);}
}
