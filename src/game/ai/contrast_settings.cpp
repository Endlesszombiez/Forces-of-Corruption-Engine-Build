#include "contrast_settings.hpp"
#include <exception>
#include <stdexcept>
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_api.hpp"
namespace engine::ai {
namespace {
// Detach the ring and buckets before invoking arbitrary retained-value releases.
// Finish releasing all nodes even when one callback throws.
void Release_Entries(foundation::IdentityMap& map){
 if(!map.sentinel)return;
 auto* first=map.sentinel->next;
 map.sentinel->next=map.sentinel->previous=map.sentinel;map.count=0;
 for(auto* b=map.buckets;b!=map.buckets_end;++b)*b={map.sentinel,map.sentinel};
 std::exception_ptr error;
 while(first!=map.sentinel){auto* next=first->next;
  try{if(first->value){using Release=std::uint32_t(*)(void*);auto* value=reinterpret_cast<void*>(first->value);(*static_cast<Release**>(value))[1](value);}}
  catch(...){if(!error)error=std::current_exception();}
  game_stl::Game_Delete(first,sizeof(foundation::IdentityNode));first=next;
 }
 if(error)std::rethrow_exception(error);
}
void Destroy_Map(foundation::IdentityMap& map){
 std::exception_ptr error;try{Release_Entries(map);}catch(...){error=std::current_exception();}
 if(map.buckets)game_stl::Deallocate_Bytes(map.buckets,static_cast<std::uint64_t>(map.buckets_capacity-map.buckets)*sizeof(foundation::IdentityBucket));
 if(map.sentinel)game_stl::Game_Delete(map.sentinel,sizeof(foundation::IdentityNode));map={};
 if(error)std::rethrow_exception(error);
}
enum class Phase{Cold,Initializing,Ready,Busy};
struct Owner{
 Contrast_State Data{};Phase Status=Phase::Cold;
 ~Owner(){Status=Phase::Busy;try{Destroy_Map(Data.Map);}catch(...){}}
};
Owner& State(){static Owner owner;return owner;}
using luascript::LuaVar;
struct Table{unsigned char Pad[0x10];game_stl::Vector<LuaVar*> Values;};
struct Text{unsigned char Pad[0x10];game_stl::String Value;};
struct Number{unsigned char Pad[0x10];double Value;};
bool Is(LuaVar* value,std::uintptr_t type){if(value)for(auto* t=value->Get_Type_Info();t;t=t->Parent)if(engine::lua::Type_Matches(t,type))return true;return false;}
}
Contrast_State& Global_Contrast(){
 auto& owner=State();
 if(owner.Status==Phase::Initializing||owner.Status==Phase::Busy)throw std::logic_error("Reentrant global contrast lifetime");
 if(owner.Status==Phase::Cold){
  owner.Status=Phase::Initializing;
  try{foundation::Initialize_Identity_Map(&owner.Data.Map);owner.Status=Phase::Ready;}
  catch(...){owner.Status=Phase::Cold;throw;}
 }
 return owner.Data;
}
void Initialize_Global_Contrast(){(void)Global_Contrast();}
void Shutdown_Global_Contrast(){
 auto& owner=State();if(owner.Status==Phase::Cold)return;
 if(owner.Status!=Phase::Ready)throw std::logic_error("Reentrant global contrast shutdown");
 auto map=owner.Data.Map;owner.Data.Map={};owner.Status=Phase::Busy;
 try{Destroy_Map(map);owner.Status=Phase::Cold;}
 catch(...){owner.Status=Phase::Cold;throw;}
 // Bounds are independent static doubles; teardown only destroys the map.
}
std::uintptr_t Clear_Global_Contrast(){
 auto& data=Global_Contrast();auto& owner=State();owner.Status=Phase::Busy;
 try{const bool hadEntries=data.Map.count!=0;Release_Entries(data.Map);owner.Status=Phase::Ready;return hadEntries?reinterpret_cast<std::uintptr_t>(data.Map.sentinel):0;}
 catch(...){owner.Status=Phase::Ready;throw;}
}
bool Read_Contrast_Settings(void* map,void* script,double* minimum,double* maximum){
 if(!map||!script||!minimum||!maximum)return false;
 struct References{LuaVar* Values[6]{};} refs;
 return engine::lua::With_Cleanup(&refs,+[](void* p)noexcept{auto& r=*static_cast<References*>(p);for(int i=5;i>=0;--i)if(r.Values[i])r.Values[i]->Release();},[&]{
  auto* state=*reinterpret_cast<lua50::lua_State**>(static_cast<char*>(script)+0x58);
  engine::lua::With_Target_Recovery(state,[&]{
   const char* keys[]={"MinContrastScale","MaxContrastScale","EnemyContrastTypes","FriendlyContrastTypes"};
   const std::uintptr_t types[]={0x140a157c0,0x140a157c0,0x140a15790,0x140a15790};
   for(unsigned i=0;i<4;++i){auto* v=static_cast<LuaVar*>(leaf::Forward_Object58_Flag_Entry(script,const_cast<char*>(keys[i]),0));if(v){v->AddRef();refs.Values[i]=v;if(!Is(v,types[i])){v->Release();refs.Values[i]=nullptr;}}}
  });
  for(unsigned i=0;i<4;++i)if(!refs.Values[i])return false;
  auto* category=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);if(!category)return false;
  auto& enemies=reinterpret_cast<Table*>(refs.Values[2])->Values;
  auto& friendly=reinterpret_cast<Table*>(refs.Values[3])->Values;
  leaf::Clear_Resource_Hash_NT(map);
  for(std::size_t i=0;i<enemies.size();++i){
   if(i>=friendly.size())return false;
   auto* text=enemies.First[i];auto* value=friendly.First[i];
   if(!Is(text,0x140a157d0)||!Is(value,0x140a44448))return false;
   std::uint64_t key=0;if(!foundation::Lookup_UInt64_Enum(category,&reinterpret_cast<Text*>(text)->Value,&key))return false;
   struct Pair{std::uint64_t Key;LuaVar* Value;} pair{key,value};
   // The insertion owner retains only a newly published node. Arrays retain inputs here.
   struct Result{void* Node;bool Inserted;} result{};leaf::Insert_Lua_Value_NC(map,&result,&pair);
  }
  *minimum=reinterpret_cast<Number*>(refs.Values[0])->Value;*maximum=reinterpret_cast<Number*>(refs.Values[1])->Value;return true;
 });
}
}
