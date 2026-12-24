#pragma once
#include <cstdint>

namespace leaf {
std::int32_t Register_Exit_Callback_SA(); // 0x140013a00
bool Return_False_SA(); // 0x1400563f0
void Throw_Deque_Too_Long_SA(); // 0x14007cc60
std::uintptr_t Save_Back_Buffer_SA(void* filename); // 0x14013e7f0
void No_Op_SA(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t); // 0x1401a8270
std::uintptr_t Set_Effect_Matrix_SA(void* self, const char* name, const void* matrix); // 0x1401b0260
void Add_Float_Value_SA(void* self, float delta); // 0x1401b1e30
void* Advance_Link_SA(void* self); // 0x1401b4950
std::uint32_t Get_Global_Word_SA(); // 0x1401d3300
void* Clear_Global_Byte_Table_SA(); // 0x14020e010
void* Enable_Owned_Record_SA(void* self); // 0x140240600
std::uint32_t Snapshot_And_Reset_Global_Count_SA(); // 0x140252a40
void* Lua_Thread_Get_Name_SA(void* self, void* script, void* arguments, std::uintptr_t pass_r9); // 0x140254a28
std::uintptr_t Set_Fill_Rectangle_Size_SA(void* self, float width, float height); // 0x140268350
void Activate_Selected_Object_SA(void* selection); // 0x1403468f0
void Set_Proxy_Enabled_SA(void* self, std::uint8_t enabled); // 0x140356ba0
float Get_Adjusted_Movement_Speed_SA(void* self, void* object); // 0x140371060
void Mark_Attachment_For_Update_SA(void* self); // 0x14039f280
void Set_Dword_Pair_SA(void* self, std::uint32_t first, std::uint32_t second); // 0x1403b01e0
void* Set_Behavior_Enabled_SA(void*, void* object, std::uint8_t enabled); // 0x140435680
void Update_Registry_From_Scale_SA(void* self); // 0x140499090
bool Compare_Float_Descending_SA(void*, const float* left, const float* right); // 0x1404ad980
std::uintptr_t Clear_Task_Force_Unit_List_SA(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f95d4
std::uintptr_t Collect_Task_Force_Free_Units_SA(void* self, void* script, void* arguments, std::uintptr_t pass_r9); // 0x1405f9664
float Get_Owned_Speed_Fraction_SA(void* self); // 0x140638790
bool Has_Valid_Index_SA(void* self); // 0x1406492e0
bool Is_Epoch_Current_SA(void* self); // 0x14064c530
void Reset_Record_Sentinel_SA(void* self); // 0x140695a30
void* Delete_Repair_Ability_From_Interface_SA(void* self, std::uint32_t flags); // 0x14070c3d8
std::uintptr_t Evaluate_Location_SA(void* self, void* context, double* output, std::uintptr_t pass_r9); // 0x14072c664
void Set_Callback_And_Reset_State_SA(void* self, const void* callback); // 0x140730560
} // namespace leaf
