#pragma once
#include <cstdint>
namespace leaf {
std::uint64_t Submit_Render_Batch_PQ(void* self); // 0x140157800
void Refresh_Terrain_Effects_PQ(void* self); // 0x140190070
bool Send_State_Records_PQ(void* unused,void* self,void* input); // 0x14024f780
void* SceneClass_Collect_Visible_Models_PQ(void* self,void* planes); // 0x140267360
void** Partition_Pointer_Callback_PQ(void*** result,void** first,void** last,std::uintptr_t(*compare)(const void*,const void*)); // 0x140298e80
void Resize_Selection_Records_PQ(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x1402b6fa0
void Resize_Nested_Pointer_Vectors_PQ(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x140362d20
void* Find_Mode_Object_Type_PQ(void* key,void* type); // 0x14035d930
std::uint32_t Matches_Contained_Type_Name_PQ(void* self,void* object); // 0x140452170
void** Partition_Collisions_PQ(void*** result,void** first,void** last,std::uint8_t unused); // 0x140503af0
std::uint32_t Select_Combat_Representatives_PQ(void* self,std::int32_t index); // 0x14060c3b0
std::uintptr_t Enter_Paused_GUI_PQ(void* self); // 0x14031fcd0
void* Attach_Named_Behaviors_PQ(void* self,void* names,std::uint8_t deferAttach); // 0x14038cb30
bool Evaluate_Planet_Force_PQ(void* self,void* perception,double* output); // 0x1406d95d0
std::uintptr_t Build_Swept_Object_Bounds_PQ(void* self,std::uint32_t id,const void* start,const void* end,const void* fallback,float expansion,bool(*callback)(void*,void*,void*)); // 0x1406b3b00
}
