#pragma once
#include "ref_count.hpp"
#include "multi_linked_list_member.hpp"
#include <cstdint>
namespace engine::graphics {
struct Shadow_Vertex {float Position[3];std::uint32_t Color;float UV[2];};
static_assert(sizeof(Shadow_Vertex)==24);
// alTerrainShadowBlob. Terrain and resource identity are borrowed; this object
// owns its generated vertex/index arrays and linked-list memberships.
class Terrain_Shadow_Blob:public RefCountClass,public MultiLinkedListMember {
public:
 Terrain_Shadow_Blob();
 Terrain_Shadow_Blob(const Terrain_Shadow_Blob&)=delete;
 Terrain_Shadow_Blob& operator=(const Terrain_Shadow_Blob&)=delete;
 ~Terrain_Shadow_Blob() override;
 void Destroy() override;
 void Set_Transform(const float*,float,const float*,float);
 void Build_Geometry();
 void Free_Geometry() noexcept;
 void Update_Color();
 static void* operator new(std::size_t);
 static void operator delete(void*) noexcept;
 void* Terrain=nullptr;std::int32_t Blend=0;
 std::uint8_t Active=1,Project=1,Padding2e[2]{};
 float Matrix[12]{},Inverse[12]{};
 float Maximum_Height=0;std::uint8_t Enabled=0,Padding95[3]{};
 float Size[2]{},Angle=0,Position[3]{},Opacity=0,ReservedB4=0;
 float Color[4]{1,1,1,1};float Extents[3]{},Center[3]{};
 std::int32_t Resource=0;std::uint8_t State=0,PaddingE5[3]{};
 Shadow_Vertex* Vertices=nullptr;std::uint16_t* Indices=nullptr;
 std::uint32_t ReservedF8=0,Packed=0;
 std::int32_t MinX=0,MaxX=0,MinY=0,MaxY=0,Vertex_Count=0,Index_Count=0;
 float Corners[4][3]{};
};
static_assert(sizeof(Terrain_Shadow_Blob)==0x148);
static_assert(offsetof(Terrain_Shadow_Blob,Terrain)==0x20&&offsetof(Terrain_Shadow_Blob,Blend)==0x28&&offsetof(Terrain_Shadow_Blob,Active)==0x2c);
static_assert(offsetof(Terrain_Shadow_Blob,Matrix)==0x30&&offsetof(Terrain_Shadow_Blob,Inverse)==0x60&&offsetof(Terrain_Shadow_Blob,Size)==0x98);
static_assert(offsetof(Terrain_Shadow_Blob,Color)==0xb8&&offsetof(Terrain_Shadow_Blob,Extents)==0xc8&&offsetof(Terrain_Shadow_Blob,Resource)==0xe0);
static_assert(offsetof(Terrain_Shadow_Blob,Vertices)==0xe8&&offsetof(Terrain_Shadow_Blob,Packed)==0xfc&&offsetof(Terrain_Shadow_Blob,Vertex_Count)==0x110&&offsetof(Terrain_Shadow_Blob,Corners)==0x118);
void Set_Shadow_Active(void*,std::uint8_t);
void* Construct_Terrain_Shadow(void*);
void* Destroy_Terrain_Shadow(void*);
void* Delete_Terrain_Shadow(void*,std::uint32_t);
}
