#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation
{
using StringRecord = game_stl::String;
using StringRecordVector = game_stl::Vector<StringRecord>;
// Appends a deep copy; aliases into the same vector are supported.
void Append_String_Record(StringRecordVector&,const char*,std::size_t);
void Destroy_String_Records(void *vector) noexcept;
} // namespace foundation
