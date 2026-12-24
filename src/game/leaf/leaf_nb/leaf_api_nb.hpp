#pragma once
#include <cstdint>
namespace leaf {
void Grow_String_Nodes_NB(void* self); // 0x14021b810
void Grow_String_Table_NB(void* self); // 0x140257450
void Grow_Pair_Table_NB(void* self); // 0x140258ef0
void Grow_Dword_Table_NB(void* self); // 0x1402d8c40
void Grow_Integer_Table_NB(void* self); // 0x140365c90
void* Construct_Radio_Button_NB(void* self); // 0x1401f1300
std::uint64_t Reset_Composite_Block_NB(void* self); // 0x14021d1b0
void* Construct_Line_Sub_NB(void* self,std::uint32_t type); // 0x14037e3a0
std::uint32_t Remove_Expired_Records_NB(void* self); // 0x1404b8330
void* Erase_Tree_Node_NB(void* self,void* result,void* value); // 0x1404eaa70
void Destroy_Owned_Vector_NB(void* self); // 0x140688710
} // namespace leaf
