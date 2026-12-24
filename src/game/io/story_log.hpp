#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdarg>
#include <cstdint>
namespace engine::story_log {
// Native LogWindowItem/StoryLogWindow storage; base name and references belong
// to DebugTreeItem. +0x0c,+0x40 and enabled padding are not constructor writes.
struct Window {
 const void* Table;
 std::uint32_t References,Padding0c;
 void* Parent;
 game_stl::Vector<void*> Children;
 std::uint64_t Auxiliary;
 game_stl::String Name;
 std::uint8_t Enabled,Padding59[3];
 std::int32_t Capacity,Write,Oldest;
 game_stl::Vector<game_stl::String> Lines;
 game_stl::String Text;
};
static_assert(sizeof(Window)==0xa0 && offsetof(Window,Lines)==0x68 && offsetof(Window,Text)==0x80);
void* Construct_Window(void*);
void Destroy_Window(void*);
void* Delete_Window(void*,std::uint32_t);
void* Delete_Story_Window(void*,std::uint32_t);
int Initialize();
void Shutdown();
Window* Published() noexcept;
std::uintptr_t Append(const char*,std::int32_t);
std::uintptr_t Finish_Print(std::uintptr_t);
char* Scratch() noexcept;
void* Type_Descriptor() noexcept;
// Native one-time deletion remains independent of window lifetime.
bool& Delete_Pending() noexcept;
}

namespace engine::event_log {
using Window=engine::story_log::Window;
int Initialize();
void Shutdown();
Window* Published() noexcept;
char* Scratch() noexcept;
void Append(const char*,std::int32_t);
void* Delete_Window(void*,std::uint32_t);
void* Type_Descriptor() noexcept;
}
