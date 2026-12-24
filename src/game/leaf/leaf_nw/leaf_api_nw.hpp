#pragma once
#include <Windows.h>
#include <cstdint>
namespace leaf {
void Filter_Selection_NW(void* self, const void* source, std::uint8_t notify); // 0x140038720
void Resize_Records64_NW(void* self, std::int32_t capacity, std::uint8_t set_count, std::uint8_t copy); // 0x14004acd0
BOOL CALLBACK Monitor_Aspect_Callback_NW(HMONITOR monitor,HDC dc,LPRECT rectangle,LPARAM data); // 0x140065ad0
std::uintptr_t GUIGadgetTrackbarSliderClass_Set_Visible_NW(void* self, std::uint8_t visible); // 0x1401d7af0
void* Construct_Shift_Table_Owner_NW(void* self); // 0x14027bb50
void Resize_Records72_NW(void* self, std::int32_t capacity, std::uint8_t set_count, std::uint8_t copy); // 0x140529740
std::uintptr_t BlackMarketAbilityClass_Validate_NW(void* self); // 0x14061b0e0
void Update_Loading_Drawables_NW(); // 0x14044e020
void* Construct_Utf8_Converter_NW(void* self); // 0x14056d1f0
std::uintptr_t GUIGadgetListboxClass_Set_Scale_NW(void* self, float scale); // 0x1401d14b0
}
