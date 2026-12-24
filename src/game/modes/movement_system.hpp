#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::modes {
struct Movement_System {void** Table;game_stl::Vector<void*> Coordinators;std::uint32_t Kind,State;};
static_assert(sizeof(Movement_System)==0x28&&offsetof(Movement_System,Coordinators)==8&&offsetof(Movement_System,Kind)==0x20&&offsetof(Movement_System,State)==0x24);
void* Construct_Movement_System(void*,std::uint32_t);
void* Create_Movement_System(std::uint32_t);
// Construction resets the shared NextFormationId even if old cleanup later fails.
void* Replace_Movement_System(void*,std::uint32_t);
void Clear_Movement_System(void*);
void* Delete_Movement_System(void*,std::uint32_t);
}
