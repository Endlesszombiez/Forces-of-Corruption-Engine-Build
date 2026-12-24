#pragma once
#include <cstdint>
namespace leaf {
void Replace_Color_Key_YS(void* self,std::int32_t index,std::uint32_t color,float time); // 0x140162150
void Remove_Color_Key_YS(void* self,std::int32_t index); // 0x140162400
void Replace_Alpha_Key_YS(void* self,std::int32_t index,std::uint8_t alpha,float time); // 0x1401626b0
bool Set_Particle_Texture_YS(void* self,const char* name); // 0x140161cf0
void Issue_Global_Cursor_Target_YS(const float* mouse); // 0x140037900
std::uintptr_t Start_Mode_Thunk_YS(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1403b5e10
std::uintptr_t Render_Queued_Geometry_Thunk_YS(void* self); // 0x14013d3f0
void Open_Mode_Buy_Dialog_YS(); // 0x140036250
void Show_Kicked_Dialog_YS(void* context); // 0x140073160
void Update_Model_Light_YS(void* self); // 0x1403bbed0
void Render_Decal_Batches_YS(void* self,void** view); // 0x140191c00
void Read_Effect_Texture_YS(void* self,void* input); // 0x14018be00
void Bind_Effect_Textures_YS(void* self); // 0x1401afd40
bool Follow_Parent_Offset_YS(void* self,std::uint32_t* status); // 0x14062d190
std::int32_t Lua_Invoke_User_Function_YS(void* state); // 0x14024a570
bool Load_Spline_Mesh_YS(void* self,void* input); // 0x1401547a0
void Update_Fleet_Tether_YS(void* self,void* input,void* target); // 0x140569980
void Show_Story_Summary_YS(void* context,void* goals,const char* name,std::int32_t category); // 0x140107280
void* Construct_Terrain_Renderer_YS(void* self,void* terrain); // 0x14018e060
bool Advance_Path_Movement_YS(void* self); // 0x14063abe0
bool Find_Formation_Placement_YS(void* self,const float* center,const float* axis,const float* direction,std::uint8_t check_origin,std::uint8_t alternate,void* rectangles,void* ignored_objects,std::uint8_t force); // 0x14043d6a0
}
