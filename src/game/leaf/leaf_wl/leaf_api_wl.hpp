#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Destroy_Serviced_AI_System_WL(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14064c290
bool Average_Enemy_Default_Token_WL(void* self, void* source, double* output); // 0x140666de0
std::uint32_t Evaluate_Alternate_Request_Ratio_WL(void* self, void* request, double* output); // 0x14072de40
void* Construct_Mouse_Database_WL(void* self, void* cursor); // 0x140607720
void* Create_Produce_Object_WL(std::int32_t identifier); // 0x1406967c0
void* Create_AI_Template_WL(const void* name, void* cursor); // 0x140670e10
void Set_Model_Color_WL(void* self, const float* color, std::uint8_t force); // 0x140266040
void Reattach_Movement_Preview_WL(void* self, void* object, std::uint8_t restore); // 0x140626390
bool Object_Has_Threat_Threshold_WL(void* self, void* object); // 0x1402f9950
void Parse_Game_Constants_WL(void* self, void* cursor); // 0x1402c8790
std::uint32_t Garrison_Exit_Is_Unblocked_WL(void* self, void* object); // 0x1404445a0
void* Destroy_Task_Force_WL(void* self); // 0x1405f9440
void Update_Shadow_Selection_WL(void* self); // 0x1402a7190
void Update_Tractor_Beam_Command_WL(void* self, void* source); // 0x140710710
std::uint32_t Remove_Radar_Blip_WL(void* unused, void* script, void* arguments); // 0x1406a8bb0
void Detach_Unit_Effect_WL(void* self, void* target, void* source); // 0x1404f4690
bool Play_Screen_Movie_WL(void* self, const char* name, std::uint8_t loop); // 0x1402fc7a0
bool Filter_Target_Distance_WL(void* self, void** source, void** target, std::uintptr_t pass_r9, void* scale, float* distance); // 0x1403ef4c0
void Print_Parameter_Bindings_WL(void* self, void* state); // 0x1406e17b0
std::uint32_t Evaluate_Recharge_Time_WL(void* self, void* context, double* output); // 0x140667120
std::uint32_t Load_Movement_Class_Types_WL(void* self); // 0x140477c10
bool Load_Bink_Movie_Database_WL(void* self, const void* filename); // 0x140480560
}

namespace leaf {
bool Validate_Attack_Target_WL(void* self,void* target,float* range,std::int32_t* reason); // 0x140567c50
}

namespace leaf {
bool Has_Available_Production_WL(void* self,void* state,std::int32_t level); // 0x140593350
}

namespace leaf {
void* Construct_Campaign_Data_WL(void* self,void* cursor); // 0x1404ae110
}

namespace leaf {
void Reset_Interface_Resources_WL(void* self); // 0x1403027d0
}
