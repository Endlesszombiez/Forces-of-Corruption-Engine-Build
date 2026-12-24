#pragma once
#include <cstdint>
#include <span>
namespace foundation {
struct Processor_Power {std::uint32_t Number,Maximum_MHz,Current_MHz,Limit_MHz,Maximum_Idle,Current_Idle;};
static_assert(sizeof(Processor_Power)==24);
struct Processor_Information {std::uint32_t Count=1,Maximum_MHz=0;};
Processor_Information& Processor() noexcept;
std::uint32_t Processor_Maximum_MHz(std::span<const Processor_Power>,bool succeeded) noexcept;
// Queries the Windows system DLL by absolute path, including in the proxy DLL build.
bool Query_Processor_Power(std::span<Processor_Power>) noexcept;
void Initialize_Processor_Power();
}
