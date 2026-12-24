#pragma once
#include <cstdint>

namespace leaf {
void Refresh_Fog_Handles_ACH(void* self); // 0x1407da500
void Destroy_Root_Solver_ACH(void*); // 0x1407d6730
void Clear_Parameter_References_ACH(void* self); // 0x1407d6460
std::uintptr_t Tidy_Parameter_References_ACH(void* self); // 0x1407d90e0
bool alRenderablePlane_False_ACH(); // 0x1407de520
void Set_Cable_Parameter3_ACH(void* self,float value); // 0x1407b44b0
const char* alRenderablePlane_Name_ACH(); // 0x1407de3e0
void* Get_Fog_Record_ACH(void* self); // 0x1407dac70
void Set_Lightning_Iterations_ACH(void* self,std::int32_t value); // 0x1407dd5f0
const char* Get_Parameter_Name_ACH(void* self); // 0x1407d8ce0
void Reset_Cable_Basis_ACH(void* self,float a,float b); // 0x1407b4450
void Destroy_Parameter_Vector_ACH(void* self); // 0x1407d6420
void Reset_Cable_Point_Storage_ACH(void* self,void* storage,std::uint64_t count,std::uint64_t capacity); // 0x1407b7d40
void Move_Cable_Point_Range_ACH(void*,const void* first,const void* last,void* destination); // 0x1407b7ff0
void Grow_Cable_Points_ACH(void* self,std::uint64_t count); // 0x1407b7b50
void Resize_Cable_Points_ACH(void* self,std::uint64_t count); // 0x1407b8260
bool Clear_Cable_Points_ACH(void* self); // 0x1407b47e0
void Set_Cable_Particle_Fixed_ACH(void* self,std::int32_t index,std::uint8_t fixed); // 0x1407b0450
std::int32_t Find_Parameter_ACH(void* self,const char* name); // 0x1407d6520
void* Erase_Cable_Point_ACH(void* self,void* result,void* position); // 0x1407b81a0
bool Remove_Selected_Cable_Point_ACH(void* self); // 0x1407b4690
void Set_Cable_Texture_ACH(void* self,const void* name); // 0x1407b43b0
void* Destroy_Renderable_Plane_ACH(void* self); // 0x1407de1b0
void* Copy_Cable_Point_Range_ACH(void*,const void* first,const void* last,void* destination); // 0x1407b7ea0
bool Get_Cable_Point_Position_ACH(void* self,std::uint32_t index,void* out,std::uint8_t force); // 0x1407b48f0
void Reset_Cable_Settings_ACH(void* self); // 0x1407b35c0
void* Construct_Cable_Settings_ACH(void* self); // 0x1407b3300
void* Create_Cable_ACH(); // 0x1407b2f10
void* Bisect_Root_ACH(void*,void* result,float(*callback)(float),float lower,float upper,float tolerance,std::int32_t limit); // 0x1407d6740
void* Iterate_Root_ACH(void*,void* result,float(*function)(float),float(*derivative)(float),float initial,float tolerance,std::int32_t limit); // 0x1407d6c50
void* Insert_Cable_Point_ACH(void* self,void* position,const void* value); // 0x1407b7820
void Add_Cable_Point_ACH(void* self,const void* position); // 0x1407b44c0
std::int32_t Add_Cable_Particle_ACH(void* self,const void* position,float scale,std::uint8_t fixed); // 0x1407b0180
float Average_Cable_Constraint_Ratio_ACH(void* self); // 0x1407b28e0
void* Construct_Lightning_Effect_ACH(void* self); // 0x1407dc420
std::uint8_t Draw_Image_Circle_ACH(void* self,float center_x,float center_y,float radius,const float* color,std::uint8_t outline); // 0x1407d59d0
bool Box_Filter_Image_ACH(void* self,std::uint32_t requested); // 0x1407d4a20
bool Weighted_Filter_Image_ACH(void* self); // 0x1407d4d20
void Update_Lightning_Effect_ACH(void* self,float delta); // 0x1407dcd40
std::uint32_t Load_Cable_ACH(void* self,void* input); // 0x1407b0ca0
} // namespace leaf
