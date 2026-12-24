#pragma once
#include <cstdint>
namespace engine::ui {
using Listbox_Compare = std::int32_t (*)(void*,void*);
// One mutable process-wide callback, matching original slot0x140a79890.
// Comparisons reload it: callbacks and nested sorts may replace it permanently.
inline Listbox_Compare& Listbox_Sort_Comparator() noexcept {
    static Listbox_Compare comparator=nullptr;
    return comparator;
}
}
