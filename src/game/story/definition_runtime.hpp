#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstdint>
namespace engine::story {
using Definition_Strings=game_stl::Vector<game_stl::String>;
using String_Group=DynamicVectorClass<game_stl::String>;
using String_Groups=DynamicVectorClass<String_Group>;
// Shared process-owned depth, as the native recursive definition parser.
std::int32_t& Definition_Parse_Depth() noexcept;
void Resize_String_Groups(void*,std::uint32_t,std::uint8_t activate,std::uint8_t preserve);
void Append_String_Group(String_Groups&,const game_stl::String*,std::int32_t);
void Append_Event_Prerequisites(void* event,void* groups);
}
