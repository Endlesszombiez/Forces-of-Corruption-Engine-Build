#pragma once
namespace leaf {
// Existing folded RET-only owner. The adapter preserves context evaluation
// without calling its zero-argument function through an incompatible type.
void Empty_Routine_XA(); // 0x14001fa90
inline void Empty_Routine_With_Context_XA(void*) { Empty_Routine_XA(); }
}
