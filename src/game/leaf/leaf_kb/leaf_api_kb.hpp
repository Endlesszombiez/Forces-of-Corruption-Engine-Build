#pragma once

// Entry points of this group: called by reimpl::call forwarders in other groups (leaf_ht
// calls 0x140168470, leaf_ag calls 0x140163c40); the orchestrator rewrites those callers.
// Accumulate_Staged_SH_Irradiance (0x140197980, leaf_jw.cpp) is declared in leaf_kb.cpp
// because it has external linkage and takes no parameters.

#include <cstdint>

namespace leaf {

// 0x140168470: releases the record's buffers and resets its counter (leaf_kb.cpp).
void Release_Record_Buffers(void* self);

// 0x140163c40: moves the active-element count of the owner toward its slot target (leaf_kb.cpp).
void Update_Active_Element_Count(void* self);

}  // namespace leaf
