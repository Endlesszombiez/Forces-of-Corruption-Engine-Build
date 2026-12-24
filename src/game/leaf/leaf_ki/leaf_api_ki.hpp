#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_Font_Registry_KI();  // 0x140015950
std::int32_t Initialize_Scheduled_Event_Queue_KI();  // 0x140017260
std::int32_t Initialize_String_Map_A_KI();  // 0x140018c90
std::int32_t Initialize_String_Map_B_KI();  // 0x140018dd0
std::int32_t Initialize_String_Map_Pair_A_KI();  // 0x140018ea0
std::int32_t Initialize_String_Map_Pair_B_KI();  // 0x140018fd0
std::int32_t Initialize_String_Map_Pair_C_KI();  // 0x1400191b0
std::int32_t Initialize_String_Map_C_KI();  // 0x140019640
void* Random_Nonmatching_Pointer_KI(void* self, void* excluded, std::uint8_t mode);  // 0x140038680
void* Clear_Global_Identity_Map_KI();  // 0x140069890
void* String_Tree_Lower_Bound_KI(void* self, void* out, const void* key);  // 0x14006ae20
void Select_Last_Flagged_Record_KI(void* self, std::int32_t index);  // 0x140076f90
void* Construct_Timed_Record_KI(void* self, std::int32_t first, std::int32_t second);  // 0x14007dca0
void Reset_Timed_Record_KI(void* self);  // 0x14007dd80
std::int32_t Read_Game_Speed_Slider_KI();  // 0x1400a23a0
std::int32_t Read_Strategic_Speed_Slider_KI();  // 0x1400a2480
float Read_Scroll_Speed_Slider_KI();  // 0x1400a2570
void Select_Record_From_Text_KI(void* self, void* text, std::uintptr_t unused, std::uintptr_t fourth);  // 0x1400ba320
std::uint32_t Sort_Three_Name_Pointers_KI(void** first, void** middle, void** last);  // 0x1400da8f0

// Entry points appended to the owning groups, without additional registrations.
float Quantized_Interp_Step_KI(float t, float start, float end, std::int32_t steps);
std::int32_t Ticks_Since_Start_KI();
std::int32_t Find_Active_Record_Index_KI(void* self, std::int32_t a, std::int32_t b);
std::uint32_t Name_298_Less_KI(void* context, const void* first, const void* second);
std::int32_t Scan_Wide_Common_Options_KI(const wchar_t* buffer, const wchar_t* format, void* argument, std::uintptr_t fourth);
void* Erase_Identity_Range_Node38_KI(void* map, void* first, void* last);
}
