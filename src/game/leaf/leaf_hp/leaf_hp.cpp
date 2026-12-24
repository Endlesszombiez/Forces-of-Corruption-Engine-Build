#include "game/render/shader_quality.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/render_state.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/window_state.hpp"
// Leaf group hp: small original routines with no direct callers (see
// CALLBACK_ROUND.txt). Original names are unknown for all of them; the names
// describe what each routine does. Routines whose target or callee signature
// could not be confirmed are listed in REPORT.txt, not written here.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"

namespace {

// Probe used by two routines below: 0x140198380 ignores its arguments in the
// decompiled body, but the original passes the object and 0 in rcx/edx, so
// the call does the same. The result is an int tested for zero.
bool Probe_Result_Is_Zero(void* object) {
    if (object == nullptr) {
        return false;
    }
    return static_cast<std::int32_t>(leaf::Copy_Render_Target_To_Back_Buffer_PY(object, std::uint32_t{0})) == 0;
}

// ---- 0x1401775f0 ------------------------------------------------------------
// Original name unknown. Returns true for code 0xf100 or 0xf170 (computed
// with 64-bit arithmetic on rcx) while the global byte at 0x140a6d420 is zero.
std::uint32_t Code_F100_Or_F170_Enabled(std::uint64_t code) {
    if (code != 0xf100 && code != 0xf170) {
        return 0;
    }
    return *engine::graphics::Windowed_Field<std::uint8_t>() == 0 ? 1u : 0u;
}
REIMPL_REPLACE(0x1401775f0, Code_F100_Or_F170_Enabled);

// ---- 0x14013d310 ------------------------------------------------------------
// Original name unknown. Takes an object pointer; null gives false, otherwise
// the probe result must be zero.
bool Is_Probe_Clear(void* object) {
    return Probe_Result_Is_Zero(object);
}
REIMPL_REPLACE(0x14013d310, Is_Probe_Clear);

// ---- 0x140181c20 ------------------------------------------------------------
// Original name unknown. Same probe as Is_Probe_Clear, applied to the object
// pointer stored in global 0x140a6fe30.
bool Is_Global_Probe_Clear() {
    return Probe_Result_Is_Zero(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Previous>());
}
REIMPL_REPLACE(0x140181c20, Is_Global_Probe_Clear);

// ---- 0x140181af0 ------------------------------------------------------------
// Original name unknown. Stores the argument into the int global at
// 0x140a6fe80, then zeroes one int field of the object in global 0x140a6fde0
// (offset 0x38) and one int field of the object in global 0x140a6fdd0 (offset
// 0x2c). Both object pointers are read before the store; each is skipped when
// null. The objects' classes are unknown, so only the fields used are named.
struct Target_38 {
    std::uint8_t pad_0000[0x38];
    std::int32_t field_38;
};
static_assert(offsetof(Target_38, field_38) == 0x38);

struct Target_2c {
    std::uint8_t pad_0000[0x2c];
    std::int32_t field_2c;
};
static_assert(offsetof(Target_2c, field_2c) == 0x2c);

// Returns the second object pointer (rax holds it at the ret).

// ---- 0x140189a80 ------------------------------------------------------------
// Original name unknown. Allocates count * 2 bytes through the game's
// operator new (0x140769c9c) and stores the pointer in *slot. The count is
// sign-extended to 64 bits; a product that overflows (count >= 2^63 as
// unsigned, i.e. negative) becomes SIZE_MAX (cmovo). The pointer is also the
// return value.
void* Allocate_Doubled_Array(void** slot, std::int32_t count) {
    const auto n = static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    const std::uint64_t bytes = (n >> 63) != 0 ? ~std::uint64_t{0} : n * 2;
    void* data = reimpl::call<void*>(0x140769c9c, bytes);
    *slot = data;
    return data;
}
REIMPL_REPLACE(0x140189a80, Allocate_Doubled_Array);

// ---- 0x140189ac0 ------------------------------------------------------------
// Original name unknown. Allocates a + b product bytes: the 32-bit product
// (imul edx, r8d) is sign-extended to 64 bits and passed to operator new
// (0x140769c9c). The pointer is stored at +8 of the object and returned.
struct Array_Owner_8 {
    std::uint8_t pad_0000[8];
    void* data_8;
};
static_assert(offsetof(Array_Owner_8, data_8) == 0x8);

void* Allocate_Product_Array(void* self, std::int32_t a, std::int32_t b) {
    const auto product = static_cast<std::int32_t>(static_cast<std::uint32_t>(a) * static_cast<std::uint32_t>(b));
    const auto bytes = static_cast<std::uint64_t>(static_cast<std::int64_t>(product));
    void* data = reimpl::call<void*>(0x140769c9c, bytes);
    static_cast<Array_Owner_8*>(self)->data_8 = data;
    return data;
}
REIMPL_REPLACE(0x140189ac0, Allocate_Product_Array);

// ---- 0x1401b0510 ------------------------------------------------------------
// Original name unknown. Calls 0x14013f100 on the object, passes its 32-bit
// result to 0x1401aead0 with the object, increments the int at +0x1b0, and
// returns the callee's rax. 0x14013f100 is a jump to 0x1401789f0, which
// returns the owned shader-quality value (render/shader_quality.cpp);
// that global is read here directly.
struct Counter_Owner_1b0 {
    std::uint8_t pad_0000[0x1b0];
    std::int32_t counter_1b0;
};
static_assert(offsetof(Counter_Owner_1b0, counter_1b0) == 0x1b0);

std::uint64_t Bump_Counter_After_Refresh(void* self) {
    const std::uint32_t value = engine::graphics::Shader_Quality();
    const std::uint64_t result = static_cast<std::uint64_t>(leaf::Validate_Render_Effect_UU(self, value));
    ++static_cast<Counter_Owner_1b0*>(self)->counter_1b0;
    return result;
}
REIMPL_REPLACE(0x1401b0510, Bump_Counter_After_Refresh);

// ---- 0x1401b60e0 and 0x1401b6270 --------------------------------------------
// Original names unknown. Two near-identical forwarders. Each calls
// 0x140177df0(0, pointer field, 0, uint field at +0x14) and then tail-jumps to
// 0x140177db0 with the int at +0x18. They differ only in the pointer field:
// +0x20 for the first, +0x28 for the second.
struct Forward_Owner {
    std::uint8_t pad_0000[0x14];
    std::uint32_t field_14;
    std::uint32_t field_18;
    std::uint8_t pad_1c[4];
    void* field_20;
    void* field_28;
};
static_assert(offsetof(Forward_Owner, field_14) == 0x14);
static_assert(offsetof(Forward_Owner, field_18) == 0x18);
static_assert(offsetof(Forward_Owner, field_20) == 0x20);
static_assert(offsetof(Forward_Owner, field_28) == 0x28);

std::uint64_t Forward_Field_20_Refresh(void* self) {
    auto* owner = static_cast<Forward_Owner*>(self);
    static_cast<std::uint64_t>(leaf::Set_Stream_Source_MS(std::uint32_t{0}, owner->field_20, std::uint32_t{0}, owner->field_14));
    return static_cast<std::uint64_t>(leaf::Set_Global_FVF_RX(owner->field_18));
}
REIMPL_REPLACE(0x1401b60e0, Forward_Field_20_Refresh);

std::uint64_t Forward_Field_28_Refresh(void* self) {
    auto* owner = static_cast<Forward_Owner*>(self);
    static_cast<std::uint64_t>(leaf::Set_Stream_Source_MS(std::uint32_t{0}, owner->field_28, std::uint32_t{0}, owner->field_14));
    return static_cast<std::uint64_t>(leaf::Set_Global_FVF_RX(owner->field_18));
}
REIMPL_REPLACE(0x1401b6270, Forward_Field_28_Refresh);

// ---- 0x140156b10 ------------------------------------------------------------
// Original name unknown. Passes rcx, rdx, the two floats at [r8] and [r8+4]
// (xmm2, xmm3) and r9 (stack slot) to 0x140156b40 and returns rdx.
void* Forward_Pair_Float_Rdx(void* a, void* b, const float* pair, void* c) {
    leaf::Terrain_Point_At_Origin_TD(a, b, pair[0], pair[1], c);
    return b;
}
REIMPL_REPLACE(0x140156b10, Forward_Pair_Float_Rdx);

// ---- 0x140158a70 ------------------------------------------------------------
// Original name unknown. Copies the three floats at rdx into a stack temporary
// and passes its address to 0x140159970 together with the object in rcx.
void Forward_Vec3_Copy(void* self, const float* v) {
    float tmp[3] = {v[0], v[1], v[2]};
    leaf::Append_Spaced_Ribbon_Point_XP(self, tmp);
}
REIMPL_REPLACE(0x140158a70, Forward_Vec3_Copy);

// ---- 0x1401803f0 ------------------------------------------------------------
// Original name unknown. Takes a step, a pointer out-parameter and an int
// out-parameter, using the object in global 0x140a6fe70. The out-pointer
// receives the record at base + 24 * index (index at +0x3c); the int
// out-parameter receives the counter at +0x38. Both counters then advance by
// the step.

// Returns the old counter (eax at the ret).
std::uint32_t Take_Record_Slot(std::int32_t step, void** out_record, std::int32_t* out_next) {
    return engine::graphics::Advance_Primitive_Vertex_24(step,out_record,out_next);
}

// ---- 0x140196940 ------------------------------------------------------------
// Original name unknown. Copies the first three dwords of the 16-byte table
// entry at index (sign-extended) from the table at 0x140a700e8 into out.
// Returns the third dword (eax at the ret).
std::uint32_t Copy_Table_Triple_Record(std::int32_t index, std::uint32_t* out) {
    const std::uint8_t* table = engine::graphics::Lighting_Field<std::uint8_t,0x140a700e8>();
    const auto* record = reinterpret_cast<const std::uint32_t*>(table + static_cast<std::int64_t>(index) * 16);
    out[0] = record[0];
    out[1] = record[1];
    out[2] = record[2];
    return record[2];
}
REIMPL_REPLACE(0x140196940, Copy_Table_Triple_Record);

}  // namespace
namespace leaf { std::uint32_t Code_F100_Or_F170_Enabled_Entry(std::uint64_t code) { return Code_F100_Or_F170_Enabled(code); } }
namespace leaf { bool Global_Probe_Clear_Entry() { return Is_Global_Probe_Clear(); } }  // 0x140181c20
namespace leaf { std::uint32_t Take_Record_Slot_KK_Entry(std::int32_t step, void** record, std::int32_t* next) { return Take_Record_Slot(step, record, next); } }  // 0x1401803f0
