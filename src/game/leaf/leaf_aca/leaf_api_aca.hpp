#pragma once
#include <cstdint>
namespace leaf {
void Update_Campaign_Screen_ACA(void* self, std::uint32_t time); // 0x14030c3b0
bool Handle_Editbox_Character_ACA(void* self, std::uint64_t character); // 0x1401f4fa0
std::uint32_t Load_AI_Planning_Chunk_ACA(void* self, void* reader); // 0x1406bb2d0
void Handle_Options_Result_ACA(std::int32_t result); // 0x1400a3cb0
void Handle_Retry_Result_ACA(std::int32_t result); // 0x1400dcf50
} // namespace leaf
