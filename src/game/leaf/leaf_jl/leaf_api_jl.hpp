#pragma once
// Leaf group jl: entry points this group calls in other files. The first two are
// one-line entries appended to leaf_jf.cpp and leaf_it.cpp (their routines sit in an
// anonymous namespace there); the third is leaf_iz's Free_Named_Object_IZ entry.
#include <cstdint>

namespace leaf {
bool Erase_Matching_Records_JL(void* self, const void* key); // 0x1403a5920
bool Erase_Pointer_Or_Clear_Slot_JL(void*,std::uintptr_t);
void Reset_Map_Pair_JL(void* self); // 0x1404ad8e0
bool Erase_Element_28_JF_Entry(void* self, std::int32_t index);                                   // 0x1402e9ae0 (leaf_jf)
std::int32_t Vsprintf_Unbounded_14032f990_Entry(char* buffer, const char* format, void* arguments); // 0x14032f990 (leaf_it)
void Free_Named_Object_IZ_Entry(void* list, void* node);                                          // 0x140144c90 (leaf_iz)

// Entry points of this group that other groups reach through reimpl::call.
float Group_Float_Sum_JL(void* self, std::int32_t index);
std::int32_t Rounded_Group_Float_Sum_JL(void* self, std::int32_t index);      // 0x1402aba70
void* Find_Node_By_Key32_JL(void* self, void* out_slot, const void* key_slot); // 0x1402d3c10
void Log_Format_JL(const char* format, ...);                                  // 0x140327b10
std::uint64_t Owner_Id_Or_First_Flagged_JL(void* self, void* reference);      // 0x140331b70
std::uint32_t Find_I32_Value_By_Key_JL(void* self, std::uint32_t key);        // 0x140477b70
}  // namespace leaf

namespace leaf {void* Erase_Named_Timestamp_Node_JL(void*,void**,void*);}

namespace leaf {
// Existing native category-bounty maps at owner+120c0 and+12100.
float Find_Float_By_Key64_JL(void* self,std::uint64_t key);
float Find_Float_By_Key64_Second_JL(void* self,std::uint64_t key);
}
