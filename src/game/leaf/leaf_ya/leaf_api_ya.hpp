#pragma once
#include <cstdint>
namespace leaf {
void Initialize_Galactic_Player_Evaluators_YA(void* self); // 0x14066b9f0
bool Initialize_Tactical_Location_Evaluators_YA(void* self); // 0x14072ef80
std::uint32_t Initialize_Terrain_Patch_Tree_YA(void* self); // 0x1401904c0
bool Query_Provider_Key_Count_YA(void* self,std::uintptr_t pass_rdx,double* result); // 0x14065e980
void Recompute_Category_Modifiers_Thunk_YA(std::uintptr_t,std::uintptr_t,void* object); // 0x14072bf80
void Play_Selected_Alias_YA(); // 0x140123a30
bool Begin_Battle_Flyby_At_Cursor_YA(void* self,void* first,void* second,std::int32_t kind); // 0x1402ccf30
bool Emit_Named_Terrain_Decal_YA(void* self,const void* text,const float* matrix); // 0x140470de0
bool Remove_Selected_Spline_Point_YA(void* self); // 0x1401560e0
void Shutdown_Render_Device_YA(); // 0x140176430
bool Toggle_Weapon_Activation_YA(void* self,void* object); // 0x140491b40
bool Play_First_Object_Notification_YA(void* self,void* object); // 0x140361470
bool Initialize_Type_Evaluators_YA(void* self); // 0x140650000
bool Initialize_Space_Ship_Evaluators_YA(void* self); // 0x1406d2990
void Update_Stealth_Reveal_YA(void* self,std::int32_t revealer); // 0x140592ae0
bool Cancel_First_Task_YA(void* self,void* object,std::int32_t index,void* player,std::uint8_t refund); // 0x140403900
void Release_Object_List_YA(void* self,std::int32_t owner,std::uint8_t special); // 0x140532ee0
void Handle_Check_Button_Event_YA(void* self,void* input); // 0x1401f0c40
std::uintptr_t Toggle_Shadow_Blob_YA(void* self,void* widget,std::uint8_t suppress,std::uintptr_t pass_r9); // 0x1402e7bc0
void Refresh_Perception_Cache_YA(void* self,std::int32_t index,std::uint8_t force); // 0x140665160
void Complete_Loading_UI_YA(); // 0x14008eff0
void Receive_LAN_Chat_YA(void* self,const void* input); // 0x1400b9420
bool Begin_Remove_Corruption_YA(void* self,void* actor,void* target,std::uintptr_t pass_r9); // 0x1405b13c0
}
namespace leaf {
void* Find_Stage_Area_YA(void* self,void* script,void* input); // 0x1406990f0
}
namespace leaf {
void Render_Queued_Geometry_YA(void* self,std::uint32_t passes); // 0x140180dc0
}
