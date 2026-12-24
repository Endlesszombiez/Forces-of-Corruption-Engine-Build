#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t DrawTextClass_Compute_Texture_Rect_NE(void* self, float* left, float* right, float* top, float* bottom); // 0x14025b6c0
std::uint32_t Load_Player_Record_NE(void* self, void* reader); // 0x140284fe0
void* Find_Preferred_Attachment_NE(void* self, void* target); // 0x140394610
std::uintptr_t Position_UI_Component_NE(void* self, void* component, const float* offset, std::uint8_t hidden); // 0x1403dc870
void* Next_Starbase_Type_NE(void* self, void* planet); // 0x1403f8fd0
std::uint32_t Load_Optional_Settings_NE(void* self, void* reader); // 0x14044b770
void* Insert_Light_Entry_NE(void* self, void* output, const void* entry); // 0x140488af0
bool Object_Categories_Compatible_NE(void* first, void* second); // 0x140505020
void* Load_Collision_Object_NE(void* reader); // 0x1405c7b70
bool Advance_Flying_Locomotor_NE(void* self); // 0x14063db30
bool Expand_Query_Rectangle_NE(); // 0x14067cf20
}
