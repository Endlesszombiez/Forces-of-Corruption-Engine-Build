#pragma once
#include <cstdint>
namespace leaf {
void* Copy_Indexed_References_OD(void* unused, void* first, void* last, void* destination); // 0x14012f350
void* Find_Animation_By_Name_OD(void* self, const char* name); // 0x140142f80
void* Find_Emitter_By_Name_OD(void* self, const char* name); // 0x140143100
bool Vertex_Type_Has_Skin_OD(std::int32_t index); // 0x14017c4b0
std::uint64_t Clear_Effect_Parameters_OD(void* self); // 0x14018bd80
std::uintptr_t End_Terrain_Crust_Effect_OD(void* self); // 0x140193b10
void Set_Control_Active_OD(void* self, std::uint8_t active); // 0x1401d11d0
std::uint32_t Capture_Input_Context_OD(void* window); // 0x1401d4700
std::uint32_t Mark_Current_Thread_Running_OD(void* self); // 0x14022e440
void Destroy_Global_Reference_List_OD(); // 0x14024c170
bool Destroy_Texture_Rectangle_OD(void* self); // 0x140260500
void Mark_Linked_Object_Interfaces_Dirty_OD(void* self); // 0x1402b3a30
void Clear_Diagnostics_Nodes_OD(void* self); // 0x140476440
std::uint64_t AITargetPerceptionNodeClass_Clear_Nodes_OD(void* self); // 0x1404dfb60
void* Create_Tactical_AI_Manager_OD(std::int32_t player_id, void* owner); // 0x1405f5160
void* Destroy_Debug_Tree_Item_OD(void* self); // 0x1405f5eb0
void StarshipLocomotorBehaviorClass_Reattach_OD(void* self, void* object); // 0x140623620
bool Fogged_Planet_Unit_Is_Visible_OD(void* self); // 0x140660f80
void* Copy_Weighted_References_OD(void* unused, void* first, void* last, void* destination); // 0x1406a4460
bool Evaluate_Planet_Force_Type_Value_OD(void* self, void* argument, double* result); // 0x1406dc1c0
} // namespace leaf
