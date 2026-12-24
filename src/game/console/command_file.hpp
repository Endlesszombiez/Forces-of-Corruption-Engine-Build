#pragma once
#include <cstdint>
#include <string>

namespace engine::console {
// Owned mutable filename and its recovered startup/cleanup lifecycle.
std::string& Command_Filename();
int Initialize_Command_Filename();
void Release_Command_Filename();
bool Execute_Line(std::uint8_t first) noexcept;
using Line_Handler = void (*)(void* context, const char* line);
// Text-mode fgets uses the original 511-byte limit (510 data bytes). Lines are
// dispatched in chunks, without trimming, and handler results are ignored.
// nullptr filename selects Command_Filename. Missing files return false.
bool Read_Command_File(const char* filename, void* context, Line_Handler handler);
// Production dispatch retains the console acquisition/command execution boundary.
bool Execute_Command_File(const char* filename);
}  // namespace engine::console
