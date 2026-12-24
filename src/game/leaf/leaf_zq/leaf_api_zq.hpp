#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
bool Add_To_Group_ZQ(void* self,void* object); // 0x1404d3620
bool Add_Eligible_Object_ZQ(void* self,void* object); // 0x14068ece0
std::uint8_t Save_Plan_Group_ZQ(void* self,ChunkWriterClass* writer); // 0x140690840
std::int32_t Play_Selected_SFX_ZQ(); // 0x1400e8e20
void Set_Particle_Transition_ZQ(void* self,std::int32_t index,float value,float duration); // 0x140265a60
bool Advance_Weather_ZQ(void* self); // 0x1404690c0
}
namespace leaf {
void Update_List_If_Type_ZQ(void* unused,void* control,void* comparator,std::uint8_t update); // 0x1401c4b90
std::uint32_t Initialize_Plan_ZQ(void* self,void* plan,void* owner); // 0x1406c0d00
void Service_Tasks_ZQ(void* self); // 0x140526590
}
namespace leaf {
void Play_Selection_Move_ZQ(void* self,const float* point); // 0x1400442f0
void Play_Owned_Object_Move_ZQ(void* unused,void* object,const float* point); // 0x140044ba0
}
namespace leaf {
void Execute_Text_Command_ZQ(void* self); // 0x1404614a0
std::uint32_t Find_Path_Position_ZQ(void* self,const void* arguments,float padding,float* output); // 0x14067b4c0
}
namespace leaf {
std::uint8_t Apply_Formation_ZQ(void* self,void* objects,std::uint8_t bypass,std::uint8_t apply,std::uintptr_t unused,std::uint8_t deferred,std::uint8_t lights); // 0x1403bd840
}
namespace leaf {
void Receive_Scoring_Signal_ZQ(void* self,void* sender,std::uint32_t signal,void* payload); // 0x140486970
}
class ChunkReaderClass;
namespace leaf {
bool Load_Terrain_ZQ(void* self,ChunkReaderClass* reader); // 0x140132a30
}
namespace leaf {
void Compute_Neutralization_Costs_ZQ(void* self,void* records,void* player,void* object); // 0x1406171e0
}
namespace leaf {
float Set_Lead_Formation_ZQ(void* self,std::int32_t index,std::int32_t remaining,float radius,void* owner); // 0x1404fd5b0
}
namespace leaf {
void Mark_Object_Terrain_ZQ(void* self,void* owner); // 0x1404f88b0
}
