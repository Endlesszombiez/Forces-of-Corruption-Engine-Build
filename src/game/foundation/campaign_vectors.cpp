#include "campaign_vectors.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_iq/leaf_api_iq.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/name_references.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <type_traits>
namespace engine::resources {
namespace {
using Kind=Campaign_Vector_Kind;
using Delete_Function=void*(*)(void*,std::uint32_t);
template<Kind kind>void Clear(void* self){
 auto* v=static_cast<foundation::AnyDynamicVector*>(self);
 if constexpr(kind==Kind::Override_Values)foundation::Free_Dynamic_Vector_Storage(v,[](void* p){leaf::Destroy_String_Record_KR(p,3);});
 else if constexpr(kind==Kind::Starting_Forces)foundation::Free_Dynamic_Vector_Storage(v,[](void* p){leaf::Delete_Cleared_Three_Strings_KZ(p,3);});
 else if constexpr(kind==Kind::Override_Names)foundation::Free_Dynamic_Vector_Storage(v,[](void* p){leaf::Delete_Campaign_Name_Record(p,3);});
 else foundation::Free_Dynamic_Vector_Storage(v,nullptr);
}
template<Kind kind>void Destroy(void* self){Install_Campaign_Vector_Table(self,kind);Clear<kind>(self);}
struct Value_Record{game_stl::String Text;std::uint32_t Value;std::uint8_t Padding[4];};
struct Name_Record{game_stl::String Text;foundation::Name_Reference Reference;};
struct Force_Record{game_stl::String First,Second,Third;std::uint64_t D,E;};
static_assert(sizeof(Value_Record)==0x28&&offsetof(Value_Record,Value)==0x20);
static_assert(sizeof(Name_Record)==0x30&&offsetof(Name_Record,Reference)==0x20);
static_assert(sizeof(Force_Record)==0x70&&offsetof(Force_Record,D)==0x60&&offsetof(Force_Record,E)==0x68);
struct Header{void* Table;void* Data;std::int32_t Count;std::uint32_t Flags;};
static_assert(sizeof(Header)==0x18&&offsetof(Header,Flags)==0x14);
void Construct(Value_Record* p){p->Text.Pointer=nullptr;game_stl::Construct_Empty(&p->Text);}
void Construct(Name_Record* p){p->Text.Pointer=nullptr;game_stl::Construct_Empty(&p->Text);leaf::Clear_Pair16_Base(&p->Reference);}
void Construct(Force_Record* p){leaf::Construct_Three_String_Record_IK(p);}
void Copy(Value_Record* d,const Value_Record* s){leaf::Assign_String_TA(&d->Text,s->Text.c_str(),s->Text.Size);std::memcpy(&d->Value,&s->Value,sizeof(d->Value));}
void Copy(Name_Record* d,const Name_Record* s){leaf::Assign_String_TA(&d->Text,s->Text.c_str(),s->Text.Size);leaf::Assign_Registered_Text_KL(&d->Reference,&s->Reference);}
void Copy(Force_Record* d,const Force_Record* s){leaf::Copy_Text_Triple_TY(d,s);}
template<class T>void Delete_Array(T* data){
 if constexpr(std::is_same_v<T,Value_Record>)leaf::Destroy_String_Record_KR(data,3);
 else if constexpr(std::is_same_v<T,Name_Record>)leaf::Delete_Campaign_Name_Record(data,3);
 else leaf::Delete_Cleared_Three_Strings_KZ(data,3);
}
template<Kind kind,class T>void Resize(void* self,std::int32_t requested,std::uint8_t activate,std::uint8_t preserve){
 auto* v=static_cast<Header*>(self);
 if(requested<0)throw std::length_error("Negative campaign vector capacity");
 if(!requested)Clear<kind>(self);
 else{
  auto* old=static_cast<T*>(v->Data);const bool had=old!=nullptr;
  const auto count=static_cast<std::uint64_t>(requested);T* data;
  if(v->Flags&0x80000000u){
   // Native process-heap storage is raw: do not construct or destroy its cells.
   const auto bytes=count*sizeof(T);
   data=static_cast<T*>(had?HeapReAlloc(GetProcessHeap(),0,old,bytes):HeapAlloc(GetProcessHeap(),0,bytes));
   if(!data)throw std::bad_alloc();
  }else{
   constexpr auto maximum=(std::numeric_limits<std::uint64_t>::max)();
   auto bytes=count>maximum/sizeof(T)?maximum:count*sizeof(T);bytes=bytes>maximum-8?maximum:bytes+8;
   auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(static_cast<std::size_t>(bytes)));*cookie=0;data=reinterpret_cast<T*>(cookie+1);
   try{
    for(std::uint64_t i=0;i<count;++i){Construct(data+i);++*cookie;}
    if(had&&preserve){const auto capacity=static_cast<std::int32_t>(v->Flags<<1)>>1;for(std::int32_t i=0;i<std::min(requested,capacity);++i)Copy(data+i,old+i);}
   }catch(...){Delete_Array(data);throw;}
   // Old storage stays published until every replacement cell has copied successfully.
   if(had)Delete_Array(old);
  }
  v->Data=data;v->Flags=(v->Flags&0x80000000u)|static_cast<std::uint32_t>(requested);v->Count=had?std::min(v->Count,requested):0;
 }
 if(activate)v->Count=static_cast<std::int32_t>(v->Flags<<1)>>1;
}

template<Kind kind>void* Delete(void* self,std::uint32_t flags){Destroy<kind>(self);if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;}
const Delete_Function Tables[][1]={{Delete<Kind::Override_Values>},{Delete<Kind::Trade_Routes>},{Delete<Kind::Starting_Forces>},{Delete<Kind::Override_Names>}};
}
void Install_Campaign_Vector_Table(void* self,Campaign_Vector_Kind kind) noexcept{*static_cast<const Delete_Function**>(self)=Tables[static_cast<unsigned>(kind)];}
void Destroy_Campaign_Override_Values(void* self){Destroy<Kind::Override_Values>(self);}
void Destroy_Campaign_Trade_Routes(void* self){Destroy<Kind::Trade_Routes>(self);}
void Destroy_Campaign_Starting_Forces(void* self){Destroy<Kind::Starting_Forces>(self);}
void Destroy_Campaign_Override_Names(void* self){Destroy<Kind::Override_Names>(self);}
void Clear_Campaign_Override_Values(void* self){Clear<Kind::Override_Values>(self);}
void Clear_Campaign_Override_Names(void* self){Clear<Kind::Override_Names>(self);}
void Clear_Campaign_Starting_Forces(void* self){Clear<Kind::Starting_Forces>(self);}
void Resize_Campaign_Override_Values(void* self,std::int32_t n,std::uint8_t a,std::uint8_t p){Resize<Kind::Override_Values,Value_Record>(self,n,a,p);}
void Resize_Campaign_Override_Names(void* self,std::int32_t n,std::uint8_t a,std::uint8_t p){Resize<Kind::Override_Names,Name_Record>(self,n,a,p);}
void Resize_Campaign_Starting_Forces(void* self,std::int32_t n,std::uint8_t a,std::uint8_t p){Resize<Kind::Starting_Forces,Force_Record>(self,n,a,p);}
REIMPL_REPLACE(0x1404790f0,Clear_Campaign_Override_Values);
REIMPL_REPLACE(0x140479150,Clear_Campaign_Override_Names);
REIMPL_REPLACE(0x1404791b0,Clear_Campaign_Starting_Forces);
REIMPL_REPLACE(0x1404ae650,Destroy_Campaign_Override_Values);
REIMPL_REPLACE(0x1404ae5e0,Destroy_Campaign_Trade_Routes);
REIMPL_REPLACE(0x1404ae730,Destroy_Campaign_Starting_Forces);
REIMPL_REPLACE(0x1404ae6c0,Destroy_Campaign_Override_Names);
REIMPL_REPLACE(0x1404aeea0,Delete<Campaign_Vector_Kind::Override_Values>);
REIMPL_REPLACE(0x1404aee60,Delete<Campaign_Vector_Kind::Trade_Routes>);
REIMPL_REPLACE(0x1404aef20,Delete<Campaign_Vector_Kind::Starting_Forces>);
REIMPL_REPLACE(0x1404aeee0,Delete<Campaign_Vector_Kind::Override_Names>);
}
