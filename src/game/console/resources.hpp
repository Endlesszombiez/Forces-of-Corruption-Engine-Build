#pragma once
#include "storage.hpp"
#include "debug_callback.hpp"
#include <cstdarg>
namespace engine::console {
bool Initialize_Resources(void*,Debug_Callback);
void Shutdown_Resources(void*);
void Append_Formatted(void*,const char*,std::va_list);
void Append_Character(void*,std::int16_t);
void Advance_Row(void*);
bool Set_Cursor(void*,std::uint8_t);
void Replace_Line(void*,const void*,std::int32_t);
std::uint8_t Set_Visible(void*,std::uint8_t);
}
