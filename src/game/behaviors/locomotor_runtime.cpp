#include "game/behaviors/locomotor_runtime.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/statics/msvc_stl.hpp"
#include <stdexcept>
#include <string>
#include <new>
namespace behaviors {
namespace {
// Canonical tables from SHA256 07daeeaec9d1e751383b1db3f5847b6c66f68785440a6c52c87b85f723d018a4.
constexpr std::array<std::uintptr_t,97> CommonPrimary{
    0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x14076af38ull,0x14013b7d0ull,0x14017d070ull,
    0x1404c2f70ull,0x14001fa90ull,0x14076af38ull,0x1404c2f90ull,0x1404c3000ull,0x14001fa90ull,
    0x14018cfa0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x1404c3090ull,0x14017dc70ull,0x14001fa90ull,0x14013b7d0ull,0x1404c30a0ull,
    0x1404c30b0ull,0x14017d070ull,0x14076af38ull,0x14001fa90ull,0x14042d7a0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14076af38ull,0x14001fa90ull,
    0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14042cfc0ull,0x14042c920ull,0x14042ced0ull,
    0x14042c890ull,0x14042ce30ull,0x14001fa90ull,0x14042c7d0ull,0x14042cba0ull,0x14042cdd0ull,
    0x14042d060ull,0x14042cad0ull,0x14042c680ull,0x14042d090ull,0x14042ccb0ull,0x14042cc60ull,
    0x14042cd30ull,0x14042cd80ull,0x14042cbd0ull,0x14042cc20ull,0x14042cbf0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14042c600ull,0x14042c600ull,0x14042c9f0ull,0x14042d000ull,0x14042ce70ull,
    0x14042cd10ull,0x14013b7d0ull,0x14017dc70ull,0x14013b7d0ull,0x14013b7d0ull,0x14018cea0ull,
    0x14013b7d0ull,0x14042c600ull,0x14042c5e0ull,0x14042c5c0ull,0x14042d0f0ull,0x14042d2a0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14042caf0ull,0x14001fa90ull,0x14001fa90ull,
    0x14042c1c0ull,0x14001fa90ull,0x14042c640ull,0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14042c400ull,0x14042c4c0ull,0x14042d7b0ull,0x14001fa90ull,0x14042d6a0ull,
    0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,4> CommonReference{
    0x1403c1c44ull,0x1403c1d6cull,0x14042bac8ull,0x14001f9d0ull,
};
constexpr std::array<std::uintptr_t,3> CommonListener{
    0x14042bad4ull,0x1404c30c0ull,0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,97> FighterPrimary{
    0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x140569f50ull,0x14017dc70ull,0x14018ceb0ull,
    0x1405cb830ull,0x140569ee0ull,0x1405ca380ull,0x1405cafc0ull,0x1404c3000ull,0x14001fa90ull,
    0x14018cfa0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x1405c9c80ull,0x14001fa90ull,
    0x14001fa90ull,0x1404c3090ull,0x14017dc70ull,0x14001fa90ull,0x14013b7d0ull,0x1404c30a0ull,
    0x1404c30b0ull,0x14017d070ull,0x14017dc70ull,0x14001fa90ull,0x14042d7a0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x1405abbf0ull,0x14001fa90ull,
    0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x1405cb4f0ull,0x1405cb420ull,0x14042ced0ull,
    0x14042c890ull,0x14042ce30ull,0x14001fa90ull,0x14042c7d0ull,0x14042cba0ull,0x14042cdd0ull,
    0x14042d060ull,0x14042cad0ull,0x14042c680ull,0x14042d090ull,0x14042ccb0ull,0x14042cc60ull,
    0x14042cd30ull,0x14042cd80ull,0x14042cbd0ull,0x14042cc20ull,0x14042cbf0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14042c600ull,0x14042c600ull,0x14042c9f0ull,0x14042d000ull,0x14042ce70ull,
    0x14042cd10ull,0x1405cb490ull,0x14017dc70ull,0x14013b7d0ull,0x14013b7d0ull,0x14018cec0ull,
    0x14013b7d0ull,0x14042c600ull,0x14042c5e0ull,0x14042c5c0ull,0x1405cb580ull,0x14042d2a0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14042caf0ull,0x1405cb020ull,0x14001fa90ull,
    0x14042c1c0ull,0x1405caf40ull,0x14042c640ull,0x14017dc70ull,0x1405c9a80ull,0x14001fa90ull,
    0x1405c9800ull,0x14042c400ull,0x14042c4c0ull,0x14042d7b0ull,0x14001fa90ull,0x14042d6a0ull,
    0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,4> FighterReference{
    0x1403c1c44ull,0x1403c1d6cull,0x1405c8a64ull,0x14001f9d0ull,
};
constexpr std::array<std::uintptr_t,3> FighterListener{
    0x1405c8a70ull,0x1404c30c0ull,0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,97> SimpleSpacePrimary{
    0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x140569f50ull,0x14017dc70ull,0x14018ceb0ull,
    0x140626420ull,0x140569ee0ull,0x140625030ull,0x140625090ull,0x140626390ull,0x14001fa90ull,
    0x14018cfa0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x1404c3090ull,0x14017dc70ull,0x14001fa90ull,0x14013b7d0ull,0x1404c30a0ull,
    0x1404c30b0ull,0x14017d070ull,0x14017dc70ull,0x14001fa90ull,0x14001fa90ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x1405abbf0ull,0x14001fa90ull,
    0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x140626330ull,0x140625410ull,0x14042ced0ull,
    0x14042c890ull,0x1406255d0ull,0x14001fa90ull,0x14042c7d0ull,0x14042cba0ull,0x14042cdd0ull,
    0x14042d060ull,0x14042cad0ull,0x14042c680ull,0x14042d090ull,0x14042ccb0ull,0x14042cc60ull,
    0x14042cd30ull,0x14042cd80ull,0x14042cbd0ull,0x14042cc20ull,0x14042cbf0ull,0x140625990ull,
    0x1406262d0ull,0x140625460ull,0x14042c600ull,0x14042c9f0ull,0x14042d000ull,0x14042ce70ull,
    0x14042cd10ull,0x140625620ull,0x14017dc70ull,0x14013b7d0ull,0x14013b7d0ull,0x14018cec0ull,
    0x14013b7d0ull,0x14042c600ull,0x14042c5e0ull,0x14042c5c0ull,0x14042d0f0ull,0x14042d2a0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14042caf0ull,0x1406251d0ull,0x14001fa90ull,
    0x14042c1c0ull,0x1405caf40ull,0x14042c640ull,0x14017dc70ull,0x1405c9a80ull,0x14001fa90ull,
    0x1405c9800ull,0x140624fe0ull,0x140625040ull,0x14042d7b0ull,0x14001fa90ull,0x14042d6a0ull,
    0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,97>TeamPrimary{
    0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x140569f50ull,0x14017dc70ull,0x14018ceb0ull,
    0x140630210ull,0x140569ee0ull,0x14062f790ull,0x14062f7a0ull,0x1404c3000ull,0x14001fa90ull,
    0x14018cfa0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x1404c3090ull,0x14017dc70ull,0x14001fa90ull,0x14013b7d0ull,0x1404c30a0ull,
    0x1404c30b0ull,0x14017d070ull,0x14017dc70ull,0x14001fa90ull,0x14042d7a0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x1405abbf0ull,0x14001fa90ull,
    0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14062ffa0ull,0x14062fad0ull,0x14062fee0ull,
    0x14062fa00ull,0x14062fd50ull,0x14001fa90ull,0x14042c7d0ull,0x14042cba0ull,0x14042cdd0ull,
    0x14042d060ull,0x14042cad0ull,0x14062f8f0ull,0x140630060ull,0x14062fc70ull,0x14042cc60ull,
    0x14042cd30ull,0x14042cd80ull,0x14042cbd0ull,0x14062fb90ull,0x14042cbf0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14042c600ull,0x14042c600ull,0x14042c9f0ull,0x14042d000ull,0x14042ce70ull,
    0x14042cd10ull,0x14062fe10ull,0x1406305a0ull,0x14013b7d0ull,0x14013b7d0ull,0x14018cec0ull,
    0x14013b7d0ull,0x14042c600ull,0x14042c5e0ull,0x14042c5c0ull,0x140630140ull,0x14042d2a0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14042caf0ull,0x14062f800ull,0x14001fa90ull,
    0x14042c1c0ull,0x14001fa90ull,0x14042c640ull,0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14042c400ull,0x14042c4c0ull,0x14042d7b0ull,0x14001fa90ull,0x14042d6a0ull,
    0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,4>TeamReference{
    0x1403c1c44ull,0x1403c1d6cull,0x14062f65cull,0x14001f9d0ull,
};
constexpr std::array<std::uintptr_t,3>TeamListener{
    0x14062f668ull,0x1404c30c0ull,0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,97>FleetPrimary{
    0x1404c2ee0ull,0x1404c2f00ull,0x1404c2f20ull,0x140569f50ull,0x14017dc70ull,0x14018ceb0ull,
    0x14056a1e0ull,0x140569ee0ull,0x140569f40ull,0x140569f60ull,0x1404c3000ull,0x14001fa90ull,
    0x14018cfa0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x1404c3090ull,0x14017dc70ull,0x14001fa90ull,0x14013b7d0ull,0x1404c30a0ull,
    0x1404c30b0ull,0x14017d070ull,0x14056a1b0ull,0x14001fa90ull,0x14042d7a0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x140569fe0ull,0x14001fa90ull,
    0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14013b7d0ull,0x14017dc70ull,0x14017dc70ull,
    0x14001fa90ull,0x14017d070ull,0x14017d070ull,0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14042c630ull,0x14042c630ull,0x14042c630ull,0x14001fa90ull,0x14001fa90ull,
    0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14013b7d0ull,0x14018cea0ull,
    0x14013b7d0ull,0x14042c630ull,0x14035deb0ull,0x14035deb0ull,0x14013b7d0ull,0x14013b7d0ull,
    0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,0x14042c630ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14001fa90ull,0x14013b7d0ull,0x14013b7d0ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14035deb0ull,0x14035deb0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14017dc70ull,
};
constexpr std::array<std::uintptr_t,4>FleetReference{
    0x1403c1c44ull,0x1403c1d6cull,0x140569688ull,0x14001f9d0ull,
};
constexpr std::array<std::uintptr_t,3>FleetListener{
    0x140569694ull,0x1404c30c0ull,0x14017dc70ull,
};
[[noreturn]] void Abstract_Locomotor_Call(){throw std::logic_error("Abstract LocomotorCommonClass virtual call");}
const char* Fleet_Name(){return "FleetLocomotorBehaviorClass";}
const char* Fighter_Name(){return "FighterLocomotorBehaviorClass";}
const char* Simple_Space_Name(){return "SimpleSpaceLocomotorBehaviorClass";}
REIMPL_REPLACE(0x140625030, Simple_Space_Name);
const char* Team_Name(){return "TeamLocomotorBehaviorClass";}
REIMPL_REPLACE(0x14062f790, Team_Name);
template<std::ptrdiff_t Offset,bool Fighter>
void* Delete_Adjusted(void* secondary,std::uint32_t flags){
    auto* object=static_cast<unsigned char*>(secondary)-Offset;
    if constexpr(Fighter)return leaf::Delete_Fighter_Locomotor_QM(object,flags);
    else return Delete_Common_Locomotor(object,flags);
}
template<std::ptrdiff_t Offset>
void* Delete_Team_Adjusted(void* secondary,std::uint32_t flags){
    return leaf::Delete_Locomotor_Common_KN(static_cast<unsigned char*>(secondary)-Offset,flags);
}
template<std::ptrdiff_t Offset>
void* Delete_Fleet_Adjusted(void* secondary,std::uint32_t flags){
    return Delete_Fleet_Locomotor(static_cast<unsigned char*>(secondary)-Offset,flags);
}
void* Resolve(std::uintptr_t target){
    if(target==0x140569f40ull)return reinterpret_cast<void*>(Fleet_Name);
    if(target==0x140569688ull)return reinterpret_cast<void*>(Delete_Fleet_Adjusted<8>);
    if(target==0x140569694ull)return reinterpret_cast<void*>(Delete_Fleet_Adjusted<24>);
    if(target==0x14076af38)return reinterpret_cast<void*>(Abstract_Locomotor_Call);
    if(target==0x1405ca380ull)return reinterpret_cast<void*>(Fighter_Name);
    if(target==0x14042bac8ull)return reinterpret_cast<void*>(Delete_Adjusted<8,false>);
    if(target==0x14042bad4ull)return reinterpret_cast<void*>(Delete_Adjusted<24,false>);
    if(target==0x1405c8a64ull)return reinterpret_cast<void*>(Delete_Adjusted<8,true>);
    if(target==0x1405c8a70ull)return reinterpret_cast<void*>(Delete_Adjusted<24,true>);
    if(target==0x14062f65cull)return reinterpret_cast<void*>(Delete_Team_Adjusted<8>);
    if(target==0x14062f668ull)return reinterpret_cast<void*>(Delete_Team_Adjusted<24>);
    void* result=nullptr;
    for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==target){
        if(result&&result!=entry->target)throw std::logic_error("Conflicting native locomotor target "+std::to_string(target));
        result=entry->target;
    }
    if(!result)throw std::runtime_error("Missing native locomotor target "+std::to_string(target));
    return result;
}
template<std::size_t N>void Bind(std::array<void*,N>& output,const std::array<std::uintptr_t,N>& targets){
    for(std::size_t i=0;i<N;++i)output[i]=Resolve(targets[i]);
}
struct Tables {
    LocomotorDispatch Common{},Fighter{},SimpleSpace{},Team{},Fleet{};
    Tables(){Bind(Common.Primary,CommonPrimary);Bind(Common.Reference,CommonReference);Bind(Common.Listener,CommonListener);Bind(Fighter.Primary,FighterPrimary);Bind(Fighter.Reference,FighterReference);Bind(Fighter.Listener,FighterListener);Bind(SimpleSpace.Primary,SimpleSpacePrimary);Bind(SimpleSpace.Reference,CommonReference);Bind(SimpleSpace.Listener,CommonListener);Bind(Team.Primary,TeamPrimary);Bind(Team.Reference,TeamReference);Bind(Team.Listener,TeamListener);Bind(Fleet.Primary,FleetPrimary);Bind(Fleet.Reference,FleetReference);Bind(Fleet.Listener,FleetListener);}
};
Tables& State(){static Tables tables;return tables;}
}
const LocomotorDispatch& Native_Locomotor_Dispatch(LocomotorKind kind){
    auto& tables=State();
    switch(kind){case LocomotorKind::Common:return tables.Common;case LocomotorKind::Fighter:return tables.Fighter;case LocomotorKind::SimpleSpace:return tables.SimpleSpace;case LocomotorKind::Team:return tables.Team;case LocomotorKind::Fleet:return tables.Fleet;}
    throw std::invalid_argument("Unknown locomotor kind");
}
void Install_Locomotor_Dispatch(void* object,LocomotorKind kind){
    const auto& table=Native_Locomotor_Dispatch(kind);auto* bytes=static_cast<unsigned char*>(object);
    *reinterpret_cast<void* const**>(bytes)=table.Primary.data();
    *reinterpret_cast<void* const**>(bytes+8)=table.Reference.data();
    *reinterpret_cast<void* const**>(bytes+0x18)=table.Listener.data();
}
// These 0x40-byte land locomotors share the common reference and listener
// methods. Resolve only their overridden primary slots, on first use.
namespace {
struct Locomotor_Override {std::size_t Slot;std::uintptr_t Method;};
template<const char* (*Name)(),std::size_t N>
void* Create_Land_Locomotor(const Locomotor_Override (&methods)[N]) {
    static const LocomotorDispatch table=[&] {
        auto result=Native_Locomotor_Dispatch(LocomotorKind::Common);
        result.Primary[8]=reinterpret_cast<void*>(Name);
        for(const auto& method:methods)result.Primary.at(method.Slot)=Resolve(method.Method);
        return result;
    }();
    void* object=game_stl::Game_New(0x40);
    if(!object)return nullptr;
    try {
        leaf::Construct_Locomotor_Common_RG(object);
        *static_cast<void* const**>(object)=table.Primary.data();
        return object;
    } catch(...) {
        static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
        game_stl::Game_Delete(object,0x40);
        throw;
    }
}
const char* Land_Team_Name(){return "LandTeamContainerLocomotorBehaviorClass";}
void* Create_Land_Team(){
    static constexpr Locomotor_Override methods[]{
        {3,0x140569f50},{4,0x14017dc70},{5,0x14018ceb0},{6,0x1405ad690},
        {7,0x140569ee0},{9,0x1405abac0},{11,0x14042a4c0},{26,0x14017dc70},
        {28,0x14001fa90},{34,0x1405abbf0},{39,0x1405ad4c0},{40,0x1405ad320},
        {44,0x1405ad3b0},{50,0x1405ad140},{62,0x1405ad380},{67,0x1405ad3f0},
        {70,0x14017dc70},{71,0x14018ceb0},{91,0x1405ab540},{92,0x1405ab540},
        {93,0x1405adec0},{94,0x1405ade20},
    };
    return Create_Land_Locomotor<Land_Team_Name>(methods);
}
REIMPL_REPLACE(0x1405ab4f0,Create_Land_Team);
const char* Land_Infantry_Name(){return "LandTeamInfantryLocomotorBehaviorClass";}
void* Create_Land_Infantry(){
    static constexpr Locomotor_Override methods[]{
        {3,0x140569f50},{4,0x14017dc70},{5,0x14018ceb0},{6,0x14062ca10},
        {7,0x140569ee0},{9,0x14062c920},{10,0x14062c9d0},{11,0x14062c080},
        {26,0x14017dc70},{28,0x14001fa90},{34,0x1405abbf0},{39,0x1405ad4c0},
        {40,0x14062c970},{56,0x14062c980},{69,0x14017dc70},{71,0x14018ceb0},
        {94,0x14062d400},
    };
    return Create_Land_Locomotor<Land_Infantry_Name>(methods);
}
REIMPL_REPLACE(0x14062bea0,Create_Land_Infantry);
const char* Bike_Name(){return "BikeLocomotorBehaviorClass";}
void* Create_Bike(){
    // The bike uses the common reference and listener tables. Primary
    // slot 6 updates path movement and slot 9 initializes motion state 0x25.
    static constexpr Locomotor_Override methods[]{
        {3,0x140569f50},{4,0x14017dc70},{5,0x14018ceb0},{6,0x140639e90},
        {7,0x140569ee0},{9,0x140639a00},{10,0x14062c9d0},{26,0x14017dc70},
        {28,0x14001fa90},{29,0x14017dc70},{34,0x1405abbf0},{40,0x140639a50},
        {43,0x140639b20},{44,0x140639b70},{62,0x140639ab0},{71,0x14018ceb0},
        {94,0x140620710},
    };
    return Create_Land_Locomotor<Bike_Name>(methods);
}
REIMPL_REPLACE(0x1406394f0,Create_Bike);
const char* Large_Walk_Name(){return "LargeWalkLocomotorBehaviorClass";}
void* Create_Large_Walk(){
    static constexpr Locomotor_Override methods[]{
        {3,0x140569f50},{4,0x14017dc70},{5,0x14018ceb0},{6,0x14061e930},
        {7,0x140569ee0},{9,0x14061dea0},{10,0x14061e690},{26,0x14017dc70},
        {28,0x14001fa90},{29,0x14017dc70},{34,0x1405abbf0},{35,0x14061d300},
        {36,0x14061df40},{37,0x14061dfd0},{38,0x14061df60},{39,0x14061e660},
        {40,0x1405ad320},{41,0x14061e570},{43,0x14061e3d0},{44,0x14061e440},
        {52,0x14061e380},{61,0x14061e0a0},{62,0x14061dff0},{67,0x14061e4b0},
        {71,0x14018ceb0},{81,0x14061e0f0},{94,0x140620710},
    };
    return Create_Land_Locomotor<Large_Walk_Name>(methods);
}
REIMPL_REPLACE(0x14061d2b0,Create_Large_Walk);
}
void* Create_Fleet_Locomotor(){
    void* object=game_stl::Game_New(0x40);
    if(!object)return nullptr;
    try {
        ::new (object) BehaviorClass();
        Install_Locomotor_Dispatch(object,LocomotorKind::Fleet);
        return object;
    } catch(...) {
        static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
        game_stl::Game_Delete(object,0x40);
        throw;
    }
}
void* Delete_Fleet_Locomotor(void* object,std::uint32_t flags){
    Install_Locomotor_Dispatch(object,LocomotorKind::Fleet);
    static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
    if(flags&1)game_stl::Game_Delete(object,0x40);
    return object;
}
void* Create_Simple_Space_Locomotor(){
    void* object=game_stl::Game_New(0x40);
    if(!object)return nullptr;
    try {
        leaf::Construct_Locomotor_Common_RG(object);
        Install_Locomotor_Dispatch(object,LocomotorKind::SimpleSpace);
        return object;
    } catch(...) {
        // Common constructs BehaviorClass before its potentially throwing table/basis setup.
        static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
        game_stl::Game_Delete(object,0x40);
        throw;
    }
}
REIMPL_REPLACE(0x140624bc0, Create_Simple_Space_Locomotor);
void* Delete_Common_Locomotor(void* object,std::uint32_t flags){
    Install_Locomotor_Dispatch(object,LocomotorKind::Common);
    static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
    if(flags&1)game_stl::Game_Delete(object,0x40);
    return object;
}
const float* Locomotor_Curve_Basis(){
    struct Basis {
        alignas(16) float Values[16];
        Basis(){
            // Constructor42b9f0 input rows, including rdata81ba00/86a220.
            constexpr float constraints[16]={1,0,0,0,1,1,1,1,0,1,0,0,0,1,2,3};
            leaf::Invert_Matrix_QP(constraints,Values);
        }
    };
    static const Basis basis;return basis.Values;
}
}
