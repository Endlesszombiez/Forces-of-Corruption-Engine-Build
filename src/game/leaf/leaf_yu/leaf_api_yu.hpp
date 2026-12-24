#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
void* Merge_Transformed_Meshes_YU(void* transforms,void* sources,void* height,std::uint8_t flag); // 0x14013ed30
std::uintptr_t Set_Particle_Color_YU(void* self,std::uint32_t color); // 0x140162350
std::uintptr_t Reset_Particle_Color_Curves_YU(void* self); // 0x140162510
std::uintptr_t Add_Named_Emitter_YU(void* self,const char* path); // 0x1401432b0
std::uintptr_t Update_Particle_Render_State_YU(void* self); // 0x140169a40
std::uintptr_t Set_Ability_Autofire_YU(void* self); // 0x1405d6cd0
bool Set_Particle_Property_YU(void* self,std::int32_t property,const void* value); // 0x1401616f0
void* Construct_Texture_Settings_YU(void* self); // 0x1401345f0
void Reset_Particle_Defaults_YU(void* self); // 0x140157600
void Draw_Ribbon_YU(void* self); // 0x140158da0
void Update_Swept_Bounds_YU(void* self); // 0x1405d8620
void Estimate_Selected_Production_YU(void* self); // 0x1406bfcf0
void Score_Production_Times_YU(void* unused,void* request); // 0x140725c50
bool Update_Movement_Turn_YU(void* self,std::uint32_t* result); // 0x140620190
void Handle_Graphics_Options_Event_YU(void* event); // 0x14007fd70
std::uint32_t Save_Task_State_YU(void* self,ChunkWriterClass* writer); // 0x14053c7f0
bool Load_Radar_Database_YU(void* self,const void* filename,std::uint8_t reuse); // 0x140359390
std::uintptr_t Copy_Particle_Definition_YU(void* self,void* source); // 0x1401604c0
std::uint32_t Build_Obstacle_Path_YU(void* self); // 0x140675240
void Update_Galactic_Summary_YU(void* self); // 0x140118bd0
}
