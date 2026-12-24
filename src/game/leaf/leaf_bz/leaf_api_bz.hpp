#pragma once
#include <cstdint>
#include <string>
namespace leaf {
std::int32_t Find_Key_Binding_BZ(void* self, std::int32_t key); // 0x1402127f0
void Set_Audio_Volume_Ramp_BZ(void* self, std::uint32_t index, float target, float duration); // 0x14021ce30
bool Is_Sample_Active_BZ(void* self, std::int32_t id); // 0x140228bf0
bool Is_Stream_Active_BZ(void* self, std::int32_t id); // 0x14022ac10
void Update_Projected_Position_BZ(void* self, const float* position, float angle, std::int32_t frame, std::uint8_t force); // 0x140266340
void Add_Unique_Owner_Entry_BZ(void* self, void* entry); // 0x14027f860
bool Has_Current_Owner_Record_BZ(void* self); // 0x1402b0350
void Weather_Fade_Out_Active_Loop_BZ(void* self); // 0x140323660
void Add_Unique_Pair_BZ(void* self, std::int32_t high, std::int32_t low); // 0x140341f40
void Assign_Owned_Cstr_Reusing_BZ(void* self, const char* source); // 0x1403547c0
std::uint32_t Find_Named_Id_Case_Insensitive_BZ(void* self, const std::string* name); // 0x140371070
void* Category_Value_With_Fallback_BZ(void* self, std::uint32_t category, std::int32_t index); // 0x140373e30
bool Angles_Equal_Within_Tolerance_BZ(const float* first, const float* second); // 0x140386170
}
