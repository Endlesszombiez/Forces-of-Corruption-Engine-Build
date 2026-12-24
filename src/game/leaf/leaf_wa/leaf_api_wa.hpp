#pragma once
#include <cstdint>
namespace leaf {
void* Construct_Music_Event_WA(void* self,void* cursor,std::int32_t kind); // 0x140521a80
bool Remove_Waypoint_Entry_WA(void* self,void* object); // 0x1405394e0
void Clear_Selected_Detail_WA(void* self); // 0x1403d2770
void Send_Selected_Ability_WA(void* self,std::int32_t index); // 0x1403d6540
bool Load_And_Attach_Skeleton_WA(void* unused,void* reader,void* script); // 0x140144270
void Play_Music_Name_WA(const char* name); // 0x140109840
bool Transfer_Named_Budget_WA(void* self,float amount,const void* name); // 0x1406939e0
std::uintptr_t Wrap_Text_Button_WA(void* self,const void* text,float maximum,std::int32_t width,void* output); // 0x140355090
bool Is_Selected_Object_At_Valid_Position_WA(void* self); // 0x140443400
bool Compare_Lua_Values_WA(void* unused,void* first,void* second); // 0x14024a100

std::uint32_t Evaluate_Weighted_Group_WA(void* self,void* input,std::uint32_t key,double* output); // 0x1406db260
bool Evaluate_Contained_Objects_WA(void* self,void* input,std::uint32_t key,double* output); // 0x1406e3a10
std::uint32_t Evaluate_Perception_Ratio_WA(void* self,void* input,double* output); // 0x140669110
std::uint32_t Is_Perception_Enemy_WA(void* self,void* target); // 0x1403f18c0
double Evaluate_Object_Mode_Perception_WA(void* self,void* object,std::uint64_t payload,std::uint8_t special); // 0x1405f2820
std::uint32_t Parse_Font_Attributes_WA(void* self,void* cursor,void* output); // 0x1401c53c0
void Detach_Unit_Effects_In_Radius_WA(void* self,void* source,void* target); // 0x1404f40c0
void Notify_Speech_Finished_WA(void* self,void* input); // 0x14032e290
void Cancel_Enabled_Unit_Abilities_WA(void* self,void* object); // 0x1404376f0
void Lua_Warning_WA(void* self,const char* format,...); // 0x140248620
void Rebuild_Region_Targets_WA(void* self); // 0x1406b8d80
void Collect_Static_Colliders_WA(void* script,void* arguments,void* output); // 0x1406a4ef0
std::uint32_t Remove_Type_Effects_WA(void* self,void* object,void* player); // 0x14070ad80
void Refresh_Credits_Balance_WA(); // 0x1400f03f0
void Initialize_Global_Effects_WA(); // 0x140189fa0
float Get_Ability_Cost_WA(void* self,std::uint32_t category,void* object); // 0x140374890
void* Collect_Masked_Sorted_Values_WA(void* self,std::uint32_t mask); // 0x1405a8fd0
std::uintptr_t Clear_Minimap_Pixels_WA(void* self); // 0x140269a30
}
