#pragma once
#include <cstdint>
namespace leaf {
bool Evaluate_Active_Player_Ability_Ratio_WT(void* self,void* input,double* result); // 0x14072de20
void* Delete_Collision_Secondary_WT(void* self,std::uint32_t flags); // 0x1405c6100
bool Hero_Speed_Less_WT(void* first,void* second); // 0x14041a060
void* Delete_Galactic_Task_Force_WT(void* self,std::uint32_t flags); // 0x1406cd110
bool Evaluate_With_Recent_Cache_WT(void* self,void* input,void** output); // 0x14065abc0
std::uint32_t Load_Galactic_Task_Force_WT(void* self,void* script,void* source); // 0x1406cebe0
float Invert_Spline_Arc_Length_WT(void* self,float distance); // 0x1402312e0
float Evaluate_Linear_Pair_Curve_WT(void* self,float time); // 0x1402c8660
void Set_Label_Id_Colors_WT(void* self,std::uint32_t id); // 0x1401e96e0
bool Initialize_Font_Manager_WT(void* self); // 0x140261280
void* Create_Sellable_Conversion_WT(); // 0x140370850
void* Create_Production_Queue_Conversion_WT(); // 0x1405e26b0
void* Create_Ability_Activation_Conversion_WT(); // 0x1405e42e0
void* Create_Map_Environment_Conversion_WT(); // 0x1405e8770
bool Transfer_Object_Effects_WT(void* self,void* source,void* destination,void* removePlayer,void* applyPlayer); // 0x14070b6e0
void* GUI_Component_Color_WT(void* self,void* script,void* input); // 0x1406a7520
bool Load_Black_Market_Items_WT(void* self,const void* filename); // 0x14048f5b0
std::uint32_t Load_AI_Template_File_WT(void* self,const void* filename,std::uint8_t reload); // 0x1404e90b0
bool Initialize_Console_WT(void* self); // 0x14007d100
bool Has_Overlapping_Mask_Object_WT(void* self); // 0x14039a620
void Create_Frame_Number_Text_WT(std::int32_t number); // 0x14044f9e0
void Service_Debug_Connections_WT(void* self); // 0x140250150
std::uint32_t Update_Tether_Model_WT(void* self,void* input,std::int32_t frame); // 0x1404352f0
void Select_Related_Objects_WT(void* self,void* input); // 0x14030da30
std::int32_t Determine_Object_Cursor_WT(void* self,void* input,const float* point,void* buildType,std::uint8_t* out,void* abilities,std::int32_t abilityId); // 0x1402ad280
}
