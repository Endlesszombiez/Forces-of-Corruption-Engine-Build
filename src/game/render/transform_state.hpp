#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// Shared renderer transform state. The legacy camera/stage views alias this
// one owner so dirty flags, row matrices and transposed uploads stay coherent.
struct Transform_State {
    std::uint8_t Dirty[12];
    std::uint8_t Camera[0x308];
    std::uint32_t World_Rows[12],World_Upload[16],View[16],Projection[16];
    std::uint8_t Pad404[4];
    void* Context;void* Other_Context;
    std::uint32_t Stage_Mode[8],Stage_Rows[8][12],Stage_Upload[8][16];
    std::uint8_t Enabled,Pad7b9[3];
    std::uint32_t Matrices[7][16];
    std::uint8_t Pad97c[0x20],Dirty_Transforms,Use_Indices,Pad99e[2];
    std::uint32_t (*Upload)[16];
    void* Pointers[256];
};
static_assert(offsetof(Transform_State,World_Rows)==0x314);
static_assert(offsetof(Transform_State,World_Upload)==0x344);
static_assert(offsetof(Transform_State,View)==0x384);
static_assert(offsetof(Transform_State,Projection)==0x3c4);
static_assert(offsetof(Transform_State,Context)==0x408);
static_assert(offsetof(Transform_State,Stage_Mode)==0x418);
static_assert(offsetof(Transform_State,Stage_Rows)==0x438);
static_assert(offsetof(Transform_State,Stage_Upload)==0x5b8);
static_assert(offsetof(Transform_State,Matrices)==0x7bc);
static_assert(offsetof(Transform_State,Upload)==0x9a0);
static_assert(offsetof(Transform_State,Pointers)==0x9a8);
static_assert(sizeof(Transform_State)==0x11a8);
Transform_State& Transforms();
std::uint64_t Set_Texture_Stage_Transform(void* owner,int stage,std::uint32_t mode,const float* matrix);
void Set_World_Matrix(const std::uint32_t* values);
void Refresh_Particle_Activation(void* group);
std::uint8_t* Inverse_Basis_Dirty_Field() noexcept;
std::uint8_t* Render_Pass_Active_Storage() noexcept;
// Frame setup/teardown coordinates this flag with all readers, as in the
// recovered renderer. This is shared state, not a newly imposed thread policy.
template<class T> T* Render_Pass_Active_Field() noexcept {static_assert(sizeof(T)==1);return reinterpret_cast<T*>(Render_Pass_Active_Storage());}
template<class T,std::size_t Offset> T* Transform_Field() {
    static_assert(Offset<sizeof(Transform_State));
    return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Transforms())+Offset);
}
}
