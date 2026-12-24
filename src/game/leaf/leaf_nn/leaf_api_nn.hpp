#pragma once
#include <cstdint>
namespace leaf {
void* Construct_Sixteen_Record_Block_NN(void* self); // 0x140227740
void Insert_Integer_Vector_Range_NN(void* self,void* first,void* last); // 0x14040c7b0
void Insert_Integer_Quad_Range_NN(void* self,void* first,void* last); // 0x14040ca30
std::uint32_t Load_Data_Vectors_NN(void* self,void* reader); // 0x140494cb0
void* Insert_Integer_State_NN(void* self,void* output,const void* key); // 0x1404d1770
void* Insert_Identity_Dword_NN(void* self,void* output,const void* value); // 0x140515aa0
void Count_Object_References_NN(void* self,void* object); // 0x140520b40
void* Insert_Dword_List_Move_NN(void* self,void* output,void* value); // 0x14055d290
void Simplify_Clear_Path_NN(void* self,void* points); // 0x14059fef0
void* Insert_Integer_Quad_NN(void* self,void* output,const void* value); // 0x1405cf130
bool Interpolate_Steering_NN(void* self,void* records,std::uint32_t time,const float* position,const float* direction,std::uintptr_t unused,float* out_position,float* out_direction,std::uint32_t* flags); // 0x140627930
void* Insert_Identity_Byte_NN(void* self,void* output,const void* key); // 0x1406706a0
void Distribute_Player_Credits_NN(void* self,float amount); // 0x140694e90
void* Insert_Integer_Pair_NN(void* self,void* output,const void* value); // 0x14069bac0
void* Insert_Object_Id_Dword_NN(void* self,void* output,const void* value); // 0x1406ba900
}
