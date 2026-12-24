#pragma once
#include <cstdint>
namespace leaf {
void Advance_All_Spline_Lifetimes_QO(void* self,float elapsed); // 0x140192170
bool Insert_Global_Name_Value_QO(const void* key,std::uint64_t value); // 0x14023b090
void Flush_Pending_Task_Vectors_QO(void* self); // 0x1404d0c90
void* Construct_AI_Learning_System_QO(void* self,void* context); // 0x140585d00
void Render_Visible_Model_Buckets_QO(void* self,const void* view); // 0x140192690
void Clear_Raster_Caches_QO(void* self); // 0x1401c78a0
void* Apply_Plan_Priorities_QO(void* self,void* target); // 0x140670ed0
void* Remove_Plan_Priorities_QO(void* self,void* target); // 0x1406712e0
void* Insert_Unsigned_Dword_QO(void* self,void* result,const void* value); // 0x1404b0f80
void* Insert_Integer_Vector_QO(void* self,void* result,const void* value); // 0x140504250
void Build_Grid_Regions_QO(void* self,const std::int32_t* values,std::int32_t* cells,void* output); // 0x14050d2b0
void Cache_File_Modification_Time_QO(const void* name); // 0x140474990
bool Object_Visibility_Through_Parent_QO(void* self,std::int32_t id); // 0x14050bba0
void Compute_Formation_Angular_Rate_QO(void* self); // 0x140411980
void Update_Steering_Toward_Target_QO(void* self,void* object,void* output); // 0x140622b80
bool Compute_Oriented_Formup_Box_QO(void* self,float* output); // 0x140414d90
}
