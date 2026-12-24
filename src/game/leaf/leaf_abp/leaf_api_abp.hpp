#pragma once
#include <cstdint>
namespace leaf {
void Update_Formation_Preview_ABP(void* self, const float* position); // 0x1400345c0
void Update_Window_Mouse_ABP(void* self, std::uint32_t buttons, const float* point); // 0x1401e34e0
void Update_Tactical_Components_ABP(void* self, float elapsed); // 0x140305890
void Mark_Object_Grid_Circle_ABP(void* self, std::int32_t index, void* object, float radius); // 0x140365630
void Apply_Cinematic_Animation_ABP(void* self); // 0x1406899f0
void Register_Link_For_Event_Pair_ABP(void* first, void* second); // 0x140347a80
void Reset_Retreat_State_ABP(void* self); // 0x140340f20
} // namespace leaf
