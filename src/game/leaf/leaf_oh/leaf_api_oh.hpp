#pragma once
#include <cstdint>
namespace leaf {
void SteamPeerLobbyClass_Destroy_OH(void* self); // 0x14006cdf0
std::uint64_t Find_DirectX_Media_File_OH(char* output, std::int32_t capacity, const char* filename); // 0x1401a6dd0
std::uint32_t Get_Chinese_IME_Version_OH(std::uint32_t index); // 0x1401d2fe0
std::uintptr_t Insert_Sequenced_Packet_OH(void* self, void* packet); // 0x14023de60
std::uint32_t Has_Pending_Contained_Object_OH(void* self); // 0x1402affb0
void Resize_SFX_Reference_Array_OH(void* self, std::int32_t capacity, std::uint8_t activate, std::uint8_t preserve); // 0x14033f050
void Clear_Tooltip_Drawings_OH(void* self); // 0x1403b1660
bool Update_Movement_Task_Readiness_OH(void* self); // 0x140422e50
void Destroy_Planner_Members_OH(void* self); // 0x1404ae7a0
void* Erase_Range_Event_OH(void* self, void** result, void* position); // 0x140582b00
// Additional move 4 candidate only for the fixed-position space stop retry.
bool Compute_Aligned_Stop_OH(void* self, void* nodePointer, float* out, float* heading, float* time, float* speed);
bool Compute_Movement_Step_OH(void* self, std::uint32_t mode, void* nodePointer, float* out, float* heading, float* time, float* speed); // 0x140596d40
float CombatantBehaviorClass_Maximum_Ability_OH(void* self); // 0x140638960
}
