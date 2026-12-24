#pragma once
#include "mesh_queries.hpp"
#include "terrain_tree.hpp"
#include <cstddef>
class alD3dTexture2D;
namespace engine::graphics {
// Views of the existing terrain, renderer and patch-tree ABI. These functions
// borrow their inputs; terrain/renderer construction is a separate lifetime.
struct Terrain_Query_Cell {std::int16_t Height;std::uint8_t Material,Flags;};
struct Terrain_Query_Material {std::byte Prefix[0x81];std::uint8_t Cover,Overlay,Reserved83;std::uint32_t Value;std::byte Tail[0x28];};
struct Terrain_Query_Data {
 std::byte Prefix[0x10];std::int32_t Width,Height;std::byte Gap18[8];Terrain_Query_Cell* Cells;
 std::byte Gap28[0x10];std::uint32_t* Colors;std::int32_t Has_Colors;std::byte Gap44[0x58];float Spacing,Inverse_Spacing,Height_Scale;
 std::byte GapA8[0x20];Terrain_Query_Material* Materials;std::byte GapD0[8];void* Renderer;
 std::byte GapE0[0x44];std::uint8_t Has_Alpha;std::byte Gap125[0xdb];float Water_Height;std::int32_t Water_Kind;
 alD3dTexture2D* Water_Texture;std::byte Gap210[0xc8];float Water_Alpha_Scale,Water_Alpha_Floor;
};
struct Terrain_Query_Patch {
 Terrain_Query_Data* Terrain;std::byte Gap08[0x28];std::int32_t X,Y;
 std::byte Gap38[0x70];float Center[3],Extent[3];std::byte GapC0[8];float (*Heights)[2];
};
struct Terrain_Query_Grid {
 void** VTable;Terrain_Query_Data* Terrain;std::int32_t Width,Height;std::byte Gap18[8];
 Terrain_Query_Patch** Patches;std::byte Gap28[0xf0];Terrain_Query_Tree* Tree;
};
static_assert(sizeof(Terrain_Query_Cell)==4&&sizeof(Terrain_Query_Material)==0xb0&&offsetof(Terrain_Query_Material,Overlay)==0x82);
static_assert(offsetof(Terrain_Query_Data,Water_Texture)==0x208);
static_assert(offsetof(Terrain_Query_Data,Water_Alpha_Scale)==0x2d8&&offsetof(Terrain_Query_Data,Water_Alpha_Floor)==0x2dc);
static_assert(offsetof(Terrain_Query_Data,Colors)==0x38&&offsetof(Terrain_Query_Data,Has_Colors)==0x40&&offsetof(Terrain_Query_Data,Has_Alpha)==0x124&&offsetof(Terrain_Query_Material,Cover)==0x81);
static_assert(offsetof(Terrain_Query_Data,Spacing)==0x9c&&offsetof(Terrain_Query_Data,Materials)==0xc8&&offsetof(Terrain_Query_Data,Renderer)==0xd8&&offsetof(Terrain_Query_Data,Water_Kind)==0x204);
static_assert(sizeof(Terrain_Query_Node)==0x40&&offsetof(Terrain_Query_Node,Left)==0x30);
static_assert(offsetof(Terrain_Query_Patch,Center)==0xa8&&offsetof(Terrain_Query_Patch,Heights)==0xc8);
static_assert(offsetof(Terrain_Query_Grid,Patches)==0x20&&offsetof(Terrain_Query_Grid,Tree)==0x118);
float Terrain_Height(void*,float,float);
void Terrain_Grid_Point(void*,std::int32_t,std::int32_t,float*);
bool Trace_Terrain_Patch(void*,std::int32_t,std::int32_t,void*,void*);
bool Trace_Terrain_Patch_Tree(void*,void*,void*,void*);
std::uint32_t Trace_Terrain_Grid(void*,void*,void*);
std::uint8_t Trace_Terrain_Segment(void*,const float*,const float*,void*);
bool Query_Ray_Plane(const void*,const void*,void*);
std::uint8_t* Terrain_Water_Query_Field() noexcept;
std::uint8_t Terrain_Water_Query_Enabled() noexcept;
std::uint32_t Terrain_Water_Material(void*);
}
