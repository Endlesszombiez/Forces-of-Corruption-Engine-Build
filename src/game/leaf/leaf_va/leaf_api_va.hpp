#pragma once
#include <cstdint>
namespace leaf {
void Parse_Dialog_Control_VA(void* context, void* owner, void* iterator); // 0x1401dcf90
void Update_Network_Diagnostics_VA(); // 0x1400d10e0
bool Find_Normalized_Named_Value_VA(void* self, const void* name, void** output); // 0x14046e910
void* Delete_Unit_Movement_Status_VA(void* self, std::uint32_t flags); // 0x1406ad8a0
void Print_AI_Diagnostics_Title_VA(); // 0x1404763a0
void Print_Diagnostic_Object_VA(void* self); // 0x140524f90
bool Load_Formation_List_VA(void* self, void* input); // 0x140426690
void Print_Linked_Diagnostic_VA(void* self, const void* text, void* source); // 0x1404758f0
std::uint32_t Load_Named_Reference_Status_VA(void* self, void* context, void* input); // 0x14069a010
void Update_Skirmish_Timer_Value_VA(); // 0x1400ecfa0
void Update_Pending_Battle_Text_VA(void* unused, void* object, std::uint8_t land, std::uint32_t start_time); // 0x140364f30
void Apply_Scene_Environment_VA(void* self, float unused); // 0x1404d8fa0
void Set_Right_Aligned_Control_Text_VA(void* self, const void* text); // 0x1401eb600
void Print_AI_Player_Diagnostics_VA(void* self); // 0x1404afbd0
void Reset_Skirmish_Options_VA(); // 0x1400eda80
bool Start_Earthquake_Attack_VA(void* self, void* target); // 0x140714890
std::uintptr_t Set_Button_Drawable_Text_VA(void* self, const void* text); // 0x1401f0270
void Update_Load_Game_Title_VA(std::int32_t index); // 0x1400b9e60
void Populate_Local_Text_List_VA(); // 0x1401223b0
void Populate_English_Text_List_VA(); // 0x1400e7720
bool Reject_Collision_Peer_VA(void* unused, void* candidate, std::uint8_t alternate); // 0x14067d580
bool Announce_Countdown_VA(void* unused, void* timer); // 0x140401e50
bool Update_Path_Speed_VA(void* self); // 0x14061ccd0
void Update_Player_Ready_Dialog_VA(); // 0x140087020
void* Render_Object_Preview_VA(void* self, void* object, const float* rgb, float intensity); // 0x1403d1b50
bool Set_Transport_Ship_Formation_VA(void* self, std::int32_t index, std::int32_t count, const float* bounds, void* anchor); // 0x1404fea10
float Set_Screen_Formation_VA(void* self, std::int32_t index, std::int32_t count, float radius, void* anchor); // 0x1404fdfb0
void Drag_Unit_Callback_VA(void* self, void* event, void* control); // 0x1403d6c50
void Initialize_Player_Setup_Dialog_VA(std::int32_t dialog, std::uint8_t flag, std::int32_t mode); // 0x1400fa1c0
}
