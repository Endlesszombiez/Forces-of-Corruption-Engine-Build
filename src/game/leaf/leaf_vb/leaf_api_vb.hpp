#pragma once
#include <cstdint>
namespace leaf {
bool Resolve_Enum_Thunk_VB(void* self,const void* text,std::uint32_t* value); // 0x1401dc260
void Remove_Inactive_Movement_Target_VB(void* self,void* target); // 0x1405d5130
void Set_Linked_Evaluator_Object_VB(void* self,void* next); // 0x140731f80
void Set_Nearby_Evaluator_Object_VB(void* self,void* next); // 0x1406ddfb0
void Set_Nearby_Child_Evaluators_VB(void* self,void* next); // 0x140661da0
void Initialize_Skirmish_Options_VB(); // 0x1400f0e90
void Initialize_Options_Dialog_VB(); // 0x1400d3090
}
namespace leaf {
std::uint8_t Load_Evaluator_System_Chunk_VB(void* self,void* input); // 0x1404df230
}
namespace leaf {
void Initialize_Tech_Tree_Dialog_VB(); // 0x14011da90
}
namespace leaf {
void Enumerate_Map_Headers_VB(void* self); // 0x14047cb40
}
namespace leaf {
void Open_Black_Market_VB(void* self,void* offers,std::uint32_t index,float scalar,void* active); // 0x1403c6680
}
namespace leaf {
bool Initialize_Audio_VB(void* self,std::int32_t language,std::uint8_t flag); // 0x14021c2f0
}
