#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Play_Object_SFX_XJ(void* self,void* event,void* attached,float volume,std::uint8_t force); // 0x1402d5320
bool Drag_Select_Objects_XJ(void* self,const float* point,std::uint8_t additive,std::uint8_t audio); // 0x14003a310
void Dispatch_Animation_Events_XJ(void* self,void** animation,float first,float last,void* position,void* attached); // 0x1404775d0
void Play_Selected_Object_SFX_XJ(void* self,void* object); // 0x140044890
void Update_Teleport_XJ(void* unused,void* object,void* pack); // 0x14063f470
void Begin_Teleport_XJ(void* unused,void* object,void* related_type); // 0x14063eba0
void Select_Control_Group_XJ(void* self,std::int32_t group); // 0x140033b30
void Play_Selection_Command_SFX_XJ(void* self,void* target,void* command,void* selected); // 0x140044590
void Begin_Fade_Teleport_XJ(void* unused,void* object,void* related_type); // 0x140632eb0
void Update_Fade_Teleport_XJ(void* pass_rcx,void* object,void* pack); // 0x140633550
void Set_Engine_Idle_Audio_XJ(void* object,std::uint8_t active); // 0x1403a7cf0
void Issue_Escort_Order_XJ(void* self,void* target,void* command,std::uint8_t audio); // 0x14003c100
void Play_Command_Feedback_XJ(void* self,std::uint32_t command); // 0x140044d90
void Stop_Locomotor_With_Audio_XJ(void* self,std::uint32_t owner); // 0x14042ced0
std::uintptr_t Play_Target_Command_SFX_XJ(void* unused,void* object,void* target,void* command); // 0x140044cd0
std::uintptr_t Play_Stop_Selection_SFX_XJ(void* self); // 0x1400447a0
std::uintptr_t Play_Escort_Selection_SFX_XJ(void* self); // 0x1400447f0
std::uintptr_t Play_Action_Selection_SFX_XJ(void* self); // 0x140044840
}
