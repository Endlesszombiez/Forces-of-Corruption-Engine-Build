#include "game/behaviors/targeting_runtime.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/msvc_stl.hpp"
#include <array>
#include <stdexcept>
#include <string>
namespace behaviors {
namespace {
// Exact tables for SHA256 07daeeaec9d1e751383b1db3f5847b6c66f68785440a6c52c87b85f723d018a4.
constexpr std::array<std::uintptr_t,49> PrimaryTargets{
    0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x14062ed50ull,0x14017dc70ull,0x14018ceb0ull,
    0x140633a30ull,0x140566160ull,0x140633a20ull,0x1405670b0ull,0x1404c3000ull,0x140566a30ull,
    0x14018cfa0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x1405661f0ull,0x140569310ull,
    0x1405688e0ull,0x1404c3090ull,0x14017dc70ull,0x14001fa90ull,0x14013b7d0ull,0x1404c30a0ull,
    0x1404c30b0ull,0x14017d070ull,0x140569160ull,0x140565f90ull,0x140567080ull,0x140566b20ull,
    0x140567060ull,0x140568c80ull,0x140568c30ull,0x140566b40ull,0x140566b80ull,0x140566ba0ull,
    0x14001fa90ull,0x140568e10ull,0x1405688f0ull,0x140566b60ull,0x140566ca0ull,0x140566eb0ull,
    0x140566c80ull,0x1405673b0ull,0x140567b40ull,0x1405688c0ull,0x1405683a0ull,0x140569540ull,
    0x140568230ull,
};
constexpr std::array<std::uintptr_t,4> ReferenceTargets{
    0x1403c1c44ull,0x1403c1d6cull,0x140633954ull,0x14001f9d0ull,
};
constexpr std::array<std::uintptr_t,3> ListenerTargets{
    0x140633960ull,0x1404c30c0ull,0x14017dc70ull,
};
const char* Name(){return "TargetingBehaviorClass";}
template<unsigned Offset>void* Delete_Adjusted(void* self,std::uint32_t flags){return Delete_Targeting_Behavior(static_cast<unsigned char*>(self)-Offset,flags);}
void* Resolve(std::uintptr_t target){
    if(target==0x140633a20)return reinterpret_cast<void*>(Name);
    if(target==0x140633954)return reinterpret_cast<void*>(Delete_Adjusted<8>);
    if(target==0x140633960)return reinterpret_cast<void*>(Delete_Adjusted<24>);
    void* result=nullptr;
    for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==target){
        if(result&&result!=entry->target)throw std::logic_error("Conflicting native targeting target "+std::to_string(target));
        result=entry->target;
    }
    if(!result)throw std::runtime_error("Missing native targeting target "+std::to_string(target));
    return result;
}
template<std::size_t N>void Bind(std::array<void*,N>& output,const std::array<std::uintptr_t,N>& targets){for(std::size_t i=0;i<N;++i)output[i]=Resolve(targets[i]);}
struct Tables {
    std::array<void*,49> Primary{};std::array<void*,4> Reference{};std::array<void*,3> Listener{};
    Tables(){Bind(Primary,PrimaryTargets);Bind(Reference,ReferenceTargets);Bind(Listener,ListenerTargets);}
};
Tables& State(){static Tables tables;return tables;}
const char* Team_Name(){return "TeamTargetingBehaviorClass";}
Tables& Team_State() {
    static Tables table=[] {
        Tables t=State();
        t.Primary[6]=Resolve(0x14062ee00);
        t.Primary[8]=reinterpret_cast<void*>(Team_Name);
        t.Primary[31]=Resolve(0x14062f550);
        t.Primary[32]=Resolve(0x14062f4c0);
        t.Primary[42]=Resolve(0x14062ecc0);
        t.Primary[47]=Resolve(0x14062f5e0);
        t.Primary[48]=Resolve(0x14062ed60);
        t.Reference[2]=Resolve(0x14062ebe4);
        t.Listener[0]=Resolve(0x14062ebf0);
        return t;
    }();
    return table;
}
void Install(void* object,Tables& tables){auto* bytes=static_cast<unsigned char*>(object);*reinterpret_cast<void***>(bytes)=tables.Primary.data();*reinterpret_cast<void***>(bytes+8)=tables.Reference.data();*reinterpret_cast<void***>(bytes+24)=tables.Listener.data();}
void* Create(Tables& tables){
    auto* memory=game_stl::Game_New(0x40);if(!memory)return nullptr;
    try{::new(memory)BehaviorClass();Install(memory,tables);return memory;}
    catch(...){game_stl::Game_Delete(memory,0x40);throw;}
}
void* Delete(void* object,std::uint32_t flags,Tables& tables){
    Install(object,tables);static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
    if(flags&1)game_stl::Game_Delete(object,0x40);return object;
}
}
void* Create_Targeting_Behavior(){return Create(State());}
void* Delete_Targeting_Behavior(void* p,std::uint32_t flags){return Delete(p,flags,State());}
void* Create_Team_Targeting(){return Create(Team_State());}
void* Delete_Team_Targeting(void* p,std::uint32_t flags){return Delete(p,flags,Team_State());}
}
REIMPL_REPLACE(0x14062ec60,behaviors::Create_Team_Targeting);
REIMPL_REPLACE(0x14062ec00,behaviors::Delete_Team_Targeting);
REIMPL_REPLACE(0x1406339d0,behaviors::Create_Targeting_Behavior);
REIMPL_REPLACE(0x140633970,behaviors::Delete_Targeting_Behavior);
