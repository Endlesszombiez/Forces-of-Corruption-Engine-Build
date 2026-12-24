#include "game/application/build_version.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/render_statistics.hpp"
// Leaf group u: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted.
#include <windows.h>

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_y/leaf_api_y.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"

namespace {

// ---- 0x140055600 ----------------------------------------------------------
// Original name unknown. The owner holds a count (int32 at +0x10) and a pointer
// to a table of 0x70-byte records (+0x8). Returns the index of the first record
// whose flag byte (+0x6c) is nonzero, whose int32 at +0x58 equals `key_a` and
// whose int32 at +0x5c equals `key_b`; returns -1 when there is none.
struct ActiveRecord {
    std::uint8_t Pad_00[0x58];
    std::int32_t KeyA_58;
    std::int32_t KeyB_5c;
    std::uint8_t Pad_60[0xc];
    std::uint8_t Active_6c;
    std::uint8_t Pad_6d[0x3];
};
static_assert(sizeof(ActiveRecord) == 0x70);
static_assert(offsetof(ActiveRecord, KeyA_58) == 0x58);
static_assert(offsetof(ActiveRecord, KeyB_5c) == 0x5c);
static_assert(offsetof(ActiveRecord, Active_6c) == 0x6c);

struct ActiveRecordOwner {
    std::uint8_t Pad_00[0x8];
    ActiveRecord* Records_08;
    std::int32_t Count_10;
};
static_assert(offsetof(ActiveRecordOwner, Records_08) == 0x8);
static_assert(offsetof(ActiveRecordOwner, Count_10) == 0x10);

std::int32_t Find_Active_Record_Index_By_Key_Pair(void* self, std::int32_t key_a, std::int32_t key_b) {
    auto* owner = static_cast<ActiveRecordOwner*>(self);
    const std::int32_t count = owner->Count_10;
    for (std::int32_t index = 0; index < count; ++index) {
        const ActiveRecord& record = owner->Records_08[index];
        if (record.Active_6c != 0 && record.KeyA_58 == key_a && record.KeyB_5c == key_b) {
            return index;
        }
    }
    return -1;
}
REIMPL_REPLACE(0x140055600, Find_Active_Record_Index_By_Key_Pair);

// ---- 0x14006a000 ----------------------------------------------------------
// Constructor of the RTTI class SteamClass (vtable 0x140803550). Sets the
// vtable pointer and clears the two pointer fields after it. Returns `this`.
struct SteamClassObject {
    void* Vtable_00;
    void* Field_08;
    void* Field_10;
};
static_assert(offsetof(SteamClassObject, Field_08) == 0x8);
static_assert(offsetof(SteamClassObject, Field_10) == 0x10);


// ---- 0x1400e9400 ----------------------------------------------------------
// Original name unknown. printf-style wrapper: formats the wide string `format`
// with the variadic arguments that follow it, to `stream`, using the common
// stdio options (0x140022b20 returns the pointer to the option word). Returns
// the character count from __stdio_common_vfwprintf.
std::int32_t Wide_Fprintf_Stream(void* stream, const wchar_t* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const std::uint64_t options = foundation::formatting::Printf_Options();
    const std::int32_t result = foundation::formatting::Wide_Stream( options, stream, format,
                                                           static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    return result;
}
REIMPL_REPLACE(0x1400e9400, Wide_Fprintf_Stream);

// ---- 0x14013d4a0 ----------------------------------------------------------
// Original name unknown. Adds `delta` (converted to float) to the first float of
// the current entry of a 48-byte table at 0x140a6e750; the index is the int32 at
// 0x140a6e740. Then it tail-jumps to 0x14017fc10 with the caller's remaining
// argument registers (rdx, r8, r9) unchanged, so it returns that routine's bool.
bool Add_Int_To_Current_Float_Then_Forward(std::int32_t delta, void* out_a, std::int32_t mode,
                                           void* out_b) {
    const auto index = static_cast<std::int64_t>(*engine::graphics::Statistics_Field<std::int32_t,0>());
    float* entry = engine::graphics::Statistics_Field<float,16>() + index * 12;  // 12 floats = 48 bytes
    *entry = static_cast<float>(delta) + *entry;
    return static_cast<bool>(leaf::Store_Two_Global_Lookups(delta, static_cast<std::uint64_t*>(out_a), static_cast<std::uint32_t>(mode), static_cast<std::uint64_t*>(out_b)));
}
REIMPL_REPLACE(0x14013d4a0, Add_Int_To_Current_Float_Then_Forward);

// ---- 0x1401a84b0 ----------------------------------------------------------
// Original name unknown. Legacy snprintf-style wrapper: formats into `buffer`
// (`count` characters) through the common stdio options with the bit 0 set
// (0x140774a48, the legacy no-terminator variant). Returns the character count,
// or -1 when the result is negative.
std::int32_t Snprintf_Legacy_Checked(char* buffer, std::size_t count, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const std::uint64_t options = foundation::formatting::Printf_Options() | 1;
    const std::int32_t result =
        foundation::formatting::Narrow( options, buffer, count, format,
                                   static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    return result < 0 ? -1 : result;
}
REIMPL_REPLACE(0x1401a84b0, Snprintf_Legacy_Checked);

// ---- 0x1401be8c0 ----------------------------------------------------------
// Original name unknown. Wide printf to stdout: `format` is the only named
// argument; the variadic arguments follow it. The stream is __acrt_iob_func(1).
std::int32_t Wide_Printf_To_Stdout(const wchar_t* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    void* stdout_stream = stdout;
    const std::uint64_t options = foundation::formatting::Printf_Options();
    const std::int32_t result = foundation::formatting::Wide_Stream( options, stdout_stream, format,
                                                           static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    return result;
}
REIMPL_REPLACE(0x1401be8c0, Wide_Printf_To_Stdout);

// ---- 0x1401c3b70 ----------------------------------------------------------
// Original name unknown. The owner has a std::list-shaped container at +0x90
// (sentinel node pointer) with its size at +0x98. Searches the list in order for
// the first object whose flag byte (+0xe0) is zero and whose int32 key (+0) is
// `key`. If one is found and it is not null, calls leaf::Find_Entry_By_Name
// (0x1401e1ef0, registered in leaf_a) with (object, param3)
// and, when that returns a non-null record, stores `flag` at its +0x2a9 byte.
// Does nothing when the list is empty or no object matches.
struct KeyedObject {
    std::int32_t Key_00;
    std::uint8_t Pad_04[0xdc];
    std::uint8_t Flag_e0;
};
static_assert(offsetof(KeyedObject, Flag_e0) == 0xe0);

struct KeyedListNode {
    KeyedListNode* Next_00;
    std::uint8_t Pad_08[0x8];
    KeyedObject* Object_10;
};
static_assert(offsetof(KeyedListNode, Object_10) == 0x10);

struct KeyedListOwner {
    std::uint8_t Pad_00[0x90];
    KeyedListNode* Head_90;
    std::uint64_t Count_98;
};
static_assert(offsetof(KeyedListOwner, Head_90) == 0x90);
static_assert(offsetof(KeyedListOwner, Count_98) == 0x98);

struct FlaggedRecord {
    std::uint8_t Pad_00[0x2a9];
    std::uint8_t Flag_2a9;
};
static_assert(offsetof(FlaggedRecord, Flag_2a9) == 0x2a9);

void Find_Keyed_Object_Set_Flag(void* self, std::int32_t key, void* param3, std::uint8_t flag) {
    auto* owner = static_cast<KeyedListOwner*>(self);
    if (owner->Count_98 == 0) {
        return;
    }
    KeyedListNode* head = owner->Head_90;
    for (KeyedListNode* node = head->Next_00; node != head; node = node->Next_00) {
        KeyedObject* object = node->Object_10;
        if (object->Flag_e0 == 0 && object->Key_00 == key) {
            void* record = leaf::Find_Entry_By_Name(static_cast<void*>(object),
                                                    static_cast<const std::string*>(param3));
            if (record != nullptr) {
                static_cast<FlaggedRecord*>(record)->Flag_2a9 = flag;
            }
            return;
        }
    }
}
REIMPL_REPLACE(0x1401c3b70, Find_Keyed_Object_Set_Flag);

// ---- 0x1401d7840 ----------------------------------------------------------
// Original name unknown. Tests whether the point (x, y) lies inside the rectangle
// (x, y, width, height), edges included. The first argument (rcx) is not read by
// the original; it is kept so that `point` and `rect` arrive in rdx and r8.
// Each test is written so that a NaN fails it, as the original's jb/ja do.
bool Point_In_Rect_Inclusive(void* unused, const float* point, const float* rect) {
    (void)unused;
    if (!(point[0] >= rect[0])) {
        return false;
    }
    if (!(point[1] >= rect[1])) {
        return false;
    }
    if (point[0] > rect[0] + rect[2]) {
        return false;
    }
    if (point[1] > rect[1] + rect[3]) {
        return false;
    }
    return true;
}
REIMPL_REPLACE(0x1401d7840, Point_In_Rect_Inclusive);

// ---- 0x140216870 ----------------------------------------------------------
// Original name unknown. Returns the eight-byte global at 0x140a7d078 (its
// type is not known; the value is returned as read).
std::uint64_t Read_Qword_Global_140a7d078() {
    return reinterpret_cast<std::uintptr_t>(engine::build::Current().Source());
}
REIMPL_REPLACE(0x140216870, Read_Qword_Global_140a7d078);

}  // namespace

// ---- Routines declared in leaf_api_u.hpp (leaf::) ----------------------------

namespace {

// ---- 0x14018b120 layout ----------------------------------------------------
struct D3dEffectInstanceObject {
    void* Vtable_00;
    std::uint8_t Pad_08[0x8];
    void* Vtable_10;
    std::uint8_t Pad_18[0x18];
    std::uint64_t Field_30;
    std::uint64_t Field_38;
    std::uint64_t Field_40;
    std::uint64_t Field_48;
    std::uint64_t Field_50;
    std::uint64_t Field_58;
};
static_assert(offsetof(D3dEffectInstanceObject, Vtable_10) == 0x10);
static_assert(offsetof(D3dEffectInstanceObject, Field_30) == 0x30);
static_assert(offsetof(D3dEffectInstanceObject, Field_58) == 0x58);
static_assert(sizeof(D3dEffectInstanceObject) == 0x60);

// ---- 0x140197f80 layout (the base sub-object is at +0x20) ------------------
struct D3dRenderTargetObject {
    void* Vtable_00;
    std::uint32_t Field_08;
    std::uint8_t Pad_0c[0x4];
    void* Vtable_10;
    std::uint64_t Field_18;
    void* Vtable_20;
    std::uint8_t Pad_28[0x10];
    std::uint64_t Field_38;
    std::uint64_t Field_40;
    std::uint32_t Field_48;
    // The original writes qwords at 0x4c and 0x54, which are only 4-byte aligned;
    // they are declared as dword halves (same bytes).
    std::uint32_t Field_4c;
    std::uint32_t Field_50;
    std::uint32_t Field_54;
    std::uint32_t Field_58;
    std::uint32_t Field_5c;
    std::uint64_t Field_60;
};
static_assert(offsetof(D3dRenderTargetObject, Vtable_10) == 0x10);
static_assert(offsetof(D3dRenderTargetObject, Field_18) == 0x18);
static_assert(offsetof(D3dRenderTargetObject, Vtable_20) == 0x20);
static_assert(offsetof(D3dRenderTargetObject, Field_38) == 0x38);
static_assert(offsetof(D3dRenderTargetObject, Field_48) == 0x48);
static_assert(offsetof(D3dRenderTargetObject, Field_4c) == 0x4c);
static_assert(offsetof(D3dRenderTargetObject, Field_50) == 0x50);
static_assert(offsetof(D3dRenderTargetObject, Field_54) == 0x54);
static_assert(offsetof(D3dRenderTargetObject, Field_58) == 0x58);
static_assert(offsetof(D3dRenderTargetObject, Field_5c) == 0x5c);
static_assert(offsetof(D3dRenderTargetObject, Field_60) == 0x60);
static_assert(sizeof(D3dRenderTargetObject) == 0x68);

// ---- 0x140198890 layout (the base sub-object is at +0x20) ------------------
struct D3dDepthBufferObject {
    void* Vtable_00;
    std::uint32_t Field_08;
    std::uint8_t Pad_0c[0x4];
    void* Vtable_10;
    std::uint64_t Field_18;
    void* Vtable_20;
    std::uint8_t Pad_28[0x10];
    std::uint64_t Field_38;
    std::uint64_t Field_40;
    std::uint64_t Field_48;
    std::uint32_t Field_50;
    float Field_54;  // 1.0f
    float Field_58;  // 1.0f
    std::uint32_t Field_5c;
};
static_assert(offsetof(D3dDepthBufferObject, Vtable_10) == 0x10);
static_assert(offsetof(D3dDepthBufferObject, Field_18) == 0x18);
static_assert(offsetof(D3dDepthBufferObject, Vtable_20) == 0x20);
static_assert(offsetof(D3dDepthBufferObject, Field_38) == 0x38);
static_assert(offsetof(D3dDepthBufferObject, Field_48) == 0x48);
static_assert(offsetof(D3dDepthBufferObject, Field_50) == 0x50);
static_assert(offsetof(D3dDepthBufferObject, Field_54) == 0x54);
static_assert(offsetof(D3dDepthBufferObject, Field_58) == 0x58);
static_assert(offsetof(D3dDepthBufferObject, Field_5c) == 0x5c);
static_assert(sizeof(D3dDepthBufferObject) == 0x60);

}  // namespace

// Constructor of the RTTI class alD3dEffectInstance. Runs the base constructor
// 0x1401b5580 on the object first, then sets two vtable pointers (offsets 0 and
// 0x10) and clears six qwords from 0x30 to 0x58. Returns `this`.

// Constructor of the RTTI class alD3dRenderTarget (derived from alRenderTarget).
// The base sub-object at offset 0x20 is constructed by 0x1401ab9f0 and then
// given the derived vtable pointers. Returns `this`.


// Constructor of the RTTI class alD3dDepthBuffer (derived from alDepthBuffer).
// Same shape as the render target constructor: the base sub-object at 0x20 is
// built by 0x1401ab9f0, then the derived vtables and the fields are set.
// Returns `this`.


// 0x14020d140. Two float products: a = (p1*q1 + q0*p0) * p6 and
// b = (p3*q1 + p2*q0) * p7, where p = first and q = second. Returns
// (float)|b| + (float)|a|, with |x| taken through 0x1407760bc (fabs).
float leaf::Abs_Weighted_Pair_Sum(const void* first_void, const void* second_void) {
    const auto* first = static_cast<const float*>(first_void);
    const auto* second = static_cast<const float*>(second_void);
    const float a = (first[1] * second[1] + second[0] * first[0]) * first[6];
    const float b = (first[3] * second[1] + first[2] * second[0]) * first[7];
    const float abs_a = static_cast<float>(foundation::Absolute(static_cast<double>(a)));
    const float abs_b = static_cast<float>(foundation::Absolute(static_cast<double>(b)));
    return abs_b + abs_a;
}
REIMPL_REPLACE(0x14020d140, leaf::Abs_Weighted_Pair_Sum);

// Entry point for other groups (leaf_api_u.hpp).
std::uint64_t leaf::Read_Qword_Global_140a7d078() {
    return ::Read_Qword_Global_140a7d078();
}

namespace leaf { std::int32_t Find_Active_Record_Index_KI(void* self, std::int32_t a, std::int32_t b) { return ::Find_Active_Record_Index_By_Key_Pair(self, a, b); } }  // 0x140055600
namespace leaf { bool Add_Int_To_Current_Float_Then_Forward_KY_Entry(std::int32_t delta, void* out_a, std::int32_t mode, void* out_b) { return Add_Int_To_Current_Float_Then_Forward(delta, out_a, mode, out_b); } }  // 0x14013d4a0

namespace leaf {bool Point_In_Rect_Inclusive_U(void* self,const float* point,const float* rect){return ::Point_In_Rect_Inclusive(self,point,rect);}}

namespace engine::ui {
void Set_Named_Custom_Image_Scrolling(void* manager,std::uint32_t id,const void* name,std::uint8_t flag) {
    ::Find_Keyed_Object_Set_Flag(manager,std::bit_cast<std::int32_t>(id),const_cast<void*>(name),flag);
}
}
