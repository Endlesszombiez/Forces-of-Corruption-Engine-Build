#include "game/behaviors/simple_j/planetary_behavior.hpp"
#include "game/leaf/leaf_ma/leaf_api_ma.hpp"
#include "game/behaviors/planetary_runtime.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "core/hook.hpp"
#include <new>
#include <stdexcept>
#include <string>
namespace behaviors {
namespace {
// Target identities below are provenance metadata for SHA256 07daeeaec9d1e751383b1db3f5847b6c66f68785440a6c52c87b85f723d018a4.
constexpr std::array<std::uintptr_t,26> PrimaryTargets{0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x1403f9470ull,0x14017dc70ull,0x14018ceb0ull,0x1403fe1b0ull,0x1403f7450ull,0x1403f8a90ull,0x1403fa0f0ull,0x1403fb000ull,0x1403f8100ull,0x14018cfa0ull,0x1403f7b70ull,0x1403f7490ull,0x1403fec30ull,0x1403f7950ull,0x14001fa90ull,0x14001fa90ull,0x1404c3090ull,0x1403fa490ull,0x1403fd930ull,0x14013b7d0ull,0x1404c30a0ull,0x1404c30b0ull,0x14017d070ull};
constexpr std::array<std::uintptr_t,4> ReferenceTargets{0x1403c1c44ull,0x1403c1d6cull,0x1403f37a0ull,0x14001f9d0ull};
constexpr std::array<std::uintptr_t,3> ListenerTargets{0x1403f37acull,0x1403fcd60ull,0x14017dc70ull};
template<unsigned Offset>void* Delete_Adjusted(void* self,std::uint32_t flags) {
    return Delete_Planetary_Behavior(static_cast<unsigned char*>(self)-Offset,flags);
}
void* Resolve(std::uintptr_t target) {
    if(target==0x1403fcd60)return reinterpret_cast<void*>(&Receive_Planetary_Signal);
    if(target==0x1403f37a0)return reinterpret_cast<void*>(Delete_Adjusted<8>);
    if(target==0x1403f37ac)return reinterpret_cast<void*>(Delete_Adjusted<24>);
    void* result=nullptr;
    for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==target) {
        if(result&&result!=entry->target)throw std::logic_error("Conflicting native planetary target "+std::to_string(target));
        result=entry->target;
    }
    if(!result)throw std::runtime_error("Missing native planetary target "+std::to_string(target));
    return result;
}
template<std::size_t N>void Bind(std::array<void*,N>& output,const std::array<std::uintptr_t,N>& targets) {
    for(std::size_t i=0;i<N;++i)output[i]=Resolve(targets[i]);
}
Planetary_Dispatch& State() {
    static Planetary_Dispatch tables=[] {
        Planetary_Dispatch value{};
        Bind(value.Primary,PrimaryTargets);Bind(value.Reference,ReferenceTargets);Bind(value.Listener,ListenerTargets);
        return value;
    }();
    return tables;
}
}
void Receive_Planetary_Signal(void* self,void* generator,std::int32_t signal,void* data) {
    if(signal==0x10) {
        auto* behavior=reinterpret_cast<PlanetaryBehaviorClass*>(reinterpret_cast<std::uintptr_t>(self)-0x18u);
        void* sender=generator?reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(generator)-0x38u):nullptr;
        behavior->PlanetaryBehaviorClass::Detach_Listed_Sender(sender);
        return;
    }
    if(signal==0x28) {
        auto* behavior=reinterpret_cast<PlanetaryBehaviorClass*>(reinterpret_cast<std::uintptr_t>(self)-0x18u);
        behavior->BehaviorClass::Receive_Signal(generator,signal,data);
        return;
    }
    leaf::PlanetaryBehaviorClass_Receive_Signal_MA(self,generator,signal,data);
}
const Planetary_Dispatch& Native_Planetary_Dispatch(){return State();}
void Install_Planetary_Dispatch(void* object) {
    auto& tables=State();auto* bytes=static_cast<unsigned char*>(object);
    *reinterpret_cast<void***>(bytes)=tables.Primary.data();
    *reinterpret_cast<void***>(bytes+8)=tables.Reference.data();
    *reinterpret_cast<void***>(bytes+24)=tables.Listener.data();
}
void* Delete_Planetary_Behavior(void* object,std::uint32_t flags) {
    // Existing factory uses C++ new for the 0x40-byte concrete behavior.
    leaf::Destroy_Planetary_Behavior_AAT(object);
    if(flags&1)::operator delete(object,std::size_t{0x40});
    return object;
}
}
