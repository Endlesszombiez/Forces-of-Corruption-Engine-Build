#pragma once
#include <cstdint>

namespace foundation {
// Original a28aa0: distinct, shared writable 104-byte formation-order fallback.
// Returned pointers are borrowed; mutations persist for this process lifetime.
void* Last_Formation_Order_Fallback() noexcept;
// Original 41a4e0: vector bounds at self+e8/f0 (self may be an interior base).
void* Last_Formation_Order(void* self) noexcept;
}

namespace foundation {
// Original a28a30: a distinct writable 0x68-byte command fallback.
void* Movement_Command_Fallback() noexcept;
// Separate shared writable records: original a28b10 (no kind3 match) and
// a28950 (record-vector out-of-range). Neither aliases other order fallbacks.
void* Kind3_Order_Fallback() noexcept;
void* Queued_Record_Fallback() noexcept;
// Original41af10: bounds at f8/100; original41a530: bounds at e8/f0.
void* Last_Movement_Command(void* self) noexcept;
void* Last_Movement_Command_At_E8(void* self) noexcept;
}

namespace foundation {std::uint32_t Movement_Command_Fallback_Flags() noexcept;}

namespace foundation {
// Original b2f0ec,b2f108/10c and a28b78: shared mutable formation-sort state.
float& Formation_Speed_Tolerance() noexcept;
float* Formation_Sort_Direction() noexcept;
std::uint32_t& Formation_Speed_Group_Passes() noexcept;
// Exact existing callback bodies; const-void facade matches the sort ABI.
bool Compare_Formation_Weighted_Positions(const void*,const void*);
bool Compare_Formation_Queued_Positions(const void*,const void*);
}

namespace foundation {
// Original b2f0f8/0fc/100: shared writable adjusted-position center.
float* Formation_Neighbor_Center() noexcept;
bool Compare_Formation_Neighbor_Distance(const void*,const void*);
}
