#pragma once
#include <cstdint>
namespace leaf {
void Register_Ability_Finished_UO(); // 0x14001b280
void Register_Target_In_Range_UO(); // 0x14001cd30
bool Evaluate_Allied_Nearest_Object_UO(void* self,void* context,double* output); // 0x140731380
bool Load_Reference_Values_UO(void* self,void* reader,std::uint8_t* overall); // 0x140687400
bool Evaluate_Object_Type_Index_UO(void* self,void* context,double* output); // 0x14064ff50
std::uint32_t Load_Story_String_Values_UO(void* self,void* reader); // 0x14045b3b0
std::uint32_t Load_Story_String_List_UO(void* self,void* reader); // 0x14045bc20
void Dispatch_Ability_Finished_UO(void* self,std::uintptr_t unused,std::int32_t kind,void* event); // 0x14037d6d0
}
namespace leaf {
void* Select_Sound_Slot_UO(void* self,std::int32_t priority,std::int32_t* index); // 0x1402291f0
void* Find_Nearby_Faction_Cell_UO(void* self,const float* position,void* object); // 0x140511520
bool Evaluate_Faction_Name_UO(void* self,void* context,double* output); // 0x1406e0700
void Register_Player_Commands_UO(); // 0x14001da90
}
namespace leaf {
void Resize_Dual_Names_UO(void* self,std::int32_t count,std::uint8_t fill,std::uint8_t preserve); // 0x140304300
bool Attach_Target_In_Range_UO(void* self,void* target,std::uint32_t value); // 0x1403822e0
void Enable_Cull_Trees_UO(void* self,std::uint8_t enabled); // 0x1401b39f0
}
namespace leaf {
std::uint32_t Query_Spatial_Mask_UO(void* self,const void* rectangle,std::uint32_t excluded,std::uint32_t other_excluded); // 0x1406b2fb0
bool Query_Spatial_Point_UO(void* self,const float* point,std::uint32_t excluded); // 0x1406b3580
}
namespace leaf {
bool Evaluate_Related_Type_Names_UO(void* self,void* context,double* output); // 0x140732900
bool Evaluate_Type_Record_Match_UO(void* self,void* context,double* output); // 0x14065c4e0
}
namespace leaf {
void Parse_Gui_Frame_UO(void* self,void* parent,void* iterator); // 0x1401de1a0
void Parse_Gui_Pushbutton_UO(void* self,void* parent,void* iterator); // 0x1401de670
void Set_Story_Hero_Planet_Names_UO(void* self,std::int32_t kind,void* input); // 0x140466030
}
namespace leaf {
void Broadcast_Network_Setup_UO(void* self); // 0x140333ac0
void Append_Or_Finish_Pending_Group_UO(void* self,void* object); // 0x1403bd400
bool Advance_Hardpoint_Angles_UO(void* self); // 0x140381ff0
}
namespace leaf {
void Create_Object_Blob_UO(void* self,void* object); // 0x140719180
}
namespace leaf {
float Accumulate_Smuggling_Income_UO(void* self,void* player,void* map); // 0x1404b1950
}
namespace leaf {
bool Remove_And_Reset_Object_UO(void* self,void* source,void* object,std::uint8_t preserve); // 0x14037a8d0
}
namespace leaf {
void Queue_Visible_Terrain_Tasks_UO(void* self,void* view); // 0x14018ee70
}
namespace leaf {
void* Describe_AI_Object_Owner_UO(void* object); // 0x1405259d0
}
namespace leaf {
bool Find_Next_Archive_Or_Disk_File_UO(void* self,void* state,void* output); // 0x140218e40
}
namespace leaf {
void Collect_AI_Candidates_UO(void* self,void* request); // 0x1407287a0
}
namespace leaf {
std::uintptr_t Register_Combat_Object_UO(void* self,void* object); // 0x140608080
}
