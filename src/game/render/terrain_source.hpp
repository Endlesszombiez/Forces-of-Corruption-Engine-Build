#pragma once
#include "ref_count.hpp"
#include "particle_constants.hpp"
#include "terrain_material.hpp"
#include "terrain_shadow_resources.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
namespace engine::graphics {
class Texture_Cache;
struct Source_Materials {
 Terrain_Material_Vector Value;
 Source_Materials() noexcept {Initialize_Terrain_Material_Vector(&Value);}
 ~Source_Materials(){Destroy_Terrain_Material_Vector(&Value);}
};
// Full alTerrain owner. Rendering and chunk readers borrow this ABI.
class Terrain_Source : public RefCountClass {
public:
 explicit Terrain_Source(Texture_Cache&);
 ~Terrain_Source() override;
 void Destroy() override;
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 Terrain_Source(const Terrain_Source&)=delete;
 Terrain_Source& operator=(const Terrain_Source&)=delete;
 void Release_Owned();
 std::int32_t Width=0,Height=0;
 foundation::OwnedTrivialVector<std::uint32_t> Cells,Colors;
 foundation::OwnedTrivialVector<std::uint8_t> Normals;
 std::uint32_t Index_Count=0,Padding64=0;
 foundation::OwnedTrivialVector<std::uint8_t> Occlusion;
 std::uint8_t Dirty=1,Padding81[3]{};
 float Center[3]{0,0,50},Extents[3]{1000,1000,50},Spacing=20,Inverse_Spacing=.05f;
 std::uint32_t Height_Scale=0x3d480000,UnusedA8=0;
 float Origin[2]{},Scale=1;
 std::uint16_t FlagsB8=0;std::uint8_t FlagBA=0,PaddingBB[5]{};
 Source_Materials Materials;
 void* Renderer=nullptr;RefCountClass* Texture=nullptr;game_stl::String Name;
 float Distance=500,Detail=5,Detail2=5;std::uint32_t Flags114=0;
 void* Resource118=nullptr;std::uint32_t Flags120=0;std::uint8_t Flag124=0,Padding125[3]{};
 foundation::OwnedTrivialVector<RefCountClass*> Decals,Shadows;
 game_stl::Vector<Shadow_Extra> Extras{};
 Particle_Reference_List Tracks,Dynamic_Tracks;
 std::uint32_t Water_Height=0,Water_Enabled=1;
 alD3dTexture* Water_Textures[3]{};game_stl::String Water_Names[3];
 float Defaults[2][4]{{150,.05f,0,0},{150,.05f,0,0}};
 float Water_Colors[8]{1,1,1,1,1,1,1,1},Water_Parameters[4]{.5f,.5f,.5f,.5f};
 float Unused2D0=0,Water_Distance=10,Water_Speed=.1f,Unused2DC=0,Unused2E0=0;
};
static_assert(sizeof(Terrain_Source)==0x2e8);
#define TS_FIELD(f,o) static_assert(offsetof(Terrain_Source,f)==o)
TS_FIELD(Width,0x10);TS_FIELD(Cells,0x18);TS_FIELD(Colors,0x30);TS_FIELD(Normals,0x48);
TS_FIELD(Occlusion,0x68);TS_FIELD(Dirty,0x80);TS_FIELD(Spacing,0x9c);TS_FIELD(Materials,0xc0);
TS_FIELD(Renderer,0xd8);TS_FIELD(Texture,0xe0);TS_FIELD(Name,0xe8);TS_FIELD(Decals,0x128);
TS_FIELD(Shadows,0x140);TS_FIELD(Extras,0x158);TS_FIELD(Tracks,0x170);TS_FIELD(Dynamic_Tracks,0x1b8);
TS_FIELD(Water_Height,0x200);TS_FIELD(Water_Textures,0x208);TS_FIELD(Water_Names,0x220);
TS_FIELD(Defaults,0x280);TS_FIELD(Water_Colors,0x2a0);TS_FIELD(Water_Parameters,0x2c0);TS_FIELD(Unused2E0,0x2e0);
#undef TS_FIELD
void Terrain_Height_Bounds(void*,float*);
void* Delete_Terrain_Source(void*,std::uint32_t);
}
