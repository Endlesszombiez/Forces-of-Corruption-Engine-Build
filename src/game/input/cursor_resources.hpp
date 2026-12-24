#pragma once
#include "cursor_manager.hpp"
namespace engine::input {
struct Cursor_Input {std::uint32_t Main_Thread;std::int32_t X,Y;};
// One shared animation gate survives selection, stop and manager replacement.
struct Cursor_Animation_Clock {std::uint32_t Last=0;bool Initialized=false;};
Cursor_Animation_Clock& Cursor_Frame_Clock() noexcept;
// Polls actual Win32 mouse input; input carries the shared client coordinates.
// now is engine milliseconds modulo2^32. The caller owns render-thread serialization.
void Update_Cursor_Frame(void*,Cursor_Input&,Cursor_Animation_Clock&,std::uint32_t now);
void Draw_Cursor_Frame(void*);
// Real resource loading uses the native archive/file/cache/texture services and
// the native player profile. Configuration/mutation serialize on the engine thread.
void Initialize_Cursor_Resources(void*);
std::uintptr_t Select_Cursor_Resources(void*,std::int32_t,std::uint8_t,const Cursor_Input*);
}
