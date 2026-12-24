#pragma once
#include <cstdint>
namespace leaf {
void Register_Ground_Conflict_Callback_UJ(); // 0x14001a170
void Register_Unit_Destroyed_Callback_UJ(); // 0x14001b2c0
void Register_Target_In_Range_Callback_UJ(); // 0x14001ce40
bool Find_Localized_Text_UJ(void* self,std::uint32_t key,void* output); // 0x1401fa450
bool Has_Available_Types_UJ(void* self,void* owner,void* entity); // 0x140619040
void* Delete_Tactical_Perception_Grid_UJ(void* self,std::uint32_t flags); // 0x1406536a0
void Append_Unread_Text_UJ(void* self,void* output,std::uint8_t* incremental,std::uint8_t* valid); // 0x140530e10
void Assign_Owned_Record_Vector_UJ(void* self,void* first,void* last); // 0x1401c9ab0
}

namespace leaf { std::int32_t Initialize_Animation_Names_UJ(); // 0x140015a80
}

namespace leaf {
float Evaluate_Path_Threshold_UJ(void* self,void* target,std::int32_t mode); // 0x140663810
void Draw_Full_Weight_Terrain_Edges_UJ(void* self); // 0x14067a5c0
void* Move_Lobby_Record_UJ(void* self,void* source); // 0x14007aa00
}

namespace leaf {
std::uint32_t Load_Story_Name_Lists_UJ(void* self,void* reader); // 0x14045a680
void* Find_Scoped_Value_UJ(void* self,const void* key); // 0x1405e5e20
bool Compute_Path_Travel_Time_UJ(void* self); // 0x140648e80
void Encode_Steam_Chat_Message_UJ(void* self,void* output); // 0x14006c650
void Capture_Screenshot_UJ(); // 0x140066670
void Resize_Environment_Vector_UJ(void* self,std::uint32_t count,std::uint8_t setCount,std::uint8_t preserve); // 0x140275520
}

namespace leaf {
void Merge_Compatible_Formations_UJ(void* self,void* other); // 0x1405d68c0
bool Evaluate_Matching_Object_Name_UJ(void* self,void* context,double* result); // 0x1406d9930
bool Evaluate_Required_Unit_Types_UJ(void* self,void* context,double* result); // 0x140668cd0
bool Evaluate_Contained_Category_Mask_UJ(void* self,void* context,double* result); // 0x1406da230
}

namespace leaf {
void Attach_Object_To_Perception_Grid_UJ(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406537d0
}

namespace leaf {
void* Make_Ability_Description_Key_UJ(void* self,void* output,std::uint32_t ability); // 0x14043eff0
void Broadcast_Lobby_Record_UJ(void* self,std::uint32_t update); // 0x1403336c0
}

namespace leaf {
void Parse_Story_Parameter_UJ(void* self,std::int32_t parameter,void* input); // 0x140466f40
}

namespace leaf {
std::uint32_t Load_Tactical_Perception_Grid_UJ(void* self,void* input); // 0x140657470
}

namespace leaf {
std::uintptr_t Append_Tooltip_Progress_Row_UJ(void* self,const void* label,float fraction,const void* value,const void* fillColor,const void* emptyColor); // 0x1403b11b0
}

namespace leaf {
void Append_Positioned_Text_UJ(void* self,void* output,const wchar_t* text,const float* position,float* color,void* secondary,std::int32_t count); // 0x1401f3650
}

namespace leaf {
std::uint32_t Load_Story_Dialog_Records_UJ(void* input); // 0x14047e340
}

namespace leaf {
std::uint32_t Build_Reachable_Path_Points_UJ(void* self); // 0x140677e40
}

namespace leaf {
void Connect_Path_Points_UJ(void* self,void* spatial,std::uintptr_t collisionContext); // 0x140678e80
}
