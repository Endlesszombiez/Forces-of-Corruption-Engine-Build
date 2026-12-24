#pragma once
#include <cstdint>
namespace leaf {
bool Set_Interpolator_Source_TI(void* self, void* source, std::uintptr_t context, const void* values); // 0x14071ea20
void* Get_Task_Force_Label_TI(void* self, void* output); // 0x1405fc8d0
std::int32_t Initialize_Language_Codes_TI(); // 0x140014580
void Advance_Hero_Clash_TI(void* event); // 0x140322400
}
namespace leaf {
std::uint32_t Load_Spline_Points_TI(void* unused, void* input, void* version, void* output); // 0x140538b70
std::uint32_t Load_Script_Reference_TI(void* unused, void* input, void* name, void** reference, void* values); // 0x140589ab0
void Assign_Owned24_Range_TI(void* self, const void* first, const void* last); // 0x140366390
std::uintptr_t Set_Text_Editing_TI(void* self, std::uint8_t enabled); // 0x140352c90
}
namespace leaf {
bool Decode_Steam_Chat_TI(void* self, const std::uint8_t* input, std::uint64_t bytes); // 0x14006c820
std::uint32_t Register_Perception_Scripts_TI(); // 0x1404db5e0
bool Authorize_Executable_Firewall_TI(void* self); // 0x1402247c0
bool Remove_Production_Effect_TI(void* self, void* source, void* target); // 0x140708e40
}
namespace leaf {
bool Evaluate_Production_Balance_TI(void* self, void* input, double* output); // 0x140667750
struct Threat_Center { float X, Y; };
inline constexpr unsigned Max_Threat_Centers = 10;
void Find_Threat_Clusters_TI(void* unused, void* destination, void* input); // 0x1406a8eb0
}
namespace leaf {
void Cluster_Collision_Objects_TI(void* input, void* output); // 0x14043aac0
void* Format_Flag_Names_TI(void* self, void* result, std::int32_t flags); // 0x140510df0
bool Parse_Story_Dialog_TI(char* input, void* output); // 0x14047eac0
}
namespace leaf {
std::uintptr_t Setup_Text_Style_TI(void* self, void* context); // 0x140353f40
void Queue_Text_Message_TI(void* self, const void* input, const float* color, std::uint8_t priority, void* voice); // 0x1402dd630
}
#include <string>
namespace leaf {
void Populate_Wrapped_Dialog_TI(const char* name,const std::wstring* text,void* value); // 0x140091f10
std::uintptr_t Refresh_Player_Selection_TI(void* self); // 0x1405f5ab0
void Match_Production_Candidate_TI(void* unused,std::int32_t index,void* context); // 0x140728000
}
namespace leaf {
void Clear_Sound_Manager_TI(void* self); // 0x1402d7060
void Get_Archive_Member_Name_TI(void* self,std::int32_t id,std::int32_t member,void* output); // 0x140219b20
bool Apply_Production_Effect_TI(void* self,void* source,void* target); // 0x140708a80
bool Sabotage_Credit_Production_TI(void* self,void* source,void* target); // 0x1405b2450
}
namespace leaf {
void Render_Text_Control_TI(void* self); // 0x14034e280
}
namespace leaf {
bool Load_Serialized_State_TI(void* self,void* input); // 0x140447310
}
