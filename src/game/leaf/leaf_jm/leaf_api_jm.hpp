#pragma once
// Leaf group jm: entry points of this group's routines. Object parameters are
// untyped; the definitions in leaf_jm.cpp cast them to their own layouts.
#include <cstdint>

namespace leaf {
void* Find_Int_Keyed_Value_JM(void* self, std::uint32_t key);                                          // 0x1405080d0
void* Find_Int_Keyed_Value_By_Object_JM(void* self, const void* object);                                     // 0x140538460
void* Move_Records_34_JM(void* first, void* last, void* destination);                                  // 0x14054e130
bool Find_Object_Keyed_Node_Flag_JM(void* self, void* object, std::uint64_t value, std::uint8_t flag);  // 0x1404d3c60
void* Find_Global_Name_Entry_JM(void* key);                                                            // 0x1404de190
void Detach_Cell_Element_JM(void* self, void* owner);                                                  // 0x1404f9d50
void Turn_Owner_Heading_JM(void* self, const float* position, float* heading);                         // 0x1405ad5a0
void Record_Index_Code_JM(void* self, std::int32_t index);                                             // 0x1404c0f40
float Choose_Tilt_Limit_JM(void* self, float angle);                                                   // 0x1404f5800
void Reset_Member_Block_JM(void* self);                                                                // 0x14052cad0
}  // namespace leaf
