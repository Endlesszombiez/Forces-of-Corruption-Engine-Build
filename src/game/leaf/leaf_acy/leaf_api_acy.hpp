#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t Broadcast_Packet_Callback_ACY(void* packet, void* context); // 0x14033a490
void Reload_Changed_AI_Files_ACY(void* self); // 0x140475260
void Reload_AI_Phase_Callback_ACY(std::int32_t phase); // 0x140065cc0
void Delete_Save_Confirmation_ACY(std::int32_t phase); // 0x1400de3e0
void Initialize_Explore_Status_ACY(void* self, void* force, void* target); // 0x1406b02d0
void Reset_Command_State_ACY(); // 0x140038150
void Delete_Recording_Confirmation_ACY(std::int32_t phase); // 0x1400bd150
void Submit_Selection_Event_ACY(); // 0x140037670
void Initialize_Space_Position_ACY(void* self, void* force, const float* position, float distance, std::uint32_t category, std::uint32_t avoidance); // 0x140738ee0
void Initialize_Space_Ambush_ACY(void* self, void* force, void* object, std::int32_t direction, float distance, float angle); // 0x14073a5a0
void Initialize_Space_Target_ACY(void* self, void* force, void* target, std::uint8_t attack, std::uint8_t repeat, std::uint32_t hardpoint, float distance, std::uint32_t category, std::uint32_t avoidance); // 0x1407390e0
void Initialize_Land_Position_ACY(void* self, void* force, const float* position, float distance, std::uint8_t pathfind, std::uint32_t category); // 0x14073c360
void Initialize_Land_Target_ACY(void* self, void* force, void* target, float distance, std::uint8_t pathfind, std::uint8_t attack, std::uint32_t category); // 0x14073c4f0
void Build_Hero_Model_ACY(void* self); // 0x1405dafa0
void* Space_Task_Force_Move_To_ACY(void* self, void* script, void* params); // 0x1406e7940
void* Land_Task_Force_Move_To_ACY(void* self, void* script, void* params); // 0x1406ec410
void* Land_Task_Force_Prepare_Ambush_ACY(void* self, void* script, void* params); // 0x1406ec8b0

void Handle_Campaign_Staging_Event_ACY(void* event); // 0x1400950f0
bool Handle_IME_Editbox_Message_ACY(void* self, void* window, std::uint32_t message, std::uint64_t wparam, std::uint64_t lparam); // 0x1401f5590

} // namespace leaf
