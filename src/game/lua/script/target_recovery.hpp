#pragma once
#include "game/lua/cleanup.hpp"
#include "game/lua/lua50.hpp"
namespace engine::lua {
lua50::lua_State*& User_Invocation_State() noexcept;
void Run_Target_Protected(lua50::lua_State*,void(*)(lua50::lua_State*,void*),void*);
template<class F> decltype(auto) With_User_Invocation(lua50::lua_State* state,F&& operation){
 auto* previous=User_Invocation_State();User_Invocation_State()=state;
 return With_Cleanup(&previous,+[](void* p) noexcept{User_Invocation_State()=*static_cast<lua50::lua_State**>(p);},static_cast<F&&>(operation));
}
template<class F> void With_Target_Recovery(lua50::lua_State* state,F&& operation){
 using Function=std::remove_reference_t<F>;
 static_assert(std::is_trivially_destructible_v<Function>);
 Run_Target_Protected(state,+[](lua50::lua_State*,void* p){(*static_cast<Function*>(p))();},&operation);
}
}
