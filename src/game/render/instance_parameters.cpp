#include "game/render/instance_parameters.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/effect_parameters.hpp"
#include <limits>
#include <algorithm>
#include <cstdint>
namespace leaf { std::uint32_t crc32_bytes_Entry(const void*,std::uint32_t,std::uint32_t); }
#include "core/hook.hpp"
#include <cstring>
#include <new>
#include <cstdlib>
namespace engine::graphics {
namespace {
template<class F> F Slot(void* p,unsigned slot){return reinterpret_cast<F>((*static_cast<void***>(p))[slot]);}
void Retain(void* p){if(p)Slot<void(*)(void*)>(p,0)(p);}
void Release(void* p){if(p)Slot<void(*)(void*)>(p,1)(p);}
void* Delete_Base(void*,std::uint32_t);
void* Abstract_Clone(void*){_purecall();std::abort();}
std::int32_t Abstract_Type(void*){_purecall();std::abort();}
HRESULT Abstract_Apply(void*,void*){_purecall();std::abort();}
// Original base setter01fa90 is RET; only concrete setters store values.
void Abstract_Set(void*,const void*){}
const Instance_Parameter_Methods base_table{Delete_Base,Abstract_Clone,Abstract_Type,Abstract_Apply,Abstract_Set};
void* Delete_Bytes(void* p,std::uint32_t flags,std::size_t bytes){static_cast<Instance_Parameter*>(p)->Methods=&base_table;if(flags&1)foundation::Deallocate_Sized(p,bytes);return p;}
void* Delete_Base(void* p,std::uint32_t f){return Delete_Bytes(p,f,0x18);}
void* Delete_20(void* p,std::uint32_t f){return Delete_Bytes(p,f,0x20);}
void* Delete_28(void* p,std::uint32_t f){return Delete_Bytes(p,f,0x28);}
void* Delete_Texture(void* p,std::uint32_t f){auto* t=static_cast<Instance_Texture_Parameter*>(p);game_stl::Tidy(&t->Name);Release(t->Texture);return Delete_Bytes(p,f,0x40);}
template<unsigned Bytes> void Set_Numeric(void* p,const void* value){std::memcpy(static_cast<std::byte*>(p)+0x18,value,Bytes);}
void Set_Texture(void* p,const void* value){Set_Instance_Texture(p,const_cast<void*>(value));}
template<int Type> std::int32_t Kind(void*){return Type;}
template<unsigned Bytes> HRESULT Apply_Numeric(void* p,void* owner){auto* v=static_cast<Instance_Parameter*>(p);auto* effect=*reinterpret_cast<void**>(static_cast<std::byte*>(owner)+0x68);return Slot<HRESULT(*)(void*,void*,const void*,unsigned)>(effect,20)(effect,v->Handle,static_cast<std::byte*>(p)+0x18,Bytes);}
HRESULT Apply_Texture(void* p,void* owner){auto* v=static_cast<Instance_Texture_Parameter*>(p);auto* effect=*reinterpret_cast<void**>(static_cast<std::byte*>(owner)+0x68);void* texture=v->Texture?Slot<void*(*)(void*)>(v->Texture,7)(v->Texture):nullptr;return Slot<HRESULT(*)(void*,void*,void*)>(effect,52)(effect,v->Base.Handle,texture);}
const Instance_Parameter_Methods tables[]{
 {Delete_20,Clone_Instance_Parameter,Kind<0>,Apply_Numeric<4>,Set_Numeric<4>},
 {Delete_20,Clone_Instance_Parameter,Kind<1>,Apply_Numeric<8>,Set_Numeric<8>},
 {Delete_28,Clone_Instance_Parameter,Kind<2>,Apply_Numeric<12>,Set_Numeric<12>},
 {Delete_28,Clone_Instance_Parameter,Kind<3>,Apply_Numeric<16>,Set_Numeric<16>},
 {Delete_Texture,Clone_Instance_Parameter,Kind<6>,Apply_Texture,Set_Texture},
 {Delete_20,Clone_Instance_Parameter,Kind<-1>,Apply_Numeric<4>,Set_Numeric<4>}
};
}
const Instance_Parameter_Methods* Instance_Parameter_Table(Instance_Parameter_Kind kind) noexcept{return &tables[static_cast<unsigned>(kind)];}
std::size_t Instance_Parameter_Size(Instance_Parameter_Kind kind) noexcept{switch(kind){case Instance_Parameter_Kind::Vector3:case Instance_Parameter_Kind::Vector4:return 0x28;case Instance_Parameter_Kind::Texture:return 0x40;default:return 0x20;}}
void Construct_Instance_Parameter(void* storage,Instance_Parameter_Kind kind,void* handle,const char* name){auto* p=static_cast<Instance_Parameter*>(storage);p->Methods=Instance_Parameter_Table(kind);p->Handle=handle;p->Hash=leaf::crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);if(kind==Instance_Parameter_Kind::Texture){auto* t=static_cast<Instance_Texture_Parameter*>(storage);t->Texture=nullptr;game_stl::Construct_Empty(&t->Name);}else if(kind==Instance_Parameter_Kind::Vector2)std::memset(static_cast<std::byte*>(storage)+0x18,0,8);}
Instance_Parameter* New_Instance_Parameter(Instance_Parameter_Kind kind,void* handle,const char* name,const void* value){auto* p=static_cast<Instance_Parameter*>(foundation::Allocate(Instance_Parameter_Size(kind)));Construct_Instance_Parameter(p,kind,handle,name);if(value)p->Methods->Set(p,value);return p;}
void Set_Instance_Texture(void* object,void* value){auto* p=static_cast<Instance_Texture_Parameter*>(object);if(p->Texture!=value){Release(p->Texture);p->Texture=value;Retain(value);}}
void Set_Instance_Texture_Name(void* object,const char* value){auto* p=static_cast<Instance_Texture_Parameter*>(object);const auto count=std::strlen(value);game_stl::String next{};game_stl::Construct_Empty(&next);if(count<16)std::memcpy(next.Buffer,value,count+1);else{next.Capacity=count|15;next.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(next.Capacity+1));std::memcpy(next.Pointer,value,count+1);}next.Size=count;game_stl::Tidy(&p->Name);p->Name=next;}
void* Clone_Instance_Parameter(void* object) noexcept {
 auto* p=static_cast<Instance_Parameter*>(object);unsigned index=0;while(index<6&&p->Methods!=&tables[index])++index;if(index==6)return nullptr;
 const auto kind=static_cast<Instance_Parameter_Kind>(index);void* memory=nullptr;
 try {memory=foundation::Allocate(Instance_Parameter_Size(kind));auto* copy=static_cast<Instance_Parameter*>(memory);*copy=*p;
  if(kind==Instance_Parameter_Kind::Texture){auto* t=static_cast<Instance_Texture_Parameter*>(memory);auto* source=static_cast<Instance_Texture_Parameter*>(object);t->Texture=nullptr;game_stl::Construct_Empty(&t->Name);Set_Instance_Texture_Name(t,source->Name.c_str());Set_Instance_Texture(t,source->Texture);}
  else std::memcpy(static_cast<std::byte*>(memory)+0x18,static_cast<std::byte*>(object)+0x18,kind==Instance_Parameter_Kind::Float||kind==Instance_Parameter_Kind::Int?4:index*4+4);
  return memory;
 }catch(...){if(memory){if(kind==Instance_Parameter_Kind::Texture){auto* t=static_cast<Instance_Texture_Parameter*>(memory);game_stl::Tidy(&t->Name);Release(t->Texture);}foundation::Deallocate_Sized(memory,Instance_Parameter_Size(kind));}return nullptr;}
}
}

