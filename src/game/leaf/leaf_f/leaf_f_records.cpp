#include "game/foundation/completion_callbacks.hpp"
// Records, Float4 helpers, pair queue and cached-value helpers. Original
// names are unknown for all of them.
#include <cstdint>
#include <memory>
#include <new>

#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"

namespace leaf_f {

namespace {

// Copies four 32-bit words (bit copy, no float conversion), as 0x1401f9320.
void Copy_Float4_Bits(float* destination, const float* source) {
    auto* d = reinterpret_cast<std::uint32_t*>(destination);
    const auto* s = reinterpret_cast<const std::uint32_t*>(source);
    for (int i = 0; i < 4; ++i) {
        d[i] = s[i];
    }
}

}  // namespace

// 0x1401caf40. The wstring is an empty std::wstring (size 0, capacity 7); the
// original writes only its first character and the size and capacity words,
// so the rest of its small buffer is whatever the default constructor leaves.
// Both Float4 blocks become 1.0f, the int and the owned object are cleared.
Record50* Init_Record50(Record50* self) {
    new (&self->Name_0) std::wstring();
    for (int i = 0; i < 4; ++i) {
        self->Vec_20[i] = 1.0f;
        self->Vec_30[i] = 1.0f;
    }
    self->Field_40 = 0;
    self->Object_48 = nullptr;
    return self;
}
REIMPL_REPLACE(0x1401caf40, Init_Record50);

// 0x1401caed0. Copy-constructs the record: the wstring first (0x14007a960 is
// the wstring copy constructor), then both Float4 blocks as bit copies, the
// int, and finally the owned object, which is cloned through vtable slot 22
// (+0xb0) of its unrecovered class. The clone is null when the source is.
Record50* Copy_Record50(Record50* self, const Record50* source) {
    new (&self->Name_0) std::wstring(source->Name_0);
    Copy_Float4_Bits(self->Vec_20, source->Vec_20);
    Copy_Float4_Bits(self->Vec_30, source->Vec_30);
    self->Field_40 = source->Field_40;
    self->Object_48 = nullptr;
    if (source->Object_48 != nullptr) {
        void** vtable = *static_cast<void***>(source->Object_48);
        self->Object_48 = reinterpret_cast<void* (*)(void*)>(vtable[22])(source->Object_48);
    }
    return self;
}
REIMPL_REPLACE(0x1401caed0, Copy_Record50);

// 0x1401cb250. Releases the owned object through its deleting destructor
// (vtable slot 0 with flags 1), clears the pointer, then destroys the wstring.
// The two Float4 blocks need no destruction (the original calls an empty
// routine for each). The original tail-jumps to the wstring tidy routine.
void Destroy_Record50_Members(Record50* self) {
    if (self->Object_48 != nullptr) {
        void** vtable = *static_cast<void***>(self->Object_48);
        reinterpret_cast<void (*)(void*, int)>(vtable[0])(self->Object_48, 1);
    }
    self->Object_48 = nullptr;
    std::destroy_at(&self->Name_0);
}
REIMPL_REPLACE(0x1401cb250, Destroy_Record50_Members);

// 0x1401ff040: append to the mode-selected owned completion list.
void Push_Pointer_Pair(void* first, void* second) {
    foundation::enqueue_completion_callback(first, second);
}
REIMPL_REPLACE(0x1401ff040, Push_Pointer_Pair);

// 0x140202370. Stores an int at +0 and a 16-bit value at +4; bytes 6..7 are
// zero. Returns the record.
IntWordRecord* Init_Int_Word_Record(IntWordRecord* self, std::int32_t value, std::uint16_t flag) {
    self->Value_0 = value;
    self->Flag_4 = flag;
    self->Pad_6 = 0;
    return self;
}
REIMPL_REPLACE(0x140202370, Init_Int_Word_Record);

// 0x1402acb70. Address of record `index` in the array at +0xc8. The stride is
// 72 bytes (index * 9 * 8). No bounds check.
Record72* Record72_At_Index(Record72Owner* self, std::int32_t index) {
    return &self->Records_c8[index];
}
REIMPL_REPLACE(0x1402acb70, Record72_At_Index);

// 0x1402ac5a0. The pointer at +0x488 when the count at +0x490 is at least 1,
// otherwise null.



// 0x1402824d0. False for index -1 (the original returns false without
// reading the array); otherwise whether element `index` equals 1.
bool Get_Flag_Is_One(FlagTableOwner* self, std::int32_t index) {
    if (index == -1) {
        return false;
    }
    return self->Flags_370[index] == 1;
}
REIMPL_REPLACE(0x1402824d0, Get_Flag_Is_One);

// 0x14028b060. True when the pointer at +0x38 is set, the int at +0x18 is 3
// and the int at +0x20 is not 1.
bool Has_Kind3_Pointer_Not_Kind1(KindOwner* self) {
    return self->Pointer_38 != nullptr && self->Kind_18 == 3 && self->Kind_20 != 1;
}
REIMPL_REPLACE(0x14028b060, Has_Kind3_Pointer_Not_Kind1);

// 0x140271c80. Returns the cached value at +0x1c. When that cache is negative
// it is refreshed through 0x14013e360 (first out-value to +0x18, second to
// +0x1c) and the second value is returned; a null source returns 0 and leaves
// the cache alone.

// 0x140271cd0. Same cache as Get_Cached_Value_1C, but the check and the
// returned value use the cache at +0x18 (the first out-value).

// 0x1401f9440 is an empty routine in the original, so the Float4 members
// need no teardown here.

// 0x140264670. Sets bit 7 of the flag byte at +0x30 of the owned object to the
// low bit of `flag` (the original shifts the byte left by 7). Null object is a
// no-op.
void Set_Flag_Bit7(FlagOwner* self, std::uint8_t flag) {
    FlagObject* object = self->Object_48;
    if (object != nullptr) {
        object->Flags_30 = static_cast<std::uint8_t>((object->Flags_30 & 0x7f) | (flag << 7));
    }
}
REIMPL_REPLACE(0x140264670, Set_Flag_Bit7);

// 0x140265d10. Replaces the owned object at +0x48 with `object` and links the
// two. The old object's back-link at +0xb8 is cleared, the old object is
// released (vtable slot 1), the new one is addref'd (slot 0) and its back-link
// is set to this owner. A null new object skips the addref and back-link.
// Both the back-link clear and the set go through the unrecovered class.
// The original tail-calls 0x1402660f0, which is called here as well.

}  // namespace leaf_f
namespace leaf { void* Record72_At_Index_Entry(void* self, std::int32_t index) { return leaf_f::Record72_At_Index(static_cast<leaf_f::Record72Owner*>(self), index); } }  // 0x1402acb70


namespace engine::ui {
void Construct_Listbox_Column(void* self) {leaf_f::Init_Record50(static_cast<leaf_f::Record50*>(self));}
void Copy_Listbox_Column(void* self,const void* source) {leaf_f::Copy_Record50(static_cast<leaf_f::Record50*>(self),static_cast<const leaf_f::Record50*>(source));}
void Destroy_Listbox_Column(void* self) {leaf_f::Destroy_Record50_Members(static_cast<leaf_f::Record50*>(self));}
}
