#pragma once
namespace leaf {
// Reuse the existing per-type slot cleanup, preserving callback iteration.
void Release_All_Type_Slot_Objects(void*);
}
