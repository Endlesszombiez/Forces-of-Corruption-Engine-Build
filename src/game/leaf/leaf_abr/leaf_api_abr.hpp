#pragma once
#include <cstdint>

namespace leaf {
void Handle_Skirmish_Settings_Event_ABR(void* event); // 0x1400eb1c0
std::uint32_t Update_Avoid_Danger_ABR(void* self, void* object, std::int32_t frame); // 0x14058e8e0
std::uint32_t Load_Script_State_ABR(void* self, void* reader, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f7660
void Update_Recruitment_Notification_ABR(void* self); // 0x1402e5580
void Clear_Goal_Reference_Maps_ABR(void* self); // 0x140721820
void Remove_Rooted_Component_ABR(void* component); // 0x140346d50
void Issue_Global_Map_Move_ABR(const float* point, std::uint8_t queued, std::uint8_t sound); // 0x140037410
}
