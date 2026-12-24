#pragma once
#include "game/statics/msvc_stl.hpp"
namespace luascript {class LuaVar;class LuaUserVar;struct LuaTable;}
namespace engine::lua {
struct Global_Value_Node {Global_Value_Node* Next;Global_Value_Node* Previous;game_stl::String Name;luascript::LuaVar* Value;};
struct Global_Value_Map {std::uint32_t Traits;float Load;Global_Value_Node* Head;std::uint64_t Size;game_stl::Vector<std::uint64_t> Buckets;std::uint64_t Mask,Count;};
static_assert(sizeof(Global_Value_Node)==0x38 && sizeof(Global_Value_Map)==0x40);
void Initialize_Global_Values();
void Destroy_Global_Values();
void Clear_Global_Values();
const Global_Value_Map* Peek_Global_Values() noexcept;
void Set_Global_Value(const game_stl::String&,luascript::LuaVar*);
luascript::LuaTable* Return_Global_Value(luascript::LuaUserVar*,const game_stl::String&);
std::uint32_t Save_Global_Values(void* writer);
std::uint32_t Load_Global_Values(void* reader);
}
