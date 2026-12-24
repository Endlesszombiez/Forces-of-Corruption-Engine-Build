#include "game/render/particle_owner_dispatch.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::graphics {
const char* Particle_Group_Name() noexcept {static constexpr char name[]="alParticleGroup";static_assert(sizeof(name)==16);return name;}
const char* Emitter_Name(void* p) noexcept {return static_cast<char*>(p)+0xd8;}
const char* Particle_Group_Object_Name(void* p) noexcept {return static_cast<char*>(p)+0xec;}
std::uint32_t Emitter_Local_Bounds(void*,void* output) {
    // Exact13c610 stores; integer zero in EAX, no floating return promised.
    auto* p=static_cast<unsigned char*>(output);
    const std::uint64_t zero64=0;const std::uint32_t zero32=0;const float extent=0.01f;
    std::memcpy(p,&zero64,8);std::memcpy(p+8,&zero32,4);
    std::memcpy(p+12,&extent,4);std::memcpy(p+16,&extent,4);std::memcpy(p+20,&extent,4);
    return 0;
}
void Particle_Group_Local_Bounds(void* object,void* output) {
    auto* p=static_cast<unsigned char*>(object)+0x28c;auto* out=static_cast<unsigned char*>(output);
    // Six ordered dword copies, preserving overlap and arbitrary float bits.
    for(unsigned i=0;i<6;++i){std::uint32_t value;std::memcpy(&value,p+i*4,4);std::memcpy(out+i*4,&value,4);}
}
void Emitter_Queue() {} // Original13c600 is a single RET.
std::uint64_t Attach_Particle_Group(void* self,void* scene) {
    using Fn=std::uint64_t(*)(void*,void*,std::uint32_t);
    return (*static_cast<Fn**>(scene))[27](scene,self,1);
}
std::uint64_t Detach_Particle_Group(void* self,void* scene) {
    using Fn=std::uint64_t(*)(void*,void*,std::uint32_t);
    return (*static_cast<Fn**>(scene))[28](scene,self,1);
}
}
REIMPL_REPLACE(0x14013c610,engine::graphics::Emitter_Local_Bounds);
REIMPL_REPLACE(0x140172710,engine::graphics::Particle_Group_Local_Bounds);
REIMPL_REPLACE(0x14013cab0,engine::graphics::Emitter_Name);
REIMPL_REPLACE(0x140175f30,engine::graphics::Particle_Group_Object_Name);
REIMPL_REPLACE(0x14013c600,engine::graphics::Emitter_Queue);
REIMPL_REPLACE(0x140172750,engine::graphics::Attach_Particle_Group);
REIMPL_REPLACE(0x140172770,engine::graphics::Detach_Particle_Group);
