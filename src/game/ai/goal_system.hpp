#pragma once
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
struct Goal_Map_Pair {foundation::IdentityMap First,Second;void* Owner;game_stl::Vector<void*> References;};
struct Goal_System {
 std::uint8_t Base[0x38];Goal_Map_Pair First,Second;
 std::uint64_t State;std::uint32_t Count;std::uint8_t Active,Padding[3];std::uint64_t Handle;
 std::uint8_t Budget[0x90];foundation::IdentityMap FirstMap,SecondMap;game_stl::Vector<void*> Goals;
};
static_assert(sizeof(Goal_Map_Pair)==0xa0 && offsetof(Goal_Map_Pair,Owner)==0x80);
static_assert(sizeof(Goal_System)==0x2b8 && offsetof(Goal_System,First)==0x38 && offsetof(Goal_System,Second)==0xd8);
static_assert(offsetof(Goal_System,State)==0x178 && offsetof(Goal_System,Count)==0x180 && offsetof(Goal_System,Active)==0x184 && offsetof(Goal_System,Handle)==0x188);
static_assert(offsetof(Goal_System,Budget)==0x190 && offsetof(Goal_System,FirstMap)==0x220 && offsetof(Goal_System,SecondMap)==0x260 && offsetof(Goal_System,Goals)==0x2a0);
void Install_Goal_Table(void*,int mode=-1);
void Install_Budget_Table(void*);
void* Construct_Budget(void*,std::uint64_t);
void* Construct_Goal_System(void*,void*);
void* Construct_Derived_Goal_System(void*,void*,unsigned mode);
void* Delete_Goal_System(void*,unsigned flags);
}
