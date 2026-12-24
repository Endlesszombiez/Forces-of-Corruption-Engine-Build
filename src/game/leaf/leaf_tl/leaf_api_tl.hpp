#pragma once
#include <cstdint>
namespace leaf {
void Lock_Vertex_Ring_TL(std::int32_t count,std::int32_t* index); // 0x14013d6c0
void Build_Box_Faces_TL(void* self,const float* box); // 0x14019a810
}
namespace leaf {
std::int32_t Initialize_Language_Names_TL(); // 0x1400146e0
void Set_Diagnostic_Mode_TL(void* self,const char* mode); // 0x14001faa0
void* Copy_D3d_Effect_Instance_TL(void* self,void* source); // 0x14018b170
bool Query_Target_Key_Count_TL(void* self,void* value,double* result); // 0x1406e0490
void* Get_Object_Player_TL(void* self,void* script); // 0x1405792e0
void* Consume_Cached_Result_TL(void* self); // 0x1406a1a50
void Collect_Selectable_Objects_TL(void* unused,void* source,void* output); // 0x140041780
}
namespace leaf {
std::uint32_t Load_Reference_Collection_TL(void* self,void* context,void* reader); // 0x1406c68e0
std::uint32_t Load_Nested_Reference_Collection_TL(void* self,void* context,void* reader); // 0x14069d630
std::uint32_t Load_Integer_Reference_Map_TL(void* reader,void* map); // 0x140240d40
void Assign_Owned_Records_TL(void* self,void* first,void* last); // 0x140366050
bool Limit_Concurrent_Connections_TL(void* self,void* candidate,const float* position); // 0x1402d3f80
}
namespace leaf {
std::uint32_t Set_Type_Enabled_Fraction_TL(std::int32_t type,float fraction); // 0x1405310b0
void Update_Named_Record_TL(void* self,std::int32_t kind,const void* first,const void* second); // 0x140446c90
std::uint32_t Load_Story_Record_TL(void* self,void* reader); // 0x14045b670
void Partition_Triangle_Indices_TL(void* unused,void* vertices,void* triangles,void* indices,void* split); // 0x1401a3cd0
}
namespace leaf {
void Draw_Offset_Ribbons_TL(void* self,void* descriptor,void* context); // 0x1401924a0
void* Collect_Key_Groups_TL(void* self,void* key); // 0x1406c0750
}
namespace leaf {
void Populate_Render_Buckets_TL(void* self,void* descriptor,std::int32_t* output); // 0x140190f00
void Resize_Weather_Records_TL(void* self,std::int32_t count,std::uint8_t activate,std::uint8_t preserve); // 0x140324bc0
}
namespace leaf {
void* Construct_Threat_Parameters_TL(void* self,void* context,void* parameters); // 0x1405a6110
void Batch_Quad_Vertices_TL(); // 0x14013ad10
}
namespace leaf {
void Dispatch_Story_Payload_TL(const char* name,std::uint32_t index,const void* objectName,const void* tag,std::uint8_t flag,void* value); // 0x14047e030
void Select_Control_Group_TL(void* self,std::int32_t group,std::uint8_t action,std::uint8_t append); // 0x140033900
bool Record_And_Apply_Effect_TL(void* self,void* target,void* second); // 0x14070d620
}
namespace leaf {
bool Add_Projected_Movement_TL(void* self,std::uint32_t value,std::uint32_t setting,const float* position,const float* direction,float speed,std::uint8_t preview); // 0x140420a40
}
namespace leaf {
void* Construct_Particle_Constants_TL(void* self); // 0x14019d200
}
namespace leaf {
void Load_License_Dialog_TL(); // 0x1400baf40
}
