#pragma once
#include <cstdint>
namespace leaf {
bool alHModel_Copy_Matrix_NF(void* self, std::int32_t index, void* output); // 0x14012d2c0
void* TextureRect_Reset_Storage_NF(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity); // 0x1401d1e70
float Player_Add_Credits_NF(void* self, float delta, std::uint8_t notify); // 0x14027f370
std::uintptr_t Refresh_Income_Values_NF(void* self, std::uintptr_t, void* name, const void* options); // 0x140291f70
void Refresh_Terrain_Height_NF(void* self, std::uint8_t snap); // 0x1402d0670
// Native owner of the recovered lazy category mask and active-mode latch.
struct Super_Category_Cache_NF { std::uint64_t Mask=0; std::uint8_t Flags=0; };
Super_Category_Cache_NF& Super_Category_State_NF() noexcept;
bool Has_Super_Category_NF(void* self); // 0x140375270
bool Object_Owner_Permitted_NF(void* self, std::int32_t index); // 0x14039bbd0
void* Planetary_Find_Owner_NF(void* self); // 0x1403f9270
std::uintptr_t Planetary_Remove_Visibility_NF(void* self, void* player, std::int32_t value); // 0x1403fdbc0
bool Point_Inside_Mode_Bounds_NF(const float* point, float margin); // 0x14059e5b0
void* Combatant_Reset_Storage_NF(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity); // 0x14060dd90
void* Get_Render_Value_NF(void* self); // 0x140623340
bool Candidate_Already_Handled_NF(void* self, void* candidate); // 0x14068efb0
void Disable_Named_Emitter_NF(void* self, void* object, std::uintptr_t keep); // 0x1407061b0
std::uintptr_t Set_Camera_Shake_Parameters_NF(void*, void* object, float frequency, float xAmplitude, float yAmplitude, float easeIn, float easeOut); // 0x1404ab060
std::uintptr_t GUIGadget_Refresh_Rectangle_NF(void* self, std::uint8_t notify); // 0x1401e3f40
std::uintptr_t GUIGadget_Set_Text_Mode_NF(void* self, std::int32_t mode); // 0x1401e74b0
std::uintptr_t Rotate_Camera_To_NF(void* self, float angle, float duration, std::uint8_t shortest); // 0x14044c020
void* Move_Plan_Records_NF(void*, void* first, void* last, void* destination); // 0x14072a960
} // namespace leaf
