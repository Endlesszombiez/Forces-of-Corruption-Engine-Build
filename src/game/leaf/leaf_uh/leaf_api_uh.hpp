#pragma once
#include <cstdint>
namespace leaf {
void Register_Hardpoint_Opportunity_Callback_UH(); // 0x14001b1a0
void Register_Unit_No_Threat_Callback_UH(); // 0x14001b320
void* Delete_Formation_UH(void* self, std::uint32_t flags); // 0x14040e070
bool Sum_Object_Income_UH(void* self, void* context, double* output); // 0x1406698f0
void Set_Steam_Metadata_Number_UH(void* self, std::uint64_t id, const void* key, double value); // 0x14006d900
std::uint32_t Launch_Mod_UH(const void* mod); // 0x1400245e0
std::uint32_t Load_Block_Status_UH(void* self, void* context, void* input); // 0x1406b0550
void Set_Planet_Row_UH(std::int32_t row, std::uint8_t visible); // 0x1401171d0
void* Describe_Object_List_UH(void* self, void* output); // 0x1405c6f60
}
namespace leaf {
void Set_Story_Object_Parameters_UH(void* self, std::int32_t which, void* input); // 0x140465cf0
void Replace_Story_Object_Parameters_UH(void* self, const void* match, const void* replacement); // 0x14045dcf0
std::uintptr_t Evaluate_Minimum_Cost_UH(void* self, std::uintptr_t context, double* output); // 0x14065e5e0
bool Evaluate_Group_Membership_UH(void* self, void* context, double* output); // 0x1406d9f80
void Apply_Object_Modifier_UH(void* self, void* source, void* target); // 0x140710280
void Initialize_Movement_Membership_UH(void* self); // 0x14073a650
}
namespace leaf {
bool Check_Path_Heading_UH(void* self, std::uint32_t* output); // 0x14063a560
void Ensure_Shadow_Blob_UH(void* self); // 0x140035280
void* Clone_IME_Editbox_UH(void* self); // 0x1401f3fd0
void* Get_Ability_Tooltip_Key_UH(void* self, void* output, std::int32_t index, void* object); // 0x14043ec50
}
namespace leaf {
std::uint32_t Parse_AI_Template_References_UH(void* self, void* cursor, void* plans, void* goals, void* categories); // 0x140672660
void Populate_Mouse_Pointer_List_UH(); // 0x1400c7130
}
namespace leaf {
void* Get_Hardpoint_Target_Angles_UH(void* self, void* output); // 0x140383650
bool Evaluate_Nearest_Object_UH(void* self, void* context, double* output, std::uint8_t allied); // 0x140730df0
bool Build_Object_Connection_Graph_UH(void* self); // 0x1403f1c10
}
namespace leaf {
void* Select_Filtered_Record_UH(void* self, std::uint32_t type_id, std::uint32_t category, std::int32_t field_a, std::int32_t min_b, std::int32_t min_c, const void* preferred, void* output_names, std::uint8_t flag, std::uint8_t exclude, std::uint8_t require); // 0x14047bf40
}
namespace leaf {
void Layout_Texture_Border_UH(void* self); // 0x1401e9c40
}
