#pragma once
#include <cstdint>
namespace luascript {class LuaUserVar;class LuaScriptClass;struct LuaTable;}
namespace engine::lua {
using User_Call=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
struct User_Method_Table {
 std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t);void(*Destroy)(void*);
 const void*(*Descriptor)(void*);int(*Tag)(void*);User_Call Lookup;std::uintptr_t(*Hash)(void*);bool(*Less)(void*,void*);bool(*Equal)(void*,void*);
 User_Call Invoke;std::uint32_t(*Format)(void*,void*);User_Call Other;bool(*A)(void*);std::uint32_t(*B)(void*,void*,void*);std::uint32_t(*C)(void*,void*,void*);void(*Empty)(void*);std::uint8_t(*Bound)(void*);
 luascript::LuaTable*(*PoolSafe)(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*);
};
static_assert(sizeof(User_Method_Table)==19*8);
const User_Method_Table& User_Table(bool wrapper=false) noexcept;
const void* User_Type() noexcept;
void Install_User_Table(void*,bool wrapper=false) noexcept;
void* Destroy_User_Value(void*,std::uint32_t flags,std::uint64_t size);
void* Destroy_User_Base(void*);
}
