#pragma once
#include <cstdint>

namespace leaf {
void* BlockingStatus_Get_Type_ACL(void* self); // 0x1407d8f90
void* Root_Solver_Construct_ACL(void* self); // 0x1407d6720
const char* al3DCable_Get_Name_ACL(void* self); // 0x1407b31b0
void* alRenderablePlane_Get_Type_ACL(void* self); // 0x1407dffd0
std::uintptr_t LightningEffect_Attach_ACL(void* self, void* owner); // 0x1407dcc90
std::uintptr_t al3DCable_Notify_Owner_ACL(void* self); // 0x1407b17c0
void* Create_Collision_Body_ACL(std::int32_t kind); // 0x1407b2180
void al3DCable_Set_Point_ACL(void* self, std::int32_t index, const float* position); // 0x1407b04c0
void alRenderablePlane_Queue_Render_ACL(void* self, void* state); // 0x1407de3f0
void al3DCable_Clear_Collision_Bodies_ACL(void* self); // 0x1407b14c0
void* al3DCable_Add_Box_ACL(void* self, const void* bounds, const void* transform); // 0x1407b13e0
void al3DCable_Replace_Box_ACL(void* self, std::uint32_t index, const void* bounds, const void* transform); // 0x1407b16d0
void BoxCollisionBody_Set_Transform_ACL(void* self, const float* transform); // 0x1407b31c0
void* al3DCable_Add_Plane_ACL(void* self, const float* plane); // 0x1407b12e0
void al3DCable_Set_Acceleration_ACL(void* self); // 0x1407b27a0
void DistanceConstraint_Solve_ACL(void* self); // 0x1407b3080
void al3DCable_Remove_Collision_Body_ACL(void* self, std::int32_t index); // 0x1407b15b0
void* Root_Solver_Regula_Falsi_ACL(void* self, void* result, void* function, float low, float high, float tolerance, std::int32_t iterations); // 0x1407d6a40
void Cable_Material_Update_ACL(void* self, float elapsed); // 0x1407b3740
void al3DCable_Integrate_ACL(void* self); // 0x1407b2200
void al3DCable_Update_ACL(void* self, float delta); // 0x1407b1800
float Gradient_Noise_ACL(const float* position); // 0x1407d8590
void CameraAnimeSpiralEffect_Update_ACL(void* self, float time, const float* transform); // 0x1407d9480
bool Rasterize_Ellipse_ACL(void* image, float center_x, float center_y, float radius_x, float radius_y, const float* color, std::uint8_t outline); // 0x1407d5cc0
}
