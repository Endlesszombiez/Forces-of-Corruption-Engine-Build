#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Initialize_Vertex_Declarations_NR(); // 0x14017ba90
std::uint32_t Save_Command_Bar_State_NR(void* self, void* writer); // 0x140304c10
bool Find_Path_Intersection_NR(void* unused, void* object, void* other, void* path, float* distance); // 0x140441b60
bool Find_Ring_Position_NR(void* unused, void* search, float* output); // 0x140440f90
bool Moving_Paths_Intersect_NR(void* first, void* second, float seconds, float padding); // 0x140442540
bool Stage_Billboards_NR(void* self,const void* entries,unsigned count,int columns,
                         bool advance,bool encode_direction,void* output);
void Prepare_Particle_Render_Data_NR(void* self, std::int32_t index, void* camera, std::int32_t frame_columns, std::uint8_t advance, void* output); // 0x140168ac0
}
