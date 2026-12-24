#pragma once
#include <cstdint>
namespace leaf {
void Resume_Streams_After_Pause_BW(void* self); // 0x14022c840
void Invert_Uniform_Scale_Transform_BW(const void* source, void* result); // 0x14022d410
void* Pop_Sequenced_Packet_BW(void* self); // 0x14023cb40
void Insert_Child_After_BW(void* self, void* child, void* after); // 0x14025c100
bool Project_World_Point_BW(void* self, const void* point, float* x, float* y, bool* front); // 0x140261e40
void Set_Light_Direction_Angles_BW(void* self, std::int32_t light, float yaw, float pitch, std::int32_t state); // 0x140276d80
void Rotate_Transform_X_BW(void* self, float angle); // 0x1402cf8d0
void Clear_UI_Entries_BW(void* self); // 0x1402e7620
std::uint64_t Production_Option_Count_BW(void* self, void* key); // 0x140372c10
std::uint32_t Find_Tier_Value_BW(void* self, std::uint32_t tier, void* key); // 0x140373d30
void* Production_Option_At_BW(void* self, void* key, std::int32_t index); // 0x140374420
std::uint32_t Remaining_Capacity_BW(void* self); // 0x1403954b0
float Get_Clamped_Progress_BW(void* self); // 0x140396470
}
