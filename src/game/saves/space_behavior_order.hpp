#pragma once
#include <algorithm>
#include <cstdint>

namespace engine::saves {
// Full saves write the live array front to back. Attach_Behavior_PU
// prepends each priority behavior and appends each ordinary behavior.
// Repair only the prepended range after initialization. Keep interface
// lookups bound to their original pointers, including ordinary slots.
inline bool Restore_Priority_Order(void** entries,int count,int priority,
                                   std::int8_t (&interfaces)[0x6a]) noexcept {
    if(priority<0 || priority>count || (count && !entries)) return false;
    if(priority<2) return true;
    std::reverse(entries,entries+priority);
    for(auto& slot:interfaces)
        if(slot>=0 && slot<priority) slot=static_cast<std::int8_t>(priority-1-slot);
    return true;
}
}

namespace leaf {
bool Restore_Space_Behaviors_PU(void* object) noexcept;
}
