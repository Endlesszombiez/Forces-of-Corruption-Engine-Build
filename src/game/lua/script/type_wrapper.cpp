#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/lua/lua_ad/leaf_api_lua_ad.hpp"
#include "game/lua/lua_at/leaf_api_lua_at.hpp"
#include "game/lua/lua_bb/leaf_api_lua_bb.hpp"
#include <cstdlib>
#include <stdexcept>
namespace luascript {LuaTable* PlayerWrapper_Is_Valid(PlayerWrapper*,LuaScriptClass*,LuaTable*);}
namespace {
using namespace engine::lua;using Wrapper=luascript::GameObjectTypeWrapper;
constinit Object_Wrapper_Cache* cache=nullptr;constinit bool constructing=false;
struct Type {std::uint64_t Unused;const void* Parent;};
std::uint64_t Hash(std::uint64_t a,std::uint64_t b){return (a^0xdeadbeefULL)+(b^0xdeadbeefULL);}
void Free(Object_Wrapper_Cache* p) noexcept{
 if(!p)return;if(p->Buckets)game_stl::Deallocate_Bytes(p->Buckets,static_cast<std::uint64_t>(p->Capacity-p->Buckets)*sizeof(Object_Wrapper_Bucket));
 if(p->Head){auto* n=p->Head->Next;while(n!=p->Head){auto* next=n->Next;game_stl::Game_Delete(n,0x28);n=next;}game_stl::Game_Delete(p->Head,0x28);}game_stl::Game_Delete(p,0x40);
}
void Erase(Object_Wrapper_Node* n) noexcept{
 auto& b=cache->Buckets[Hash(n->Object_Key,n->Script_Key)&cache->Mask];if(b.Last==n){if(b.First==n)b.First=b.Last=cache->Head;else b.Last=n->Prev;}else if(b.First==n)b.First=n->Next;
 --cache->Count;n->Prev->Next=n->Next;n->Next->Prev=n->Prev;game_stl::Game_Delete(n,0x28);
}
const void* Descriptor(void*){return Type_Wrapper_Type();}
std::uint32_t Save(void* p,void* script,void* out){return leaf::GameObjectTypeWrapper_Save(p,script,out);}
luascript::LuaTable* PoolSafe(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*){return static_cast<luascript::LuaTable*>(leaf::Return_False_TT());}
const auto& Table(){static const auto t=[] {auto v=User_Table();v.Delete=Delete_Type_Wrapper;v.Descriptor=Descriptor;v.Equal=Type_Wrapper_Equals;v.B=Save;v.C=leaf::GameObjectTypeWrapper_Load_QN;v.PoolSafe=PoolSafe;return v;}();return t;}
struct Method {const char* Name;User_Call Callback;};
const Method methods[]={
 {"Get_Build_Cost",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Build_Cost)},
 {"Get_Combat_Rating",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Combat_Rating)},
 {"Is_Valid",reinterpret_cast<User_Call>(&luascript::PlayerWrapper_Is_Valid)},
 {"Is_Hero",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Is_Hero)},
 {"Get_Name",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Name)},
 {"Get_Base_Level",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Base_Level)},
 {"Get_Tech_Level",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Tech_Level)},
 {"Is_Affiliated_With",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Is_Affiliated_With)},
 {"Is_Build_Locked",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Is_Build_Locked)},
 {"Is_Obsolete",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Is_Obsolete)},
 {"Get_Tactical_Build_Cost",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Tactical_Build_Cost)},
 {"Get_Score_Cost_Credits",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Score_Cost_Credits)},
 {"Get_Max_Range",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Max_Range)},
 {"Get_Min_Range",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Min_Range)},
 {"Get_Bribe_Cost",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Get_Bribe_Cost)},
 {"Is_Affected_By_Missile_Shield",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Is_Affected_By_Missile_Shield)},
 {"Is_Affected_By_Laser_Defense",reinterpret_cast<User_Call>(&leaf::GameObjectTypeWrapper_Is_Affected_By_Laser_Defense)},
};static_assert(sizeof(methods)/sizeof(Method)==17);
void Install(void* p){*static_cast<const User_Method_Table**>(p)=&Table();}
}
engine::lua::Object_Wrapper_Cache& engine::lua::Type_Wrapper_Cache(){
 if(cache)return *cache;if(constructing)throw std::logic_error("Recursive object wrapper cache initialization");constructing=true;Object_Wrapper_Cache* pending=nullptr;
 try{pending=static_cast<Object_Wrapper_Cache*>(game_stl::Game_New(0x40));*pending={};pending->Head=static_cast<Object_Wrapper_Node*>(game_stl::Game_New(0x28));pending->Head->Next=pending->Head->Prev=pending->Head;pending->Mask=7;pending->BucketCount=8;pending->MaximumLoad=1;
  pending->Buckets=static_cast<Object_Wrapper_Bucket*>(game_stl::Allocate_Bytes(8*sizeof(Object_Wrapper_Bucket)));pending->End=pending->Capacity=pending->Buckets+8;for(unsigned i=0;i<8;++i)pending->Buckets[i]={pending->Head,pending->Head};
  if(std::atexit(Destroy_Type_Wrapper_Cache))throw std::runtime_error("Object wrapper cache exit registration failed");cache=pending;constructing=false;return *cache;
 }catch(...){Free(pending);constructing=false;throw;}
}
engine::lua::Object_Wrapper_Cache* engine::lua::Peek_Type_Wrapper_Cache() noexcept{return cache;}
void engine::lua::Destroy_Type_Wrapper_Cache() noexcept{auto* old=cache;cache=nullptr;Free(old);}
void Remove_Type_Wrapper_Token(void* p) noexcept{
 auto* w=static_cast<Wrapper*>(p);if(!w->Unknown30 || !cache)return;const auto first=reinterpret_cast<std::uint64_t>(w->Type),second=w->Unknown30;auto& b=cache->Buckets[Hash(first,second)&cache->Mask];auto* n=b.Last;if(n==cache->Head)return;
 for(;;){if(n->Object_Key<=first){if(n->Object_Key!=first)return;if(n->Script_Key<=second){if(n->Script_Key!=second)return;break;}}if(n==b.First)return;n=n->Prev;}if(n->Value!=w)return;Erase(n);w->Unknown30=0;
}
const void* engine::lua::Type_Wrapper_Type() noexcept{static const Type type{0,User_Type()};return &type;}
bool engine::lua::Type_Wrapper_Equals(void* a,void* b){auto* other=static_cast<luascript::LuaVar*>(b);if(!other || !luascript::Is_Kind_Of(other,0x140a44270))return false;other->AddRef();const bool same=static_cast<Wrapper*>(a)->Type==static_cast<Wrapper*>(b)->Type;other->Release();return same;}
void* engine::lua::Construct_Type_Wrapper(void* p){leaf::Construct_Lua_User_WI(p,0,1);auto* w=static_cast<Wrapper*>(p);Install(w);w->Type=nullptr;w->Unknown30=0;
 try{for(const auto& m:methods)Bind_Adjusted_Script_Member(p,m.Name,m.Callback,0);}catch(...){Delete_Type_Wrapper(p,0);throw;}return p;
}
void* engine::lua::New_Type_Wrapper(std::uint32_t type){void* p=game_stl::Game_New(0x38);try{Construct_Type_Wrapper(p);static_cast<Wrapper*>(p)->Pool_Index=static_cast<std::int32_t>(type);return p;}catch(...){game_stl::Game_Delete(p,0x38);throw;}}
void* engine::lua::Delete_Type_Wrapper(void* p,std::uint32_t flags){auto* w=static_cast<Wrapper*>(p);Install(w);Remove_Type_Wrapper_Token(w);if(w->Type)reinterpret_cast<RefCountClass*>(w->Type)->Release();Destroy_User_Base(w);if(flags&1)game_stl::Game_Delete(w,0x38);return p;}
void* engine::lua::Wrap_Type(void* type,void* script){if(!type)return nullptr;
 Object_Wrapper_Node* node=nullptr;
 if(script){struct Key{void* Type;void* Script;void* Value;} key{type,script,nullptr};struct Result{Object_Wrapper_Node* Node;bool Inserted;} result;leaf::Insert_Pair_QJ(&Type_Wrapper_Cache(),&result,&key);if(!result.Inserted)return result.Node->Value;node=result.Node;}
 Wrapper* w=nullptr;try{w=static_cast<Wrapper*>(New_Type_Wrapper(0x804));w->Type=static_cast<GameObjectTypeClass*>(type);reinterpret_cast<RefCountClass*>(type)->AddRef();if(node){node->Value=w;w->Unknown30=reinterpret_cast<std::uintptr_t>(script);}return w;}
 catch(...){if(w)Delete_Type_Wrapper(w,1);if(node)Erase(node);throw;}
}
