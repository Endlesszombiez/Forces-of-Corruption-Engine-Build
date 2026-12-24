#pragma once
#include <cstdint>
namespace leaf {
bool Select_All_Command_XN(); // 0x140037490
void Switch_Sides_Command_XN(); // 0x14001fb30
bool Load_Ability_Children_XN(void* cursor,void* output); // 0x140517990
void* Create_Personality_XN(void* cursor); // 0x14060f400
void Attach_To_Parent_XN(void* self,void* parent,std::uint32_t bone,const float* translation); // 0x14038d320
std::uint32_t Place_Formation_XN(void* self,std::uint32_t orders,std::uint8_t retry); // 0x14040eb90
void Move_Object_And_Children_XN(void* self,const float* destination); // 0x1403abb80
void Update_Spatial_Cell_Sizes_XN(void* self); // 0x1402af4f0
void Update_Modal_Effects_XN(void* self,float delta); // 0x14044bc90
bool Emit_Terrain_Decal_XN(void* self,const float* matrix); // 0x1405f0d40
bool Initialize_Distant_Camera_XN(void* self,void* mode,std::uint32_t id); // 0x1404a0830
bool Initialize_Model_Camera_XN(void* self,void* mode,std::uint32_t id); // 0x1404a23d0
bool Initialize_Target_Camera_XN(void* self,void* mode,std::uint32_t id); // 0x14049f880
bool Initialize_Flyby_Camera_XN(void* self,void* mode,std::uint32_t id); // 0x1404a6dd0
bool Initialize_Shake_Camera_XN(void* self,void* mode,std::uint32_t id); // 0x1404a0140
bool Initialize_Selected_Camera_XN(void* self,void* mode,std::int32_t view); // 0x1404a6790
bool Initialize_Chase_Camera_XN(void* self,void* mode); // 0x14049f370
bool Initialize_File_Camera_XN(void* self,void* mode,std::uint32_t id); // 0x1404a3b40
bool Initialize_Approach_Camera_XN(void* self,void* mode,std::uint32_t id); // 0x1404a26f0
void Network_Options_Message_XN(void* message); // 0x1400cfb70
}
