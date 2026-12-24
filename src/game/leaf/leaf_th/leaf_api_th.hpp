#pragma once
#include <cstdint>
namespace leaf {
void* Delete_Special_Ability_Manager_TH(void* self,std::uint32_t flags); // 0x14037b4e0
void* Release_File_Textures_TH(void* self); // 0x1401e72f0
void Lock_Vertex_Ring_TH(std::int32_t count,std::int32_t* index); // 0x140180310
void Copy_Target_Name_TH(void* self,void* output); // 0x14060ea70
std::uint64_t Find_Name_Value_TH(void* self,const char* name); // 0x140144600
std::uint32_t Intersect_Unit_Movement_Masks_TH(void* self); // 0x1406ebc60
bool Remove_Matching_Object_Effects_TH(void* self,void* name,void* object); // 0x14070e140
void Resolve_Type_Names_TH(void* self); // 0x1402c79d0
void Append_Ribbon_Point_TH(void* self,const void* point); // 0x14015cbb0
}
namespace leaf {
void Complete_Drag_Selection_TH(void* self); // 0x1403de120
void Place_Selected_Campaign_Object_TH(void* self); // 0x1402ea380
void* Hit_Campaign_Panels_TH(void* self,const float* mouse); // 0x1403cd5f0
}
namespace leaf {
std::uintptr_t Set_Story_Target_Parameter_TH(void* self,std::int32_t kind,void* input); // 0x140463c90
void* Find_Compatible_Allied_Unit_TH(void* self,void* key,std::int32_t player,void* excluded); // 0x1402a8920
void Simplify_Path_Points_TH(void* self,void* points,void* output); // 0x1405a49c0
}
namespace leaf {
void Resize_Weather_Records_TH(void* self,std::uint32_t count,std::uint8_t activate,std::uint8_t preserve); // 0x140324910
void Resize_Registry_Records_TH(void* self,std::uint32_t count,std::uint8_t activate,std::uint8_t preserve); // 0x14033f280
void Parse_Contrast_Settings_TH(void* self,void* input); // 0x14066f0c0
void* Copy_Renderable_Mesh_TH(void* self,const void* source); // 0x14014bc80
std::uintptr_t Clear_Queue_Owner_TH(void* self); // 0x1402c1e30
}
namespace leaf {
bool Rebind_Packet_Handler_TH(void* self,void** source); // 0x140205de0
void Prepend_Story_Summary_TH(const char* name,std::uint32_t chapter,const void* a,const void* tag,void* value,std::uint8_t flagA,std::uint8_t flagB); // 0x14047dc70
}
namespace leaf {
bool Set_Named_Type_Flag_TH(void* self,void* type,const void* name,std::uint8_t flag); // 0x1404c62d0
std::uint32_t Collect_Changed_Files_TH(void* self,void* output); // 0x1404077c0
}
namespace leaf {
void Collect_Grid_Circle_TH(void* self,const float* center,float radius,void* output,std::uint8_t mark,std::uint8_t includeClear,std::uint8_t includeBlocked,std::uint8_t apply); // 0x1404c1000
void Clip_Polygon_Plane_TH(void* self,const float* plane); // 0x140152d60
}
namespace leaf {
void Compact_Resource_Collection_TH(void* self); // 0x140143960
}
