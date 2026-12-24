#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace leaf {
bool Create_Main_Window_OB(void* instance, std::int32_t show); // 0x140060a50
void Reset_Color_Vector_OB(void* self); // 0x140139350
void Adjust_Particle_Heap_OB(void* array, std::int64_t top, std::uint64_t length, void* value); // 0x140175960
void BlackMarketItemClass_Destroy_OB(void* self); // 0x1405afdd0
void SlicerAbilityClass_Destroy_OB(void* self); // 0x140618550
void* Construct_Mask_Record_OB(void* self, const void* source); // 0x140694270
std::uint32_t Load_Record_Lists_OB(void* self, ChunkReaderClass* reader); // 0x1404ba9d0
void* Partition_Element_Slots_OB(void* result, void** first, void** last, std::uint8_t unused); // 0x1401ca130
void Update_Timed_Text_OB(void* self, std::uint32_t now); // 0x1400493f0
void* SceneClass_Models_In_Rectangle_OB(void* self, const float* minimum, const float* maximum, void* camera, std::uint8_t (*predicate)(void*)); // 0x140267680
void Update_Special_Control_OB(void* self); // 0x14031acd0
}
