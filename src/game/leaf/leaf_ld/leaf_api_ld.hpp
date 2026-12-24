#pragma once
#include <cstdint>

namespace leaf {
std::uint32_t BudgetWrapper_Load(void* self, void* unused, void* reader); // 0x1406bd550
std::uint32_t ButtonComponentClass_Set_Normal_Texture(void* self, const char* name); // 0x140351050
void ButtonComponentClass_Set_Highlight(void* self, std::uint8_t enabled, std::uint8_t mode, std::uint8_t force); // 0x1403512d0
void ButtonComponentClass_Set_Color(void* self, const float* color); // 0x140351750
void ButtonComponentClass_Set_Pressed(void* self, std::uint8_t pressed); // 0x1403527d0
std::uint32_t ButtonComponentClass_Set_Overlay_Texture(void* self, const char* name); // 0x1403534c0
std::uint32_t ButtonComponentClass_Set_Highlight_Texture(void* self, const char* name); // 0x1403535d0
std::uint32_t ButtonComponentClass_Set_Alternate_Texture(void* self, const char* name); // 0x1403538d0
std::uint32_t ButtonComponentClass_Set_Selected_Texture(void* self, const char* name); // 0x1403539d0
std::uint32_t ButtonComponentClass_Set_Disabled_Texture(void* self, const char* name); // 0x140354670
std::uint32_t ButtonComponentClass_Set_Pressed_Texture(void* self, const char* name); // 0x140354b80
std::uintptr_t CollisionClass_Remove_Object(void* self, void* signal); // 0x1405c7d10
void* CombatBonusAbilityClass_Deleting_Destructor(void* self, std::uint32_t flags); // 0x1406f41d0
bool CombatBonusAbilityClass_Can_Target(void* self, void* source, void* target); // 0x1406f4bf0
bool CorruptPlanetAbilityClass_Can_Target(void* self, void* source, void* target); // 0x1406f6410
bool CorruptionAbilityClass_Can_Target(void* self, void* source, void* target); // 0x14052be20
void* DatabaseObjectManagerClass_FactionClass_Get_Name(void* self, void* output, void* faction); // 0x140332b50
void* DatabaseUIntConversionClass_Deleting_Destructor(void* self, std::uint32_t flags); // 0x14023b470
void DifficultyAdjustmentManagerClass_Destroy_Record(void* self, void* record); // 0x140484dc0
}
