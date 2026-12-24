#pragma once
// Leaf routines in group leaf_v that other recovered code calls directly.
// Object parameters are untyped; each definition casts to its own partial
// layout struct (see leaf_v.cpp). Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

// 0x14028f570. Evaluate the active mode victory state through manager+38.
bool Lookup_Through_Inner_Value(void* self, std::uint32_t kind, std::int32_t player);

// 0x14022bf10. Pauses and closes the two Miles streams held by the object
// (each only when its handle is non-null; the object is skipped when the
// qword at +0 is zero).
void Pause_And_Close_Stream_Pair(void* self);  // 0x14022bf10

// 0x1402d4880. Looks up `key` in the map at self+0x10 and returns the qword at
// +0x18 of the found node, or 0 when the map is empty or the key is absent.
std::uint64_t Find_Map_Value_For_Key(void* self, std::uint32_t key);  // 0x1402d4880

// 0x14038d190. Looks up one object through the manager at +0x2b8 and, when it
// is found, fills a result via 0x14038d320 using the count clamped at 0. Returns the
// found object, or null.
void* Query_Object_And_Fill(void* self, void* arg, std::int32_t count);  // 0x14038d190

}  // namespace leaf

namespace leaf {
void Decrement_Count_Clamped(void* self); // 0x1402d28e0
void Set_Sound3D_Rolloff_Store(void* self, float factor); // 0x14021d0b0
}

namespace leaf { void Clear_Entries_Delete_V_Entry(void*); }

namespace leaf {bool Flag_Lookup_Or_Tail_V_Entry(void* self,std::uint32_t kind,std::int32_t player);}

namespace leaf {void Set_Line_Timer_V(void* self,std::int32_t value);}
