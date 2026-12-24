#include "game/text/mutable_text.hpp"
#include "game/render/light_context.hpp"
// Leaf group hm: small original routines called from one place each. Original
// names are unknown for all of them; the names describe what each routine does.
// Routines that could not be reproduced exactly are listed in REPORT.txt, not
// written here.

#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include <cwchar>
#include "game/leaf/leaf_hm/leaf_api_hm.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"

namespace {

// ---- 0x1401bb050 ------------------------------------------------------------
// Original name unknown. Takes two angles in degrees and writes a 3-float
// vector through `out` (returned in rax):
//   a = first * pi/180, b = pi/2 - second * pi/180
//   out[0] = sin(a) * sin(b)
//   out[1] = -(sin(b) * cos(a))
//   out[2] = cos(b)
// Native sin/cos replace the original CRT functions. Each is
// called only when the exponent bits of its argument exceed 0x1d000000; below
// that the sine is the argument itself and the cosine is 1.0f. Constants:
// 0.017453292f is the float at 0x14084e628 (pi/180), 1.5707964f is the float at
// 0x14081afc0 (pi/2), and 1.0f is at 0x1407ffaf8.
float* Degrees_Pair_To_Direction(float* out, float first_degrees, float second_degrees) {return engine::graphics::Light_Direction_From_Degrees(out,first_degrees,second_degrees);}

// ---- 0x1401ce690 ------------------------------------------------------------
// Original name unknown. Searches the owner's vector of entry pointers (begin
// at +0xa8, end at +0xb0) for the first entry whose name, a std::wstring
// pointer stored at entry +0x98, compares equal to `key` under _wcsicmp. The
// comparison is (entry name, key). Returns that entry, or null when none match.
struct Named_Entry_Hm {
    std::uint8_t Pad_0[0x98];
    std::wstring* Name_98;
};
static_assert(offsetof(Named_Entry_Hm, Name_98) == 0x98);

struct Named_Entry_List_Hm {
    std::uint8_t Pad_0[0xa8];
    Named_Entry_Hm** Begin_a8;
    Named_Entry_Hm** End_b0;
};
static_assert(offsetof(Named_Entry_List_Hm, Begin_a8) == 0xa8);
static_assert(offsetof(Named_Entry_List_Hm, End_b0) == 0xb0);

}  // namespace

namespace leaf {

// Untyped entry point so other leaf groups can call it through leaf_api_hm.hpp;
// the parameters are cast to their real types inside.
void* Find_Named_Entry(void* self_void, const void* key_void) {
    auto* self = static_cast<Named_Entry_List_Hm*>(self_void);
    const auto* key = static_cast<const std::wstring*>(key_void);
    // Count is (end - begin) / 8 as a 32-bit value, which is the element count.
    const std::int32_t count = static_cast<std::int32_t>(self->End_b0 - self->Begin_a8);
    for (std::int32_t index = 0; index < count; ++index) {
        Named_Entry_Hm* entry = self->Begin_a8[index];
        if (::_wcsicmp(entry->Name_98->c_str(), key->c_str()) == 0) {
            return entry;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1401ce690, leaf::Find_Named_Entry);

}  // namespace leaf

namespace {

// ---- 0x1401d2430 ------------------------------------------------------------
// Original name unknown. Writes `position` to *out first. Then, unless the gate
// byte at +0x18 is set and the gate check 0x1401d2210 returns a negative value,
// it queries the usp10 script handle at +0x20 through three pointers the loader
// 0x1401d25b0 fills in (0x140a13630 pLogAttr, 0x140a13638 pcOutChars, the second
// one called twice). If the attribute pointer or either count pointer is null,
// *out keeps `position`. Otherwise it scans backward from index min(position -
// 1, count) and stops at the first index that is a word break: attribute bit 8
// is set there, or bit 2 is clear there and set on the previous character.
// Index 0 is never examined. *out becomes that index, or 0 when no break is
// found.
struct Script_Break_Owner_Hm {
    std::uint8_t Pad_0[0x18];
    std::uint8_t Gate_18;
    std::uint8_t Pad_19[0x7];
    void* Script_Handle_20;
};
static_assert(offsetof(Script_Break_Owner_Hm, Gate_18) == 0x18);
static_assert(offsetof(Script_Break_Owner_Hm, Script_Handle_20) == 0x20);

using Script_Log_Attr_Fn = std::uint8_t* (*)(void*);
using Script_Count_Fn = std::int32_t* (*)(void*);

void Find_Break_Before_Position(void* self, std::int32_t position, std::int32_t* out) {
    engine::text::Previous_Boundary(self,position,out);
}

// ---- 0x1401d27c0 ------------------------------------------------------------
// Original name unknown. Inserts text into a wide-character buffer at
// `position`. The buffer is {wchar_t* data, int32 capacity, int32 length, byte
// dirty}. text_length -1 means the length is measured with lstrlenW. Returns
// false, changing nothing, when position is past the length, when the new
// length would reach 0xffff, or when growth 0x1401d24f0 fails. Otherwise the
// tail from position (with its terminator) moves right by text_length
// characters, the text is copied in, the length grows, and the dirty byte is
// set. The dirty byte is set after the copy, and the call returns true.
struct Wide_Text_Hm {
    wchar_t* Data_0;
    std::int32_t Capacity_8;
    std::int32_t Length_c;
    std::uint8_t Pad_10[0x8];
    std::uint8_t Dirty_18;
};
static_assert(offsetof(Wide_Text_Hm, Data_0) == 0x0);
static_assert(offsetof(Wide_Text_Hm, Capacity_8) == 0x8);
static_assert(offsetof(Wide_Text_Hm, Length_c) == 0xc);
static_assert(offsetof(Wide_Text_Hm, Dirty_18) == 0x18);

using Lstrlen_W_Fn = std::int32_t (*)(const wchar_t*);

bool Insert_Wide_Text(void* self, std::int32_t position, const wchar_t* text, std::int32_t text_length) {
    return engine::text::Insert(self,position,text,text_length);
}

}  // namespace
namespace leaf { float* Degrees_Pair_To_Direction_Entry(float* out, float first, float second) { return Degrees_Pair_To_Direction(out, first, second); } }  // 0x1401bb050
