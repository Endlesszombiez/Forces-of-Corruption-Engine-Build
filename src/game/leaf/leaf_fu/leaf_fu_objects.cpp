#include "game/render/primitive_buffers.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf group fu: small routines on object fields. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"

namespace leaf {
namespace {

// ---- 0x14015e890 -----------------------------------------------------------
// Original name unknown. Reads the inner object at +0x118. When its int at
// +0x8b0 is 3 the original tail-jumps to 0x140168130(this, dl = 1), so this
// returns that callee's rax. Otherwise rax still holds the inner pointer,
// which is what the function returns.
struct Owner_Inner_118 {
    std::uint8_t Pad_0[0x118];
    void* Inner_118;
};
static_assert(offsetof(Owner_Inner_118, Inner_118) == 0x118);

struct Inner_Mode_8b0 {
    std::uint8_t Pad_0[0x8b0];
    std::int32_t Mode_8b0;
};
static_assert(offsetof(Inner_Mode_8b0, Mode_8b0) == 0x8b0);

// ---- 0x140163a30 -----------------------------------------------------------
// Original name unknown. Returns 1 when the byte at +0x2cc is set. Otherwise
// with inner->+0x1107 clear: returns the byte at +0x194 when inner->+0x8a0 is
// set, inner->+0x8c4 is nonzero and +0xf8 is not positive, else 0. With
// inner->+0x1107 set it returns 1 when +0xf8 is not positive, else 0. The
// result is uint32 because the byte path is a movzx eax.
struct Owner_Query_163 {
    std::uint8_t Pad_0[0xf8];
    std::int32_t Count_f8;
    std::uint8_t Pad_fc[0x118 - 0xfc];
    void* Inner_118;
    std::uint8_t Pad_120[0x194 - 0x120];
    std::uint8_t Byte_194;
    std::uint8_t Pad_195[0x2cc - 0x195];
    std::uint8_t Byte_2cc;
};
static_assert(offsetof(Owner_Query_163, Count_f8) == 0xf8);
static_assert(offsetof(Owner_Query_163, Inner_118) == 0x118);
static_assert(offsetof(Owner_Query_163, Byte_194) == 0x194);
static_assert(offsetof(Owner_Query_163, Byte_2cc) == 0x2cc);

struct Inner_Query_163 {
    std::uint8_t Pad_0[0x8a0];
    std::uint8_t Byte_8a0;
    std::uint8_t Pad_8a1[0x8c4 - 0x8a1];
    std::int32_t Int_8c4;
    std::uint8_t Pad_8c8[0x1107 - 0x8c8];
    std::uint8_t Byte_1107;
};
static_assert(offsetof(Inner_Query_163, Byte_8a0) == 0x8a0);
static_assert(offsetof(Inner_Query_163, Int_8c4) == 0x8c4);
static_assert(offsetof(Inner_Query_163, Byte_1107) == 0x1107);

// ---- 0x1401709a0 -----------------------------------------------------------
// Original name unknown. Copies the records in [first, last) to dest, one at a
// time in order. Each record is 28 bytes: a word at +0, a word at +2 and six
// dwords at +4..+0x1b. Returns dest advanced past the last copied record (dest
// itself when the range is empty). The first argument is unused.
struct Record28 {
    std::uint16_t Word_0;
    std::uint16_t Word_2;
    std::uint32_t Dwords_4[6];
};
static_assert(sizeof(Record28) == 0x1c);

// ---- 0x140173100 -----------------------------------------------------------
// Original name unknown. Unless the calling thread is the thread recorded in
// global 0x140a155d0 while the flag at 0x140a62740 is set, sets the byte at
// +0x414 of the sub-object (+0x118 of each entry) for every pointer in the
// vector at +0xd0 (begin) / +0xd8 (end). The count is re-read after each store,
// as the original does.
struct Sub_414 {
    std::uint8_t Pad_0[0x414];
    std::uint8_t Byte_414;
};
static_assert(offsetof(Sub_414, Byte_414) == 0x414);

struct Entry_118 {
    std::uint8_t Pad_0[0x118];
    Sub_414* Sub_118;
};
static_assert(offsetof(Entry_118, Sub_118) == 0x118);

struct Owner_Entries_d0 {
    std::uint8_t Pad_0[0xd0];
    Entry_118** Begin_d0;
    Entry_118** End_d8;
};
static_assert(offsetof(Owner_Entries_d0, Begin_d0) == 0xd0);
static_assert(offsetof(Owner_Entries_d0, End_d8) == 0xd8);

std::uint64_t Entry_Count_d0(const Owner_Entries_d0* owner) {
    return static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(owner->End_d8) -
                                      reinterpret_cast<std::uintptr_t>(owner->Begin_d0)) >>
           3;
}

// The original calls the Win32 GetCurrentThreadId through its import slot.
using Get_Current_Thread_Id_Fn = std::uint32_t (*)();

// ---- 0x14017fbe0 -----------------------------------------------------------
// Original name unknown. Stores 0x1401854d0(global 0x140a6fe48, index) into
// *first and returns true. The index is the 32-bit ecx value passed on as edx.

// ---- 0x1401855a0 -----------------------------------------------------------
// Original name unknown. Clears the dword at +0x18, the qword at +0x20, the
// dword at +0x28 and the qword at +0x30. Then, for each pointer in the vector
// at +0 (begin) / +8 (end), it calls 0x1401ace00 on it. That routine is
// tiny::Store_Byte_Field<0x14, 1>, so it stores 1 at +0x14 of the element.
struct Owner_Fields_18 {
    void** Begin_0;
    void** End_8;
    std::uint8_t Pad_10[8];
    std::uint32_t Dword_18;
    std::uint8_t Pad_1c[4];
    std::uint64_t Qword_20;
    std::uint32_t Dword_28;
    std::uint8_t Pad_2c[4];
    std::uint64_t Qword_30;
};
static_assert(offsetof(Owner_Fields_18, Begin_0) == 0x0);
static_assert(offsetof(Owner_Fields_18, End_8) == 0x8);
static_assert(offsetof(Owner_Fields_18, Dword_18) == 0x18);
static_assert(offsetof(Owner_Fields_18, Qword_20) == 0x20);
static_assert(offsetof(Owner_Fields_18, Dword_28) == 0x28);
static_assert(offsetof(Owner_Fields_18, Qword_30) == 0x30);

struct Mark_Entry_14 {
    std::uint8_t Pad_0[0x14];
    std::uint8_t Byte_14;
};
static_assert(offsetof(Mark_Entry_14, Byte_14) == 0x14);

std::uint64_t Owner_Count_0(const Owner_Fields_18* owner) {
    return static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(owner->End_8) -
                                      reinterpret_cast<std::uintptr_t>(owner->Begin_0)) >>
           3;
}

}  // namespace

