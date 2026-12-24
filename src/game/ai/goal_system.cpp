#include "goal_system.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "core/hook.hpp"
#include <array>
#include <stdexcept>
namespace engine::ai {
namespace {
void* Method(std::uintptr_t identity) {
 for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==identity)return entry->target;
 throw std::logic_error("Unregistered native GoalSystem virtual method");
}
template<std::size_t N>auto Resolve(const std::array<std::uintptr_t,N>& ids) {
 std::array<void*,N> table{};for(std::size_t i=0;i<N;++i)table[i]=Method(ids[i]);return table;
}
// Pinned original table identities are metadata; only native registrations resolve.
auto& Goal_Tables() {
 static const std::array tables{
  Resolve(std::array<std::uintptr_t,12>{0x1406c7b60,0x1406c86c0,0x1406cacd0,0x14035deb0,0x1406ca9a0,0x1406ca450,0x1406ca1f0,0x1406cafb0,0x1406c9a40,0x14017dc70,0x14013b7d0,0x14017d070}),
  Resolve(std::array<std::uintptr_t,12>{0x1406b84b0,0x1406c86c0,0x1406cacd0,0x14035deb0,0x1406ca9a0,0x1406ca450,0x1406ca1f0,0x1406cafb0,0x1406b8590,0x1406b84f0,0x1406b8660,0x1406b8630}),
  Resolve(std::array<std::uintptr_t,12>{0x1406b84b0,0x1406c86c0,0x1406cacd0,0x14035deb0,0x1406ca9a0,0x1406ca450,0x1406b87e0,0x1406b8860,0x1406c9a40,0x1406b8710,0x1406b8850,0x1406b87b0}),
  Resolve(std::array<std::uintptr_t,12>{0x1406b84b0,0x1406c86c0,0x1406cacd0,0x14035deb0,0x1406ca9a0,0x1406ca450,0x1406ca1f0,0x1406cafb0,0x1406c9a40,0x1406b8900,0x1406b8850,0x1406b8950})};
 return tables;
}
auto& Budget_Table(){static const auto table=Resolve(std::array<std::uintptr_t,2>{0x140610b90,0x140612900});return table;}
}
void Install_Goal_Table(void* p,int mode) {
 if(mode< -1||mode>2)throw std::invalid_argument("Invalid native GoalSystem mode");
 *static_cast<void* const**>(p)=Goal_Tables()[mode+1].data();
}
void Install_Budget_Table(void* p){*static_cast<void* const**>(p)=Budget_Table().data();}
void* Construct_Goal_System(void* p,void* context) {
 // Resolve every required table before any subobject starts owning storage.
 (void)Goal_Tables();(void)Budget_Table();leaf::Construct_ServicedAI_Object(p,context);Install_Goal_Table(p);
 auto* s=static_cast<Goal_System*>(p);unsigned stage=0;
 try {
  leaf::Construct_Goal_Map_Pair_LB(&s->First);stage=1;
  leaf::Construct_Goal_Map_Pair_LB(&s->Second);stage=2;
  s->State=0;s->Count=0;s->Active=0;s->Handle=0;
  Construct_Budget(s->Budget,reinterpret_cast<std::uint64_t>(context));stage=3;
  foundation::Initialize_Identity_Map(&s->FirstMap);stage=4;
  foundation::Initialize_Identity_Map(&s->SecondMap);stage=5;
  s->Goals={};s->First.Owner=p;s->Second.Owner=p;return p;
 } catch(...) {
  if(stage>=4)foundation::Destroy_Identity_Map(&s->FirstMap);
  // Unpublished diagnostics bases contain only null borrowed links; no manager
  // notification is needed. The completed budget owns just its empty map.
  if(stage>=3)foundation::Destroy_Identity_Map(reinterpret_cast<foundation::IdentityMap*>(s->Budget+0x28));
  if(stage>=2)leaf::Destroy_Goal_Reference_Storage_ABX(&s->Second);
  if(stage>=1)leaf::Destroy_Goal_Reference_Storage_ABX(&s->First);
  throw;
 }
}
void* Construct_Derived_Goal_System(void* p,void* context,unsigned mode) {
 if(mode>2)throw std::invalid_argument("Invalid native GoalSystem mode");
 Construct_Goal_System(p,context);Install_Goal_Table(p,static_cast<int>(mode));return p;
}
void* Delete_Goal_System(void* p,unsigned flags) {
 leaf::Destroy_AI_Goal_System_CX(p);if(flags&1)foundation::Deallocate_Sized(p,0x2b8);return p;
}
}
namespace {
void* Galactic_Goal(void* p,std::uint64_t context,std::uint64_t,std::uint64_t){return engine::ai::Construct_Derived_Goal_System(p,reinterpret_cast<void*>(context),0);}
void* Land_Goal(void* p,std::uint64_t context,std::uint64_t,std::uint64_t){return engine::ai::Construct_Derived_Goal_System(p,reinterpret_cast<void*>(context),1);}
void* Space_Goal(void* p,std::uint64_t context,std::uint64_t,std::uint64_t){return engine::ai::Construct_Derived_Goal_System(p,reinterpret_cast<void*>(context),2);}
}
REIMPL_REPLACE(0x1406b8480,Galactic_Goal);
REIMPL_REPLACE(0x1406b86e0,Land_Goal);
REIMPL_REPLACE(0x1406b88d0,Space_Goal);
REIMPL_REPLACE(0x1406b84b0,engine::ai::Delete_Goal_System);
