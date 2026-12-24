#pragma once
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include <type_traits>
namespace engine::lua {
// Stack records are trivial: a Lua jump may abandon their C++ frames.
// Cleanup runs before the jump and must not allocate, throw, pool, or call Lua.
struct Cleanup_Record {Cleanup_Record* Previous;void* Context;void(*Callback)(void*) noexcept;};
static_assert(std::is_trivially_destructible_v<Cleanup_Record>);
void Register_Cleanup(Cleanup_Record*,void*,void(*)(void*) noexcept) noexcept;
void Cancel_Cleanup(Cleanup_Record*) noexcept;
void Run_Cleanup(Cleanup_Record*) noexcept;
template<class F> decltype(auto) With_Cleanup(void* context,void(*cleanup)(void*) noexcept,F&& operation){
 static_assert(std::is_trivially_destructible_v<std::remove_reference_t<F>>);
 using Result=decltype(operation());
 static_assert(std::is_void_v<Result> || std::is_trivially_destructible_v<Result>);
 Cleanup_Record record;Register_Cleanup(&record,context,cleanup);
 try {
  if constexpr(std::is_void_v<Result>){operation();Run_Cleanup(&record);}
  else {auto result=operation();Run_Cleanup(&record);return result;}
 }catch(...){Run_Cleanup(&record);throw;}
}
template<class T> void Release_Reference_Slot(void* context) noexcept {
 auto& slot=*static_cast<T**>(context);auto* value=slot;slot=nullptr;
 if(value)reinterpret_cast<RefCountClass*>(value)->Release();
}
template<class T,class F> decltype(auto) With_Reference(T*& value,F&& operation){
 return With_Cleanup(&value,Release_Reference_Slot<T>,static_cast<F&&>(operation));
}
inline void Tidy_String(void* context) noexcept{game_stl::Tidy(static_cast<game_stl::String*>(context));}
}
