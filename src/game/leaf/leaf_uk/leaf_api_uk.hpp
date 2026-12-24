#pragma once
#include <cstdint>
namespace leaf {
void Register_Target_Owner_Callback_UK(); // 0x14001b180
void Register_Move_Finished_Callback_UK(); // 0x14001b300
void Replace_Story_Parameters_Forward_UK(void* self,const void* match,const void* replacement); // 0x14045e020
void Expire_Named_Object_Effect_UK(void* self,void* owner,void* object); // 0x1407151c0
void Set_Steam_Lobby_Integer_UK(void* unused,std::uint64_t lobby,const void* key,std::int64_t value); // 0x14006d830
std::uint32_t Launch_Steam_Mod_UK(void* self); // 0x140024750
void Ensure_Mod_Labels_UK(); // 0x14004f150
void Begin_Stealth_Effect_UK(void* self,void* object); // 0x1405931b0
void Set_Planet_Control_Visibility_UK(std::int32_t planet,std::uint8_t visible); // 0x14011cdc0
void Refill_Lua_Array_Pool_UK(); // 0x14024bb80
void Resize_Triple_Text_Array_UK(void* self,std::int32_t count,std::uint8_t fill,std::uint8_t preserve); // 0x140479d60
void Set_Movement_Mode_UK(void* self,std::int32_t mode); // 0x140568c80
void Update_Hero_Pair_Frame_UK(void* self,std::int32_t frame); // 0x1405daa20
bool Transport_Matches_Type_List_UK(void* self,void* script,double* result); // 0x140733500
bool Production_Matches_Type_List_UK(void* self,void* script,double* result); // 0x14065f3b0
std::uint32_t Load_Membership_State_UK(void* self,void* context,void* input); // 0x140739620
std::uint32_t Load_Story_Lists_UK(void* self,void* input); // 0x14045c1b0
void Log_Tree_Cull_UK(void* self); // 0x14020ed70
void Initialize_Goal_Blocks_UK(void* self); // 0x140693550
void* Get_Ability_Tooltip_Name_UK(void* self,void* output,std::uint32_t id); // 0x14043f6e0
void* Get_Object_Ability_Tooltip_Name_UK(void* self,void* output,std::int32_t index,void* object); // 0x14043f340
std::uint32_t Parse_AI_Template_Fields_UK(void* unused,void* cursor,void* category_output,void* goal_output); // 0x1406721c0
void Publish_Steam_Lobby_Options_UK(void* self); // 0x140077070
void Resolve_Target_State_UK(void* self,void* target); // 0x1406498f0
void Play_Environment_Music_UK(void* self,std::uint8_t force); // 0x14028f020
std::int32_t Update_Production_Modifiers_UK(void* self,void* object,std::int32_t* output); // 0x1403f6af0
void Create_Command_Line_UK(void* self,const float* start,const float* end,std::uint8_t dashed,float phase); // 0x14003e9e0
void Rebuild_Three_Part_Control_UK(void* self); // 0x1401eec40
std::int32_t Start_2D_Sample_UK(void* self,const void* filename,std::uint32_t id,std::uintptr_t pass_r9,float volume,std::uint8_t voice,std::int32_t priority,float pan,std::int32_t loops,float rate,float fade); // 0x140228750
void Refresh_Profile_Display_UK(void* self); // 0x140051d10
float Draw_Recharge_Timers_UK(void* self,float y); // 0x14003d2b0
std::uint32_t Update_Starship_Flight_UK(void* self,void* object,std::int32_t frame); // 0x1406236b0
std::uint32_t Apply_Battlefield_Modifiers_UK(void* self,void* object); // 0x1406f02c0
}

namespace leaf {
void Reset_Game_Constants_UK(void* self); // 0x1402c91c0
}
