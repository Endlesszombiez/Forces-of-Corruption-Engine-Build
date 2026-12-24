#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Global_Rotation_Key_QQ(void*,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached); // 0x14044ca20
void Clear_Trade_Routes_QQ(void* self); // 0x1404724c0
void Cache_File_Timestamp_QQ(void* self,const void* filename); // 0x140475140
void* Construct_Debug_Manager_QQ(void* self); // 0x14047fb40
void Clear_Global_Objects_And_Flag_QQ(void* self); // 0x14048aff0
void* Construct_Invade_Event_QQ(void* self); // 0x14048fce0
bool Prepend_Triple_QQ(void* self,const void* value); // 0x140499d40
bool Insert_Perception_Value_QQ(void* self,std::uint32_t key,void* value); // 0x1404db4f0
bool Insert_Global_Perception_Value_QQ(std::uint32_t key,void* value); // 0x1404db800
void* Construct_Galactic_Perception_QQ(void* self,void* context); // 0x1404e1880
void Release_Buffer_And_Collisions_QQ(void* self,std::uint64_t bytes); // 0x1405117f0
void* Name_Reference_Value_QQ(void* self,const void* key); // 0x1405176b0
bool Inverted_Boolean_Calculation_QQ(void* self); // 0x140527f00
void Destroy_Buffer_Vectors_QQ(void* self); // 0x140528090
void Grow_Dword_Hash_QQ(void* self); // 0x1405307a0
void Destroy_Eleven_Trees_QQ(void* self); // 0x140535fb0
void* Insert_Damage_Count_QQ(void* self,void* output,const std::uint32_t* key); // 0x140551f30
bool Add_Effect_Object_QQ(void* self,const void* name,void* object); // 0x14055e100
bool Remove_Effect_Object_QQ(void* self,const void* name,void* object); // 0x14055f120
void Reset_Lure_Data_Pack_QQ(void* self); // 0x14058c480
std::uint32_t Insert_Evaluator_Alias_QQ(void* self,std::int32_t key,std::int32_t source); // 0x1405b41c0
void* Construct_AI_Diags_Node_QQ(void* self); // 0x1405f6170
void Register_Player_Result_QQ(void* self); // 0x140600cc0
void* Get_Player_Result_QQ(void* owner,void* script); // 0x1406019f0
void Reset_Graphic_Detail_QQ(void* self,void* parser); // 0x140606750
} // namespace leaf
