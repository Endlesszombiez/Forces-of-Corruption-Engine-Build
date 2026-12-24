#pragma once
#include <cstdint>
namespace leaf {
void Destroy_Plane_Clip_Workspace_ACJ() noexcept; // 0x1407fc430
void* Lightning_Deleting_Destroy_ACJ(void* self, std::uint32_t flags); // 0x1407dc660
void* Lightning_Destroy_From_Interface10_ACJ(void* self, std::uint32_t flags); // 0x1407dc63c
void* Lightning_Destroy_From_Interface20_ACJ(void* self, std::uint32_t flags); // 0x1407dc648
void Tidy_Cable_Vertex_Vector_ACJ(void* self); // 0x1407b7c90
void Destroy_Cable_Data_ACJ(void* self); // 0x1407b34f0
void* Cable_Deleting_Destroy_ACJ(void* self, std::uint32_t flags); // 0x1407b2dd0
void* Cable_Destroy_From_Interface10_ACJ(void* self, std::uint32_t flags); // 0x1407b2d4c
void* Cable_Destroy_From_Interface20_ACJ(void* self, std::uint32_t flags); // 0x1407b2d58
void Detach_Lightning_From_Owner_ACJ(void* self); // 0x1407dcd00
void Get_Cable_Mesh_Counts_ACJ(void* self, std::uint32_t* vertices, std::uint32_t* indices); // 0x1407b3b90
void* Get_Cable_Path_Position_ACJ(void* self, void* output, std::int32_t index); // 0x1407b0540
bool Set_Selected_Cable_Position_ACJ(void* self, const void* position); // 0x1407b4730
void Queue_Cable_Render_Task_ACJ(void* self, void* state); // 0x1407b1ae0
void Solve_Cable_Constraints_ACJ(void* self); // 0x1407b2660
void* Construct_Blocking_Status_ACJ(std::uint32_t status); // 0x1407d8e60
void* Solve_Secant_Root_ACJ(void*,void* output,float(*evaluate)(float),float current,float previous,float tolerance,std::int32_t limit); // 0x1407d68e0
void* Insert_Plane_Vertex_Reallocate_ACJ(void* self,void* position,const void* value); // 0x1407df030
void Clip_Plane_Polygon_ACJ(void* self,const void* clippingPlane); // 0x1407df500
void Build_Clipped_Plane_Polygon_ACJ(void* self,void* context); // 0x1407de8d0
void Render_Clipped_Plane_ACJ(void* self,void* contextPointer); // 0x1407de530
float Evaluate_Smooth_Noise_ACJ(const float* point); // 0x1407d8310
void Update_Noise_Offset_ACJ(void* self,float time,const float* basis); // 0x1407d97d0
void Update_Cable_Color_ACJ(void* self,float elapsed); // 0x1407b6820
void* Clone_Lightning_Effect_ACJ(void* self); // 0x1407dc7c0
} // namespace leaf
