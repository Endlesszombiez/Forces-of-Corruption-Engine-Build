#pragma once
#include <cstdint>
namespace leaf {
bool Maximum_Default_Evaluations_WP(void* self,void* input,double* output); // 0x140669f20
bool Count_Default_Evaluations_WP(void* self,void* input,double* output); // 0x14066aa60
std::int32_t Initialize_Event_Log_Window_WP(); // 0x14001aa70
void Print_Instantiated_Goal_WP(void* self); // 0x140691970
void* Assign_Internet_Players_WP(void* self,const void* source); // 0x14002c550
float* Clamp_Target_Position_WP(void* self,float* position,void* source); // 0x1405835c0
std::uint32_t Push_Formatted_Script_Value_WP(void* state); // 0x14024c320
bool Find_Cached_Evaluation_WP(void* self,void* input,double* output); // 0x14064d740
bool Evaluate_With_Elapsed_Time_WP(void* self,void* input,double* output); // 0x14065aa20
void Draw_Pending_Primitives_WP(void* self,const float* const* matrix,std::int32_t buffer); // 0x140162a20
void Receive_Visibility_Signal_WP(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,void* data); // 0x1406dde60
void* Clone_Signal_Wrapper_WP(void* self,void* key); // 0x1402597e0
void* Create_Visibility_Conversion_WP(); // 0x140510120
void Announce_Lan_Host_Left_WP(void* player); // 0x1400b9ca0
std::uint32_t Evaluate_Faction_Ratio_WP(void* self,void* input,double* output); // 0x1407331a0
std::uint32_t Load_Gui_Texture_Definition_WP(void* self,void* cursor); // 0x1401c70d0
void Add_Threat_To_Grid_WP(void* self,void* input); // 0x140656a10
}

namespace leaf {
void Clear_All_Game_Modes_WP(void* self); // 0x14028d940
// Internal restore path. Only after End_Generation and before the new map.
void Clear_Drained_Modes_WP(void* self);
bool Count_Owned_Matching_Objects_WP(void* self,void* input,double* output); // 0x140735ef0
}

namespace leaf {
bool Load_Light_Database_WP(const char* filename); // 0x140488ec0
void Display_Corruption_Removal_Cost_WP(void* self,void* event); // 0x1403e1790
}

namespace leaf {
bool Load_Weather_Scenarios_WP(void* self,const void* filename,std::uint8_t update); // 0x140489660
}

namespace leaf {
bool Queue_Object_Construction_WP(void* self,void* building,void* type,void* player,std::uint32_t flags); // 0x1403fff70
}

namespace leaf {
std::uint32_t Compute_Group_Intercept_Frame_WP(void* self,void* input,void* target); // 0x1405cff60
}

namespace leaf {
void Refresh_Production_Buttons_WP(void* self); // 0x1403145c0
}

namespace leaf {
bool Load_Render_Definition_WP(void* object,void* input); // 0x14015f900
}
namespace leaf {
void Update_Timed_Tactical_Text_WP(std::uint32_t frame,std::int32_t lower); // 0x14044f420
}
namespace leaf {
void Generate_Random_Story_Plot_WP(void* object); // 0x1404bfdc0
}
namespace leaf {
float* Position_Formation_Orders_WP(void* self,float* output,void* input,void* settings); // 0x1405d2a60
}
