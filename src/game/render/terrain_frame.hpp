#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
namespace engine::graphics {
struct Spline_Path_Point {float X,Y,Z;std::int32_t Segment_Count;float OffsetX,OffsetY,OffsetZ;std::byte Reserved[12];std::int32_t Kind;};
struct Spline_Path_Vector {float X,Y,Z;};
struct Spline_Lifetime_State {
 std::byte Prefix[0x50]{};void* Terrain=nullptr;std::uint32_t Reserved58=0;float Width=1;
 std::byte Gap60[12]{};float Lifetime=0,Speed=1,Time=0;std::int32_t Current=-1;std::byte Gap7c[0x1c]{};
 game_stl::Vector<Spline_Path_Point> Points{};game_stl::Vector<float> Values{},Times{};
 game_stl::Vector<std::uint8_t> Flags{};game_stl::Vector<Spline_Path_Vector> Positions{},Normals{};
 float Center[3]{},Extent[3]{};
};
static_assert(sizeof(Spline_Path_Point)==44&&offsetof(Spline_Path_Point,Kind)==40);
static_assert(sizeof(Spline_Lifetime_State)==0x140&&offsetof(Spline_Lifetime_State,Lifetime)==0x6c&&offsetof(Spline_Lifetime_State,Points)==0x98&&offsetof(Spline_Lifetime_State,Times)==0xc8&&offsetof(Spline_Lifetime_State,Positions)==0xf8&&offsetof(Spline_Lifetime_State,Normals)==0x110&&offsetof(Spline_Lifetime_State,Center)==0x128);
void Read_Terrain_Model_Scale_Rotation(const void*,void*,void*);
void Read_Terrain_Model_Translation(const void*,void*);
void Append_Spline_Path_Edge(void*,std::int32_t);
void Emit_Spline_Path_Corner(void*,std::int32_t);
void Emit_Spline_Path_Join(void*,std::int32_t,float*,float*);
void Update_Spline_Path_Bounds(void*);
void Rebuild_Spline_Path(void*);
void Advance_Spline_Lifetime(void*,float);
std::uintptr_t Update_Terrain_Renderer_Frame(void*,float);
}
