#pragma once
#include "game/statics/msvc_stl.hpp"
#include <type_traits>
namespace luascript {class LuaVar;}
namespace engine::lua {
struct Script_Pool_Link {Script_Pool_Link* Next;Script_Pool_Link* Previous;luascript::LuaVar* Script;};
struct Script_Pool_List {Script_Pool_Link* Head;std::uint64_t Size;};
struct Script_Pool_Group {Script_Pool_Group* Next;Script_Pool_Group* Previous;game_stl::String Key;Script_Pool_List Scripts;};
struct Script_Pool_Bucket {Script_Pool_Group* First;Script_Pool_Group* Last;};
struct Script_Pool_Map {
 std::uint32_t Policy;float MaximumLoad;Script_Pool_Group* Head;std::uint64_t Size;
 game_stl::Vector<Script_Pool_Bucket> Buckets;std::uint64_t Mask,BucketCount;
};
static_assert(sizeof(Script_Pool_Map)==0x40 && sizeof(Script_Pool_Group)==0x40 && sizeof(Script_Pool_Link)==0x18);
static_assert(offsetof(Script_Pool_Group,Scripts)==0x30 && offsetof(Script_Pool_Map,Head)==8 && offsetof(Script_Pool_Map,Buckets)==0x18);
Script_Pool_Map& Named_Script_Pool();
const Script_Pool_Map* Peek_Named_Script_Pool() noexcept;
void Initialize_Named_Script_Pool();
void Destroy_Named_Script_Pool() noexcept;
void Clear_Script_Pool_Table(void*);
void* Insert_Script_Pool_Group_Move(void*,void*,void*);
std::uint64_t Script_Pool_Name_Hash(const game_stl::String&);
void Clear_Script_Pool_List(Script_Pool_List&);
void Append_Script_Pool_Member(Script_Pool_Group*,luascript::LuaVar*);
void Erase_Script_Pool_Group(Script_Pool_Map&,Script_Pool_Group*);
// Caller must retain the script through VM close and pool unlink.
void Abandon_Named_Script(luascript::LuaVar*) noexcept;
void** Acquire_Named_Script(void**,const game_stl::String&,std::uint8_t);
template<class T,std::size_t Offset=0> T* Named_Script_Pool_Field(){
 if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=sizeof(Script_Pool_Map));
 return reinterpret_cast<T*>(reinterpret_cast<char*>(&Named_Script_Pool())+Offset);
}
}
