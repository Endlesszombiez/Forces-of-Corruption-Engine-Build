#pragma once
#include <cstdint>
namespace leaf {
bool Evaluate_Contained_Default_WI(void* self,void* input,double* output); // 0x1406e3a00
bool Average_Enemy_Default_WI(void* self,void* input,double* output); // 0x140666af0
void Format_Command_WI(void* self,const char* format,...); // 0x14001da40
void* Construct_Lua_User_WI(void* self,std::uint32_t type,std::uint8_t pool_safe); // 0x140249c20
bool Average_Matching_Evaluations_WI(void* self,void* input,double* output); // 0x14066aef0
void Refresh_Object_Ability_WI(void* self,std::int32_t ability,std::uint8_t reset); // 0x1403a97e0
void Destroy_Owned_Text_Buttons_WI(void* self); // 0x1402f4b50
void* Lua_Map_Subscript_WI(void* self,void* key); // 0x140485360
}
namespace leaf {
void Ensure_Learning_Diagnostics_WI(void* self); // 0x1405866a0
void Print_Diagnostic_Children_WI(void* self); // 0x140505200
void Sort_Symbols_Around_Center_WI(void* unused,void* input); // 0x1403dd450
std::uint32_t Load_Serialized_Block_WI(void* self,void* context,void* source); // 0x14071fcd0
float Get_Object_Scale_WI(void* self,void* object); // 0x1403749d0
}
namespace leaf {
void Post_Fleet_Move_Commands_WI(void* unused,void* destination,void* source,std::uint32_t value,void* target,std::uint8_t mode,void* extra); // 0x1403d51f0
bool Select_Owned_Object_WI(void* self,void* object,const float* screen); // 0x1403bd6f0
bool Attach_Company_WI(void* self,void* object,void* parent,void* fleet,bool (*release)(void*,void*));
bool Attach_Unowned_Object_WI(void* self,void* object,void* parent); // 0x1404f3bd0
std::uint8_t Evaluate_State_Ratio_WI(void* self,void* input,double* output,std::uint8_t enabled); // 0x140735040
}
namespace leaf {
std::uint32_t Collect_All_Free_Units_WI(void* self,void* script,void* arguments); // 0x1405fc040
void* Play_Lightning_Effect_WI(void* self,void* script,void* arguments); // 0x1406a5fc0
void Build_Mesh_Bounds_Tree_WI(void* self); // 0x140188ae0
}
namespace leaf {
std::uint32_t Prevent_AI_Usage_WI(void* self,void* script,void* arguments); // 0x14057ec40
void Copy_Shader_Directories_WI(void* source,void* destination); // 0x1401bd290
void* Create_Arrangement_Enum_WI(); // 0x1405dd790
void Refresh_Dialog_Localization_WI(void* self); // 0x1401c7690
}
namespace leaf {
std::uint32_t Collect_Target_Records_WI(void* self,void* input,void* output,void* owner,std::uint8_t requested); // 0x140615d20
std::uint8_t Add_Weighted_Object_Keys_WI(void* self,void* object,std::uint32_t mode); // 0x1406f1bc0
std::uint8_t Evaluate_Normalized_Sum_WI(void* self,void* context,std::uint32_t parameter,double* output); // 0x1406dc250
std::uint32_t Trace_Terrain_Grid_WI(void* self,void* ray,void* hit); // 0x14018f490
void Refresh_Minimap_Colors_WI(void* self); // 0x140359ae0
void* Choose_Nearby_Target_WI(void* self,void* object,float* best); // 0x140385190
std::uint32_t Parse_Xml_File_WI(void* self,const void* filename,std::uint8_t flag); // 0x1402397d0
bool Play_Movie_WI(void*,const char* name,std::uint8_t loop,void (*callback)(),std::uint8_t flag5,std::uint8_t flag6); // 0x14044d920
}
