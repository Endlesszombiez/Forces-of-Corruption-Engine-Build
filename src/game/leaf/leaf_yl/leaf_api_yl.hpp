#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Render_And_Clear_Queued_Geometry_YL(void* self); // 0x140180d90
void Set_Fleet_Tether_Target_YL(void* self,void* fleet,void* target,std::uint8_t enabled); // 0x140435690
void Initialize_Mode_Visibility_YL(void* self); // 0x1403c05d0
void Retreat_For_Current_Mode_YL(); // 0x140346ae0
void Update_Player_Technology_YL(void* self,void* unused,void* technology,void* settings); // 0x140292590
void Apply_Owner_Model_Color_YL(void* self,void* owner); // 0x1405011c0
void Stop_Object_Special_State_YL(void* unused,void* object); // 0x140713d20
void Inspect_Object_YL(void* self); // 0x14010a7c0
void Detect_Graphics_Settings_YL(std::uint32_t* index,void* output); // 0x14025e740
std::uint32_t End_Cinematic_Cleanup_YL(); // 0x140541e20
void Update_Movement_Animation_YL(void* self); // 0x14062cf90
void Play_Turn_Animation_YL(void* self,void* from,void* to); // 0x14062bef0
bool Update_Movement_Path_State_YL(void* self,std::uint32_t* status); // 0x14061ff40
std::uintptr_t Read_Mesh_Indices_YL(void* self,void* reader); // 0x140189500
void Read_Mesh_Vertices_YL(void* self,void* reader); // 0x140189800
bool Create_Mesh_From_Vertices_YL(void* self,const void* vertices,std::int32_t count,const void* indices,std::int32_t index_count,void* source,std::uint8_t bounds); // 0x1401869c0
void Build_Grid_Buffers_YL(void* self); // 0x140190520
void Advance_Turn_Toward_Target_YL(void* self,const float* target,float* residual); // 0x140639bb0
void Initialize_Timed_Object_Animation_YL(void* unused,void* object); // 0x1405d6e40
bool Apply_Target_Teleport_Effect_YL(void* self,void* object,void* target); // 0x1406f7240
void Open_Skirmish_Buy_Dialog_YL(void* context,std::uint8_t flag,std::uint32_t category); // 0x1400eddd0
bool Set_Children_Cloaked_YL(void* self,std::uint8_t enabled); // 0x1403a3500
void Apply_Nearby_Reaction_Animations_YL(void* self); // 0x14062e040
void Start_AI_Build_Plan_YL(void* self); // 0x140648980
std::uint32_t Update_Reaction_Animation_YL(void* self,void* object,std::uint32_t frame); // 0x14062e570
void* Merge_Transformed_Meshes_YL(void* transforms,void* sources,void* height,std::uint8_t flag); // 0x140186c70
void Build_Terrain_Layer_Batch_YL(void* output,void* terrain,std::int32_t tile_x,std::int32_t tile_y,std::int32_t layer); // 0x1401b7f20
}
