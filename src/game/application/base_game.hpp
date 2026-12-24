#pragma once
#include <cstdint>
namespace engine::application {
enum class Base_Game_Result { Found, Missing, Revision_Too_Old };
// key is a borrowed HKEY. A null key retains revision; successful file probes
// publish the engine-owned content root. Failures preserve the previous root.
Base_Game_Result Discover_Base_Game(const char* supplied_path, void* key, std::uint32_t& revision);
using Base_Game_Notice=void(*)(const char* text,const char* caption,unsigned flags);
// Null notice uses the native Windows dialog. Tests can observe presentation
// while retaining the real registry, file probes and root publication.
std::uint32_t Locate_Base_Game(const char* supplied_path,Base_Game_Notice notice=nullptr);
const char* Base_Game_Error(Base_Game_Result result) noexcept;
}
