#pragma once
#include <cstdint>

namespace leaf {
void Clear_Link_SB(void* self); // 0x1400338e0
std::uintptr_t Steam_Callback_Run_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14006c630
void Clear_Global_Flag_SB(); // 0x140101eb0
std::uint32_t Get_Indexed_Table_Value_SB(void* self); // 0x140136820
std::uintptr_t Capture_Back_Buffer_SB(void** output, std::uint32_t* size); // 0x14013e800
std::uint32_t Enter_Sampling_Counter_SB(); // 0x14013ef40
void* alTerrainDecal_Delete_Adjusted_SB(void* self, std::uint32_t flags); // 0x140152c0c
std::uint32_t Get_Global_Word_SB(); // 0x140177240
std::uintptr_t Dispatch_Renderer_49_SB(std::uintptr_t argument, std::uintptr_t, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140177c10
std::uint8_t* Copy_Global_Indexed_Records_SB(std::uint32_t index, std::int32_t* count); // 0x14017fb10
std::uint32_t Get_Enabled_Global_Value_SB(); // 0x1401ab960
bool Is_First_Not_Above_Second_SB(void* self); // 0x1401b1e50
void Add_Accumulator_SB(void* self, float delta); // 0x1401b2260
std::int32_t Set_Thread_Priority_SB(void* self, std::int32_t priority); // 0x14022e470
std::uint32_t Copy_Global_Dword_SB(); // 0x140252a30
std::uintptr_t Dispatch_Kill_All_Or_Produce_Force_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x140254a34
std::uintptr_t TaskForce_Get_AI_Power_Vs_Unit_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f95e0
std::uintptr_t TaskForce_Block_Goal_Proposal_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1405f9670
std::uintptr_t TacticalPlayer_Visible_Dispatch_SB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x1407347bc
void Clear_Global_Lua_Name_Table_SB(); // 0x1402566d0
void Copy_Block16_To_Member_SB(void* self, const void* source); // 0x140278000
[[noreturn]] void Throw_Container_Error_SB(); // 0x1402c0700
void* Set_Record_Flag_SB(void* self, std::uint8_t flag); // 0x14034d460
bool Is_Global_At_Least_Limit_SB(void* self); // 0x140375250
void* Set_Secondary_Record_Link_SB(void*, void* owner, void* link); // 0x1404355e0
void Reset_Display_Settings_SB(void* self); // 0x140445ac0
void Set_Integer_Pair_SB(void* self, std::uint32_t first, std::uint32_t second); // 0x1404c2020
bool Has_Positive_Count_SB(void* self); // 0x1404c36f0
void* Get_Force_Plan_Player_SB(void* self); // 0x140649110
void Forward_Non22_Signal_SB(void* self, void* source, std::int32_t signal); // 0x1406907c0
void* Get_Vtable_Entry_SB(void* self, std::int32_t index); // 0x140691240
float Get_Record_Float_SB(void* self); // 0x1406cbbb0
bool LandLocation_Visible_SB(void* self, void* context, double* result); // 0x1406d5740
}
