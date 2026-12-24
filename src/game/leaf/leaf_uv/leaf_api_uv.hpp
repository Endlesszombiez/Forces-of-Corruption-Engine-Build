#pragma once
#include <cstdint>
namespace leaf {
void Begin_Member_Timed_Effect_UV(void* self,void* object); // 0x140714e20
void Report_Not_Leaf_Evaluator_UV(); // 0x14064d4d0
std::uint32_t Copy_Effect_Resource_UV(void* self,void* source); // 0x1401aea20
void* Delete_Produce_Force_Status_UV(void* self,std::uint32_t flags); // 0x1406c6550
bool Parse_Enum_Mask_UV(void* self,const void* input,std::uint32_t* mask); // 0x140511300
void Handle_Slice_Failure_UV(void* self,void* target,float* effort,std::uintptr_t context); // 0x140618e30
void Set_Scenario_Description_UV(std::uint32_t index); // 0x1400f4ad0
std::uintptr_t Set_Filtered_Locomotor_Path_UV(void* self,void* input); // 0x14042c680
bool Match_Hardware_Profile_UV(void* self); // 0x14025f650
std::int32_t Find_Unused_Player_Slot_UV(void* first,void* second); // 0x140101030
void Update_Tech_Display_UV(void* self); // 0x14031d360
std::uint32_t Get_Hovered_Control_Row_UV(void* self,std::int32_t id,const void* name,void* output); // 0x1401c42d0
void Print_Economic_Evaluator_UV(void* self); // 0x1406112c0
void Update_Setup_Phase_Message_UV(void* self,void* renderer,void* source); // 0x1403be8b0
void Initialize_Travel_Player_Weights_UV(void* self); // 0x1404e3e30
void Print_Object_Statistics_UV(void* self); // 0x1406de770
void Initialize_Scene_Preview_UV(void* self,void* model,std::uint8_t foreground); // 0x1402713b0
void Add_Source_Type_Weights_UV(void* self,void* player,void* source,float weight,void* owner); // 0x14069cbb0
std::uint32_t Load_Saved_Enum_References_UV(void* self,void* input); // 0x1404df4c0
void Initialize_Region_Grid_UV(void* self); // 0x1406b9da0
void Append_Cycle_Log_UV(const void* text,const float* color); // 0x14009d2a0
void Refresh_Droid_Dialog_UV(); // 0x14009db60
std::int32_t Append_Connected_Players_UV(); // 0x1400c91e0
void Rebuild_Wrapped_Control_Text_UV(void* self,const void* input,const float* primary,const float* secondary); // 0x1401ee440
void Set_Path_Display_Visible_UV(void* self,std::uint8_t visible); // 0x140539c70
}
