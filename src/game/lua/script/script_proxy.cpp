#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/cleanup.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_mx/leaf_api_mx.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_mh/leaf_api_mh.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
#include "game/lua/lua_aj/leaf_api_lua_aj.hpp"
#include "game/lua/lua_ay/leaf_api_lua_ay.hpp"
#include <cstdlib>
#include <stdexcept>
namespace {
using namespace engine::lua;
constinit Proxy_Cache_Storage* cache=nullptr;
constinit bool constructing=false;
struct Proxy {char Base[0x28];void* ListenerTable;void* Links;luascript::LuaVar* Script;void* Key;std::uint8_t Flag;};
static_assert(offsetof(Proxy,Script)==0x38 && offsetof(Proxy,Flag)==0x48 && sizeof(Proxy)==0x50);
struct Type{std::uint64_t Unused;const void* Parent;};
std::uint64_t Hash(std::uint64_t first,std::uint64_t second){return (first^0xdeadbeefULL)+(second^0xdeadbeefULL);}
void Free(Proxy_Cache_Storage* p) noexcept{if(!p)return;if(p->Buckets)game_stl::Deallocate_Bytes(p->Buckets,static_cast<std::uint64_t>(p->Capacity-p->Buckets)*sizeof(Proxy_Cache_Bucket));if(p->Head){auto* n=p->Head->Next;while(n!=p->Head){auto* next=n->Next;game_stl::Game_Delete(n,0x28);n=next;}game_stl::Game_Delete(p->Head,0x28);}game_stl::Game_Delete(p,0x40);}
const void* Descriptor(void*){return Script_Proxy_Type();}
bool Equal(void* a,void* b){return leaf::LuaScriptWrapper_Equals_MX(a,b)!=0;}
std::uintptr_t Other(void* p,std::uintptr_t key,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::Get_Owner_Script_Proxy_XB(p,reinterpret_cast<void*>(key)));}
std::uint32_t Save(void* p,void* script,void* out){return leaf::LuaScriptWrapper_Save(p,script,out);}
std::uint32_t Load(void* p,void* script,void* in){return leaf::LuaScriptWrapper_Load_MH(p,script,in);}
luascript::LuaTable* PoolSafe(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*){return static_cast<luascript::LuaTable*>(leaf::Return_False_TT());}
void* Identity(void* p){return p;}
struct Primary{User_Method_Table Base;void*(*Identity)(void*);};static_assert(sizeof(Primary)==20*8);
const auto& Table(){static const auto table=[] {Primary t{User_Table(),Identity};t.Base.Delete=leaf::LuaScriptWrapper_Delete_NS;t.Base.Descriptor=Descriptor;t.Base.Equal=Equal;t.Base.Format=leaf::Describe_Object_Reference_US;t.Base.Other=Other;t.Base.B=Save;t.Base.C=Load;t.Base.PoolSafe=PoolSafe;return t;}();return table;}
void* Delete_Listener(void* p,std::uint32_t flags){return leaf::LuaScriptWrapper_Delete_NS(static_cast<char*>(p)-0x28,flags);}
std::uint8_t Flag(void* p){return static_cast<std::uint8_t*>(p)[0x20];}
struct ListenerTable{void*(*Delete)(void*,std::uint32_t);std::uintptr_t(*Signal)(void*,void*);std::uint8_t(*Flag)(void*);};
const ListenerTable listener{Delete_Listener,leaf::LuaScriptWrapper_Invalidate_NY,Flag};
void* Delete_Base(void* p,std::uint32_t flags);
// Recovered SignalListener base notification is an empty void body.
std::uintptr_t Empty_Notification(void*,void*){return 0;}
std::uint8_t True(void*){return 1;}
const ListenerTable base_listener{Delete_Base,Empty_Notification,True};
void* Delete_Base(void* p,std::uint32_t flags){*static_cast<const ListenerTable**>(p)=&base_listener;static_cast<MultiLinkedListMember*>(p)->Unlink_All();if(flags&1)game_stl::Game_Delete(p,0x10);return p;}
template<auto Method> std::uintptr_t Call(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(Method(reinterpret_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
std::uintptr_t Valid(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::StoryEventWrapper_Is_Valid(reinterpret_cast<leaf::lua_ag::StoryEventWrapper*>(p),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
std::uintptr_t Get(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::LuaScriptWrapper_Get_Variable(reinterpret_cast<leaf::lua_aj::LuaScriptWrapper*>(p),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
std::uintptr_t Set(void* p,std::uintptr_t script,std::uintptr_t args,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::LuaScriptWrapper_Set_Variable(reinterpret_cast<leaf::lua_aj::LuaScriptWrapper*>(p),reinterpret_cast<luascript::LuaScriptClass*>(script),reinterpret_cast<luascript::LuaTable*>(args)));}
}
engine::lua::Proxy_Cache_Storage& engine::lua::Script_Proxy_Cache(){
 if(cache)return *cache;if(constructing)throw std::logic_error("Recursive Script proxy cache initialization");constructing=true;Proxy_Cache_Storage* pending=nullptr;
 try{pending=static_cast<Proxy_Cache_Storage*>(game_stl::Game_New(0x40));*pending={};pending->Head=static_cast<Proxy_Cache_Node*>(game_stl::Game_New(0x28));pending->Head->Next=pending->Head->Prev=pending->Head;pending->Mask=7;pending->BucketCount=8;pending->MaximumLoad=1;
  pending->Buckets=static_cast<Proxy_Cache_Bucket*>(game_stl::Allocate_Bytes(8*sizeof(Proxy_Cache_Bucket)));pending->End=pending->Capacity=pending->Buckets+8;for(unsigned i=0;i<8;++i)pending->Buckets[i]={pending->Head,pending->Head};
  if(std::atexit(Destroy_Script_Proxy_Cache))throw std::runtime_error("Script proxy cache exit registration failed");cache=pending;constructing=false;return *cache;
 }catch(...){Free(pending);constructing=false;throw;}
}
engine::lua::Proxy_Cache_Storage* engine::lua::Peek_Script_Proxy_Cache() noexcept{return cache;}
void engine::lua::Destroy_Script_Proxy_Cache() noexcept{auto* old=cache;cache=nullptr;Free(old);}
void engine::lua::Erase_Script_Proxy_Node(Proxy_Cache_Node* n) noexcept{auto* t=cache;auto& bucket=t->Buckets[Hash(n->Script,n->Key)&t->Mask];if(bucket.Last==n){if(bucket.First==n)bucket.First=bucket.Last=t->Head;else bucket.Last=n->Prev;}else if(bucket.First==n)bucket.First=n->Next;--t->Count;n->Prev->Next=n->Next;n->Next->Prev=n->Prev;game_stl::Game_Delete(n,0x28);}
void engine::lua::Remove_Script_Proxy_Token(void* p) noexcept{auto* proxy=static_cast<Proxy*>(p);if(!proxy->Key || !cache)return;const auto first=reinterpret_cast<std::uint64_t>(proxy->Script),second=reinterpret_cast<std::uint64_t>(proxy->Key);auto& bucket=cache->Buckets[Hash(first,second)&cache->Mask];auto* n=bucket.Last;if(n==cache->Head)return;for(;;){if(n->Script<=first){if(n->Script!=first)return;if(n->Key<=second){if(n->Key!=second)return;break;}}if(n==bucket.First)return;n=n->Prev;}if(n->Value!=p)return;Erase_Script_Proxy_Node(n);proxy->Key=nullptr;}
const void* engine::lua::Script_Proxy_Type() noexcept{static const Type type{0,User_Type()};return &type;}
void engine::lua::Install_Script_Proxy_Tables(void* p) noexcept{*static_cast<const Primary**>(p)=&Table();static_cast<Proxy*>(p)->ListenerTable=const_cast<ListenerTable*>(&listener);}
void engine::lua::Install_Script_Proxy_Listener_Base(void* p) noexcept{*static_cast<const ListenerTable**>(p)=&base_listener;}
void* engine::lua::Construct_Script_Proxy(void* p){leaf::Construct_Lua_User_WI(p,0,1);auto* self=static_cast<Proxy*>(p);Install_Script_Proxy_Tables(p);self->Links=nullptr;self->Script=nullptr;self->Key=nullptr;self->Flag=1;
 try{Bind_Adjusted_Script_Member(p,"Is_Valid",Valid,0);Bind_Adjusted_Script_Member(p,"Call_Function",Call<leaf::LuaScriptWrapper_Call_Function>,1);Bind_Adjusted_Script_Member(p,"Set_Variable",Set,1);Bind_Adjusted_Script_Member(p,"Get_Variable",Get,0);}catch(...){leaf::LuaScriptWrapper_Delete_NS(p,0);throw;}return p;
}
std::uintptr_t engine::lua::Register_Script_Proxy(void* p){auto* proxy=static_cast<Proxy*>(p);auto* object=proxy->Script;if(!object || !proxy->Key)return 0;object->AddRef();return With_Reference(object,[&]() -> std::uintptr_t {auto* entry_object=object;auto* key=proxy->Key;entry_object->AddRef();With_Reference(entry_object,[&]{struct Entry{void* Object;void* Key;void* Value;} entry{object,key,p};void* result[2];leaf::Insert_Pair_Qword_NG(&Script_Proxy_Cache(),result,&entry);});auto* release=object;object=nullptr;return release->Release();});}
