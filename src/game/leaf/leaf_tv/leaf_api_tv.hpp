#pragma once
#include <cstdint>
namespace leaf {
void Issue_Selected_Order_Prepend_TV(void* self); // 0x1402fdcd0
void Draw_Vertex_Snapshot_TV(void* self); // 0x140188db0
void* Return_Enabled_Bool_TV(void* self); // 0x140511a20
void* Return_Last_Player_Bool_TV(); // 0x14069e6e0
void Snap_Object_To_Ground_TV(void* self,const float* position); // 0x14042d6a0
std::int32_t Initialize_Language_Names_TV(); // 0x140014860
void* Clear_Gadget_Render_Entries_TV(void* self); // 0x1401eb4e0
}
namespace leaf {
void* Return_Goal_Threshold_Bool_TV(void* self); // 0x140699eb0
float* Compute_Oriented_Rect_Bounds_TV(const void* self,float* result); // 0x14020dd40
}
namespace leaf {
std::uint8_t Initialize_Ability_Icons_TV(void* self); // 0x14043fab0
}
namespace leaf {
void Build_Box_Planes_TV(void* self,const void* box,const void* height); // 0x14019b6c0
}
namespace leaf {
void Load_Track_Data_TV(void* self,void* input); // 0x1401a2f50
void Refresh_Object_Weights_TV(void* self); // 0x1404098d0
void* Find_Affordable_Upgrade_Type_TV(void* unused,void* object,std::uint8_t first,float limit,float scale); // 0x1403f88b0
}
namespace leaf {
void* Clone_Checkbox_TV(void* self); // 0x1401f0a00
}
namespace leaf {
std::uint32_t Load_Tactical_AI_Owner_TV(void* self,void* input,std::uint8_t flag); // 0x1404b0750
std::uint32_t Load_Story_Text_TV(void* self,void* input); // 0x1404e6230
}
namespace leaf {
void* Format_Goal_Label_TV(void* self,void* output); // 0x1406c9df0
}
namespace leaf {
void Apply_Pending_Player_Names_TV(void* self); // 0x1404df960
}
namespace leaf {
void Apply_Ground_Transform_TV(void* unused,const float* position,const float* angles,void* renderable,const void* type); // 0x1403c0fb0
}
namespace leaf {
std::uint32_t Load_AI_Budget_TV(void* self,void* input); // 0x140613e90
}

namespace leaf {
std::uint32_t Load_Perception_Grid_List_TV(void* input,void** list); // 0x1406523f0
}

namespace leaf {
void Apply_Story_Unit_Unlock_TV(void* self); // 0x14045e8b0
}

#include <string>
namespace leaf {
void Populate_Wrapped_Dialog_Text_TV(const char* key,const std::wstring* text,void* style); // 0x1400d5d00
void Populate_Language_List_TV(); // 0x1401215a0
}

namespace leaf {
void Refresh_Image_Gadget_TV(void* self); // 0x1401f06f0
}

namespace leaf {
std::uint32_t Load_Build_State_TV(void* self,void* input); // 0x14053bf30
}

namespace leaf {
std::uint32_t Select_Weighted_Target_TV(void* self,void* target); // 0x1406aae80
}

namespace leaf {
bool Select_All_Of_Type_TV(void* self,void* type,std::uint8_t notify); // 0x14003a690
}

namespace leaf {
float* Find_Line_Position_TV(void* unused,float* output,void* object,const float* center,const float* direction,std::uint32_t mask,std::uint64_t ignored,void* exclusions); // 0x1405d0d90
}

namespace leaf {
void Set_Language_From_Steam_TV(void* unused,void* input); // 0x14006a480
}

namespace leaf {
void Offset_Path_To_Formation_TV(void* self,void* input,void* object,void* output); // 0x140413340
}

namespace leaf {
void Refresh_Lobby_Player_TV(void* self,std::uintptr_t unused2,std::int32_t dialog,std::int32_t slot,std::uint32_t mode,std::uintptr_t unused6,const std::uint8_t* used_colors); // 0x1401023d0
}

namespace leaf {
void Draw_Bounds_Lines_TV(void* self,const float* bounds,float height); // 0x140416ec0
}

namespace leaf {
void Partition_Fleet_For_Battle_TV(void* unused,void* input,void* selected,void* rejected,void* preferred_type,std::uint8_t prefer_pathfinder); // 0x1402bd500
}
