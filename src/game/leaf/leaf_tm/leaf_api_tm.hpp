#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void Append_Global_String_TM(const char* text); // 0x14025d7b0
bool Queue_Path_Order_TM(void* self, const std::uint32_t* direction); // 0x14061e4b0
void* Lua_Get_Ratio_TM(void* self); // 0x14073d760
void* Delete_Grenade_Attack_Ability_TM(void* self, std::uint32_t flags); // 0x140700750
float Find_Best_Matching_Target_TM(void* self, void* source, void* candidates, void** result); // 0x1405e9300
void* Find_Or_Create_Action_Settings_TM(void* self, std::uint32_t key); // 0x1404d7610
}
namespace leaf {
void Release_Production_Reference_TM(void* unused, std::int32_t index, void* owner); // 0x140727b30
bool Get_Attachment_Matrices_TM(void* self, float* position, float* first, float* second); // 0x140385e70
void Generate_Dashed_Line_TM(void* self, float dash, float gap, float phase); // 0x140428dc0
void Copy_Description_Fields_TM(void* self, void* source); // 0x1406b6620
void Resize_Ambient_Entries_TM(void* self, std::uint32_t capacity, char set_count, char copy_old); // 0x140324460
}
namespace leaf {
void* Load_Archive_Member_TM(void* self,std::int32_t archive_id,const std::string* name,std::uint32_t* size,std::int32_t* index); // 0x140217b00
void Set_Loading_Image_TM(const char* name); // 0x1401099f0
void Reward_Reinforcements_TM(void* self); // 0x14045eca0
void Add_Object_Record_Id_TM(void* self,void* object,void* record); // 0x140504c90
}
namespace leaf {
bool Remove_Matching_Object_Effects_TM(void* self,void* source,void* target); // 0x140703600
std::uint32_t Read_Define_List_TM(void* unused,const char* filename,void* list); // 0x1401df960
}
namespace leaf {
std::uint32_t Load_Localized_String_File_TM(void* self,const char* filename,std::int32_t language); // 0x1401fabc0
}
namespace leaf {
std::uintptr_t Populate_Video_Options_TM(std::int32_t detail,void* settings,std::uint8_t defaults); // 0x140129470
}
namespace leaf {
void Update_Terrain_Shadow_Transform_TM(void* self,const float* position,float angle,const float* size,float opacity); // 0x14012f570
void Collect_Trade_Route_Summary_TM(void* self,void* output); // 0x14010a8e0
}
namespace leaf {
std::uint32_t Load_Story_Event_Fields_TM(void* self,void* reader); // 0x14045bd80
std::uint8_t Load_Multi_Object_References_TM(void* self,void* context,void* reader); // 0x14073b650
}
namespace leaf {
void Populate_Production_Teams_TM(void* unused,void* object); // 0x140726410
void Adjust_Target_Position_TM(void* self,const float* origin); // 0x1404f48a0
}
namespace leaf {
void Configure_Texture_Request_TM(void* self,const char* name,const char* source,std::uint32_t kind,std::uint8_t managed); // 0x140198ec0
}
namespace leaf {
void Create_Terrain_Line_Effects_TM(const float* from,const float* to,const float* color,void* output); // 0x14040fc50
void Update_Galaxy_Connection_TM(void* self,void* source,void* target); // 0x1407182d0
}
namespace leaf {
void Build_Graph_Components_TM(void* self); // 0x14050da90
}
namespace leaf {
void Render_Text_Button_Overlay_TM(void* self); // 0x14034f160
}
