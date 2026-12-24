#pragma once
#include <cstdint>
namespace leaf {
void Set_Slot_Notify_On_Change_Entry(void* self,void* target,void** slot); // 0x140382510
void* Construct_Node_Holder_Entry(void* self); // 0x1404ad870
void Normalize_Vec2_Fast_Entry(float* value); // 0x140417490
bool Flag_Bit16_With_Entry_Check_Entry(void* self,std::int32_t id); // 0x14050bb10
std::int32_t Scale_Round_Plus_Base_Entry(void* self,float value); // 0x14035cd20
const char* Text_CStr_Or_Null_Entry(void* self); // 0x14034c630
void* Get_Triple12_Or_Dummy_Entry(void* self,std::uint32_t index); // 0x14041b8f0
void* Tail_To_1403973b0_If_Nonnull(void* unused,void* object); // 0x1402f6270
void* Create_Mutex_Handle_Pair(void* self); // 0x14023c2a0
void Erase_Id_KR(void* self,std::uint32_t key); // 0x14032ab70
void* Construct_Network_State_KR(void* self); // 0x140332cd0
bool Evaluate_Conditions_KR(void* self,void* object,std::int32_t* failed); // 0x1403706f0
void* Select_Id_Choice_KR(void* self,std::int32_t key,std::int32_t variant,std::int32_t index); // 0x1403718f0
bool Save_Named_Records_KR(void* self,void* writer,std::uint8_t mode); // 0x14037d920
void* Resolve_Named_Model_KR(void* self); // 0x140385cf0
void Set_Target_State_KR(void* self,void* target,void* state); // 0x140387b70
void* Construct_Rotated_Bounds_KR(void* self,void* out); // 0x14038de80
void* Get_Cached_Owner_Value_KR(void* self); // 0x1403956c0
void Set_Model_Resource_Flags_KR(void* self,std::uint8_t flag); // 0x1403a8140
bool Insert_Or_Update_Key_KR(void* self,const std::uint8_t* flag,const void* key,const char* text,float delay); // 0x1403a8cb0
void* Highest_Eligible_Score_KR(void* unused,void* map,void* object); // 0x1403cff80
void Connect_Grid_Actions_KR(void* self); // 0x1403d0080
std::uint32_t Large_Texture_Height_KR(void* unused,void* object); // 0x1403d4190
std::uint32_t Large_Texture_Width_KR(void* unused,void* object); // 0x1403d4300
float Distance_Along_Path_KR(void* self,void* object); // 0x14041afe0
float* Interpolate_Path_KR(void* self,float* out,void* enabled,float time); // 0x14041b770
void* Construct_Tutorial_State_KR(void* self); // 0x140445ad0
void Clear_Five_Map_Groups_KR(void* self); // 0x1404683c0
void* Destroy_String_Record_KR(void* self,std::uint32_t flags); // 0x140478b80
}
