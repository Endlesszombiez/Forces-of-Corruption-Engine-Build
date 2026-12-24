#pragma once
#include <cstdint>

namespace leaf {
void Set_Texture_Pixel_Rect_BQ(void* object, std::uint32_t left, std::uint32_t top, std::uint32_t width, std::uint32_t height); // 0x1402606b0
bool Queue_Speech_Event_BQ(void* object, void* event); // 0x140321170
void* Get_Local_Player_Locked_BQ(void* object); // 0x1403355d0
void* Find_Attached_Target_BQ(void* object, std::uint32_t* index); // 0x140397a40
void* Collect_Objects_Of_Type_BQ(void* object, void* type, void* list); // 0x1402a87d0
}
