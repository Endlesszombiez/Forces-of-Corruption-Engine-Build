#include "behavior_registry.hpp"
#include "game/statics/tiny_templates.hpp"
#include "core/hook.hpp"
#include <stdexcept>
namespace foundation {
std::span<const Behavior_Registration,117> Behavior_Registrations() noexcept {
 static const Behavior_Registration entries[]={
#include "behavior_tables.inc"
 };return entries;
}
void* Create_Registered_Behavior(const Behavior_Registration& entry){
 for(auto* native=reimpl::replacements();native;native=native->next)if(native->va==entry.Factory_Identity)return reinterpret_cast<void*(*)()>(native->target)();
 throw std::logic_error("Behavior has no native factory registration");
}
}
