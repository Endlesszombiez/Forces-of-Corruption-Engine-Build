#pragma once
#include <cstdint>
#include <cstdio>
#include <d3d9.h>
namespace engine::graphics {
struct Render_Diagnostics_State {
 std::uint8_t Pending=0,Active=0;
 std::uint32_t Completed=0,Level=1;
 char Frame_Log_Name[64]{};
};
Render_Diagnostics_State& Render_Diagnostics() noexcept;
int Request_Render_Diagnostics(std::uint32_t level) noexcept;
void Advance_Render_Diagnostics() noexcept;
std::uint8_t Render_Diagnostics_Active() noexcept;
std::uint8_t Render_Diagnostics_Pending() noexcept;
std::uint32_t Render_Diagnostics_Level() noexcept;
const char* Render_State_Name(std::uint32_t state) noexcept;
// Read the actual device, without changing cached render state. Unlike the
// empty retail logger, diagnostics produce observable output to the given stream.
HRESULT Dump_Render_States(std::FILE* output=stderr) noexcept;
}
