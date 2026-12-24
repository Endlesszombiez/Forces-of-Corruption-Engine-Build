#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_jo/leaf_api_jo.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/lua_api.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <emmintrin.h>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
using namespace engine::lua;
constinit Script_Pool_Map pool{};enum class Phase{Cold,Constructing,Ready};constinit Phase phase{};
float Float(std::uint64_t v){if(static_cast<std::int64_t>(v)>=0)return static_cast<float>(static_cast<std::int64_t>(v));const float half=static_cast<float>(static_cast<std::int64_t>((v>>1)|(v&1)));return half+half;}
std::uint64_t Growth(Script_Pool_Map& m){float q=std::ceil(Float(m.Size+1)/m.MaximumLoad);std::uint64_t high=0;if(q>=0x1p+63f){q-=0x1p+63f;if(q<0x1p+63f)high=std::uint64_t{1}<<63;}auto needed=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(q)))+high;if(needed<8)needed=8;auto n=m.BucketCount;if(n<needed){if(n<512)n*=8;if(n<needed || m.BucketCount>=512)n=needed;}return n;}
struct Position {Script_Pool_Group* Before;Script_Pool_Group* Found;};
struct Result {Script_Pool_Group* Group;std::uint8_t Inserted;};
struct Value {game_stl::String Key;Script_Pool_List Scripts;};
static_assert(offsetof(Value,Scripts)==0x20);
}
std::uint64_t engine::lua::Script_Pool_Name_Hash(const game_stl::String& key){return static_cast<std::uint64_t>(Name_Hash_Schrage(0,reinterpret_cast<const std::string*>(&key)));}
const engine::lua::Script_Pool_Map* engine::lua::Peek_Named_Script_Pool() noexcept{return phase==Phase::Ready?&pool:nullptr;}
void engine::lua::Initialize_Named_Script_Pool(){(void)Named_Script_Pool();}
engine::lua::Script_Pool_Map& engine::lua::Named_Script_Pool(){
 if(phase==Phase::Ready)return pool;if(phase==Phase::Constructing)throw std::logic_error("Recursive named Script pool initialization");
 // Script deletion consults the instance registry: register its exit first.
 Instance_Registry();phase=Phase::Constructing;Script_Pool_Map pending{};
 try {
  pending.Head=static_cast<Script_Pool_Group*>(game_stl::Game_New(0x40));pending.Head->Next=pending.Head;pending.Head->Previous=pending.Head;
  pending.MaximumLoad=1;pending.Mask=7;pending.BucketCount=8;
  leaf::Assign_Qword_Storage_KO(&pending.Buckets,16,reinterpret_cast<std::uint64_t>(pending.Head));
  if(std::atexit(Destroy_Named_Script_Pool))throw std::runtime_error("Named Script pool exit registration failed");
  pool=pending;phase=Phase::Ready;return pool;
 }catch(...){if(pending.Buckets.First)game_stl::Free_Storage(&pending.Buckets);if(pending.Head)game_stl::Game_Delete(pending.Head,0x40);phase=Phase::Cold;throw;}
}
void engine::lua::Clear_Script_Pool_List(Script_Pool_List& list) {
 auto* head=list.Head;head->Previous->Next=nullptr;auto* n=head->Next;
 while(n){auto* next=n->Next;if(n->Script)n->Script->Release();game_stl::Game_Delete(n,0x18);n=next;}
 head->Next=head;head->Previous=head;list.Size=0;
}
void engine::lua::Clear_Script_Pool_Table(void* p){
 auto& m=*static_cast<Script_Pool_Map*>(p);if(!m.Head || !m.Size)return;
 if(m.Size<(m.BucketCount>>3)){leaf::Erase_String_List_Map_Range_JO(&m,m.Head->Next,m.Head);return;}
 leaf::Destroy_String_List_Nodes_KK(&m.Head,m.Head);
 m.Head->Next=m.Head;m.Head->Previous=m.Head;m.Size=0;for(auto* b=m.Buckets.First;b!=m.Buckets.Last;++b)*b={m.Head,m.Head};
}
void engine::lua::Destroy_Named_Script_Pool() noexcept {
 if(phase!=Phase::Ready)return;
 // Original static destruction frees buckets before releasing group contents.
 if(pool.Buckets.First)game_stl::Free_Storage(&pool.Buckets);pool.Buckets={};
 leaf::Destroy_String_List_Nodes_KK(&pool.Head,pool.Head);game_stl::Game_Delete(pool.Head,0x40);pool={};phase=Phase::Cold;
}
void* engine::lua::Insert_Script_Pool_Group_Move(void* p,void* out,void* source){
 auto& m=*static_cast<Script_Pool_Map*>(p);auto& input=*static_cast<Value*>(source);auto& result=*static_cast<Result*>(out);auto hash=Script_Pool_Name_Hash(input.Key);Position position;
 leaf::Find_String_Hash_Position_KO(p,&position,&input.Key,hash);if(position.Found){result={position.Found,0};return out;}
 if(m.Size==0x3ffffffffffffffULL)throw std::length_error("String list map size exceeded");
 auto* node=static_cast<Script_Pool_Group*>(game_stl::Game_New(0x40));Script_Pool_Link* empty=nullptr;
 try {
  empty=static_cast<Script_Pool_Link*>(game_stl::Game_New(0x18));empty->Next=empty;empty->Previous=empty;
  if(Float(m.Size+1)/Float(m.BucketCount)>m.MaximumLoad){leaf::Rehash_String_Table_KU(p,Growth(m));leaf::Find_String_Hash_Position_KO(p,&position,&input.Key,hash);}
 }catch(...){if(empty)game_stl::Game_Delete(empty,0x18);game_stl::Game_Delete(node,0x40);throw;}
 node->Key=input.Key;game_stl::Construct_Empty(&input.Key);node->Scripts=input.Scripts;input.Scripts={empty,0};
 auto* before=position.Before;auto* previous=before->Previous;++m.Size;node->Next=before;node->Previous=previous;previous->Next=node;before->Previous=node;
 auto& bucket=m.Buckets.First[hash&m.Mask];if(bucket.First==m.Head)bucket={node,node};else if(bucket.First==before)bucket.First=node;else if(bucket.Last==previous)bucket.Last=node;
 result={node,1};return out;
}
void engine::lua::Append_Script_Pool_Member(Script_Pool_Group* group,luascript::LuaVar* script){
 auto& list=group->Scripts;if(list.Size==0xaaaaaaaaaaaaaaaULL)throw std::length_error("list too long");auto* n=static_cast<Script_Pool_Link*>(game_stl::Game_New(0x18));n->Script=script;if(script)script->AddRef();
 ++list.Size;auto* head=list.Head;n->Next=head;n->Previous=head->Previous;head->Previous=n;n->Previous->Next=n;
}
void engine::lua::Erase_Script_Pool_Group(Script_Pool_Map& m,Script_Pool_Group* group){
 auto& b=m.Buckets.First[Script_Pool_Name_Hash(group->Key)&m.Mask];if(b.Last==group){if(b.First==group)b={m.Head,m.Head};else b.Last=group->Previous;}else if(b.First==group)b.First=group->Next;
 --m.Size;group->Previous->Next=group->Next;group->Next->Previous=group->Previous;leaf::Destroy_String_List_Object_40_Entry(&m.Head,group);
}

