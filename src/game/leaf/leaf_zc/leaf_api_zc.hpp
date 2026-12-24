#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Restore_Rendering_ZC(); // 0x14017a400
void Refresh_Base_Shield_ZC(void* self,void* object); // 0x14056ac00
bool Query_Object_History_ZC(void* self,void* object,const float* rectangle,float time); // 0x140538290
void Add_Tutorial_Arrow_ZC(void* self,void* source,void* target,const char* text,std::uint8_t follow,std::uint32_t value_a,std::uint32_t value_b); // 0x1402fd210
}
namespace leaf {
bool Has_Detectable_Object_At_ZC(const float* position); // 0x1404379a0
void* Destroy_Instantiated_Goal_ZC(void* self,std::uint32_t flags); // 0x140691840
void Update_Linked_Render_Transition_ZC(void* self); // 0x14062b6f0
}
class ChunkReaderClass;
namespace leaf {
void Send_Galactic_Destroyed_Event_ZC(void* self,void* object); // 0x140487b20
void Send_Tactical_Production_End_ZC(void* self,void* object,void* type,void* player); // 0x1404882a0
bool Load_Material_Records_ZC(void* self,ChunkReaderClass* reader,std::int32_t count); // 0x1401338b0
}
namespace leaf {
void* Add_Radar_Blip_ZC(void* self,void* script,void* parameters); // 0x1406a6ac0
void Handle_Summary_Dialog_Event_ZC(void* event); // 0x14009cfd0
bool Buy_Selected_Skirmish_Force_ZC(); // 0x1400f0920
}
namespace leaf {
void Destroy_Game_Object_Type_ZC(void* self); // 0x14036a070
}
class ChunkWriterClass;
namespace leaf {
std::uint8_t Save_Instantiated_Group_ZC(void* self,ChunkWriterClass* writer); // 0x1404d5250
}
namespace leaf {
bool Trim_Path_At_Obstruction_ZC(std::uintptr_t self,void* object,void* target,const float* destination); // 0x140685e10
}
namespace leaf {
bool Build_Single_Object_Path_ZC(void* self); // 0x140418d90
}
namespace leaf {
bool Add_Object_To_Instantiated_Group_ZC(void* self,void* object); // 0x1404d2c90
}

namespace leaf {
void Generate_Rotated_Formation_ZC(void* self,void* output); // 0x140643130
void Build_Ability_Tooltip_ZC(void* self,std::uint32_t ability,void* object,std::int32_t index,std::uint8_t alternate); // 0x1402f3e20
}
