#pragma once
#include <cstdint>

namespace leaf_dh {
std::uint64_t Resolve_Unit_Chain_Value_520(void* self);
inline void* Attachment_Preference(void* self) {
    static_assert(sizeof(void*) == sizeof(std::uint64_t));
    return reinterpret_cast<void*>(Resolve_Unit_Chain_Value_520(self));
}
}

