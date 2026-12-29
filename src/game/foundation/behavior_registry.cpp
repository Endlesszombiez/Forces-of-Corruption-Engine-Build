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
 // The native dispatch index already checks for missing or ambiguous targets.
 // Spawning units must not walk the complete registration list per behavior.
 if(auto* factory=reimpl::native_entry::Registered_Routine(entry.Factory_Identity))
  return reinterpret_cast<void*(*)()>(factory)();
 throw std::logic_error("Behavior has no native factory registration");
}
}
