#pragma once
#include "terrain_decal.hpp"
#include "render_task.hpp"
class alD3dTexture;
namespace engine::graphics {
struct Camera_Geometry;
struct Ribbon_Point {Decal_Position Position;std::uint32_t Segments;std::byte Reserved[0x1c]{};};
static_assert(sizeof(Ribbon_Point)==44);
class Terrain_Ribbon:public RefCountClass,public MultiLinkedListMember {
public:
 Terrain_Ribbon(const Terrain_Ribbon&)=delete;Terrain_Ribbon& operator=(const Terrain_Ribbon&)=delete;
 Terrain_Ribbon();~Terrain_Ribbon() override;void Destroy() override;
 static void* operator new(std::size_t);static void operator delete(void*)noexcept;
 void Set_Texture(alD3dTexture*);void Set_Texture_Name(const char*);
 alD3dTexture* Texture=nullptr;game_stl::String Texture_Name{};
 float Opacity=1,Reserved4c=0;void* Terrain=nullptr;
 std::uint8_t Enabled=1,Dead=0;std::byte Reserved5a[2]{};float Path_Width=12;
 float Width=1;std::int32_t Mode=0;float Fade_Start=0,Fade_End=1;
 float Speed=20,Time=0;std::int32_t Current=-1;float Corner_Radius=10;
 std::int32_t Vertex_Start=-1,Debug_Start=-1,Debug_Buffer=-1,Vertex_Buffer=-1,Index_Buffer=-1,Reserved94=0;
 game_stl::Vector<Ribbon_Point> Points{};
 game_stl::Vector<std::uint32_t> Colors{};game_stl::Vector<float> Times{};game_stl::Vector<std::uint8_t> Hidden{};
 game_stl::Vector<Decal_Position> Positions{},Normals{};
 float Bounds[6]{};std::uint8_t Visible=0;std::byte Reserved141[7]{};
};
static_assert(sizeof(Terrain_Ribbon)==0x148&&offsetof(Terrain_Ribbon,Texture)==0x20&&offsetof(Terrain_Ribbon,Opacity)==0x48&&offsetof(Terrain_Ribbon,Terrain)==0x50&&offsetof(Terrain_Ribbon,Dead)==0x59&&offsetof(Terrain_Ribbon,Mode)==0x64);
static_assert(offsetof(Terrain_Ribbon,Vertex_Start)==0x80&&offsetof(Terrain_Ribbon,Debug_Buffer)==0x88&&offsetof(Terrain_Ribbon,Vertex_Buffer)==0x8c&&offsetof(Terrain_Ribbon,Index_Buffer)==0x90&&offsetof(Terrain_Ribbon,Points)==0x98&&offsetof(Terrain_Ribbon,Colors)==0xb0&&offsetof(Terrain_Ribbon,Times)==0xc8&&offsetof(Terrain_Ribbon,Hidden)==0xe0&&offsetof(Terrain_Ribbon,Positions)==0xf8&&offsetof(Terrain_Ribbon,Normals)==0x110&&offsetof(Terrain_Ribbon,Bounds)==0x128&&offsetof(Terrain_Ribbon,Visible)==0x140);
std::int32_t& Terrain_Ribbon_Debug()noexcept;
float Terrain_Ribbon_Point_Opacity(void*,std::int32_t);
void Count_Terrain_Ribbon(void*,std::uint32_t* wide,std::uint32_t* narrow,std::uint32_t* indices,bool debug);
void Fill_Terrain_Ribbon_Debug(void*,bool debug);
void Emit_Terrain_Ribbon(void*,std::int32_t narrow,std::int32_t wide,std::int32_t indices,bool debug);
bool Terrain_Ribbon_Visible(void*,const Camera_Geometry&);
void Draw_Terrain_Ribbon(void*,bool debug,int quality);
void Initialize_Terrain_Ribbon_List(void* terrain);void Destroy_Terrain_Ribbon_List(void* terrain);
void Attach_Terrain_Ribbon(void* terrain,Terrain_Ribbon*);
bool Ribbon_Source_Requires_Quality(void* renderer)noexcept;
struct Terrain_Ribbon_Task {Render_Task Base;void* Renderer;std::int32_t Mode;std::uint8_t Debug,Quality,Reserved[2];};
static_assert(sizeof(Terrain_Ribbon_Task)==0x78&&offsetof(Terrain_Ribbon_Task,Mode)==0x70);
void* Construct_Terrain_Ribbon_Task(void*,const void* context,void* renderer,void* bounds,bool debug,int quality);
Terrain_Ribbon_Task* Queue_Terrain_Ribbon_Task(void* context,void* renderer,void* bounds,bool debug,int quality);
void Fill_Terrain_Ribbon_Task(void*,void*,std::int32_t narrow,std::int32_t wide,std::int32_t indices);
void Draw_Terrain_Ribbon_Task(void*,void* context);
}
