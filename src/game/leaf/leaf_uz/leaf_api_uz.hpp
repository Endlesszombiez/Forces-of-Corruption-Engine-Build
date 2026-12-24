#pragma once
#include <cstdint>
namespace leaf {
void Print_Collision_System_UZ(); // 0x1405057e0
bool Add_Connection_If_Missing_UZ(void* key,void* required,void* object); // 0x140208030
void* Assign_Texture_Extension_UZ(void* self,const void* source); // 0x140278280
void Play_Current_Environment_UZ(); // 0x14028ba60
std::uint32_t Report_Lua_Errors_UZ(void* state); // 0x140246dd0
}
namespace leaf {
void Print_Connection_Target_UZ(void* self); // 0x1406df410
std::uint32_t Parse_Named_Mask_UZ(void* self,const void* input,std::uint64_t* mask); // 0x14046e680
void Print_Active_Templates_UZ(void* self); // 0x1406bbac0
}
namespace leaf {
void Print_Statistic_Ratios_UZ(void* self); // 0x1405882d0
void Initialize_Scene_Layers_UZ(void* self); // 0x1404b1d60
void Update_Enabled_Label_UZ(void* self,const void* text); // 0x1401f1120
std::uintptr_t Update_Aligned_Label_UZ(void* self,const void* text); // 0x1401f2090
}
namespace leaf {
void Set_Load_Game_Title_UZ(std::int32_t index); // 0x14002b3d0
std::int32_t Bribe_Display_Amount_UZ(void* self,void* event);
void Update_Bribe_Display_UZ(void* self,void* event); // 0x1403e1500
}
namespace leaf {
std::uint32_t Read_Saved_Properties_UZ(void* self,void* input); // 0x140380cc0
void Update_Zoom_Transition_UZ(void* self,std::uint32_t time); // 0x1403c3bf0
}
namespace leaf {
void Update_Player_Tooltip_UZ(void* self,void* input); // 0x14006ed80
void Rebuild_Goal_List_UZ(); // 0x140107f00
}
namespace leaf {
void Rebuild_Lobby_Players_UZ(void* self); // 0x1402926c0
}
namespace leaf {
void Update_Black_Market_UZ(void* self); // 0x1403e5aa0
}
namespace leaf {
void Remove_Object_Subscriptions_UZ(void* self,void* source); // 0x1406ade90
}
namespace leaf {
bool Handle_Player_Transition_UZ(void* self,void* player,std::int32_t state,const void* name,const void* description); // 0x140335d00
}
namespace leaf {
float Draw_Tactical_Timer_UZ(void* self,float y); // 0x14003ce60
}
namespace leaf {
void Create_Object_Preview_UZ(void* self,void* output); // 0x14010ab40
}
namespace leaf {
std::uint32_t Create_Named_Dialog_UZ(void* self,const void* name,void* context,std::uint32_t position,std::uint8_t flag,float scale,std::uint8_t reverse); // 0x1401c1570
}
namespace leaf {
void Populate_Network_Options_UZ(); // 0x1400ce980
}
namespace leaf {
std::uint8_t Read_Configuration_UZ(void* self,const void* filename,std::uint8_t namesOnly,std::uint8_t valueOnly); // 0x1402c1270
}
namespace leaf {
void Update_Object_Collisions_UZ(void* self); // 0x140508170
}
