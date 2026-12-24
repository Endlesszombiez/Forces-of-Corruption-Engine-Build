#include "game/statics/msvc_stl.hpp"
#include "game/resources/black_market_items.hpp"
#include "player_loading.hpp"
#include "registry_access.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
namespace engine::players {
namespace {
template<class T>T& Field(void* p,std::size_t offset){return *reinterpret_cast<T*>(static_cast<char*>(p)+offset);}
struct Object_Value {void* Object;std::int32_t Value;std::uint32_t Padding;};
struct Words {std::uint32_t Value[5];};
static_assert(sizeof(Object_Value)==16&&sizeof(Words)==20);
struct Insert_Result {void* Node;std::uint8_t Inserted;std::uint8_t Padding[7];};
std::int32_t Integer_Micro(ChunkReaderClass* r){std::int32_t value=0;if(r->Open_Micro_Chunk()){r->Read(&value,4,nullptr);r->Close_Micro_Chunk();}return value;}
void* Type(std::int32_t id){return id?leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0>(),static_cast<std::uint32_t>(id)):nullptr;}
void Counted_Objects(void* p,std::size_t offset,ChunkReaderClass* r,bool black_market=false){
 auto& v=Field<DynamicVectorClass<void*>>(p,offset);foundation::free_dynamic_vector_storage(&v);
 auto count=Integer_Micro(r);for(std::int32_t i=0;i<count;++i){auto id=static_cast<std::uint32_t>(Integer_Micro(r));auto* type=black_market?engine::resources::Find_Black_Market_Item(engine::resources::Black_Market_Items(),id):leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0>(),id);if(type)foundation::append_trivial_vector(&v,type);}
}
std::uint8_t Types(void* p,std::size_t offset,std::uint32_t micro,ChunkReaderClass* r){
 auto& v=Field<DynamicVectorClass<void*>>(p,offset);void* type=nullptr;std::uint8_t ok=1;
 while(r->Open_Micro_Chunk()){
  if(r->Cur_Micro_Chunk_Id()!=micro)ok=0;
  else{std::int32_t id=-1;ok&=static_cast<std::uint8_t>(r->Read(&id,4,nullptr));type=Type(id);}
  foundation::append_trivial_vector(&v,type);r->Close_Micro_Chunk();
 }return ok;
}
std::uint8_t Maps(void* p,std::size_t offset,std::uint32_t nameChunk,std::uint32_t micro,ChunkReaderClass* r){
 void* type=nullptr;std::uint8_t ok=1;
 while(r->Open_Chunk()){
  const auto id=r->Cur_Chunk_Id();
  if(id==nameChunk){while(r->Open_Micro_Chunk()){if(r->Cur_Micro_Chunk_Id()==micro){std::int32_t key=0;r->Read(&key,4,nullptr);type=Type(key);}r->Close_Micro_Chunk();}}
  else if(id==nameChunk+1&&type){Insert_Result result{};leaf::Insert_Identity_Tree_QP(static_cast<char*>(p)+offset,&result,&type);ok&=leaf::Load_Keyed_Records_TK(static_cast<char*>(result.Node)+0x18,r);}
  r->Close_Chunk();
 }return ok;
}
}
std::uint32_t Load_Player(void* p,ChunkReaderClass* r,std::uint8_t flags){
 std::uint8_t ok=1;
 // Jump table 284f3c in original 2832f0, checked against the native writer.
 while(r->Open_Chunk()){
  switch(r->Cur_Chunk_Id()){
  case 0:ok&=static_cast<std::uint8_t>(leaf::Load_Player_Record_NE(p,r));break;
  case 1:{
   auto*& ai=Field<void*>(p,0x360);ai=reimpl::original<void*(*)(void*)>(0x1404aff50)(p);
   if(!ai)ok=0;else{ok&=static_cast<std::uint8_t>(leaf::Load_Tactical_AI_Owner_TV(ai,r,flags));if(!ok){(*reinterpret_cast<void*(***)(void*,std::uint32_t)>(ai))[0](ai,1);ai=nullptr;}}
   break;
  }
  case 2:{
   auto& v=Field<DynamicVectorClass<Object_Value>>(p,0x190);foundation::free_dynamic_vector_storage(&v);
   const auto count=Integer_Micro(r);for(std::int32_t i=0;i<count;++i){auto* type=Type(Integer_Micro(r));const auto value=Integer_Micro(r);if(type&&value>0)foundation::append_trivial_vector(&v,Object_Value{type,value,0});}break;
  }
  case 3:Counted_Objects(p,0x1a8,r);break;
  case 4:Counted_Objects(p,0x1c0,r);break;
  case 0x14:Counted_Objects(p,0x1d8,r);break;
  case 6:Counted_Objects(p,0x290,r);break;
  case 0x15:Counted_Objects(p,0x430,r,true);break;
  case 5:{const auto count=std::min(Integer_Micro(r),::players::kPlayerCapacity);auto* values=Field<std::int32_t*>(p,0x370);for(std::int32_t i=0;i<count;++i)values[i]=std::clamp(Integer_Micro(r),0,2);break;}
  case 7:leaf::Read_Named_Records_SS(static_cast<char*>(p)+0x378,r);break;
  case 8:{auto*& plan=Field<void*>(p,0x3a0);plan=foundation::Allocate(0xb8);reimpl::original<void*(*)(void*)>(0x1404967e0)(plan);ok&=static_cast<std::uint8_t>(leaf::Load_Key_Tables_TW(plan,r));break;}
  case 0x22:ok&=Types(p,0x2a8,0x23,r);break;
  case 0x24:ok&=Types(p,0x2c0,0x25,r);break;
  case 0x26:ok&=Types(p,0x2d8,0x27,r);break;
  case 0xf:ok&=Types(p,0x300,0x2a,r);break;
  case 0x10:ok&=Types(p,0x318,0x2b,r);break;
  case 9:ok&=Maps(p,0x1f0,0xa,0x28,r);break;
  case 0xc:ok&=Maps(p,0x230,0xd,0x29,r);break;
  case 0x11:{
   auto& words=Field<game_stl::Vector<Words>>(p,0x3c8);words.Last=words.First;const auto count=Integer_Micro(r);
   for(std::int32_t i=0;i<count;++i){Words value{};for(auto& word:value.Value)word=static_cast<std::uint32_t>(Integer_Micro(r));if(words.Last==words.End)leaf::Insert_Record20_Reallocate_SS(&words,words.Last,&value);else *words.Last++=value;}
   break;
  }
  case 0x12:ok&=static_cast<std::uint8_t>(leaf::Load_Flag_Key_List_KX(static_cast<char*>(p)+0x410,r));break;
  case 0x13:{
   for(unsigned i=0;i<10;++i)Field<DynamicVectorClass<std::uint32_t>>(p,0x90+i*0x18).ActiveCount=0;
   while(r->Open_Micro_Chunk()){
    const auto index=r->Cur_Micro_Chunk_Id();if(index>=10)ok=0;
    else{auto& v=Field<DynamicVectorClass<std::uint32_t>>(p,0x90+index*0x18);std::uint32_t word=0;while(r->Read(&word,4,nullptr))foundation::append_trivial_vector(&v,word);}
    r->Close_Micro_Chunk();
   }break;
  }
  case 0x16:{
   std::uint32_t key=0x3fffff;void* type=nullptr;
   while(r->Open_Micro_Chunk()){
    switch(r->Cur_Micro_Chunk_Id()){
    case 0x3e:ok&=static_cast<std::uint8_t>(r->Read(&key,4,nullptr));break;
    case 0x3f:{std::int32_t id=-1;ok&=static_cast<std::uint8_t>(r->Read(&id,4,nullptr));type=Type(id);break;}
    default:ok=0;break;
    }
    if(key!=0x3fffff&&type){foundation::append_trivial_vector(&Field<DynamicVectorClass<std::uint32_t>>(p,0x330),key);foundation::append_trivial_vector(&Field<DynamicVectorClass<void*>>(p,0x348),type);key=0x3fffff;type=nullptr;}
    r->Close_Micro_Chunk();
   }break;
  }
  case 0x17:ok&=static_cast<std::uint8_t>(leaf::Load_Word_Key_List_KX(static_cast<char*>(p)+0x270,r));break;
  default:break;
  }
  r->Close_Chunk();
 }
 return ok;
}
}
REIMPL_REPLACE(0x1402832f0,engine::players::Load_Player);
