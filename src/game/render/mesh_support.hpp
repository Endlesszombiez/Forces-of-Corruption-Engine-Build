#pragma once
#include "mesh_object.hpp"
#include "effect_instance_creation.hpp"
namespace engine::graphics {
bool Mesh_Has_Skin(const void*) noexcept;
std::int32_t Mesh_Bone_Count(const void*) noexcept;
std::uint32_t Mesh_Bone_Index(const void*,std::int32_t) noexcept;
const char** Alternate_Marker_Field() noexcept;
const char** LOD_Marker_Field() noexcept;
std::int32_t Parse_Mesh_Alternate(const char*) noexcept;
std::int32_t Parse_Mesh_LOD(const char*) noexcept;
const char* Gloss_Effect_Name(bool) noexcept;
HRESULT Create_Gloss_Effect(bool,const Effect_Load_Options&,bool may_load,alD3dEffectInstance**) noexcept;
void* Create_Gloss_Effect_Entry(bool);
struct Mesh_Submesh {RefCountClass* Mesh;RefCountClass* Effect;};
class Mesh_Submeshes {
public:
 Mesh_Submeshes() noexcept=default;
 virtual ~Mesh_Submeshes();
 Mesh_Submeshes(const Mesh_Submeshes&)=delete;Mesh_Submeshes& operator=(const Mesh_Submeshes&)=delete;
 Mesh_Submesh* Data=nullptr;std::int32_t Count=0;std::uint32_t Capacity=0;
};
static_assert(sizeof(Mesh_Submeshes)==0x18&&offsetof(Mesh_Submeshes,Data)==8&&offsetof(Mesh_Submeshes,Count)==0x10&&offsetof(Mesh_Submeshes,Capacity)==0x14);
void* Assign_Submesh(void*,const void*);
void Resize_Submeshes(void*,std::int32_t,std::uint8_t set_count,std::uint8_t copy_old);
void Clear_Submeshes(void*) noexcept;
}
