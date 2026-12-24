#pragma once
#include <cstdint>
namespace leaf {
void Handle_Internet_Menu_Lazy_ABM(void* event); // 0x1400270d0
void Save_And_Show_Confirmation_ABM(std::int32_t slot, void* title); // 0x140057600
void Capture_And_Auto_Save_ABM(); // 0x140057850
void Handle_Load_Game_ABM(void* self); // 0x140092940
void Receive_Steam_Chat_ABM(void* self, void* message); // 0x140072570
bool Start_Selected_Staging_Map_ABM(); // 0x1400e4e60
void Handle_Staging_Map_Event_ABM(void* event); // 0x1400e4aa0
bool Hack_Planet_And_Notify_ABM(void* self, void* actor, void* planet); // 0x14061b520
bool Reload_Changed_Type_ABM(void* self, const void* name, void* cursor); // 0x140409190
bool Select_Next_Planet_ABM(void* self); // 0x1403d6730
bool Select_Previous_Planet_ABM(void* self); // 0x1403dd020
std::uint32_t Start_Staging_Faction_ABM(std::int32_t faction_index); // 0x1400957a0
void Execute_Special_Ability_Event_ABM(void* self); // 0x1404b4d70
std::uint32_t Update_Planetary_Behavior_ABM(void* self, void* object, std::int32_t frame); // 0x1403fe1b0
void Update_Camera_And_Pending_Start_ABM(void* self, float time); // 0x14044a3f0
void Save_From_Name_Dialog_ABM(std::uint8_t confirmed); // 0x1400dfcd0
}
