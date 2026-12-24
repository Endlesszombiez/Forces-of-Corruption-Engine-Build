#pragma once
#include "terrain_decal.hpp"
#include "render_task.hpp"
#include "cubic_spline.hpp"
#include "mesh_object.hpp"
class alD3dTexture;
namespace engine::graphics {
using Spline_Sample=Cubic_Sample;
// Full recovered terrain track ownership; rendering borrows this same ABI.
class Terrain_Spline:public RefCountClass,public MultiLinkedListMember {
public:
 Terrain_Spline();~Terrain_Spline()override;void Destroy()override;
 Terrain_Spline(const Terrain_Spline&)=delete;Terrain_Spline& operator=(const Terrain_Spline&)=delete;
 static void* operator new(std::size_t);static void operator delete(void*)noexcept;
 void Set_Texture(alD3dTexture*);
 Cubic_Spline Curve;float Lifetime=10;std::int32_t Selected=-1;void* Terrain=nullptr;
 float Start=0;std::uint32_t Flags=7;float Height_Offset=0;std::uint32_t Padding104=0;
 Mesh_Collision_Data Collision{};Lit_Decal_Vertex* Vertices=nullptr;std::uint16_t* Indices=nullptr;
 std::uint32_t Vertex_Count=0,Index_Count=0;std::int32_t Narrow_Start=0,Wide_Start=0,Index_Start=0;
 std::uint32_t Narrow_Count=0,Wide_Count=0,Element_Count=0;
 std::int32_t Narrow_Buffer=0,Wide_Buffer=0,Index_Buffer=0,Spacing=50;
 std::int32_t Height_Mode=1;std::uint32_t Padding1ac=0;game_stl::Vector<float> Control_Widths{},Widths{};
 float Default_Width=20,Texture_Length=0,U_Speed=0,V_Speed=0,Matrix[12]{};alD3dTexture* Texture=nullptr;
 game_stl::String Texture_Name{};float Opacity=1;std::uint32_t Padding24c=0;
 game_stl::Vector<float> Alphas{};float First_Alpha=0,Last_Alpha=0;
 std::uint8_t Sampler_U=0,Sampler_V=0;std::byte Tail[6]{};
};
static_assert(sizeof(Terrain_Spline)==0x278&&offsetof(Terrain_Spline,Curve)==0x20&&offsetof(Terrain_Spline,Lifetime)==0xe8&&offsetof(Terrain_Spline,Selected)==0xec&&offsetof(Terrain_Spline,Terrain)==0xf0&&offsetof(Terrain_Spline,Flags)==0xfc&&offsetof(Terrain_Spline,Collision)==0x108&&offsetof(Terrain_Spline,Vertices)==0x168&&offsetof(Terrain_Spline,Narrow_Start)==0x180&&offsetof(Terrain_Spline,Narrow_Count)==0x18c&&offsetof(Terrain_Spline,Narrow_Buffer)==0x198&&offsetof(Terrain_Spline,Spacing)==0x1a4&&offsetof(Terrain_Spline,Height_Mode)==0x1a8&&offsetof(Terrain_Spline,Control_Widths)==0x1b0&&offsetof(Terrain_Spline,Widths)==0x1c8&&offsetof(Terrain_Spline,Default_Width)==0x1e0&&offsetof(Terrain_Spline,Matrix)==0x1f0&&offsetof(Terrain_Spline,Texture)==0x220&&offsetof(Terrain_Spline,Texture_Name)==0x228&&offsetof(Terrain_Spline,Alphas)==0x250&&offsetof(Terrain_Spline,Sampler_U)==0x270);
std::uint8_t& Terrain_Spline_Surface_Only()noexcept;
void Update_Terrain_Spline_UV(void*);
void Count_Terrain_Spline(void*,std::uint32_t* narrow,std::uint32_t* wide,std::uint32_t* indices,bool surface_only);
void Fill_Terrain_Spline(void*,int narrow,int wide,int indices,bool surface_only);
void Draw_Terrain_Spline(void*,bool surface_only);
void Initialize_Terrain_Spline_List(void*);void Destroy_Terrain_Spline_List(void*);void Attach_Terrain_Spline(void*,Terrain_Spline*);
struct Terrain_Spline_Task {Render_Task Base;void* Renderer;std::int32_t Mode;std::uint8_t Surface_Only,Reserved[3];};
static_assert(sizeof(Terrain_Spline_Task)==0x78);
void* Construct_Terrain_Spline_Task(void*,const void*,void*,void*,int mode,bool surface_only);
Terrain_Spline_Task* Queue_Terrain_Spline_Task(void*,void*,void*,int mode,bool surface_only);
void Fill_Terrain_Spline_Task(void*,void*,int,int,int);void Draw_Terrain_Spline_Task(void*,void*);
}
