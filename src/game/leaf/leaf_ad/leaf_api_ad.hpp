#pragma once
// Leaf routines in group leaf_ad that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_ad.cpp). Original names are unknown.
#include <cstdint>

namespace leaf {

// Apply an organiser slot locally and publish the native event when required.
void Dispatch_GUI_Index_AD(void* object, std::int32_t index);

// Tail-forwards to 0x14037cf20 with (self->+0x100 object + 8, first) when the
// object at self->+0x100 exists (returning its result); otherwise returns first.
void* Forward_To_Child_100_Plus8(void* first, void* self);  // 0x1403a04d0

// Lazily initializes self->+0x20 once, then stores into self->+0x36 the AND of
// the byte at +0x184 over the global list entries whose byte at +0x62 is set.
void Update_Global_List_Flag_36(void* self);  // 0x1403bed70

// Clears the flag byte at pending->+8 (pending = self->+0xb0) and calls
// 0x1403c1e60(first, self) when `id` equals the global list count.
void Clear_Pending_If_Count_Matches(void* first, void* self, std::int32_t id);  // 0x1403c1ce0

// 0x1403c2bf0. Returns +0x3c unchanged when signed +0x44 is nonzero.
float Float_3c_If_Int_44_Nonzero_AD(void* self);

}  // namespace leaf
