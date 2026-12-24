#pragma once
#include <cstdint>
namespace leaf {
void Activate_When_Tactical_MM(void* self); // 0x140039380
void* SteamClass_Deleting_Destructor_MM(void* self, std::uint32_t flags); // 0x14006af50
std::uintptr_t Attach_Occlusion_Pass_MM(void* self, void* object); // 0x14012dbf0
std::uintptr_t Attach_Terrain_Track_MM(void* self, void* object); // 0x140137300
std::uint32_t Check_All_D3d_Resources_MM(); // 0x1401abac0
std::int32_t Unload_Render_Library_MM(); // 0x1401d2a00
std::uintptr_t DrawTextClass_Offset_Position_MM(void* self, float x, float y); // 0x14025ba60
bool DrawTextClass_Queue_MM(void* self); // 0x14025bb00
std::uintptr_t DrawTextClass_Set_Extent_MM(void* self, float width, float height); // 0x14025bc70
bool TacticalSuperWeaponBehaviorClass_Tick_Countdown_MM(void* self); // 0x14042b450
bool ScheduledEventQueueClass_Append_MM(void* self, void* object); // 0x1404b3a80
std::uint32_t BehaviorClass_Get_Override_MM(void* self); // 0x1404c36b0
void DatabaseObjectManagerClass_Clear_MM(void* self); // 0x1404e88d0
bool Capture_Active_Mode_Object_MM(void* self); // 0x1404eb4e0
float Get_Space_Override_Float_MM(void* self); // 0x14059c170
std::uint32_t ServicedAISystemClass_Schedule_MM(void* self); // 0x14064c4d0
bool ForceLightningAbilityClass_Check_Target_MM(void*, void* object); // 0x1406fd6b0
std::uintptr_t PlanetIncomeGamblingAbilityClass_Notify_MM(void* self, void* object); // 0x140708840
}
