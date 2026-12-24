#pragma once
#include <cstdint>
#include <string>
namespace leaf {
// Original names unknown; addresses refer to the original FoC executable.
void Flash_Command_Component_By_Id(void*, std::int32_t, std::uint8_t, float, std::uint32_t, const char*); // 0x1402f5440
bool Hit_Test_Command_Position(void*, const float*, void**); // 0x1402f9c00
std::uint32_t Capture_Command_Position(void*, std::uint8_t); // 0x1402fdec0
bool Queue_Selection_Event_29(); // 0x14030e610
float Scaled_Command_Image_Height(void*, void*); // 0x1403107b0
void Fade_Out_Weather_Loop(void*, void*); // 0x140323800
void* Assign_Story_Text_Record(void*, const void*); // 0x140326190
void Story_Attack_Hardpoint(void*, const std::string*); // 0x140326780
void Story_Object_Interaction(void*, void*, void*); // 0x140327bd0
void Story_Lost_Land_Battle(void*, void*, void*); // 0x14032a340
void Story_Lost_Space_Battle(void*, void*, void*); // 0x14032a3b0
void Story_Won_Land_Battle(void*, void*, void*); // 0x14032f4d0
void Story_Won_Space_Battle(void*, void*, void*); // 0x14032f570
std::uint32_t Find_Lobby_Pointer_Index(void*, const void*); // 0x140331c00
bool Add_Lan_Player_Record(void*, const void*); // 0x140333250
void Set_Lan_Player_Callback(void*, void (*)(void*)); // 0x1403364f0
}
