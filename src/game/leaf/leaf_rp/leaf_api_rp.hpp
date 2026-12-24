#pragma once
#include <cstdint>
namespace leaf {
void* Find_Segment_Object_RP(void* self,std::int32_t index,const float* start,const float* end,void* hit,void** component,void* excluded,std::uint32_t flags); // 0x1402acb90
void* Partition_Inspection_Records_RP(void* output,void* first,void* last,bool(*compare)(void*,void*)); // 0x14010d450
void* Model_Clone_RP(void* self,void* context); // 0x140264150
void* FighterLocomotor_Create_RP(); // 0x1405c9c10
void* Wrap_Game_Object_RP(void* self,void* script,std::uint8_t persist); // 0x1405751d0
float Child_Progress_RP(void* self,std::int32_t index); // 0x140495250
void Track_Interface_Target_RP(void* self,void* target); // 0x1404d29a0
void Record_Recent_Target_RP(void* self,void* target); // 0x14062e450
std::uintptr_t ForceHealing_Remove_Blobs_RP(void* self,void* object,std::int32_t force); // 0x1406fc270
void* Model_Delete_RP(void* self,std::uint32_t flags); // 0x140263e40
void* Initialize_Scene_Defaults_RP(void* self); // 0x140355650
void Compute_Production_Values_RP(void* self,void* output); // 0x14054cef0
bool Credits_Screen_Bounds_RP(void* self,float* minimum,float* maximum); // 0x1402f60a0
void Group_Set_Target_RP(void* self,void* target,std::int32_t index); // 0x140406370
void Apply_Tactical_Camera_RP(void* self,void* camera); // 0x1402d03f0
bool Evaluate_Visible_Player_RP(void* self,void* context,double* result); // 0x140667570
void* Insert_Reference_Value_RP(void* self,void* output,const void* value); // 0x1405854d0
void* Insert_Reference_Vector_RP(void* self,void* output,const void* value); // 0x140585280
void TerrainPatch_Clear_RP(void* self); // 0x1401b5910
void Clear_Planet_Rendering_RP(void* unused,void* object); // 0x1403fec30
std::uint32_t Enumerate_Device_Combinations_RP(void* self,void* description,void* formats); // 0x1401a8af0
}
