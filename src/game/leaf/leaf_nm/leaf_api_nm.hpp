#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_NAT_State_NM(); // 0x140014ed0
std::uint64_t alHModel_Attach_Children_NM(void* self,void* scene); // 0x14012c6c0
std::uint64_t alHModel_Detach_Children_NM(void* self,void* scene); // 0x14012c740
std::uintptr_t alHModel_Attach_Animation_NM(void* self,void* animation,float rate); // 0x14012d220
void* Release_Reference_Vector_NM(void* self); // 0x1401456b0
std::uintptr_t Clear_Render_Tasks_NM(void* self); // 0x140149650
std::uint64_t Reset_Particle_Children_NM(void* self); // 0x140172ed0
std::int32_t Set_Effect_State_Manager_NM(void* manager); // 0x14018b010
std::uintptr_t Release_Draw_Primitives_NM(); // 0x140195730
std::uintptr_t GUIGadgetTextClass_Reset_Colors_NM(void* self); // 0x1401ee070
bool WinsockAsyncSocketImpl_Send_To_NM(void* self,const char* data,std::int32_t length,std::int64_t* sent,const void* address); // 0x140227380
void Destroy_Lua_Map_Record_NM(void* self); // 0x140249d90
std::uintptr_t DrawTextClass_Set_Color_NM(void* self,const void* color); // 0x14025bbd0
std::uintptr_t Attach_Player_Object_List_NM(void* self,std::int32_t player,void* object); // 0x1402b5f70
bool Clear_UI_Modifier_NM(void* self,std::int32_t key); // 0x1402f6bc0
std::uintptr_t Detach_Object_Abilities_NM(void* self); // 0x14037de80
void* LandModeClass_Find_Grid_Object_NM(void* self,const float* position); // 0x1403b7f50
std::uint64_t Remove_Object_From_Coordinators_NM(void* self,void* object); // 0x140426d50
bool Begin_Linked_Garrison_Action_NM(void* self); // 0x140444490
std::uintptr_t StorySubPlot_Replace_Event_Parameter_NM(void* self,void* first,void* second); // 0x14052fba0
std::uint32_t JetPackLocomotorBehaviorClass_Get_State_NM(void* self); // 0x140640f90
void* Create_Type_Evaluator_NM(void* type); // 0x14064fcb0
bool Planet_Evaluator_Has_Special_Behavior_NM(void* self,void*,double* output); // 0x14065f350
void* Create_Galactic_Player_Evaluator_NM(void* player); // 0x1406667d0
bool Evaluate_Active_Tactical_Mode_NM(void*,void*,double* output); // 0x1406e1ff0
}
