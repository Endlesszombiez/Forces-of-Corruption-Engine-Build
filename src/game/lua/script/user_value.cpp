#include "game/lua/script/user_value.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
namespace {
using Call=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
struct Header {void* Table;std::uint32_t References,Padding;void* Members;};
struct Type {std::uint64_t Unused;const void* Parent;};
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void* Delete(void* p,std::uint32_t flags){return engine::lua::Destroy_User_Value(p,flags,0x28);}
void* Delete_Wrapper(void* p,std::uint32_t flags){return engine::lua::Destroy_User_Value(p,flags,0x40);}
void Destroy(void* p){if(p)(*static_cast<void*(***)(void*,std::uint32_t)>(p))[2](p,1);}
const void* Descriptor(void*){return engine::lua::User_Type();}
int Tag(void*){return 9;}
std::uintptr_t Null(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return 0;}
std::uintptr_t Hash(void* p){return reinterpret_cast<std::uintptr_t>(p)^0xdeadbeefULL;}
bool Less(void* a,void* b){return reinterpret_cast<std::uintptr_t>(a)<reinterpret_cast<std::uintptr_t>(b);}
bool Equal(void* a,void* b){return a==b;}
std::uint32_t Format(void* p,void* out){return leaf::Format_No_RTTI_UT(reinterpret_cast<std::uintptr_t>(p),out);}
bool True(void*){return true;}
std::uint32_t Serialize_True(void*,void*,void*){return 1;}
void Empty(void*){} // Recovered slot16 is an empty void body.
std::uint8_t False(void*){return 0;}
std::uint8_t Bound(void* p){return static_cast<std::uint8_t*>(p)[0x38];}
using Vtable=engine::lua::User_Method_Table;
Vtable base{Add,Release,Delete,Destroy,Descriptor,Tag,Null,Hash,Less,Equal,Null,Format,Null,True,Serialize_True,Serialize_True,Empty,False,leaf::LuaUserVar_Is_Pool_Safe};
Vtable wrapper{Add,Release,Delete_Wrapper,Destroy,Descriptor,Tag,Null,Hash,Less,Equal,leaf::Invoke_Owned_Callback_SC,Format,Null,True,Serialize_True,Serialize_True,Empty,Bound,leaf::LuaUserVar_Is_Pool_Safe};
}
const void* engine::lua::User_Type() noexcept{static const Type type{0,Root_Type()};return &type;}
void engine::lua::Install_User_Table(void* p,bool member) noexcept{static_cast<Header*>(p)->Table=member?&wrapper:&base;}
void* engine::lua::Destroy_User_Base(void* p){
 auto* h=static_cast<Header*>(p);auto* members=h->Members;Install_User_Table(p);
 if(members){Tidy_Member_Map(members);game_stl::Game_Delete(members,0x40);}
 RefCountClass base_object;h->Table=*reinterpret_cast<void**>(&base_object);return h->Table;
}
void* engine::lua::Destroy_User_Value(void* p,std::uint32_t flags,std::uint64_t size){Destroy_User_Base(p);if(flags&1)game_stl::Game_Delete(p,size);return p;}

const engine::lua::User_Method_Table& engine::lua::User_Table(bool member) noexcept{return member?wrapper:base;}
