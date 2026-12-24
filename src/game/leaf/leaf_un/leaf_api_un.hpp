#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void Register_Special_Weapon_Online_UN(); // 0x14001b240
void Register_Current_Target_Destroyed_UN(); // 0x14001ccf0
bool Evaluate_Nearest_Enemy_UN(void* self, void* context, double* output); // 0x140731370
void* Clone_Vertical_Scrollbar_UN(void* self); // 0x1401ec830
void* Construct_Short_Map_Name_UTF8_UN(void* output, const char* path, std::int32_t limit); // 0x1400fb6c0
void Write_Profile_Tree_UN(const char* filename); // 0x140215ee0
}
namespace leaf {
void Parse_String_Configuration_UN(void* self, std::int32_t field, void* values); // 0x1404659a0
std::uint32_t Service_Player_File_Transfers_UN(); // 0x1400cc1a0
void Link_Named_Dependencies_UN(void* self); // 0x1406b7fa0
}
namespace leaf {
void Attach_Moving_Object_Signals_UN(void* self,void* target); // 0x1406affb0
void Find_Colliding_Entries_UN(void* self,std::int32_t kind,void* key_object,void* result); // 0x1405052f0
void Refresh_Owner_Label_UN(void* self,void* player,const std::wstring* text); // 0x140365150
}
namespace leaf {
void Collect_Selected_Bounds_UN(void* self,void* output); // 0x140055060
std::uintptr_t Handle_Evaluator_Signal_UN(void* self,std::uintptr_t pass_rdx,std::uint32_t event,void* data); // 0x140661b00
void* Compute_Object_Display_Color_UN(void* self,void* output); // 0x14053d600
}
namespace leaf {
std::uint32_t Count_Unique_Target_Objects_UN(void* self,void* type); // 0x1405fdfc0
void Initialize_Moving_Selection_UN(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140739200
void Destroy_Credit_Queues_UN(void* self); // 0x140496830
}
namespace leaf {
bool Evaluate_Entry_Position_Proximity_UN(void* self,void* context,double* output); // 0x14072e0f0
bool Copy_Adjusted_Current_Path_UN(void* unused,void* output); // 0x140676c10
}
namespace leaf {
void Post_Configured_Player_Records_UN(void* self,void* player,void* config,std::int32_t mode); // 0x140289a90
}
namespace leaf {
std::uint32_t Collect_Named_Type_Objects_UN(void* self,const void* names); // 0x14060fd30
}
namespace leaf {
void* Collect_Group_Objects_UN(void* self,void* key); // 0x1406c0100
}
namespace leaf {
void Collect_Loaded_Script_Filenames_UN(void* self,void* output); // 0x140252160
}
namespace leaf {
std::uint32_t Load_Object_Grid_UN(void* self,void* input); // 0x1404f9e10
}
namespace leaf {
void Process_Execute_Text_Request_UN(void* self,void* connection,void* input); // 0x14024e870
}
namespace leaf {
std::uint32_t Trigger_Random_Eligible_Event_UN(void* self,void* target,std::uint8_t force,std::uintptr_t pass_r9); // 0x14037d280
}
namespace leaf {
std::int32_t Write_Colored_Primitive_Vertices_UN(std::int32_t count,std::int32_t* next); // 0x14026f880
}
namespace leaf {
void Refresh_Three_Part_Widget_UN(void* self); // 0x1401e7b30
}
namespace leaf {
void Destroy_Special_Ability_Data_UN(void* self); // 0x14055da50
}
namespace leaf {
std::uint32_t Load_Named_Value_Maps_UN(void* input); // 0x1404e2a90
}
namespace leaf {
std::uint32_t Query_Moving_Ellipse_Collisions_UN(void* self,void* query,const float* start,const float* end); // 0x1406b24f0
}
namespace leaf {
void Refresh_Network_Diagnostics_UN(void* self); // 0x1400503d0
}