namespace leaf_ek {
void alD3dEffectParam_Vector2_Copy_Value(void* p,const void* v){engine::graphics::Set_Numeric<8>(p,v);}
void alD3dEffectParam_Vector4_Copy_Value(void* p,const void* v){engine::graphics::Set_Numeric<16>(p,v);}
void* alD3dEffectParam_Float_Clone(void* p){return engine::graphics::Clone_Instance_Parameter(p);}
void* alD3dEffectParam_Int_Clone(void* p){return engine::graphics::Clone_Instance_Parameter(p);}
}
namespace leaf {
void* alD3dEffectParam_Vector2_Clone_LP(void* p){return engine::graphics::Clone_Instance_Parameter(p);}
void* alD3dEffectParam_Vector3_Clone_LP(void* p){return engine::graphics::Clone_Instance_Parameter(p);}
void* alD3dEffectParam_Vector4_Clone_LP(void* p){return engine::graphics::Clone_Instance_Parameter(p);}
void* alD3dTextureEffectParam_Clone_MH(void* p){return engine::graphics::Clone_Instance_Parameter(p);}
void* Construct_Texture_Effect_Param_LL(void* p,void* handle,const char* name){engine::graphics::Construct_Instance_Parameter(p,engine::graphics::Instance_Parameter_Kind::Texture,handle,name);return p;}
std::int32_t alD3dTextureEffectParam_Apply_MK(void* p,void* e){return engine::graphics::Apply_Texture(p,e);}
void* alD3dTextureEffectParam_Delete_MB(void* p,std::uint32_t flags){return engine::graphics::Delete_Texture(p,flags);}
std::uint32_t Copy_Texture_Format_RW(void* p,const std::uint32_t* v){engine::graphics::Set_Numeric<4>(p,v);return *v;}
std::uintptr_t alD3dTextureEffectParam_Set_Texture_OP(void* p,void* v){auto*& old=static_cast<engine::graphics::Instance_Texture_Parameter*>(p)->Texture;std::uintptr_t result=0;if(old!=v){if(old)result=engine::graphics::Slot<std::uintptr_t(*)(void*)>(old,1)(old);old=v;if(v)result=engine::graphics::Slot<std::uintptr_t(*)(void*)>(v,0)(v);}return result;}
}
REIMPL_REPLACE(0x14018cf10,leaf_ek::alD3dEffectParam_Vector2_Copy_Value);
REIMPL_REPLACE(0x14018cf40,leaf_ek::alD3dEffectParam_Vector4_Copy_Value);
REIMPL_REPLACE(0x14018ca60,leaf_ek::alD3dEffectParam_Float_Clone);
REIMPL_REPLACE(0x14018ca10,leaf_ek::alD3dEffectParam_Int_Clone);
REIMPL_REPLACE(0x14018cab0,leaf::alD3dEffectParam_Vector2_Clone_LP);
REIMPL_REPLACE(0x14018cb10,leaf::alD3dEffectParam_Vector3_Clone_LP);
REIMPL_REPLACE(0x14018cb80,leaf::alD3dEffectParam_Vector4_Clone_LP);
REIMPL_REPLACE(0x14018cd10,leaf::alD3dTextureEffectParam_Clone_MH);
REIMPL_REPLACE(0x14018c6d0,leaf::Construct_Texture_Effect_Param_LL);
REIMPL_REPLACE(0x14018c9a0,leaf::alD3dTextureEffectParam_Apply_MK);
REIMPL_REPLACE(0x14018c880,leaf::alD3dTextureEffectParam_Delete_MB);
REIMPL_REPLACE(0x14018cf00,leaf::Copy_Texture_Format_RW);
REIMPL_REPLACE(0x14018cf60,leaf::alD3dTextureEffectParam_Set_Texture_OP);
REIMPL_REPLACE(0x14018c740,engine::graphics::Delete_20);
REIMPL_REPLACE(0x14018c770,engine::graphics::Delete_28);
REIMPL_REPLACE(0x14018c850,engine::graphics::Delete_Base);
REIMPL_REPLACE(0x14018c920,engine::graphics::Apply_Numeric<4>);
REIMPL_REPLACE(0x14018c940,engine::graphics::Apply_Numeric<8>);
REIMPL_REPLACE(0x14018c960,engine::graphics::Apply_Numeric<12>);
REIMPL_REPLACE(0x14018c980,engine::graphics::Apply_Numeric<16>);
REIMPL_REPLACE(0x14018cf20,engine::graphics::Set_Numeric<12>);

