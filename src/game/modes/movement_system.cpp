#include "movement_system.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include <stdexcept>
namespace engine::modes {
namespace {
struct Operation {void* Object;Operation* Previous;static thread_local Operation* Active;
 static void Check(void* p){for(auto* n=Active;n;n=n->Previous)if(n->Object==p)throw std::logic_error("Movement system lifecycle reentry");}
 explicit Operation(void* p):Object(p),Previous(Active){Check(p);Active=this;}~Operation(){Active=Previous;}
};thread_local Operation* Operation::Active=nullptr;
void* table[]={reinterpret_cast<void*>(Delete_Movement_System)};
void Clear_Children(Movement_System& s){
 for(auto** at=s.Coordinators.First;at!=s.Coordinators.Last;++at){
  auto* child=*at;if(!child)continue;
  leaf::Clear_Formation_Orders_ZV(child);
  reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(child))[0])(child,1);
  // A later child may throw. Retry must not revisit completed deletions.
  *at=nullptr;
 }
 s.Coordinators.Last=s.Coordinators.First;
}
}
void* Construct_Movement_System(void* p,std::uint32_t kind){Operation::Check(p);auto& s=*static_cast<Movement_System*>(p);s.Table=table;s.Coordinators={};s.Kind=kind;s.State=0;Next_Formation_Id()=1;return p;}
void* Create_Movement_System(std::uint32_t kind){auto* raw=foundation::Allocate(0x28);try{return Construct_Movement_System(raw,kind);}catch(...){foundation::Deallocate_Sized(raw,0x28);throw;}}
void* Replace_Movement_System(void* previous,std::uint32_t kind){if(previous)Operation::Check(previous);auto* fresh=Create_Movement_System(kind);try{if(previous)Delete_Movement_System(previous,1);}catch(...){Delete_Movement_System(fresh,1);throw;}return fresh;}
void Clear_Movement_System(void* p){Operation operation(p);Clear_Children(*static_cast<Movement_System*>(p));}
void* Delete_Movement_System(void* p,std::uint32_t flags){Operation operation(p);auto& s=*static_cast<Movement_System*>(p);s.Table=table;Clear_Children(s);if(s.Coordinators.First)game_stl::Free_Storage(&s.Coordinators);if(flags&1)foundation::Deallocate_Sized(p,0x28);return p;}
}
