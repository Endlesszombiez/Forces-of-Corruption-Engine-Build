#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
enum class Startup_Target : unsigned {Reflection,Refraction,Depth,Cube,Cube_Depth};
void** Startup_Target_Storage(Startup_Target) noexcept;
std::uint32_t& Startup_Cube_Generation() noexcept;
std::uint32_t Render_Target_Generation(void*) noexcept;
std::uintptr_t Replace_Startup_Target(Startup_Target,void*);
void Release_Startup_Target(Startup_Target);
void Release_Startup_Targets();
int Register_Startup_Target_Cleanup();
void Prime_Target_Bindings();
}
