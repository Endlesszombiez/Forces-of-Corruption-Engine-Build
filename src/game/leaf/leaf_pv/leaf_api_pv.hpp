#pragma once
#include <cstdint>
namespace leaf {
void Handle_Mouse_Pointer_Event_PV(void* event); // 0x1400c7000
void Compile_Shader_Paths_PV(void* self,const char* directory,const char* extension); // 0x1401bc520
void* Rasterize_Font_Text_PV(void* self,const void* text,std::uint32_t* width); // 0x140270500
void Release_Allocation_Table_PV(void* self); // 0x140516cd0
bool Different_Main_Faction_PV(void* unused,void* object,void* other); // 0x14048d900
bool Save_Options_PV(void* self,void* stream); // 0x14044c120
bool Save_Ranges_And_Bitsets_PV(void* self,void* stream); // 0x140664c00
bool Save_Asset_State_PV(void* self,void* stream); // 0x140132370
void Destroy_Land_Pathfinder_PV(void* self); // 0x14059fb60
void* Partition_Descending_Records_PV(void* result,void* first,void* last,std::uint8_t predicate); // 0x140520060
void Linearize_Curve_Runs_PV(void* self); // 0x1404241b0
void* Copy_Composite_State_PV(void* self,const void* source); // 0x14040d160
void Emit_Ribbon_Quads_PV(void* self,void* unused,const void* position); // 0x140159100
bool Update_Aiming_Bones_PV(void* self); // 0x140631210
void Build_Graph_Components_PV(void* unused,void* graph,void* output); // 0x14050d540
}
