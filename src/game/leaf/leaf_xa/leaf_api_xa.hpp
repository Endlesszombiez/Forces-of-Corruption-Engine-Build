#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Collect_Active_SFX_XA(void* self,void* event,void* output,void* attached,std::uint8_t filter,std::int32_t* attached_count); // 0x1402d4470
bool Find_Fleet_Path_XA(void*,void* from,void* to,void* gate,void* player,void* output); // 0x1403ce870
void Set_Contained_Render_Color_XA(void* self,std::uint8_t enabled); // 0x1402a74f0
bool Count_Land_Area_Matches_XA(void* self,void* request,double* output,std::uint8_t flag); // 0x1406d5ac0
void Clear_Command_Bar_Settings_XA(void* self); // 0x14030c2e0
void* Destroy_Land_Perception_System_XA(void* self,std::uint32_t flags); // 0x1406b8a60
void Notify_Unit_Damaged_XA(void* self,void*,void* target); // 0x1404f59d0
void Draw_Filtered_Primitives_XA(void* self,void* context); // 0x140174cb0
void Rebuild_Spatial_Tree_XA(void* self); // 0x14020f180
bool Can_Reach_Terrain_Position_XA(void* self,void* object,const float* from,const float* to); // 0x14040f7c0
float Choose_Formation_Curvature_XA(void*,void* objects,void* target,const float* position,float radius,std::uintptr_t,float fallback,float first,float second); // 0x1405cf810
void Queue_Fleet_Move_XA(void*,void* object,void* from,void* to); // 0x1403d2f70
void* Are_On_Opposite_Sides_Of_Shield_XA(void*,void* script,void* parameters); // 0x1406a44e0
void* Movement_Get_Next_Hop_XA(void* self); // 0x1406aedc0
bool Can_Formation_Reach_Target_XA(void* self); // 0x14040edd0
std::int32_t Start_SFX_Event_XA(void* self,void* event,std::uint32_t priority,const float* position,void* attached,void* check_position,float volume,std::uint8_t force); // 0x1402d5440
bool Scatter_Formation_Members_XA(void* self,std::uint8_t move,const float* direction); // 0x1405ac2a0
void Move_Story_Fleet_XA(void* self); // 0x140460050
void* Construct_Command_Bar_XA(void* self); // 0x1402d9890
std::uint32_t Place_Formation_Rows_XA(void* self,const float* frame,std::uint8_t queued,std::uint32_t order_count); // 0x14041ece0
}
