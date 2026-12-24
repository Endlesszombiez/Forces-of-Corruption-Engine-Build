#pragma once
#include <cstdint>
#include <string>
#include <string_view>
namespace audio {
// Original relative speech directory and selected language, owned by the engine.
const char* Speech_Directory() noexcept;
std::string Speech_Path(std::string_view sample,int language);
void Pause_Current_Music(void* self);
void Resume_Current_Music(void* self);
void Pause_Listed_Stream(void* self,std::uint32_t id);
}
