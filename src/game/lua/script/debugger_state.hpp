#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::lua {
struct Debug_Record {std::int32_t Owner,Thread;game_stl::String First;std::int32_t Kind;std::uint32_t Padding;game_stl::String Second;};
static_assert(sizeof(Debug_Record)==0x50 && offsetof(Debug_Record,First)==8 && offsetof(Debug_Record,Second)==0x30);
struct Debug_State {
 std::uint8_t Paused=0,Lifecycle=0;std::int32_t Mode=0,Frame=0,Thread=-1;void* Selected=nullptr;
 game_stl::Vector<Debug_Record> Records{};game_stl::Vector<void*> Frames{};
};
Debug_State& Debugger_State();
void Destroy_Debug_Records() noexcept;
void Destroy_Debug_Frames() noexcept;
void Destroy_Debugger_State() noexcept;
void Set_Debug_Mode_If_Paused(std::int32_t) noexcept;
void Reset_Script_Subsystems();
// Tokens identify recovered field aliases only; no original image is consulted.
template<class T,std::uintptr_t Token>T* Debugger_Field(){
 auto& s=Debugger_State();
 if constexpr(Token>=0x140b09e90 && Token<=0x140b09ea0)return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&s.Records)+(Token-0x140b09e90));
 else if constexpr(Token>=0x140b09ea8 && Token<=0x140b09eb8)return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&s.Frames)+(Token-0x140b09ea8));
 else if constexpr(Token==0x140b09e71)return reinterpret_cast<T*>(&s.Paused);
 else if constexpr(Token==0x140b09e74)return reinterpret_cast<T*>(&s.Mode);
 else if constexpr(Token==0x140b09e78)return reinterpret_cast<T*>(&s.Selected);
 else if constexpr(Token==0x140b09e80)return reinterpret_cast<T*>(&s.Frame);
 else if constexpr(Token==0x140a15834)return reinterpret_cast<T*>(&s.Thread);
 else if constexpr(Token==0x140b09d30)return reinterpret_cast<T*>(&s.Lifecycle);
 else static_assert(Token==0,"Unknown debugger field");
}
}
