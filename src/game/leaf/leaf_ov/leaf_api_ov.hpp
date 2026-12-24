#pragma once
#include <cstdint>
namespace leaf {
void* DynamicVector_Vector2_Copy_OV(void* self,const void* source); // 0x14007a820
std::uintptr_t Set_Texture_Cached_OV(std::int32_t stage,void* texture); // 0x140177c30
bool alD3dTexture2D_Copy_Pixels_OV(void* self,void* destination); // 0x14018dbc0
void* alD3dEffect_Find_Parameter_Hash_OV(void* self,std::uint32_t hash); // 0x1401b02f0
void ModelClass_World_Bounds_OV(void* self,void* output); // 0x140264ab0
std::int32_t Clear_Text_Records_OV(); // 0x14026dbe0
std::uintptr_t Median_Of_Three_Pointers_OV(void** first,void** middle,void** last,std::uintptr_t(*compare)(const void*,const void*)); // 0x140298d60
float Reduce_Float_Modifiers_OV(void* self,void* combine,void* compare); // 0x14033fb70
void* Victory_State_Construct_OV(void* self,void* owner,std::uint32_t kind); // 0x140341850
void* GameObject_Get_Effective_Type_OV(void* self); // 0x1403973b0
float GameObject_Get_Bounds_Radius_OV(void* self); // 0x140397780
std::int32_t Reduce_Int_Modifiers_OV(void* self,void* combine,void* compare); // 0x1403f7130
void Destroy_Two_String_Record_Array_OV(void* self); // 0x140446620
std::uint32_t Destroy_Pass_Record_Array_OV(void* self); // 0x14048a2d0
void Clear_UnitAI_Grid_Entries_OV(void* self); // 0x1404f4ba0
bool StoryPlot_Check_Enter_Events_OV(void* self,void* a,void* b); // 0x14052ed20
std::uint32_t Count_Empty_High_Target_Entries_OV(void* self,std::uintptr_t key,void* target); // 0x140588760
std::uint32_t Count_Empty_Low_Target_Entries_OV(void* self,std::uintptr_t key,void* target); // 0x140588980
void* Create_Planet_Evaluator_For_Object_OV(void* owner,void* object); // 0x14065a900
}
