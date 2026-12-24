#include "game/behaviors/reveal_runtime.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include <array>
#include <cstdint>
#include <new>
#include <stdexcept>
#include <string>
namespace behaviors {
namespace {
// Exact tables for SHA256 07daeeaec9d1e751383b1db3f5847b6c66f68785440a6c52c87b85f723d018a4.
constexpr std::array<std::uintptr_t,27> PrimaryTargets{
    0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x1405370d0ull,0x14017dc70ull,0x14018ceb0ull,
    0x1405373c0ull,0x14001fa90ull,0x1405370c0ull,0x1405370e0ull,0x1404c3000ull,0x140537010ull,
    0x14018cfa0ull,0x14001fa90ull,0x14001fa90ull,0x140537660ull,0x14001fa90ull,0x14001fa90ull,
    0x1405371c0ull,0x1404c3090ull,0x14017dc70ull,0x14001fa90ull,0x14013b7d0ull,0x1404c30a0ull,
    0x1404c30b0ull,0x14017d070ull,0x140537390ull,
};
constexpr std::array<std::uintptr_t,4> ReferenceTargets{
    0x1403c1c44ull,0x1403c1d6cull,0x140536ed0ull,0x14001f9d0ull,
};
constexpr std::array<std::uintptr_t,3> ListenerTargets{
    0x140536edcull,0x1404c30c0ull,0x14017dc70ull,
};
const char* Name(){return "RevealBehaviorClass";}
template<unsigned Offset>void* Delete_Adjusted(void* self,std::uint32_t flags){return leaf::Delete_Reveal_Behavior_KM(static_cast<unsigned char*>(self)-Offset,flags);}
void* Resolve(std::uintptr_t target){
    if(target==0x1405370c0)return reinterpret_cast<void*>(Name);
    if(target==0x140536ed0)return reinterpret_cast<void*>(Delete_Adjusted<8>);
    if(target==0x140536edc)return reinterpret_cast<void*>(Delete_Adjusted<24>);
    void* result=nullptr;
    for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==target){
        if(result&&result!=entry->target)throw std::logic_error("Conflicting native reveal target "+std::to_string(target));
        result=entry->target;
    }
    if(!result)throw std::runtime_error("Missing native reveal target "+std::to_string(target));
    return result;
}
template<std::size_t N>void Bind(std::array<void*,N>& output,const std::array<std::uintptr_t,N>& targets){for(std::size_t i=0;i<N;++i)output[i]=Resolve(targets[i]);}
struct Tables {
    std::array<void*,27> Primary{};std::array<void*,4> Reference{};std::array<void*,3> Listener{};
    Tables(){Bind(Primary,PrimaryTargets);Bind(Reference,ReferenceTargets);Bind(Listener,ListenerTargets);}
};
Tables& State(){static Tables tables;return tables;}
struct Reveal_Layout {
    unsigned char Base[0x40];
    std::uint64_t Zero40;
    std::uint32_t Zero48;
    unsigned char Padding4c[4];
    std::uint64_t Zero50,Zero58,Zero60;
    std::uint16_t Zero68;
    unsigned char Padding6a[6];
};
static_assert(sizeof(Reveal_Layout)==0x70);
static_assert(offsetof(Reveal_Layout,Zero40)==0x40&&offsetof(Reveal_Layout,Zero48)==0x48);
static_assert(offsetof(Reveal_Layout,Zero50)==0x50&&offsetof(Reveal_Layout,Zero68)==0x68);
}
void Prepare_Reveal_Dispatch(){State();}
void Install_Reveal_Dispatch(void* object){auto& tables=State();auto* bytes=static_cast<unsigned char*>(object);*reinterpret_cast<void***>(bytes)=tables.Primary.data();*reinterpret_cast<void***>(bytes+8)=tables.Reference.data();*reinterpret_cast<void***>(bytes+24)=tables.Listener.data();}
void* Construct_Reveal_Behavior(void* object){
    Prepare_Reveal_Dispatch();
    ::new(object)BehaviorClass();auto* self=static_cast<Reveal_Layout*>(object);
    self->Zero40=0;self->Zero48=0;self->Zero50=0;self->Zero58=0;self->Zero60=0;self->Zero68=0;
    Install_Reveal_Dispatch(object);return object;
}
}
