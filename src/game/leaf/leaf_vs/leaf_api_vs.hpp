#pragma once
#include <cstdint>
namespace leaf {
void* RefCount_Tree_Delete_VS(void* self,std::uint32_t flags); // 0x140242c20
void Set_Visibility_State_VS(void* self,std::int32_t index,std::uint8_t visible); // 0x140265ae0
void* Get_Configuration_Result_VS(void* self,const void* filename); // 0x1402c0f30
void* Destroy_Waypoints_VS(void* self,std::uint32_t flags); // 0x140537c60
void* Split_Patch_Tree_VS(void* self,const void* bounds); // 0x1401ba390
std::uint32_t Get_Type_Cost_VS(void* self,void* object); // 0x1403711c0
float Calculate_Type_Cost_VS(void* self,void* type,void* object); // 0x140400240
void Print_Script_Bindings_VS(void* self,void* value); // 0x14065a030
void Print_Plan_Bindings_VS(void* self,void* value); // 0x1406e2e90
void Print_Lua_Bindings_VS(void* self,void* value); // 0x140737790
}
namespace leaf {
std::int32_t Count_Type_Objects_VS(void* self,void* type,std::uint8_t all_players); // 0x140281df0
bool Dispatch_Object_Events_VS(void* self,void* object,void* argument); // 0x1402e68c0
bool Dispatch_Events_For_Selected_Type_VS(void* self,void* object,void* argument); // 0x1402e6110
void Delete_Matching_Files_VS(const char* directory,const char* extension,std::uint8_t recurse); // 0x1401bd760
std::uint32_t Load_Weighted_References_VS(void* self,void* script,void* reader); // 0x1406a3cc0
std::uint32_t Load_Lua_Vectors_VS(void* self,void* reader); // 0x140688ec0
std::uint8_t Load_Skeleton_VS(void* self,void* reader,void* script); // 0x140145ab0
void* Find_Or_Load_Font_VS(void* self,const void* name,std::int32_t height,std::uint8_t bold,std::uint8_t italic,std::uint8_t pixels,float stretch); // 0x140260cc0
}
namespace leaf {
void Clear_Named_Buttons_VS(void* self); // 0x1402fefc0
void Refresh_Build_Entries_VS(void* self); // 0x1403fd560
}
namespace leaf {
void Refresh_Selection_Controls_VS(void* self); // 0x1403e1b70
}
