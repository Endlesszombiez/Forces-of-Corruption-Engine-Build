#pragma once
#include <cstdint>
namespace leaf {
void Steam_Debug_Message_SH(std::int32_t severity, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14006c2c0
void Steam_Peer_Disconnect_SH(void* self, const std::uint64_t* address); // 0x14006c1f0
bool Find_Ordered_Kind_SH(void* self, const void* key); // 0x140208410
void* Grow_Zero_Dwords_SH(void* self, std::uint64_t count); // 0x140137f70
std::uintptr_t Grow_Uninitialized_Triples_SH(void* self, std::uint64_t count); // 0x140141300
void* Grow_Zero_References_SH(void* self, std::uint64_t count); // 0x14001e360
void* Insert_Reference_SH(void* self, void* position, const void* value); // 0x1400999e0
void* Insert_Indexed_Reference_SH(void* self, void* position, const void* value); // 0x140137cc0
void* Insert_Six_Words_SH(void* self, void* position, const void* value); // 0x140366da0
void* Insert_Named64_SH(void* self, void* position, const void* value); // 0x1401be920
void* Insert_Named40_Move_SH(void* self, void* position, void* value); // 0x140483850
void* Insert_Key_Vector40_SH(void* self, void* position, const void* value); // 0x140514b70
void* Insert_Record160_SH(void* self, void* position, const void* value); // 0x14025ced0
void Assign_References18_SH(void* self, void** first, void** last); // 0x140291420
void* Destroy_Scene_SH(void* self); // 0x1401996b0
void* Delete_Scene_SH(void* self, std::uint32_t flags); // 0x14019a420
bool Set_Timed_Object_Key_SH(void* self, const std::uint32_t* value, const void* key, const char* text, float duration); // 0x1403fe9e0
std::uint32_t Contains_Locked_String_Value_SH(void* self, void* value); // 0x14021aeb0
std::uintptr_t Apply_Crust_Material_SH(void* self, void* context); // 0x1401938f0
bool Is_Duplicate_Packet_SH(void* self, void* packet); // 0x1403365c0
std::uint32_t Disable_Player_Power_SH(void* self, void* object); // 0x1406eff70
void Update_Tracking_Bounds_SH(void* self, std::int32_t start, std::int32_t end, float expansion, bool(*callback)(void*,void*,void*)); // 0x1406b5cb0
void* Destroy_Terrain_SH(void* self); // 0x140131360
bool Advance_Movement_SH(void* self); // 0x14042b560
bool Is_Target_In_Range_SH(void* self, const float* position, void* target_pointer, void* attachment); // 0x1405683a0
void Service_Packets_SH(void* object); // 0x14023ccc0
bool Initialize_Steam_Socket_SH(void* object); // 0x14006b550
std::uint32_t Receive_Pregame_Info_SH(); // 0x1400c8690
}
