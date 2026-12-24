#pragma once
#include <cstdint>
namespace leaf {
void Resize_Targeting_Overlays_PR(void* self, std::int32_t count, std::uint8_t setCount, std::uint8_t copyOld); // 0x140047e80
void Resize_Story_Event_Vectors_PR(void* self, std::int32_t count, std::uint8_t setCount, std::uint8_t copyOld); // 0x14045e670
void Resize_Bomber_States_PR(void* self, std::int32_t count, std::uint8_t setCount, std::uint8_t copyOld); // 0x140495440
void* SetupPhaseManagerClass_Delete_PR(void* self, std::uint32_t flags); // 0x1403bd2f0
void Destroy_Cursor_Manager_PR(void* self); // 0x140262310
void Find_Tread_Shaders_PR(void* self, void* model); // 0x140629cc0
void Bind_Model_Text_PR(void* self); // 0x1405dacc0
float* Compute_Avoidance_PR(float* output, void* object, const float* direction, void* other, float scale); // 0x1405c6d40
std::int32_t Select_Object_Faction_PR(void* self, void* object); // 0x1403d18f0
std::uintptr_t GUIGadgetListboxClass_Reset_Colors_PR(void* self); // 0x1401ce400
void* Insertion_Sort_Inspection_PR(void* begin, void* end, std::uintptr_t(*compare)(const void*, const void*)); // 0x14010cb60
void* Partition_Records16_PR(void* output, void* begin, void* end, std::uintptr_t(*compare)(const void*, const void*)); // 0x1402d8e10
void Update_Targeting_Overlays_PR(void* self, const float* point); // 0x14003f330
std::uint32_t Select_Preferred_Object_PR(void* registry, void* values, void* preferredType); // 0x14029c0c0
void Configure_Paired_Components_PR(void* self, void* first, void* second, std::int32_t firstIndex, std::int32_t secondIndex, void* firstName, void* secondName); // 0x1403dec00
}
