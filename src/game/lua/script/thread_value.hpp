#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::lua {
const void* Thread_Value_Type() noexcept;
void* New_Thread_Value(std::uint32_t id);
void* Delete_Thread_Value(void*,std::uint32_t flags);
std::uint32_t Reset_Thread_Value(void*);
void Tidy_Thread_Map_Vector(void*);
void* Construct_Thread_Maps(void* first,std::uint64_t count);
}
