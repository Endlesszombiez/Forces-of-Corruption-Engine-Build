#pragma once
#include <cstdint>
namespace leaf {
void Resize_Byte_Vector_PF(void* self, std::int32_t count, std::uint8_t setCount, std::uint8_t copyOld); // 0x140139880
void Clear_Submesh_Vector_PF(void* self); // 0x14014e020
std::uintptr_t Load_Texture_Stream_PF(void* self, void* stream, std::uint32_t kind, std::uint8_t managed); // 0x140186420
void Load_Texture_File_PF(void* self, const char* name, std::uint32_t kind, std::uint8_t managed); // 0x140186330
void* Initialize_Bomber_State_PF(void* self); // 0x140492340
void Clear_Lua_Thread_Record_PF(void* self, std::int32_t index); // 0x140245d40
float Sum_Threat_Cells_PF(void* self, void* cells, void* player); // 0x140653e90
void Set_Model_Animation_PF(void* self, void* animation, float blend); // 0x14012d020
bool GameObject_Has_Active_Locomotion_PF(void* self); // 0x14039ad40
std::uintptr_t Drain_Scene_Pending_PF(void* self); // 0x140199f60
void Clear_Packet_Pool_PF(void* self); // 0x1402092c0
std::uintptr_t Initialize_Build_Task_PF(void* self, void* a, void* b, void* c, std::uint32_t value, std::uint8_t flag); // 0x140649200
void Increment_Player_Behavior_Counters_PF(); // 0x14033fe40
void Adjust_Collision_Heap_PF(void** first, std::int64_t hole, std::uint64_t count, void** value); // 0x140503e00
std::uintptr_t Move_Lightning_References_PF(void* self, std::int32_t destination, std::int32_t source, std::uint32_t count); // 0x1406fd720
void Clear_Lightning_Manager_PF(void* self); // 0x1404828d0
void* Construct_Thread_PF(void* self, const char* name); // 0x14022e310
void Close_Steam_Peer_PF(void* self, std::uint64_t peer); // 0x14006bc00
void Detach_Setup_Models_PF(void* self); // 0x1403be2a0
std::uintptr_t Update_GUI_Threshold_Colors_PF(void* self); // 0x1403e79b0
}
