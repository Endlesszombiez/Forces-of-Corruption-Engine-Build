#include "game/lua/lua_ab/leaf_api_lua_ab.hpp"
#include "game/lua/lua_at/leaf_api_lua_at.hpp"
#include "game/lua/lua_av/leaf_api_lua_av.hpp"
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "game/lua/lua_az/leaf_api_lua_az.hpp"
#include "game/lua/lua_ba/leaf_api_lua_ba.hpp"
#include "game/lua/lua_bb/leaf_api_lua_bb.hpp"
#include "game/lua/lua_bc/leaf_api_lua_bc.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_mx/leaf_api_mx.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/lua/lua_at/leaf_api_lua_at.hpp"
#include "game/lua/lua_bb/leaf_api_lua_bb.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include <cstdlib>
#include <stdexcept>
class ChunkWriterClass;
namespace leaf_ed {bool PlayerWrapper_Save_Qword_28_In_Micro_Chunk(void*,void*,ChunkWriterClass*);}
namespace luascript {LuaTable* PlayerWrapper_Is_Valid(PlayerWrapper*,LuaScriptClass*,LuaTable*);}
namespace {
using namespace engine::lua;using Wrapper=luascript::PlayerWrapper;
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
const void* Descriptor(void*){return Player_Wrapper_Type();}
std::uint32_t Save(void* p,void* script,void* out){return leaf_ed::PlayerWrapper_Save_Qword_28_In_Micro_Chunk(p,script,static_cast<ChunkWriterClass*>(out));}
luascript::LuaTable* PoolSafe(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*){return static_cast<luascript::LuaTable*>(leaf::Return_False_TT());}
struct Player_Table : User_Method_Table {luascript::LuaTable*(*Valid)(luascript::PlayerWrapper*,luascript::LuaScriptClass*,luascript::LuaTable*);};
static_assert(sizeof(Player_Table)==20*8);
const auto& Table(){static const auto t=[] {Player_Table v{};static_cast<User_Method_Table&>(v)=User_Table();v.Valid=luascript::PlayerWrapper_Is_Valid;v.Delete=Delete_Player_Wrapper;v.Descriptor=Descriptor;v.Equal=Player_Wrapper_Equals;v.B=Save;v.C=leaf::PlayerWrapper_Load;v.PoolSafe=PoolSafe;return v;}();return t;}
struct Method {const char* Name;User_Call Callback;};
const Method methods[]={
 {"Is_Neutral",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Is_Neutral)},
 {"Get_ID",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_ID)},
 {"Get_Name",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Name)},
 {"Is_Valid",reinterpret_cast<User_Call>(&leaf::Forward_Lua_Slot_19_RZ)},
 {"Give_Money",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Give_Money)},
 {"Set_Tech_Level",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Set_Tech_Level)},
 {"Release_Credits_For_Tactical",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Release_Credits_For_Tactical)},
 {"Get_Credits",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Credits)},
 {"Get_GameSpy_Stats_Player_ID",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_GameSpy_Stats_Player_ID)},
 {"Get_Enemy",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Enemy)},
 {"Get_Faction_Name",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Faction_Name)},
 {"Get_Tech_Level",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Tech_Level)},
 {"Retreat",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Retreat)},
 {"Give_Random_Sliceable_Tech",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Give_Random_Sliceable_Tech)},
 {"Unlock_Tech",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Unlock_Tech)},
 {"Lock_Tech",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Lock_Tech)},
 {"Is_Human",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Is_Human)},
 {"Enable_As_Actor",reinterpret_cast<User_Call>(&leaf::Player_Enable_As_Actor_HX)},
 {"Is_Enemy",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Is_Enemy)},
 {"Is_Ally",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Is_Ally)},
 {"Select_Object",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Select_Object)},
 {"Disable_Bombing_Run",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Disable_Bombing_Run)},
 {"Enable_Advisor_Hints",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Enable_Advisor_Hints)},
 {"Get_Difficulty",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Difficulty)},
 {"Set_Black_Market_Tutorial",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Set_Black_Market_Tutorial)},
 {"Set_Sabotage_Tutorial",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Set_Sabotage_Tutorial)},
 {"Make_Ally",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Make_Ally)},
 {"Make_Enemy",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Make_Enemy)},
 {"Disable_Orbital_Bombardment",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Disable_Orbital_Bombardment)},
 {"Remove_Orbital_Bombardment",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Remove_Orbital_Bombardment)},
 {"Get_Clan_ID",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Clan_ID)},
 {"Get_Team",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Team)},
 {"Get_Space_Station",reinterpret_cast<User_Call>(&leaf::PlayerWrapper_Get_Space_Station)},
};static_assert(sizeof(methods)/sizeof(Method)==33);
void Install(void* p){*static_cast<const User_Method_Table**>(p)=&Table();}
}
engine::lua::Object_Wrapper_Cache& engine::lua::Player_Wrapper_Cache(){
 if(cache)return *cache;if(constructing)throw std::logic_error("Recursive object wrapper cache initialization");constructing=true;Object_Wrapper_Cache* pending=nullptr;
 try{pending=static_cast<Object_Wrapper_Cache*>(game_stl::Game_New(0x40));*pending={};pending->Head=static_cast<Object_Wrapper_Node*>(game_stl::Game_New(0x28));pending->Head->Next=pending->Head->Prev=pending->Head;pending->Mask=7;pending->BucketCount=8;pending->MaximumLoad=1;
  pending->Buckets=static_cast<Object_Wrapper_Bucket*>(game_stl::Allocate_Bytes(8*sizeof(Object_Wrapper_Bucket)));pending->End=pending->Capacity=pending->Buckets+8;for(unsigned i=0;i<8;++i)pending->Buckets[i]={pending->Head,pending->Head};
  if(std::atexit(Destroy_Player_Wrapper_Cache))throw std::runtime_error("Object wrapper cache exit registration failed");cache=pending;constructing=false;return *cache;
 }catch(...){Free(pending);constructing=false;throw;}
}
engine::lua::Object_Wrapper_Cache* engine::lua::Peek_Player_Wrapper_Cache() noexcept{return cache;}
void engine::lua::Destroy_Player_Wrapper_Cache() noexcept{auto* old=cache;cache=nullptr;Free(old);}
void Remove_Player_Wrapper_Token(void* p) noexcept{
 auto* w=static_cast<Wrapper*>(p);if(!w->Unknown30 || !cache)return;const auto first=reinterpret_cast<std::uint64_t>(w->Player),second=w->Unknown30;auto& b=cache->Buckets[Hash(first,second)&cache->Mask];auto* n=b.Last;if(n==cache->Head)return;
 for(;;){if(n->Object_Key<=first){if(n->Object_Key!=first)return;if(n->Script_Key<=second){if(n->Script_Key!=second)return;break;}}if(n==b.First)return;n=n->Prev;}if(n->Value!=w)return;Erase(n);w->Unknown30=0;
}
const void* engine::lua::Player_Wrapper_Type() noexcept{static const Type type{0,User_Type()};return &type;}
bool engine::lua::Player_Wrapper_Equals(void* a,void* b){return b && leaf::PlayerWrapper_Equals_MX(a,b)!=0;}
void* engine::lua::Construct_Player_Wrapper(void* p){leaf::Construct_Lua_User_WI(p,0,1);auto* w=static_cast<Wrapper*>(p);Install(w);w->Player=nullptr;w->Unknown30=0;
 try{for(const auto& m:methods)Bind_Adjusted_Script_Member(p,m.Name,m.Callback,0);}catch(...){Delete_Player_Wrapper(p,0);throw;}return p;
}
void* engine::lua::New_Player_Wrapper(std::uint32_t type){void* p=game_stl::Game_New(0x38);try{Construct_Player_Wrapper(p);static_cast<Wrapper*>(p)->Pool_Index=static_cast<std::int32_t>(type);return p;}catch(...){game_stl::Game_Delete(p,0x38);throw;}}
void* engine::lua::Delete_Player_Wrapper(void* p,std::uint32_t flags){auto* w=static_cast<Wrapper*>(p);Install(w);Remove_Player_Wrapper_Token(w);Destroy_User_Base(w);if(flags&1)game_stl::Game_Delete(w,0x38);return p;}
void* engine::lua::Wrap_Player(void* type,void* script){if(!type)return nullptr;
 Object_Wrapper_Node* node=nullptr;
 if(script){struct Key{void* Type;void* Script;void* Value;} key{type,script,nullptr};struct Result{Object_Wrapper_Node* Node;bool Inserted;} result;leaf::Insert_Pair_QJ(&Player_Wrapper_Cache(),&result,&key);if(!result.Inserted)return result.Node->Value;node=result.Node;}
 Wrapper* w=nullptr;try{w=static_cast<Wrapper*>(New_Player_Wrapper(0x803));w->Player=static_cast<PlayerClass*>(type);if(node){node->Value=w;w->Unknown30=reinterpret_cast<std::uintptr_t>(script);}return w;}
 catch(...){if(w)Delete_Player_Wrapper(w,1);if(node)Erase(node);throw;}
}