namespace engine::graphics {
void Create_Instance_Parameters(void* instance,std::uint8_t unique){
 auto* shader=*reinterpret_cast<void**>(static_cast<std::byte*>(instance)+0x30);
 auto& values=*reinterpret_cast<game_stl::Vector<Instance_Parameter*>*>(static_cast<std::byte*>(instance)+0x38);
 auto& records=Effect_Parameters(shader);
 for(auto* record=records.First;record!=records.Last;++record){
  if(unique&&Slot<std::int32_t(*)(void*,const char*)>(instance,17)(instance,record->Description.Name)!=-1)continue;
  Instance_Parameter_Kind kind;
  if(record->Description.Class==0)kind=Instance_Parameter_Kind::Float;
  else if(record->Description.Class==1){switch(record->Description.Columns){case 2:kind=Instance_Parameter_Kind::Vector2;break;case 3:kind=Instance_Parameter_Kind::Vector3;break;case 4:kind=Instance_Parameter_Kind::Vector4;break;default:continue;}}
  else if(record->Description.Class==4&&record->Description.Type==5)kind=Instance_Parameter_Kind::Texture;
  else continue;
  auto* value=New_Instance_Parameter(kind,record->Handle,record->Description.Name,record->Data);
  try{
   if(values.Last==values.End){const auto count=values.First?values.Last-values.First:0;const auto capacity=values.First?values.End-values.First:0;const auto next=(std::max)(count+1,capacity+capacity/2);auto* data=static_cast<Instance_Parameter**>(game_stl::Allocate_Bytes(next*sizeof(value)));if(count)std::memcpy(data,values.First,count*sizeof(value));if(values.First)game_stl::Free_Storage(&values);values={data,data+count,data+next};}
   *values.Last++=value;
  }catch(...){value->Methods->Delete(value,1);throw;}
 }
}
}
namespace leaf {void Create_Effect_Parameters_TR(void* p,std::uint8_t unique){engine::graphics::Create_Instance_Parameters(p,unique);}}
REIMPL_REPLACE(0x14018ba20,leaf::Create_Effect_Parameters_TR);
