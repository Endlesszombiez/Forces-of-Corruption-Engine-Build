#pragma once
#include <cstdint>

namespace leaf {
std::uint32_t Append_Owner_Value_QF(void* self, std::uint64_t value); // 0x14059f1e0
bool Find_Owner_Name_Value_QF(void* self, const void* key, std::uint32_t* value); // 0x1405a8f50
void* Gated_Pointer_Element_QF(void* self, std::uint32_t index); // 0x1405c4af0
void* Construct_Story_Select_Planet_QF(void* self); // 0x1405dc4b0
void* Construct_Action_QF(void* self); // 0x1405e8e20
void* Construct_Plan_Behavior_QF(void* self); // 0x1405f6870
void Ensure_Hash_397c8_QF(); // 0x140602360
void Ensure_Hash_397d8_QF(); // 0x140605b20
void Ensure_Hash_39830_QF(); // 0x14060e640
void* Construct_Neutralize_Hero_QF(void* self); // 0x140615b70
void* Construct_Black_Market_QF(void* self); // 0x14061a250
bool Facing_Side_Angle_QF(void* self, void* object); // 0x140623450
void* Move_Triples_QF(void* first, void* last, void* destination, void* /*owner*/); // 0x140652f90
float Sum_List_Cell_Values_QF(void* self, void* cells, std::uint64_t categories, void* player, std::uint8_t clear); // 0x140656750
void* Construct_Perception_Bindings_QF(void* self); // 0x140659c60
void Destroy_Visible_Planet_Evaluator_QF(void* self); // 0x140659d80
void* Assign_Perception_Bindings_QF(void* self, const void* source); // 0x140659df0
void* Create_Production_Status_QF(std::uint32_t type); // 0x140696830
void* Create_Give_Desire_Status_QF(std::uint32_t type); // 0x140699a40
void* Create_Markup_Status_QF(std::uint32_t type); // 0x14069d0a0
void* Create_Lightning_Status_QF(std::uint32_t type); // 0x1406a5f50
void* Create_Ability_Status_QF(std::uint32_t type); // 0x1406ae620
void* Clear_Target_List_QF(void* self); // 0x1406bc790
void* Append_Target_Node_QF(void* self, const void* value); // 0x1406bc840
} // namespace leaf
