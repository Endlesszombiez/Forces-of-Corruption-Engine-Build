#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Clear_Asset_PU(void* self); // 0x140149c20
std::uintptr_t Clear_Type_Selection_PU(void* self); // 0x140522dd0
std::uintptr_t Set_Player_Values_PU(void* self,std::int32_t value,std::int32_t detail); // 0x140490ba0
bool Process_Camera_Input_PU(void* self,std::int32_t event,const float* data); // 0x1402cc3e0
std::uint32_t Recreate_Render_Target_PU(void* self); // 0x140198540
std::uintptr_t Append_Submesh_PU(void* self,void* mesh,void* material); // 0x14014d370
std::uintptr_t Resize_Pass_Cache_PU(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t copyOld); // 0x14048a690
std::uint64_t Attach_Behavior_PU(void* self,void* behavior,std::uint8_t reattach); // 0x14038c570
std::uintptr_t Count_Selected_Behaviors_PU(void* self,std::uint8_t up,std::uint8_t includeLoco); // 0x14063f060
std::uintptr_t Count_Unexcluded_Behaviors_PU(void* self,void* target,std::uint8_t up); // 0x1403c0680
bool Can_Move_Object_PU(void* unused,void* target); // 0x140425e30
std::uintptr_t Select_Primitive_Effect_PU(void* unused,std::uint32_t index); // 0x140183260
void* Blend_Animation_PU(void* self,std::uintptr_t unused,const float* root,void* clipA,float frameA,void* clipB,float frameB,float blend); // 0x140146d50
std::uintptr_t Reset_Camera_Track_PU(void* self); // 0x1404a7a90
std::uint64_t Resolve_Wrapper_Position_PU(void* wrapper,void* position_raw,void* orientation_raw); // 0x1404990b0
std::uint32_t Classify_Movement_Collision_PU(void* self,void* other); // 0x140679750
std::uintptr_t Layout_Tooltip_PU(void* self); // 0x1403b1b50
}
