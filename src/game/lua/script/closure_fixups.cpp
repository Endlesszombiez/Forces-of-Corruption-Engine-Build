#include "closure_fixups.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "core/hook.hpp"
namespace engine::lua {
namespace {
struct Owner {
 game_stl::Vector<Closure_Fixup> Values{};
 void Clear() noexcept {if(Values.First){foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(Values.First),Values.capacity()*sizeof(Closure_Fixup));game_stl::Free_Storage(&Values);}}
 ~Owner(){Clear();}
};
Owner& Storage(){static Owner owner;return owner;}
}
game_stl::Vector<Closure_Fixup>& Closure_Fixups(){return Storage().Values;}
void Destroy_Closure_Fixups() noexcept{Storage().Clear();}
}
REIMPL_REPLACE(0x1407edf10,engine::lua::Destroy_Closure_Fixups);
