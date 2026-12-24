#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/render/texture_references.hpp"
#include <cstddef>
namespace engine::input {
struct Cursor_Record {
 std::uint32_t Crc,Padding;game_stl::String Texture;std::int32_t Hotspot_X,Hotspot_Y;
 graphics::Texture_References Frames;std::int32_t Index,Delay;
};
struct Cursor_Manager {
 std::uint8_t Initialized,Padding01[7];void* Texture;Cursor_Record Records[53];
 std::int32_t Frame,Delay,Selection,Padding10ac;void* Drawable;
 std::uint8_t Existing,Device,Hardware,Active,Visible,Pending_Visibility,Pending_Selection,Padding10bf;
 std::int32_t Requested_Selection;
};
static_assert(sizeof(Cursor_Record)==0x50 && offsetof(Cursor_Record,Frames)==0x30);
static_assert(sizeof(Cursor_Manager)==0x10c8 && offsetof(Cursor_Manager,Records)==0x10 && offsetof(Cursor_Manager,Active)==0x10bb);
const char* Cursor_Mode_Name(std::uint32_t) noexcept;
std::uint32_t Find_Cursor_Mode(const void*,const char*) noexcept;
void* Construct_Cursor_Manager(void*);
void Destroy_Cursor_Manager(void*);
// Creation/loaded resource mutation/cleanup are serialized on the engine thread.
void* Peek_Cursor_Manager() noexcept;
void* Get_Cursor_Manager();
void Shutdown_Cursor_Manager();
std::uint32_t* Force_Software_Cursor_Field() noexcept;
// Clears all owned resources, including partial startup, without allocating.
// Retains empty vector capacity for restart; destruction frees that storage.
std::uintptr_t Stop_Cursor_Resources(void*);
std::uintptr_t Show_Cursor_Visibility(bool);
std::uintptr_t Request_Cursor_Visibility(void*,std::uint8_t,std::uint32_t main_thread);
using Cursor_Selection=std::uintptr_t(*)(void*,std::int32_t,std::uint8_t);
std::uintptr_t Refresh_Cursor(void*,std::uint32_t main_thread,Cursor_Selection);
}
