#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::lua {
struct Closure_Fixup {void* Closure;std::uint32_t Index,Padding;void** Reference;void** Raw;};
static_assert(sizeof(Closure_Fixup)==32&&offsetof(Closure_Fixup,Index)==8&&offsetof(Closure_Fixup,Reference)==16&&offsetof(Closure_Fixup,Raw)==24);
game_stl::Vector<Closure_Fixup>& Closure_Fixups();
void Destroy_Closure_Fixups() noexcept;
}
