#pragma once
#include <cstdint>
namespace leaf {
void Fit_Text_To_Current_Width(void* text, float width, void* font, std::uint8_t extra, void* lines); // 0x14026ec10
void Flush_Queued_Render_Regions(); // 0x14026eef0
std::uint32_t RtsScene_Get_Fog_Enabled(void* self, std::int32_t index); // 0x140273160
float RtsScene_Get_Light_Intensity(void* self, std::int32_t light, std::int32_t index); // 0x1402733a0
void RtsScene_Set_Fog_Blend(void* self, float blend, std::int32_t index); // 0x140276d50
std::uint32_t RtsScene_Set_Exposure(void* self, float exposure, std::int32_t index); // 0x140276fc0
std::uint64_t RtsScene_Select_Environment(void* self, std::int32_t index); // 0x140276ff0
bool Is_Projected_Scene_Type(std::uint32_t type); // 0x140278fa0
bool Is_Special_Surface_Type(std::uint32_t type); // 0x14027b570
bool FrameTiming_Should_Update(void* self); // 0x14027d800
void Player_Increment_Type_Counter(void* self, std::uint32_t type); // 0x1402820a0
bool Player_Is_Ready(void* self); // 0x140282400
std::uint32_t Player_Contains_Member(void* self, void* member); // 0x140282510
bool Player_Remove_Relation(void* self, std::int32_t id, void* object); // 0x1402861f0
bool Player_Remove_Object_Slot(void* self, std::int32_t index); // 0x140286270
std::uint64_t GameMode_Initialize_Vote(void* self, const char* dialog); // 0x14028adb0
bool GameMode_Is_Attacker(void* self, std::int32_t player); // 0x14028adf0
void GameMode_Reserve_Object_Id(void* self, std::int32_t id); // 0x14028c4e0
void GameMode_Set_Difficulty(void* self, std::int32_t difficulty); // 0x14028d760
void* Initialize_Player_Selection(void* self); // 0x1402918d0
}
