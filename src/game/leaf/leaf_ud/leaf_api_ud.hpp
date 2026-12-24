#pragma once
#include <cstdint>
namespace leaf {
void Register_Production_Failed_UD(); // 0x14001b220
void Register_Reached_System_UD(); // 0x14001cc00
void Draw_With_Render_State_UD(void* self,std::uint32_t index,std::int32_t pass_r8,std::int32_t pass_r9); // 0x14013d760
void Append_Text_Character_UD(void* self,std::int16_t value); // 0x14007eb30
bool Set_Modifier_If_Absent_UD(void* self,std::uint32_t kind,float value,const std::int32_t* index,void* key,const char* name,float duration); // 0x140536a70
const char* Get_Version_Description_UD(); // 0x14021d920
void Log_Random_Result_UD(void* self,std::int32_t low,std::int32_t high,std::uint32_t before,std::uint32_t after,std::int32_t result); // 0x1401ffdf0
}
namespace leaf {
void Reset_Particle_Parameters_UD(void* self); // 0x1401589a0
bool Cancel_Named_Object_Effect_UD(void* self,void* source,void* target); // 0x1406f2c20
std::uint32_t Load_State_Chunks_UD(void* self,void* context,void* reader); // 0x14073a9a0
std::uint32_t Evaluate_Enemy_Faction_UD(void* self,void* input,double* output); // 0x14065c280
}
namespace leaf {
void Serialize_Host_Options_UD(void* unused,void* pairs,void* options); // 0x140074d50
void Serialize_Player_Options_UD(void* unused,void* pairs,void* options); // 0x140074260
}
namespace leaf {
void Reset_Selection_Cache_UD(void* self); // 0x1406c3080
void Send_Local_Profile_UD(void* self,void* first,void* second,std::uint32_t option,std::uint32_t setting); // 0x140333f30
float Sum_Production_Income_UD(void* self,void* player,std::uint8_t consume); // 0x1404b16f0
}
namespace leaf {
void Rebuild_Scrollbar_UD(void* self); // 0x1401d4c80
void Rebuild_Vertical_Scrollbar_UD(void* self); // 0x1401ebf30
}
namespace leaf {
void Draw_Terrain_Line_UD(void* self,const float* start,const float* end); // 0x14067a960
void Draw_Postprocess_Quad_UD(void* self); // 0x1401b1e70
}
namespace leaf {
void Set_Story_Object_Counts_UD(void* self,std::int32_t kind,void* values); // 0x1404667e0
void Parse_Editbox_UD(void* parser,void* owner,void* iterator); // 0x1401dde20
void* Move_Player_Options_UD(void* self,void* source); // 0x14007b8b0
}
namespace leaf {
void Resize_Name_Record_Vector_UD(void* self,std::int32_t capacity,std::uint8_t activate,std::uint8_t preserve); // 0x140058600
void Cache_Draw_Text_UD(void* self,void* text,std::int32_t x,std::int32_t y,float* color); // 0x1403b1f50
std::uint32_t Reset_AutoResolve_UD(void* self); // 0x14060b570
}
namespace leaf {
std::uint32_t Load_Object_State_Chunk_UD(void* self,void* input,std::int32_t* reference_index,std::int32_t* reference_count); // 0x14041d170
}

namespace leaf {
void* Describe_Movement_Destination_UD(void* self); // 0x1405253a0
bool Find_Nearest_Matching_Distance_UD(void* self,void* script,double* distance,std::uint8_t relation); // 0x14072d000
}