namespace {
struct Pool_Script {
 char Pad00[0x58];lua50::lua_State* State;std::uint32_t Thread;char Pad64[4];game_stl::String Name;
 char Pad88[0x99];std::uint8_t Reset,Pooled,InUse,Retain,CRC;
};
static_assert(offsetof(Pool_Script,Reset)==0x121);
struct Pending_Script {luascript::LuaVar* Value{};bool Release_Only{};engine::lua::Script_Registration_Snapshot Previous{};};
void Finish_Pending(void* context) noexcept {
 auto& p=*static_cast<Pending_Script*>(context);if(!p.Value)return;
 if(p.Release_Only)p.Value->Release();
 else {engine::lua::Destroy_Partial_Script(p.Value,p.Previous);game_stl::Game_Delete(p.Value,0x138);}
 p.Value=nullptr;
}
void Allocate(Pending_Script& pending){pending.Previous=engine::lua::Capture_Script_Registration_For_ID(engine::lua::Next_Script_ID());pending.Value=static_cast<luascript::LuaVar*>(engine::lua::New_Script());pending.Value->AddRef();}
void Tidy_Value(void* p) noexcept {
 auto* value=static_cast<Value*>(p);game_stl::Tidy(&value->Key);
 if(value->Scripts.Head){engine::lua::Clear_Script_Pool_List(value->Scripts);game_stl::Game_Delete(value->Scripts.Head,0x18);}
}
Script_Pool_Group* Add_Group(Script_Pool_Map& map,const game_stl::String& name){
 Value value{};value.Key.Capacity=15;
 return engine::lua::With_Cleanup(&value,Tidy_Value,[&]{
  leaf::Copy_String_Construct(&value.Key,&name);
  auto* head=static_cast<Script_Pool_Link*>(game_stl::Game_New(0x18));head->Next=head;head->Previous=head;value.Scripts={head,0};
  Result inserted;engine::lua::Insert_Script_Pool_Group_Move(&map,&inserted,&value);return inserted.Group;
 });
}
}
void** engine::lua::Acquire_Named_Script(void** output,const game_stl::String& name,std::uint8_t discard){
 auto& map=Named_Script_Pool();Position position;leaf::Find_String_Hash_Position_KO(&map,&position,&name,Script_Pool_Name_Hash(name));auto* group=position.Found;
 if(discard && group){
  for(auto* n=group->Scripts.Head->Next;n!=group->Scripts.Head;n=n->Next){auto* p=reinterpret_cast<Pool_Script*>(n->Script);p->Retain=0;if(!p->InUse)leaf::Shutdown_Script_YQ(p);}
  Clear_Script_Pool_List(group->Scripts);
 }
 Pending_Script selected;
 return With_Cleanup(&selected,Finish_Pending,[&]() -> void** {
  if(group)for(auto* n=group->Scripts.Head->Next;n!=group->Scripts.Head;n=n->Next){auto* p=reinterpret_cast<Pool_Script*>(n->Script);if(!p->InUse && selected.Value!=n->Script){if(selected.Value)selected.Value->Release();n->Script->AddRef();selected.Value=n->Script;selected.Release_Only=true;}}
  bool retain=true;
  if(!selected.Value){
   Allocate(selected);auto* script=reinterpret_cast<Pool_Script*>(selected.Value);
   if(!leaf::Load_Named_Lua_Script_ZM(script,&name)){leaf::Shutdown_Script_YQ(script);selected.Release_Only=true;*output=nullptr;return output;}
   if(group){Append_Script_Pool_Member(group,selected.Value);selected.Release_Only=true;script->Pooled=1;}
   else {
    luascript::LuaVar* number=nullptr;
    With_Reference(number,[&]{
     With_Target_Recovery(script->State,[&]{
      leaf::lua_pushstring(script->State,"ScriptPoolCount");leaf::lua_gettable(script->State,lua50::LUA_GLOBALSINDEX);
      auto* value=static_cast<luascript::LuaVar*>(leaf::Read_Lua_Value_YJ(script->State,0,1,0));if(value)value->AddRef();
      With_Reference(value,[&]{if(value && luascript::Is_Kind_Of(value,luascript::type_info::kLuaNumber)){value->AddRef();number=value;}});
     });
     const auto count=number?_mm_cvttsd_si32(_mm_set_sd(static_cast<luascript::LuaNumber*>(number)->Value)):0;
     script->Pooled=1;
     if(number && count==0)retain=false;
     else {
      group=Add_Group(map,name);
      try{Append_Script_Pool_Member(group,selected.Value);}
      catch(...){if(!group->Scripts.Size)Erase_Script_Pool_Group(map,group);throw;}
      selected.Release_Only=true;
      for(std::int32_t i=1;i<count;++i){
       Pending_Script extra;bool loaded=false;
       With_Cleanup(&extra,Finish_Pending,[&]{
        Allocate(extra);auto* p=reinterpret_cast<Pool_Script*>(extra.Value);
        if(!leaf::Load_Named_Lua_Script_ZM(p,&name)){leaf::Shutdown_Script_YQ(p);extra.Release_Only=true;return;}
        Append_Script_Pool_Member(group,extra.Value);extra.Release_Only=true;p->Pooled=1;p->Retain=1;loaded=true;
       });
       if(!loaded)break;
      }
     }
    });
   }
  }
  auto* script=reinterpret_cast<Pool_Script*>(selected.Value);script->Retain=retain;script->InUse=1;script->Reset=0;script->Thread=0xffffffff;
  *output=selected.Value;selected.Value->AddRef();selected.Release_Only=true;return output;
 });
}

void engine::lua::Abandon_Named_Script(luascript::LuaVar* script) noexcept {
 if(!script)return;
 // The caller owns a hold,so releasing pool links and VM self cannot delete it.
 if(phase==Phase::Ready)for(auto* group=pool.Head->Next;group!=pool.Head;group=group->Next){
  auto& list=group->Scripts;for(auto* n=list.Head->Next;n!=list.Head;){auto* next=n->Next;if(n->Script==script){n->Previous->Next=next;next->Previous=n->Previous;--list.Size;n->Script->Release();game_stl::Game_Delete(n,0x18);}n=next;}
 }
 auto* value=reinterpret_cast<Pool_Script*>(script);value->Pooled=0;value->InUse=0;value->Retain=0;
 Rollback_Script_State(script,{false,0});
}
