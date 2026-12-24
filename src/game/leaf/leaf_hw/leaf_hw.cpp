#include "ranked_object.hpp"
#include <cstring>
// Leaf group hw: small original routines with no direct callers (see
// CALLBACK_ROUND.txt). Original names are unknown for all of them; the names
// describe what each routine does. Routines whose callees or return contract
// could not be confirmed are listed in REPORT.txt, not written here.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xx/leaf_api_xx.hpp"

namespace {

// Miles import slots used below (the same slots the leaf_bk and leaf_ah
// groups use): 0x1407fdb80 resumes a sample handle, 0x1407fdb08 pauses a
// stream handle (second argument 1).
using ResumeFn = void (*)(void*);
using PauseFn = void (*)(void*, std::int32_t);

// ---- 0x140228b90 ------------------------------------------------------------
// Original name unknown. Takes a base pointer and an int index; the record is
// 64 bytes (index * 64, sign-extended). When the armed byte is clear the
// routine returns false. Otherwise it resumes the handle at +0x28 unless the
// byte at +0x54 is set (no null check on the handle, as in the original),
// clears the armed byte and returns true.
struct Armed_Record_64 {
    std::uint8_t pad_00[0x28];
    void* handle_28;
    std::uint8_t pad_30;
    std::uint8_t armed_31;
    std::uint8_t pad_32[0x22];
    std::uint8_t flag_54;
};
static_assert(offsetof(Armed_Record_64, handle_28) == 0x28);
static_assert(offsetof(Armed_Record_64, armed_31) == 0x31);
static_assert(offsetof(Armed_Record_64, flag_54) == 0x54);

Armed_Record_64* Armed_Record_At(void* base, std::int32_t index) {
    return reinterpret_cast<Armed_Record_64*>(static_cast<std::uint8_t*>(base) +
                                              static_cast<std::int64_t>(index) * 64);
}

bool Resume_Record_If_Armed(void* base, std::int32_t index) {
    Armed_Record_64* record = Armed_Record_At(base, index);
    if (record->armed_31 == 0) {
        return false;
    }
    if (record->flag_54 == 0) {
        (*reimpl::at<ResumeFn>(reimpl::Import::mss64_AIL_resume_sample))(record->handle_28);
    }
    record->armed_31 = 0;
    return true;
}
REIMPL_REPLACE(0x140228b90, Resume_Record_If_Armed);

// ---- Sample slot records (80 bytes) for 0x14022aac0 and 0x14022ab10 --------
// Original names unknown. Fields used: handle at +0x20, active byte at +0x28,
// state byte at +0x29, flag byte at +0x5c. The stride is index * 80: the
// original computes index * 5 * 16 (0x14022aac0) and (index * 5 * 2) * 8
// (0x14022ab10), both 80.
struct Sample_Slot_80 {
    std::uint8_t pad_00[0x20];
    void* handle_20;
    std::uint8_t active_28;
    std::uint8_t state_29;
    std::uint8_t pad_2a[0x32];
    std::uint8_t flag_5c;
};
static_assert(offsetof(Sample_Slot_80, handle_20) == 0x20);
static_assert(offsetof(Sample_Slot_80, active_28) == 0x28);
static_assert(offsetof(Sample_Slot_80, state_29) == 0x29);
static_assert(offsetof(Sample_Slot_80, flag_5c) == 0x5c);

Sample_Slot_80* Sample_Slot_At(void* base, std::int32_t index) {
    return reinterpret_cast<Sample_Slot_80*>(static_cast<std::uint8_t*>(base) +
                                             static_cast<std::int64_t>(index) * 80);
}

// ---- 0x14022aac0 ------------------------------------------------------------
// Original name unknown. When the slot is active and its state byte is not 1,
// releases the handle through 0x14021d510 (a null-checked jump to the import
// slot 0x1407fdb78, recovered as statics::Call_Import_If_Not_Null) and sets the
// state byte to 1. The import reads only its first argument.
bool Release_Slot_Handle_If_Active(void* base, std::int32_t index) {
    Sample_Slot_80* slot = Sample_Slot_At(base, index);
    if (slot->active_28 == 0 || slot->state_29 == 1) {
        return false;
    }
    statics::Call_Import_If_Not_Null<reimpl::Import::mss64_AIL_stop_sample>(slot->handle_20, 0, 0, 0);
    slot->state_29 = 1;
    return true;
}
REIMPL_REPLACE(0x14022aac0, Release_Slot_Handle_If_Active);

// ---- 0x14022ab10 ------------------------------------------------------------
// Original name unknown. When the slot is active and its state byte is set,
// clears the state byte. The handle is resumed through 0x14021d550 (a
// null-checked jump to the resume import 0x1407fdb80, recovered as
// statics::Call_Import_If_Not_Null) only when the flag byte
// at +0x5c is zero. Returns true whenever the state byte was set.
bool Resume_Slot_If_Paused(void* base, std::int32_t index) {
    Sample_Slot_80* slot = Sample_Slot_At(base, index);
    if (slot->active_28 == 0 || slot->state_29 == 0) {
        return false;
    }
    slot->state_29 = 0;
    if (slot->flag_5c == 0) {
        statics::Call_Import_If_Not_Null<reimpl::Import::mss64_AIL_resume_sample>(slot->handle_20, 0, 0, 0);
    }
    return true;
}
REIMPL_REPLACE(0x14022ab10, Resume_Slot_If_Paused);

// ---- 0x14022c2b0 ------------------------------------------------------------
// Original name unknown. If enabled, with a stream handle present and not yet
// paused, pauses the stream (import 0x1407fdb08, second argument 1) only when
// the count at +0x0c is zero, then sets the paused flag. The paused flag is
// set even when the pause call is skipped.
struct Stream_Owner {
    std::uint8_t pad_00[0x08];
    std::uint8_t enabled_08;
    std::uint8_t pad_09[0x03];
    std::int32_t count_0c;
    std::uint8_t pad_10[0x08];
    void* stream_18;
    std::uint8_t pad_20[0x0c];
    std::uint8_t paused_2c;
};
static_assert(offsetof(Stream_Owner, enabled_08) == 0x08);
static_assert(offsetof(Stream_Owner, count_0c) == 0x0c);
static_assert(offsetof(Stream_Owner, stream_18) == 0x18);
static_assert(offsetof(Stream_Owner, paused_2c) == 0x2c);




// ---- 0x1402b39d0 ------------------------------------------------------------
// Original name unknown. For a non-null object, takes the pointer at +0x2b8
// (a cursor buffer). The unrecovered routine 0x1404eea10 is called with the
// object itself (rcx, never reloaded), the data pointer at base + cursor
// (+0x608 base, +0x614 cursor, sign-extended), the count limit - cursor as
// 32 bits (+0x610 limit) and a zeroed out dword; the out value is added to the
// cursor.
struct Cursor_Buffer {
    std::uint8_t pad_000[0x608];
    std::uint8_t* base_608;
    std::int32_t limit_610;
    std::int32_t cursor_614;
};
static_assert(offsetof(Cursor_Buffer, base_608) == 0x608);
static_assert(offsetof(Cursor_Buffer, limit_610) == 0x610);
static_assert(offsetof(Cursor_Buffer, cursor_614) == 0x614);

struct Cursor_Owner {
    std::uint8_t pad_000[0x2b8];
    Cursor_Buffer* buffer_2b8;
};
static_assert(offsetof(Cursor_Owner, buffer_2b8) == 0x2b8);

void Advance_Buffer_Cursor(void* self) {
    if (self == nullptr) {
        return;
    }
    Cursor_Buffer* buffer = static_cast<Cursor_Owner*>(self)->buffer_2b8;
    if (buffer == nullptr) {
        return;
    }
    const std::int64_t cursor = buffer->cursor_614;
    std::uint8_t* data = buffer->base_608 + cursor;
    const auto count = static_cast<std::uint32_t>(buffer->limit_610) - static_cast<std::uint32_t>(cursor);
    std::uint32_t out = 0;
    leaf::Format_Object_Diagnostics_XX(self, reinterpret_cast<char*>(data), count, reinterpret_cast<std::int32_t*>(&out));
    buffer->cursor_614 += static_cast<std::int32_t>(out);
}
REIMPL_REPLACE(0x1402b39d0, Advance_Buffer_Cursor);

// ---- 0x1402c0720 ------------------------------------------------------------
// Original name unknown. Compares the squared distances from the two objects'
// positions to one point stored in the global at 0x140b15670 (x, y as a qword,
// z as the dword at +8; both loads read the same three floats). Returns true
// when the second object is farther from the point (comisd + seta).
bool Is_Second_Farther_From_Global_Point(GameObjectClass* first, GameObjectClass* second) {
    const float* global = reimpl::at<float>(0x140b15670);
    const float point[3] = {global[0], global[1], global[2]};
    const double first_distance = gameobject::Get_Squared_Distance_To_Point(first, point);
    const double second_distance = gameobject::Get_Squared_Distance_To_Point(second, point);
    return second_distance > first_distance;
}
REIMPL_REPLACE(0x1402c0720, Is_Second_Farther_From_Global_Point);

// ---- 0x1403202e0 ------------------------------------------------------------
// Original name unknown. Ordering predicate over two slots that each hold an
// object pointer (both pointers are read from the slots). A null object gives
// false. Objects with equal signed key at +0x1660 are ordered by the unsigned
// value at +0x11c (left < right). Otherwise both keys must be positive and
// the left key must be smaller.
struct Ranked_Object {
    std::uint8_t pad_000[0x11c];
    std::uint32_t order_11c;
    std::uint8_t pad_120[0x1660 - 0x120];
    std::int32_t rank_1660;
};
static_assert(offsetof(Ranked_Object, order_11c) == 0x11c);
static_assert(offsetof(Ranked_Object, rank_1660) == 0x1660);

bool Less_Ranked_Object(void** left_slot, void** right_slot) {
    auto* left = static_cast<Ranked_Object*>(*left_slot);
    if (left == nullptr) {
        return false;
    }
    auto* right = static_cast<Ranked_Object*>(*right_slot);
    if (right == nullptr) {
        return false;
    }
    if (left->rank_1660 == right->rank_1660) {
        return left->order_11c < right->order_11c;
    }
    if (left->rank_1660 <= 0 || right->rank_1660 <= 0) {
        return false;
    }
    return left->rank_1660 < right->rank_1660;
}
REIMPL_REPLACE(0x1403202e0, Less_Ranked_Object);

}  // namespace

// The record sorter supplies two 16-byte records, each starting with a
// pointer. Keep the original bool predicate and adapt its result to the sort ABI.
std::uintptr_t leaf::Compare_Ranked_Type_Records(const void* a,const void* b) {
    void* left;
    void* right;
    std::memcpy(&left,a,sizeof left);
    std::memcpy(&right,b,sizeof right);
    return Less_Ranked_Object(&left,&right);
}