// ---- 0x14015e890 -----------------------------------------------------------
std::uint64_t Inner_Mode3_Dispatch(void* self) {
    auto* owner = static_cast<Owner_Inner_118*>(self);
    auto* inner = static_cast<Inner_Mode_8b0*>(owner->Inner_118);
    if (inner->Mode_8b0 == 3) {
        return static_cast<std::uint64_t>(leaf::Refresh_Particles_YI(self, std::uint8_t{1}));
    }
    return reinterpret_cast<std::uint64_t>(inner);
}

// ---- 0x140163a30 -----------------------------------------------------------
std::uint32_t Query_Flag_Or_Byte_194(void* self) {
    auto* owner = static_cast<Owner_Query_163*>(self);
    if (owner->Byte_2cc != 0) {
        return 1;
    }
    auto* inner = static_cast<Inner_Query_163*>(owner->Inner_118);
    if (inner->Byte_1107 == 0) {
        if (inner->Byte_8a0 != 0 && inner->Int_8c4 != 0 && owner->Count_f8 <= 0) {
            return owner->Byte_194;
        }
        return 0;
    }
    return owner->Count_f8 < 1 ? 1u : 0u;
}

// ---- 0x1401709a0 -----------------------------------------------------------
void* Copy_Record28_Range(void* /*unused*/, const void* first, const void* last, void* dest) {
    const auto* source = static_cast<const Record28*>(first);
    const auto* source_end = static_cast<const Record28*>(last);
    auto* out = static_cast<Record28*>(dest);
    for (; source != source_end; ++source, ++out) {
        *out = *source;
    }
    return out;
}

// ---- 0x140173100 -----------------------------------------------------------
void Set_Byte_414_On_Entries(void* self, std::uint8_t value) {
    auto* owner = static_cast<Owner_Entries_d0*>(self);
    const auto get_thread_id = *reimpl::at<Get_Current_Thread_Id_Fn>(reimpl::Import::KERNEL32_GetCurrentThreadId);
    const std::uint32_t thread_id = get_thread_id();
    if (thread_id == *engine::threading::Main_Id_Field<std::uint32_t>() &&
        *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() != 0) {
        return;
    }
    if (Entry_Count_d0(owner) == 0) {
        return;
    }
    std::uint32_t index = 0;
    do {
        const std::uint32_t next = index + 1;
        owner->Begin_d0[index]->Sub_118->Byte_414 = value;
        index = next;
    } while (static_cast<std::uint64_t>(index) < Entry_Count_d0(owner));
}

// ---- 0x14017fbe0 -----------------------------------------------------------


// ---- 0x1401855a0 -----------------------------------------------------------
void Clear_Fields_And_Mark_Entries(void* self) {
    engine::graphics::Reset_Primitive_Index_Pool(self);
}

// ---- 0x1401859f0 -----------------------------------------------------------


// ---- 0x140185b70 -----------------------------------------------------------


}  // namespace leaf

REIMPL_REPLACE(0x14015e890, leaf::Inner_Mode3_Dispatch);
REIMPL_REPLACE(0x140163a30, leaf::Query_Flag_Or_Byte_194);
REIMPL_REPLACE(0x1401709a0, leaf::Copy_Record28_Range);
REIMPL_REPLACE(0x140173100, leaf::Set_Byte_414_On_Entries);
