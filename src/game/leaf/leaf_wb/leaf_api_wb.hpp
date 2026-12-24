#pragma once
#include <cstdint>
namespace leaf {
void Service_Global_Connection_Group_WB(); // 0x1402089e0
bool Ability_Five_Allowed_WB(void* self); // 0x140568e10
std::uintptr_t Face_Immediate_WB(void* self,void* script,void* args); // 0x140576110
std::uintptr_t Kill_Lua_Thread_WB(void* self,void* script,void* args); // 0x140255e40
std::uintptr_t Get_Global_Lua_Value_WB(void* self,void* script,void* args); // 0x140255880
bool Check_Pair_Grid_WB(void* self); // 0x140686e80
void Begin_Particle_Update_WB(void* self,float delta); // 0x140163a90
void Open_Component_Dialog_WB(void* self); // 0x1402f4e90
void Fade_Text_Buttons_WB(void* self,std::int32_t delta); // 0x1402f4ca0
void Attach_Build_Object_WB(void* self,void* object); // 0x140647df0
std::uint32_t Evaluate_Ratio_WB(void* self,void* input,double* output,const std::uint64_t* numerator,const std::uint64_t* denominator); // 0x1404de270
std::uint32_t Load_Byte_Curve_WB(void* self,void* reader); // 0x14016f740
void Print_Diagnostic_Node_WB(void* self,void* item); // 0x140475af0
void Copy_Minimap_Pixels_WB(void* self,const void* pixels,std::int32_t width,std::int32_t height); // 0x140268ca0
void Enable_Font_Items_WB(void* self,std::uint8_t enabled); // 0x140051ba0
bool Average_Matching_Evaluations_WB(void* self,void* input,double* output,std::uint32_t selector); // 0x140666df0
bool Sum_Matching_Evaluations_WB(void* self,void* input,double* output); // 0x140667fb0
bool Count_Matching_Evaluations_WB(void* self,void* input,double* output); // 0x14066af70
bool Maximum_Matching_Evaluations_WB(void* self,void* input,double* output,std::uint32_t selector); // 0x14066aa80
std::uintptr_t Flash_GUI_Component_WB(void* self,void* script,void* args); // 0x1406a7ad0
std::uintptr_t Add_Galactic_Force_WB(void* self,void* script,void* args); // 0x1406cd1a0
bool Find_Range_Escape_Angle_WB(void* self,void* target,float* output); // 0x1404c6e30
std::uint32_t Load_Binding_Tree_WB(void* self,void* reader); // 0x14064ddc0
std::uint32_t Apply_Type_Modifiers_WB(void* self,void* object,void* target); // 0x14070a3e0
bool Queue_Timed_Effect_WB(void* self,void* object,void* player,void* target); // 0x14070f510
void Apply_Graphics_Detail_WB(); // 0x14025d8e0
bool Dispatch_Attack_WB(void* self,void* target,std::int32_t id,std::uint8_t flag,std::int32_t mode,std::uint32_t extra,std::uint8_t bypass); // 0x14038d730
void* Construct_Text_Button_WB(void* self,void* owner); // 0x140349a20
}
