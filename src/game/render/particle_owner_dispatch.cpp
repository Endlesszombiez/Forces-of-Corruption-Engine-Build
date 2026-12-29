#include "game/render/particle_owner_dispatch.hpp"
#include "game/render/renderable.hpp"
#include "game/leaf/leaf_pm/leaf_api_pm.hpp"
#include "game/leaf/leaf_mx/leaf_api_mx.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include <array>
#include <algorithm>
namespace engine::graphics {
namespace {
template<class Fn>void* Code(Fn f){return reinterpret_cast<void*>(f);}
void* Delete_Emitter_Member(void* p,std::uint32_t f){return leaf::alEmitter_Delete_PM(static_cast<unsigned char*>(p)-0x10,f);}
void* Delete_Emitter_Cull(void* p,std::uint32_t f){return leaf::alEmitter_Delete_PM(static_cast<unsigned char*>(p)-0x20,f);}
void* Delete_Group_Member(void* p,std::uint32_t f){return leaf::alParticleGroup_Delete_QU(static_cast<unsigned char*>(p)-0x10,f);}
void* Delete_Group_Cull(void* p,std::uint32_t f){return leaf::alParticleGroup_Delete_QU(static_cast<unsigned char*>(p)-0x20,f);}
const std::array<void*,18>& Emitter_Table(){
    static const auto table=[] {
        std::array<void*,18> t;std::copy_n(Base_Renderable_Table(),t.size(),t.begin());
        t[2]=Code(leaf::alEmitter_Delete_PM);t[4]=Code(Emitter_Type_Identity);
        t[5]=Code(leaf::alEmitter_Clone_MX);t[6]=Code(Emitter_Name);
        t[7]=Code(leaf::Update_Emitter_Particles_SD);t[8]=Code(Emitter_Queue);
        t[10]=Code(Emitter_Local_Bounds);t[13]=Code(leaf::alEmitter_Attach_PM);t[14]=Code(leaf::alEmitter_Detach_PM);
        return t;
    }();return table;
}
const std::array<void*,18>& Group_Table(){
    static const auto table=[] {
        std::array<void*,18> t;std::copy_n(Base_Renderable_Table(),t.size(),t.begin());
        t[2]=Code(leaf::alParticleGroup_Delete_QU);t[4]=Code(Particle_Group_Type_Identity);
        t[5]=Code(leaf::Clone_Particle_Group_ZA);t[6]=Code(Particle_Group_Object_Name);
        t[7]=Code(leaf::Update_Particle_Group_YZ);t[8]=Code(leaf::Submit_Particle_Group_ZF);
        t[10]=Code(Particle_Group_Local_Bounds);t[13]=Code(Attach_Particle_Group);t[14]=Code(Detach_Particle_Group);
        return t;
    }();return table;
}
void Install(void* p,const std::array<void*,18>& primary,void* member,void* cull) {
    *static_cast<void***>(p)=const_cast<void**>(primary.data());
    *reinterpret_cast<void***>(static_cast<unsigned char*>(p)+0x10)=static_cast<void**>(member);
    *reinterpret_cast<void***>(static_cast<unsigned char*>(p)+0x20)=static_cast<void**>(cull);
}
}
void Install_Emitter_Tables(void* p) noexcept {
    static void* member[]={Code(Delete_Emitter_Member)};
    static void* cull[]={Code(Delete_Emitter_Cull),Base_Renderable_Cull_Table()[1]};
    Install(p,Emitter_Table(),member,cull);
}
bool Native_Particle_Group(const void* p) noexcept {
    return p && *static_cast<void* const* const*>(p)==Group_Table().data();
}
void Install_Particle_Group_Tables(void* p) noexcept {
    static void* member[]={Code(Delete_Group_Member)};
    static void* cull[]={Code(Delete_Group_Cull),Base_Renderable_Cull_Table()[1]};
    Install(p,Group_Table(),member,cull);
}
}
REIMPL_REPLACE(0x14013c9b8,engine::graphics::Delete_Emitter_Member);
REIMPL_REPLACE(0x14013c9c4,engine::graphics::Delete_Emitter_Cull);
REIMPL_REPLACE(0x140175d64,engine::graphics::Delete_Group_Member);
REIMPL_REPLACE(0x140175d70,engine::graphics::Delete_Group_Cull);
