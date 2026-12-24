#include "game/ai/scoring_manager.hpp"
#include "game/signals/runtime.hpp"
#pragma once
// Named accessors for lazily created singletons whose getters are generated
// by tools/static_families.py (Get_Lazy_Singleton in static_templates.hpp).
// Recovered code calls these instead of forwarding to the getter address.
#include "game/statics/static_templates.hpp"

namespace statics {

// 0x140058570: the signal generator / object event manager (0x78 bytes,
// constructor 0x140221820) used by behaviors to connect and raise signals.
inline void* Signal_Generator() {
    return engine::signals::Get_Dispatcher();
}

// 0x14004fd50: 0x20-byte singleton (constructor 0x140485340) whose
// 0x140488190 handles a player quitting; name not recovered.
inline void* Quit_Handler_Singleton() {
    return engine::ai::Get_Scoring_Manager();
}

}  // namespace statics
