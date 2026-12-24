#pragma once
#include <cstdint>
namespace leaf {
void Set_Graphics_Override_WE(std::uint8_t enabled); // 0x14025fd00
bool Maximum_Default_Evaluations_WE(void* self,void* input,double* output); // 0x140669f30
void Set_Particle_Inputs_WE(void* self,const std::uint32_t* first,const std::uint32_t* second,float input); // 0x140168770
void Resize_And_Update_Height_WE(void* self,const void* input); // 0x1401b7330
void Print_Scored_Node_WE(void* self); // 0x1404dbf10
void* Construct_Movie_Definition_WE(void* self,void* cursor); // 0x1405db4f0
void Remove_Tasks_For_Key_WE(void* self,void* key); // 0x1404d5150
}
namespace leaf {
void Update_Global_Movie_WE(); // 0x14044e2f0
void Print_Diagnostic_Items_WE(void* self); // 0x1406111f0
std::uint32_t Apply_Effect_By_Mode_WE(void* self,void* object,void* target); // 0x14070a340
std::uint8_t Transfer_Type_Effects_WE(void* self,void* object,void* target,void* previous,void* next); // 0x14070aa20
void Colorize_Child_Materials_WE(void* self,const float* color); // 0x140266480
std::uint32_t Evaluate_Selector_Ratio_WE(void* self,void* request,double* output,std::uint32_t numerator,std::uint32_t denominator); // 0x14066a730
std::uint8_t Evaluate_Context_Ratio_WE(void* self,void* request,double* output,std::uint8_t alternate); // 0x14072e7d0
bool Fraction_Equal_Evaluations_WE(void* self,void* request,double* output,std::uint32_t firstSelector,std::uint32_t secondSelector); // 0x140669f60
std::uint8_t Evaluate_Copied_Context_WE(void* self,void* request,std::uint32_t selector,std::uint32_t parameter,double* output); // 0x1406dc6b0
}
namespace leaf {
void Sort_Dynamic_Objects_By_Distance_WE(void* self,void* vector,void* origin); // 0x1403fefc0
float Select_Production_Within_Budget_WE(void* self,float budget); // 0x1405f7d40
void Parse_Mouse_Database_WE(void* self,void* cursor); // 0x140607770
std::uint32_t Load_Saved_Value_Vector_WE(void* self,void* context,void* reader); // 0x140512240
}
namespace leaf {
void Sort_Float_Key_Pointers_WE(void** first,void** last,std::int64_t ideal,std::uint8_t predicate); // 0x140211290
void Sort_Descending_Records_WE(void* first,void* last,std::int64_t ideal,std::uint8_t predicate); // 0x140520740
void Update_Fleet_From_Object_WE(void* self,void* object,void* target,std::uint8_t raid); // 0x1403df2e0
void Attach_Team_Member_WE(void* self,void* owner,void* member); // 0x140430d90
void* Construct_Text_Crawl_WE(void* self,void* cursor); // 0x1405d8b20
}
namespace leaf {
std::uint8_t Matches_Owner_Filter_WE(void* self,void* target); // 0x1403f2510
void* Evaluate_Lua_Bit_Results_WE(void* self,void* script,void* wrapper,void* request,void* arguments); // 0x14069b670
float Score_Build_Plan_WE(void* self,std::int32_t index,void* plan); // 0x140727d30
}
namespace leaf {
std::int32_t Choose_Movement_Animation_WE(void* self,float* parameter,float* duration,std::uint32_t* flags,float* frame); // 0x14062c420
void Create_Predicted_Path_WE(void* self,void* object,void* route); // 0x14053a900
}
namespace leaf {
void Update_Sell_Button_WE(void* self); // 0x140310e40
}
namespace leaf {
void Initialize_Lan_Lobby_WE(); // 0x1400b1240
}
