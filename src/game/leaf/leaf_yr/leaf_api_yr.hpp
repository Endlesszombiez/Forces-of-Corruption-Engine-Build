#pragma once
#include <cstdint>
namespace leaf {
void Clear_Locomotor_YR(void* self,std::int32_t force); // 0x14062c970
std::uint32_t Upload_Mesh_YR(void* self); // 0x140189d60
std::uintptr_t Scale_Particle_YR(void* self,float scale,std::uint32_t flags); // 0x14015e8b0
std::uintptr_t Set_Particle_Size_YR(void* self,float size); // 0x140161b50
std::uintptr_t Set_Particle_Color_YR(void* self,std::uint32_t color); // 0x1401622a0
bool Set_Particle_Texture_YR(void* self,const char* name); // 0x140161c30
bool Set_Spawn_Dependency_YR(void* self,void* definition,std::int32_t which); // 0x140161210
void Set_Texture_Holder_YR(void* self,void* texture,const void* name); // 0x140134710
void Update_Particle_Detail_YR(void* self,std::uint32_t mode); // 0x140173610
void Team_Locomotor_Reset_YR(void* self,std::int32_t force); // 0x14062fad0
void Initialize_Mode_Managers_YR(void* self); // 0x14035cc10
void* Merge_Mesh_List_YR(void* objects,void* height,std::uint8_t flag); // 0x14014d570
void Draw_Particle_Geometry_YR(void* self); // 0x14014fd40
void Draw_Terrain_Batches_YR(void* self); // 0x140192a00
void Begin_Lobby_Request_YR(void* self,const void* name,std::int32_t mode,const void* password); // 0x140070cc0
void Notify_Owner_Change_YR(void* self,void* oldOwner,void* newOwner); // 0x140500e30
bool Sabotage_Starbase_YR(void* self,void* attacker,void* planet); // 0x1405b3b60
void Evaluate_Force_Conflicts_YR(void* self); // 0x1404e4850
bool Evaluate_Victory_YR(void* self,void* conditions,std::int32_t kind,std::int32_t player); // 0x140344710
}
