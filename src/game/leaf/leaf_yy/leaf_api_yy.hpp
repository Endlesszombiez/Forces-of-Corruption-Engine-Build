#pragma once
#include <cstdint>
namespace leaf {
void Clear_Script_Holder_YY(void* self); // 0x140488ab0
std::uintptr_t Set_Particle_Color_Curves_YY(void* self,std::uint32_t color,float time); // 0x1401620b0
void Prepare_Particle_Vertices_YY(void* self,void* camera,std::uint8_t advance); // 0x140162b50
void Append_Geometry_Reference_YY(void* self,void* source); // 0x140136fb0
void Set_Owner_Fleet_Idle_YY(void* self,std::uint8_t conditional); // 0x14062f5e0
std::uint32_t Save_Script_Records_YY(void* self,void* script,void* output); // 0x140256dc0
std::uint8_t Save_Command_References_YY(void* self,void* script,void* output); // 0x14057f4c0
void* Delete_Plan_Behavior_YY(void* self,std::uint32_t flags); // 0x1405f6940
void Reset_Material_Vector_YY(void* self); // 0x140139590
bool Check_Path_Length_YY(void* unused,void* object,const float* start,const float* end); // 0x140679e20
void Load_Effect_Parameters_YY(void* self,void* input); // 0x14018b310
void Update_Recharge_Labels_YY(void* self,std::int32_t index); // 0x14030f1a0
void Update_Tactical_Indicator_YY(void* self); // 0x1402ded90
void Update_Object_Recharge_YY(void* self,void* target); // 0x140316050
void Open_Fleet_Summary_YY(void* object); // 0x140114660
void Prepare_Nearby_Fleet_Conflict_YY(void* unused,void* attacker,void* planet); // 0x140569700
void* Produce_Object_YY(void* self,void* script,void* arguments); // 0x1406960e0
void Refit_Production_Categories_YY(void* self,float budget,void* object,void* counts,float divisor,std::int32_t multiplier,void* output); // 0x1406cdf60
void Update_Galactic_Radar_YY(void* self); // 0x1403ed800
void Select_Production_Candidates_YY(void* self); // 0x1406c3da0
bool Load_Model_Record_Map_YY(void* self,void* input); // 0x1404eb520
void Create_Planet_Rows_YY(void* self); // 0x1403d3790
void* Create_Wrapped_Text_YY(void* self,void* widget,void* text,void* output,const float* color,std::uint8_t trailing,std::int32_t x,std::int32_t tag,std::uint8_t adjust,std::uint32_t width); // 0x1402df0c0
}
