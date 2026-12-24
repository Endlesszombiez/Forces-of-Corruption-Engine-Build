#pragma once
#include <cstdint>
namespace leaf {
void Print_Goal_Debug_Value_WF(void* self,std::uint32_t key,void* value); // 0x1406d5e50
void* Construct_Weather_Pattern_WF(void* self,void* cursor); // 0x1406b6e50
void Set_Static_Control_Localization_WF(const char* key); // 0x1401096e0
void* Create_Gloss_Effect_WF(bool skinned); // 0x14013e060
std::uint32_t Construct_Numbered_Patch_Tree_WF(void* self,std::int32_t width,std::int32_t height,float split); // 0x1401b9f50
bool Evaluate_Default_Group_WF(void* self,void* input,double* output); // 0x1406d9f70
bool Maximum_Default_Evaluations_WF(void* self,void* input,double* output); // 0x140669f10
}
namespace leaf {
void Update_Minimap_WF(void* self,bool complete); // 0x1402689c0
void Set_Minimap_Grid_WF(void* self,void* grid); // 0x140269db0
float* Scatter_Hardpoint_Target_WF(void* self,float* result,float scale,const float* point,std::uint64_t mask,std::uint32_t category); // 0x140381dc0
bool Hardpoint_State_Allows_Firing_WF(void* self,void* target); // 0x140384850
void Collect_Movable_Objects_WF(void* self,void* output); // 0x1404d3830
}
namespace leaf {
bool Evaluate_Ability_Ratio_WF(void* self,void* input,double* output,bool active); // 0x14072d620
bool Evaluate_Player_Ability_Ratio_WF(void* self,void* input,double* output,bool active); // 0x14072d8c0
bool Evaluate_Configured_Player_Ratio_WF(void* self,void* input,double* output); // 0x140735290
bool Normalize_Same_Sign_Evaluation_WF(void* self,void* input,double* output); // 0x14065cd80
bool Sum_Player_Matching_Evaluations_WF(void* self,void* input,double* output); // 0x14066b3c0
void Initialize_Particle_Origin_WF(void* self,const std::uint32_t* point); // 0x140168600
void Render_Particle_Vertices_WF(void* self,const void* camera); // 0x14016b260
}
namespace leaf {
float Spline_Arc_Length_WF(void* self,float start,float end); // 0x1402313b0
void* Any_Static_Collider_Flag_WF(void* self,void* script,void* arguments); // 0x1406a4d20
std::uint64_t Enable_GUI_Component_WF(void* self,void* script,void* arguments); // 0x1406a7960
}
namespace leaf {
void Print_Binding_Diagnostics_WF(void* self); // 0x14064d1d0
bool Remove_Player_Effects_WF(void* self,void* object,void* player); // 0x14070ba40
bool Cache_Callback_Evaluation_WF(void* self,void* input,const double* result,std::uint32_t key); // 0x14064d990
void* Create_Edge_Annotation_Conversion_WF(); // 0x1405e2a60
void Parse_Hardpoint_XML_WF(void* self,void* cursor); // 0x1405401d0
}
namespace leaf {
void Sort_Descending_Objects_WF(void* first,void* last,std::int64_t budget,std::uint8_t tag); // 0x140185000
void Push_Script_Value_WF(void* state,void* value); // 0x140247700
}
namespace leaf {
std::uint32_t Fix_Faction_Mismatch_WF(void* self,std::int32_t faction,void* excluded,std::int32_t excludedSlot); // 0x140334660
void Update_Ability_Buttons_WF(void* self,void* entry,bool hidden); // 0x1403eb200
}
