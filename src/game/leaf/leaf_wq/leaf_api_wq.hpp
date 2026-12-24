#pragma once
#include <cstdint>
namespace leaf {
bool Average_Default_Matching_WQ(void* self,void* input,double* output); // 0x140667110
bool Average_Default_Owner_WQ(void* self,void* input,double* output); // 0x14066b1b0
bool Play_Credits_WQ(); // 0x1400942b0
void Start_End_Movie_WQ(); // 0x140094340
bool Parse_Text_List_WQ(void* parser,void* list,void* output); // 0x1401dff70
bool Evaluate_Resolved_Area_WQ(void* self,void* context,double* output); // 0x1406d5950
std::uint8_t Add_Object_Weights_WQ(void* self,void* object,void* filter); // 0x1406f1ab0
void* Construct_FOW_Reveal_WQ(void* self); // 0x1406a51b0
void* Delete_Tactical_AI_Manager_WQ(void* self,std::uint32_t flags); // 0x1405f4c30
}
namespace leaf {
void* Create_Reachability_Enum_WQ(); // 0x1405e70b0
void* Create_Action_Relevance_Enum_WQ(); // 0x1405e94a0
std::uintptr_t Write_Recording_Header_WQ(void* self,void* stream,const void* name); // 0x140057870
std::uintptr_t Draw_Tactical_Camera_WQ(void* self,float elapsed); // 0x1403bac70
}
namespace leaf {
void* Evaluate_Type_List_WQ(void* self,void* script,void* arguments); // 0x14069ade0
void Reset_Lobby_State_WQ(); // 0x1400cab70
void Populate_Goal_Category_Diagnostics_WQ(void* self); // 0x1406c8290
}
namespace leaf {
void Print_Parameter_Bindings_WQ(void* self,void* bindings); // 0x1406d6900
void Reassign_Lobby_Player_Slots_WQ(); // 0x1400baa60
void Refresh_Selectable_Types_WQ(); // 0x1400f0600
}
namespace leaf {
void Pop_Active_Mode_WQ(void* self,std::uint8_t record); // 0x14028f320
std::uint8_t Load_Goal_Directory_WQ(void* self,std::uint8_t update); // 0x1405e6c10
}
namespace leaf {
std::uint8_t Place_Objects_On_Grid_WQ(void* self,void* objects,std::uint8_t terrain,std::uint8_t apply,std::uint8_t single,std::uint8_t defer,std::uint8_t effects); // 0x1403bded0
void Advance_Formation_Movement_WQ(void* self); // 0x1405cbea0
}
namespace leaf {
std::uint8_t Load_Decal_Database_WQ(void* self,const void* filename); // 0x140470ef0
std::uint8_t Load_Trade_Route_Database_WQ(void* self,const void* filename,std::uint8_t update); // 0x140467740
}
namespace leaf {
void* Find_Best_Local_Threat_Center_WQ(void* self,void* script,void* arguments); // 0x1406a95e0
}
namespace leaf {
std::uint64_t Build_Region_Path_WQ(void* self,void* linked,void* output); // 0x1405a0550
}
namespace leaf {
std::uint8_t Load_Mouse_Database_WQ(void* self,const void* filename); // 0x14048b8a0
std::uint64_t Load_Faction_Database_WQ(void* self,const void* filename); // 0x140331d70
}
namespace leaf {
void Refresh_Battle_Panels_WQ(void* self); // 0x1403df8b0
}
namespace leaf {
void* Load_Category_Bitfield_WQ(const void* directory,const void* name); // 0x14046ad50
}
