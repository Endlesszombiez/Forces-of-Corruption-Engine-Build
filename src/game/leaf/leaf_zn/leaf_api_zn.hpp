#pragma once
#include <cstdint>
namespace leaf {
void Clear_Objective_Selection_ZN(void* self); // 0x14032aa50
void Remove_Terrain_Object_Thunk_ZN(void* self, void* object); // 0x1406292f0
void* Create_Task_Force_Diagnostics_ZN(void* self); // 0x1405fb820
void* Copy_String_Pair_Records_ZN(const void* first, const void* last, void* output); // 0x140366a90
std::uintptr_t Validate_Summon_Ability_ZN(void* self); // 0x14071d1e0
std::int32_t Set_Display_Mode_ZN(std::int32_t width, std::int32_t height, std::int32_t mode); // 0x140178720
void Handle_Reinforcement_Dialog_ZN(void* event); // 0x1400dc0e0
void Sample_And_Apply_Camera_ZN(void* self, void* camera); // 0x1402cdeb0
std::int32_t Resize_Display_ZN(std::int32_t width, std::int32_t height); // 0x140177620
std::uint32_t Load_Execution_State_ZN(void* self, void* input); // 0x1405262d0
bool Track_Selectable_Object_ZN(void* self, void* object); // 0x140690a10
std::uintptr_t Set_Reward_Parameter_ZN(void* self, void* script, void* parameters); // 0x14073eca0
void Refresh_Tactical_Viewport_ZN(void* self, std::uint8_t force); // 0x140304770
bool Predict_Flight_Height_ZN(void* self, std::int32_t step, float* position, float* angles, float distance, std::uint8_t follow_path); // 0x14063b920
void Handle_Build_Task_Signal_ZN(void* self, void* sender, std::uint32_t signal, void* data); // 0x140649be0
bool Handle_Camera_Key_ZN(void* self, std::int32_t key); // 0x1402cbd00
void Update_Production_Queue_ZN(void* self, void* object); // 0x14053cd60
std::uint32_t Populate_Battle_Summary_ZN(std::int32_t battle_kind, std::int32_t player_id, void* planet); // 0x140088fe0
}
