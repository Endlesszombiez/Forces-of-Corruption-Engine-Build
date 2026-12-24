#pragma once
#include <cstdint>
namespace leaf {
void Reset_Story_Trigger_XL(void* self); // 0x14045e480
void Restore_Story_Counts_XL(void* self); // 0x14045e5c0
void Bind_Targeting_Info_XL(void* self,void* object); // 0x140566a30
void Set_Fleet_Slot_XL(void*,void* object,void* planet,std::int32_t slot); // 0x140435600
void Clear_Container_Owner_XL(void* self); // 0x14060f160
void Update_Infantry_Local_Offset_XL(void* self); // 0x14062c080
std::uintptr_t Bind_Reveal_Radius_XL(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140537010
void Move_Fleet_From_GUI_XL(void* self,void* source,void* event); // 0x1403d1490
void Initialize_Space_Perception_XL(void* self); // 0x1406ba570
void Initialize_Land_Perception_XL(void* self); // 0x1406b9140
float Find_Formation_Curvature_XL(void* self,void* input,void* target,const float* position,float distance,std::uintptr_t ignored,void* exclusions); // 0x1405cfce0
void Set_Terrain_Shadow_XL(void* self,void* source,const float* position,float angle,const float* size,float scale,std::int32_t a,std::int32_t b,std::int32_t c,std::int32_t d); // 0x14014f130
void Set_Tactical_Modal_Pause_XL(void* self,std::uint8_t restoring); // 0x14049b1a0
void Start_Modal_Transition_XL(void* self,float duration); // 0x14044b550
void Show_Planet_Information_XL(void* object); // 0x1400d3c20
void Handle_Auto_Resolve_Command_XL(void* event); // 0x140083df0
bool Select_All_Eligible_Objects_XL(void* self); // 0x14003aad0
std::uint8_t Check_Formation_Path_XL(void* self); // 0x14040e7a0
bool Trim_Path_Before_Obstacles_XL(void* self); // 0x140410e90
bool Attach_Fleet_To_Planet_XL(void* self,void* fleetObject,void* planetObject,std::int32_t slot,std::uint8_t suppressConflict); // 0x1404338d0
void Handle_Fleet_Drop_XL(void* self,void* source,void* destination); // 0x1403d2900
void Open_Planet_Ground_Panel_XL(void* self); // 0x1403c5fc0
}
