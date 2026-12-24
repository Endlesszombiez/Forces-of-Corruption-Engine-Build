#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Update_Model_Child_Visibility_OW(void* self, std::uint8_t force); // 0x14012e620
void* Construct_D3d_Texture_2D_OW(void* self, std::int32_t width, std::int32_t height, const void* pixels, std::int32_t format); // 0x14018d520
bool Linked_Container_Handled_OW(void* self, void* object); // 0x1406902b0
void Clear_Goal_Type_OW(void* self, std::uint32_t type); // 0x1407218c0
std::uint32_t Selection_Matches_Masks_OW(void* unused, void* object); // 0x140432e20
float Squad_Bounds_Size_OW(void* self, std::int32_t index, float* output); // 0x1404fc3d0
void* Construct_Texture_Rect_OW(void* self, float x, float y, float width, float height, void* texture); // 0x14025ff10
void* Move_Inspect_Record_OW(void* self, void* source); // 0x14010f070
std::uintptr_t Update_Renderable_Bounds_OW(void* self, void* output); // 0x14013fc40
float Path_Adjusted_Speed_OW(void* self, void* object); // 0x1405c69f0
std::int32_t Count_Player_Population_OW(void* self, std::int32_t player); // 0x1402ac700
float Update_Skeleton_Transforms_OW(void* self, std::uintptr_t unused, const float* root); // 0x140146310
}
