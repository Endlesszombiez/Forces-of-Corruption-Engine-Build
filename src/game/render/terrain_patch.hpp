#pragma once
#include "terrain_queries.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "ref_count.hpp"
#include <unknwn.h>
namespace engine::graphics {
struct Terrain_Height_Range {float Center,HalfHeight;};
// The legacy Vertices name denotes the layer index buffer at+0x18.
struct Terrain_Layer_Pass {std::int32_t Triangle_Count,Vertex_Count;std::byte Reserved08[8];std::int32_t Layer,Second_Layer;IUnknown* Vertices;RefCountClass* Texture;};
struct Terrain_Water_Pass {
 std::int32_t Rectangle[4];float Height;std::int32_t Vertex_Count,Triangle_Count;
 std::uint32_t Format,Stride;std::uint32_t Reserved;IUnknown* Vertices;IUnknown* Indices;
};
struct Terrain_Patch {
 Terrain_Query_Data* Terrain;void* Owner;std::int32_t Vertex_Count,Stride;std::uint32_t Format,Reserved1C;
 IUnknown* Vertices;IUnknown* Colors;std::int32_t OriginX,OriginY,TileX,TileY;
 Terrain_Layer_Pass* Base;Terrain_Water_Pass* Water;float MinV,MinU,MaxV,MaxU;
 std::uint8_t Geometry_Dirty,Layers_Dirty;std::byte Reserved62[6];
 foundation::OwnedTrivialVector<Terrain_Layer_Pass*> Passes,DualPasses;
 RefCountClass* Reference98;RefCountClass* ReferenceA0;float Center[3],Extent[3];
 foundation::OwnedTrivialVector<Terrain_Height_Range> Heights;std::uint8_t Dirty;
 Terrain_Patch()noexcept:Terrain_Patch(nullptr,nullptr){}
 explicit Terrain_Patch(Terrain_Query_Data* terrain,void* owner=nullptr)noexcept;
 ~Terrain_Patch();
 Terrain_Patch(const Terrain_Patch&)=delete;Terrain_Patch& operator=(const Terrain_Patch&)=delete;
};
static_assert(sizeof(Terrain_Layer_Pass)==0x28&&offsetof(Terrain_Layer_Pass,Vertices)==0x18&&offsetof(Terrain_Layer_Pass,Layer)==0x10&&offsetof(Terrain_Layer_Pass,Second_Layer)==0x14);
static_assert(sizeof(Terrain_Water_Pass)==0x38&&offsetof(Terrain_Water_Pass,Vertices)==0x28);
static_assert(sizeof(Terrain_Patch)==0xe0&&offsetof(Terrain_Patch,Passes)==0x68&&offsetof(Terrain_Patch,DualPasses)==0x80);
static_assert(offsetof(Terrain_Patch,OriginX)==0x30&&offsetof(Terrain_Patch,Center)==0xa8&&offsetof(Terrain_Patch,Heights)==0xc0&&offsetof(Terrain_Patch,Dirty)==0xd8);
void* Construct_Terrain_Patch(void*,void*,void*);
void Clear_Terrain_Patch(void*)noexcept;
void Destroy_Terrain_Layer_Pass(Terrain_Layer_Pass*)noexcept;
void* Initialize_Terrain_Water_Pass(void*)noexcept;
void Clear_Terrain_Water_Pass(void*)noexcept;
void Update_Terrain_Node_Height_Bounds(void*,void*);
void Update_Terrain_Patch_Heights(void*,const void*);
}
