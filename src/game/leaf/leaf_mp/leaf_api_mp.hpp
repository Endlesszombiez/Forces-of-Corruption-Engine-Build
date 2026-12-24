#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Clear_Render_Rectangles_MP(); // 0x1400fc8d0
std::uint8_t Terrain_Intersect_Segment_MP(void* self,const float* start,const float* end,void* result); // 0x140135840
std::int32_t Clear_Device_Rectangle_MP(std::uint32_t flags,const float* start,const float* end); // 0x1401788a0
std::uint32_t Tidy_Texture_Rectangles_MP(void* self); // 0x1401cb190
void* Create_Registered_Lua_Value_MP(std::uint32_t key); // 0x14024a320
void* DrawLineSegmentClass_Construct_MP(void* self,float x1,float y1,float x2,float y2,float* color,float width); // 0x140277ce0
std::uintptr_t Drain_Player_Object_List_MP(void* self,std::int32_t index); // 0x1402a6370
std::uint32_t Next_Ground_Production_Level_MP(void*,void* raw); // 0x1403f8b90
std::uint32_t Next_Space_Production_Level_MP(void*,void* raw); // 0x1403f8f20
void* Refresh_Object_Positions_MP(void* self); // 0x14040e700
std::uint32_t Sum_Weighted_Lua_Values_MP(void* self); // 0x1405f3e60
std::uintptr_t Select_Production_Build_State_MP(void* self); // 0x14064a1f0
std::uintptr_t Set_Plan_Host_MP(void* self,void* value,std::uint32_t code,std::uint8_t flag,void* context,const std::uint32_t* position); // 0x1406a1120
void* Create_Behavior_By_Hash_MP(std::uint32_t hash); // 0x1404c3610
void* Copy_Build_Task_Vector_MP(void* self,void* source); // 0x1404d2570
}
