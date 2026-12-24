#pragma once
#include <cstdint>

namespace leaf {
void Destroy_Membership_Vector18_KM(void* self); // 0x1404f97d0
void Clear_Dword_Vector_Nodes_KM(void* unused, void* head); // 0x140503920
void* Delete_Reveal_Behavior_KM(void* self, std::uint32_t flags); // 0x140536ef0
void Destroy_Membership_Vector_KM(void* self); // 0x14053b380
void* Construct_AI_Planet_Build_Queue_KM(void* self, std::int32_t owner); // 0x14053b5c0
std::uintptr_t Remove_Planet_Build_Task_KM(void* self, void* task); // 0x14053b9b0
std::uint8_t Write_Global_Build_Tasks_KM(void* writer); // 0x14053cc90
void Destroy_Spawn_Squadron_Data_KM(void* self); // 0x14055c590
void Clear_Key_List_Nodes_KM(void* unused, void* head); // 0x14055ce50
void Clear_Nested_List_Nodes_KM(void* unused, void* head); // 0x14055cf10
float Apply_Shield_Damage_Effect_KM(void* unused, void* object, std::uintptr_t unused3, float value, void* source, const char* kind); // 0x14056ba20
void* Construct_Land_Path_Finder_KM(void* self); // 0x14059f960
void* Copy_String_Value_Range_KM(void* context, void* first, void* last, void* destination); // 0x1405a6000
std::uintptr_t Lookup_Key_Mask_KM(void* self, std::uint64_t key, std::uint32_t mask); // 0x1405a9af0
void* Destroy_Action_KM(void* self); // 0x1405e8f80
void* Gated_Vector_Member_KM(void* self, std::uint32_t index); // 0x14060f6c0
void* Consume_List_Fractions_KM(void* self); // 0x140612b00
void* Find_Entry_For_Object_KM(void* self, void* object); // 0x140612bd0
void* Construct_Slicer_Ability_KM(void* self); // 0x140618470
void Reserve_Records16_KM(void* self, std::uint64_t capacity); // 0x14061b3b0

// Public definition in leaf_jl.cpp (its group's header omits this entry).
void Linear_Interpolator_Destroy_JL(void* self); // 0x1402c7170
}
