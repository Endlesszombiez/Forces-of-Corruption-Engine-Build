#pragma once
// Leaf routines in group leaf_ih that other recovered code may call directly.
#include <cstdint>

namespace leaf {

// Entry point for the file-local Entry_Slot_Active (leaf_s.cpp, 0x140494410).
bool Entry_Slot_Active_Entry(void* self, std::int32_t index);

// Entry point for the file-local Flag_Table_Entry_Permits (leaf_af.cpp, 0x140528970).
bool Flag_Table_Entry_Permits_Entry(void* self, std::int32_t index);

}  // namespace leaf
namespace leaf {bool Tactical_Object_Membership_IH(void*,void*,double*);bool Tactical_Object_Capacity_IH(void*,void*,double*);}
namespace leaf { bool Game_Mode_Probe_IH(void*,void*,double*); }
