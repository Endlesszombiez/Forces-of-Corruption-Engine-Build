#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Dword_List_QM(void* self, void* result, const void* key); // 0x14055d020
void Destroy_Special_Ability_Data_QM(void* self); // 0x1405655e0
void* Insert_Signed_Packed_QM(void* self, void* result, const void* key); // 0x140584de0
std::uint32_t Load_Unsigned_Byte_Map_QM(void* reader, void* self); // 0x1405a8260
void Destroy_Trade_Route_Data_QM(void* self); // 0x1405c36f0
void* Delete_Fighter_Locomotor_QM(void* self, std::uint32_t flags); // 0x1405c8a80
bool Compare_Projected_Movement_QM(void* first, void* second); // 0x1405cf4a0
float Estimate_Travel_Time_QM(void* unused, void* object, void* destination); // 0x1405d05c0
void* Copy_Action_QM(void* self, const void* source); // 0x1405e8d00
void* Construct_Move_Action_QM(void* self); // 0x1405e9b50
void Set_Category_Object_QM(void* self, std::int32_t key, std::uint64_t value, std::int32_t priority); // 0x140615420
void Set_Category_Value_QM(void* self, std::int32_t key, float value, std::int32_t priority); // 0x140615550
bool Transfer_Category_Budget_QM(void* self, float amount, void* source, void* target); // 0x140615880
bool Spend_Plan_Budget_QM(void* self, float amount); // 0x14064adb0
float Movement_Alignment_Speed_QM(void* self, void* source, void* target); // 0x14067f590
void Register_Uppercase_Name_QM(const void* name, std::uint64_t value); // 0x14068b1f0
void* Copy_Record40_Range_QM(void* unused, void* first, void* last, void* destination); // 0x14068e900
void Copy_Record40_Range_In_Place_QM(void* unused, void* first, void* last, void* destination); // 0x14068e980
void Set_Object_Priority_QM(void* self, void* object, std::uint8_t positive, std::int32_t priority); // 0x1406bb570
void Set_Qword_Priority_QM(void* self, std::uint64_t key, std::uint8_t positive, std::int32_t priority); // 0x1406cadf0
void* Construct_Attack_Action_QM(void* self); // 0x14071e840
void* Construct_Special_Ability_Action_QM(void* self); // 0x14071f1d0
void Remove_Goal_From_Category_QM(void* self, void* const* goal_ref); // 0x1407227a0
std::uint32_t Save_Categorized_Goals_QM(void* self, void* writer, std::uint8_t mode); // 0x1407228c0
void* Create_Region_Target_Location_QM(void* self, void* source, std::int32_t index); // 0x1407253d0
} // namespace leaf
