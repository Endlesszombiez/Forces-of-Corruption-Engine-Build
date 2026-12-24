#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Child_Path_Countdown_QL(void* self,std::int32_t offset); // 0x1404950f0
float Modified_Object_Cost_QL(void* self,void* object); // 0x140496d80
bool Append_State_Key_QL(void* self,const void* value); // 0x140499ac0
bool Insert_State_Key_QL(void* self,const void* value,std::int32_t index); // 0x1404a78d0
void Update_Rotation_Track_QL(void* self,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identity_flag); // 0x1404abdf0
void* Insert_Integer_Value_QL(void* self,void* out,const std::uint32_t* key); // 0x1404d1510
void Set_Composite_Flag_QL(void* self,const void* name,std::uint64_t key,std::uint8_t flag); // 0x1404e0190
void* Insert_Integer_Pointer_QL(void* self,void* out,const std::uint32_t* key); // 0x1404e11c0
std::uint32_t Save_Global_Name_Maps_QL(void* output); // 0x1404e4270
void Shuffle_Records32_QL(void* first,void* last,void* random); // 0x1404e5240
void Remove_Region_References_QL(void* self,void* region); // 0x14050a2c0
bool Can_Produce_Space_Fallback_QL(void* self,std::int32_t id); // 0x14050b4c0
bool Can_Produce_Ground_QL(void* self,std::int32_t id); // 0x14050b840
bool Has_Ground_Visibility_QL(void* self,std::int32_t id); // 0x14050b970
bool Has_Ground_Visibility_Or_Bit7_QL(void* self,std::int32_t id); // 0x14050ba40
bool Has_Combined_Production_Visibility_QL(void* self,std::int32_t id); // 0x14050c300
bool Can_Produce_Space_QL(void* self,std::int32_t id); // 0x14050c420
void Destroy_Collision_Arrays_QL(void* self); // 0x14050cbd0
void Build_Region_Neighbours_QL(void* self,const std::int32_t* cells,void* regions); // 0x14050cd20
void* Copy_Name_Int_Range_QL(void* unused,void* first,void* last,void* destination); // 0x14051f160
void* Copy_Name_Int_Range_Alternate_QL(void* unused,void* first,void* last,void* destination); // 0x14051f1e0
void* Move_Name_String_Range_QL(void* unused,void* first,void* last,void* destination); // 0x14051f260
void Copy_Name_String_Range_QL(void* unused,void* first,void* last,void* destination); // 0x14051f380
void Destroy_Score_List_QL(void* self); // 0x140537740
float Sum_Remaining_Paths_QL(void* self,const float* position); // 0x140556840
}
