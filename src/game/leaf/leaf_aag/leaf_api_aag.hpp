#pragma once
#include <cstdint>
namespace leaf {
void Remove_Object_By_Id_AAG(void* self,std::uint32_t id); // 0x1402a6280
void Render_Scene_Cube_AAG(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1404d9c20
void Transfer_Fleet_Contents_AAG(void* unused,void* source,void* destination); // 0x140433dd0
std::uint32_t Load_Perception_Chunks_AAG(void* input); // 0x1404df890
bool Initialize_Object_Effect_AAG(void* self,void* target); // 0x140719000
void* Get_Move_Completion_AAG(void* self); // 0x1407394f0
bool Prefer_Target_AAG(void* self,void* candidate,float rating,void* previous,float previous_rating); // 0x140567110
bool Begin_Ability_AAG(void* self,void* target,void* source); // 0x140704980
void* Destroy_Space_Mode_AAG(void* self,std::uint32_t flags); // 0x1404d6ea0
bool Check_Final_Movement_Order_AAG(void* self); // 0x1404234d0
void Execute_Command_Selection_AAG(void* self,void* control); // 0x1402e53e0
void* Move_Galactic_Wrapper_AAG(void* self,void* script,void* parameters); // 0x14057d8c0
void Update_Object_Ribbons_AAG(void* self,void* target,std::int32_t state); // 0x1405efff0
void Apply_Planet_Type_Lists_AAG(void* unused,void* target,void* source); // 0x1403fae10
void Move_And_Lock_Orders_AAG(void* self,std::int32_t frames,void* effect); // 0x1406364e0
void* Spawn_Galactic_Unit_AAG(void* self,void* script,void* parameters); // 0x1406a2520
void Apply_Radius_Modifier_AAG(void* self,void* input); // 0x1404c6950
void Calculate_Combat_Contrast_AAG(void* self,void* input,void* output,std::int32_t player,void** cheapest); // 0x14060b0d0
void Pump_Loading_Progress_AAG(); // 0x14008e9a0
void Rebuild_Composite_Objects_AAG(void* self); // 0x1402ab060
void* Find_Order_Target_AAG(void* self,void* player,float* rating); // 0x1405662b0
bool Load_Story_XML_AAG(void* self,const void* filename,void* player); // 0x140329aa0
void Refresh_Fleet_Controls_AAG(void* self); // 0x1403e4cb0
}
