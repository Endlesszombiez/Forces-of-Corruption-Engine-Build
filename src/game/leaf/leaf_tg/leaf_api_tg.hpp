#pragma once
#include <cstdint>
namespace leaf {
bool Read_Steam_String_TG(void* unused, std::uintptr_t key, const void* name, void* output); // 0x14006da70
void* Return_Zero_State_TG(void* self); // 0x14073d6b0
void* Clone_IME_Locale_Indicator_TG(void* self); // 0x1401f8360
void Append_Global_String_TG(const char* text); // 0x14013e5f0
void Initialize_Identity_Matrices_TG(void* self, void* context); // 0x140694140
bool Add_Window_Swap_Chain_TG(void* window); // 0x140176bd0
}
namespace leaf {
void Assign_Owned40_Range_TG(void* self,void* first,void* last); // 0x140366530
bool Disconnect_Group_Signals_TG(void* self,void* object); // 0x1406ee5e0
void* Parse_New_Goal_Type_TG(void* name,void* cursor); // 0x1406b7c70
std::uint32_t Load_Target_Locations_TG(void* self,void* input); // 0x1406b93a0
bool Remove_Player_Key_Records_TG(void* self,void* player); // 0x14070d9b0
}
namespace leaf {
void* Assign_Wide_Entries_TG(void* self,void* other); // 0x1400c38d0
bool Format_Localized_Integer_TG(std::int32_t number,void* output); // 0x14022f780
bool Generate_Spaced_Rows_TG(const void* input,std::uint32_t count,void* output,void* bounds); // 0x14040f970
std::uint32_t Write_Texture_Map_TG(void* self,const void* filename); // 0x140239220
void* Describe_Name_And_Scope_TG(void* self,void* output); // 0x140613110
}
namespace leaf {
void Collect_Collision_Peer_Ids_TG(void* self,void* object,void* output); // 0x140505e10
bool Append_Player_Timed_Actions_TG(void* self,void* object,void* second); // 0x1406f9540
std::uint32_t Release_Linked_Values_TG(void* self); // 0x140174010
void Mark_Successor_Owner_TG(void* self,std::uint32_t index,void* type,void* source_object); // 0x1402b2cc0
void Replace_Story_Planet_Instances_TG(void* self); // 0x140460b30
}
namespace leaf {
void Generate_Curved_Path_TG(void* self,void* output,float radius,float scale,float angle,const float* start,const float* end); // 0x140505870
void Initialize_Collision_Grid_TG(void* self); // 0x14050ef60
}
namespace leaf {
void* Construct_Player_TG(void* self,const void* player_name); // 0x14027df90
}
namespace leaf {
void Gather_Object_Type_Information_TG(void* self,void* output); // 0x14010b0f0
}
namespace leaf {
void Refresh_Auto_Resolve_Forces_TG(); // 0x1400a8e40
}
namespace leaf {
bool Dispatch_Window_Input_TG(void* self,std::uint32_t kind,const float* point,std::int32_t key,std::uint32_t value); // 0x1401e2190
}
