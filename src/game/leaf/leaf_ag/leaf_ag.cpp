#include "game/ui/menu_dialogs.hpp"
#include "game/foundation/memory.hpp"
#include "game/application/demo_timer.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/render_state.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf group ag: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include "game/timing/clock.hpp"
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <new>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"


namespace {

// ---- 0x140022bc0 ------------------------------------------------------------
// Original name unknown. Marks the object's byte at +0xd and stores the
// elapsed time origin: +4 and +8 both get timeGetTime() minus the 32-bit
// global at 0x140a7bec0.
struct TimerStamp {
    std::uint8_t Pad0[4];
    std::int32_t Int_4;
    std::int32_t Int_8;
    std::uint8_t Pad0c;
    std::uint8_t Flag_d;
};
static_assert(offsetof(TimerStamp, Int_4) == 0x4);
static_assert(offsetof(TimerStamp, Int_8) == 0x8);
static_assert(offsetof(TimerStamp, Flag_d) == 0xd);

void Timer_Stamp_Reset(void* self) {
    auto* timer = static_cast<TimerStamp*>(self);
    timer->Flag_d = 1;
    const DWORD origin = static_cast<DWORD>(engine::timing::Clock_Origin());
    using TimeGetTime = DWORD (*)();
    // timeGetTime through the game's import slot (0x1407fd900).
    const auto value = static_cast<std::int32_t>(engine::timing::Clock_Ticks() - origin);
    timer->Int_8 = value;
    timer->Int_4 = value;
}
REIMPL_REPLACE(0x140022bc0, Timer_Stamp_Reset);

// ---- 0x140054c60 ------------------------------------------------------------
// Original name unknown. Table of 0x70-byte slots whose std::string sits at
// +0x28 of each slot; the slot array starts at self->+8 and the count is at
// +0x10. Copy-constructs out from slot[index].name when 0 <= index < count,
// otherwise writes an empty string to out. Returns out.
struct NameSlot {
    std::uint8_t Pad0[0x28];
    std::string Name_28;
    std::uint8_t Pad48[0x70 - 0x28 - sizeof(std::string)];
};
static_assert(sizeof(NameSlot) == 0x70);
static_assert(offsetof(NameSlot, Name_28) == 0x28);

struct NameTable {
    std::uint8_t Pad0[8];
    NameSlot* Slots_8;
    std::int32_t Count_10;
};
static_assert(offsetof(NameTable, Slots_8) == 0x8);
static_assert(offsetof(NameTable, Count_10) == 0x10);

std::string* Copy_Name_Slot_Or_Empty(void* self, std::string* out, std::int32_t index) {
    auto* table = static_cast<NameTable*>(self);
    if (index >= 0 && index < table->Count_10) {
        leaf::Copy_String_Construct(out, &table->Slots_8[index].Name_28);
        return out;
    }
    new (out) std::string();  // empty string: no allocation
    return out;
}
REIMPL_REPLACE(0x140054c60, Copy_Name_Slot_Or_Empty);

// ---- 0x14012fde0 ------------------------------------------------------------
// Original name unknown. When the object's type at +0x28 is 0xc, the routine
// 0x14013f100 must return at least 1 or nothing happens. Then, when the byte
// at +0x2c and the pointer at +0x20 are set and either delta at +0x114 or
// +0x110 is nonzero, adds +0x110 to *x and +0x114 to *y (32-bit wrap).
struct Owner12f {
    std::uint8_t Pad0[0x20];
    void* Ptr_20;
    std::int32_t Int_28;
    std::uint8_t Flag_2c;
    std::uint8_t Pad2d[0x110 - 0x2d];
    std::int32_t Int_110;
    std::int32_t Int_114;
};
static_assert(offsetof(Owner12f, Ptr_20) == 0x20);
static_assert(offsetof(Owner12f, Int_28) == 0x28);
static_assert(offsetof(Owner12f, Flag_2c) == 0x2c);
static_assert(offsetof(Owner12f, Int_110) == 0x110);
static_assert(offsetof(Owner12f, Int_114) == 0x114);

std::int32_t Wrap_Add_32(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

} // namespace
namespace leaf {
void Add_Offsets_If_Active(void* self, std::int32_t* out_x, std::int32_t* out_y) {
    const auto* shadow=static_cast<const engine::graphics::Terrain_Shadow_Blob*>(self);
    const auto quality=shadow->Blend==12?static_cast<std::int32_t>(engine::graphics::Shader_Quality()):1;
    engine::graphics::Accumulate_Shadow_Geometry_Counts(self,out_x,out_y,quality);
}
} // namespace leaf
namespace {
REIMPL_REPLACE(0x14012fde0, leaf::Add_Offsets_If_Active);

// ---- 0x140056400 (leaf API) -------------------------------------------------
// Original name unknown. Frees the pointer at +0x20 with operator delete when
// it is set, then stores ptr at +0x20 and count at +0x28. Called from leaf_y.
struct Owner56 {
    std::uint8_t Pad0[0x20];
    void* Ptr_20;
    std::int32_t Count_28;
};
static_assert(offsetof(Owner56, Ptr_20) == 0x20);
static_assert(offsetof(Owner56, Count_28) == 0x28);

}  // namespace

namespace leaf {

void Replace_Owned_Ptr_And_Count(void* self, void* ptr, std::int32_t count) {
    auto* owner = static_cast<Owner56*>(self);
    if (owner->Ptr_20 != nullptr) {
        foundation::Deallocate(owner->Ptr_20);
    }
    owner->Ptr_20 = ptr;
    owner->Count_28 = count;
}

}  // namespace leaf

namespace {

REIMPL_REPLACE(0x140056400, leaf::Replace_Owned_Ptr_And_Count);

// ---- 0x14013d030 ------------------------------------------------------------
// Original name unknown. Builds a flag word from the byte in cl: bit 1 when
// the second argument is nonzero, bit 2 when the third is nonzero. Then tail
// calls 0x1401788a0 with (flags, rdx, r8) = (word, fourth, fifth argument);
// r9 still holds the fourth argument.
void Forward_Flags_Tail(std::uint8_t flags, std::uint8_t set_bit1, std::uint8_t set_bit2,
                        void* fourth, void* fifth) {
    std::uint32_t word = flags;
    if (set_bit1 != 0) {
        word |= 2u;
    }
    if (set_bit2 != 0) {
        word |= 4u;
    }
    leaf::Clear_Device_Rectangle_MP(word, static_cast<const float*>(fourth), static_cast<const float*>(fifth));
}
REIMPL_REPLACE(0x14013d030, Forward_Flags_Tail);

// ---- 0x14013d520, 0x14013d5a0, 0x14013d5e0, 0x14013d780 --------------------
// Original names unknown. These four share a global table of 48-byte entries
// at 0x140a6e750, indexed by the int32 at 0x140a6e740. Each one edits a float
// of the current entry (A at +0, B at +4) and then tail-calls another routine
// with the arguments it received, so their return values are the callee's.
struct Slot48 {
    float A_0;
    float B_4;
    std::uint8_t Pad8[40];
};
static_assert(sizeof(Slot48) == 48);
static_assert(offsetof(Slot48, B_4) == 4);

Slot48& Current_Slot() {
    const std::int32_t index = *engine::graphics::Statistics_Field<std::int32_t,0>();
    return engine::graphics::Statistics_Field<Slot48,16>()[index];
}



std::uint8_t Add_Int_To_Slot_A_Then_Tail_14017ff00(std::int32_t p1, std::uint64_t p2,
                                                   std::uint64_t p3, std::uint64_t p4) {
    Current_Slot().A_0 += static_cast<float>(p1);
    return leaf::Store_Global_Lookup_Pair(static_cast<std::uint32_t>(p1),
                                          reinterpret_cast<std::uint64_t*>(p2),
                                          static_cast<std::uint32_t>(p3),
                                          reinterpret_cast<std::uint64_t*>(p4));
}
REIMPL_REPLACE(0x14013d5a0, Add_Int_To_Slot_A_Then_Tail_14017ff00);

std::uint8_t Bump_Slot_B_Then_Tail_14017ff60(std::uint64_t p1, std::uint64_t p2, std::uint64_t p3,
                                             std::uint64_t p4) {
    Current_Slot().B_4 += 1.0f;
    return static_cast<std::uint8_t>(leaf::Draw_Buffer_With_State_UB(p1, p2, p3, p4));
}
REIMPL_REPLACE(0x14013d5e0, Bump_Slot_B_Then_Tail_14017ff60);

std::uint64_t Bump_Slot_B_Then_Tail_140180a40(std::uint64_t p1, std::uint64_t p2, std::uint64_t p3,
                                     std::uint64_t p4, std::uint32_t p5, std::int32_t p6,
                                     std::int32_t p7, std::uint32_t p8, std::uint32_t p9,
                                     std::uint32_t p10) {
    Current_Slot().B_4 += 1.0f;
    return static_cast<std::uint64_t>(leaf::Draw_Buffer_Primitive_SV(static_cast<std::int32_t>(p1), static_cast<std::uint32_t>(p2), static_cast<std::int32_t>(p3), static_cast<std::uint32_t>(p4), p5, p6, p7, p8, p9, p10));
}
REIMPL_REPLACE(0x14013d780, Bump_Slot_B_Then_Tail_140180a40);

// ---- 0x14014e760 ------------------------------------------------------------
// Original name unknown. Vector of 24-byte elements (begin at +0, end at +8).
// Returns begin + index * 24 when 0 <= index < count, where count is the byte
// size divided by 24 and compared as a 32-bit value; otherwise null.
struct Vector24Header {
    std::uint8_t* Begin_0;
    std::uint8_t* End_8;
};
static_assert(offsetof(Vector24Header, End_8) == 0x8);

void* Element24_At_Or_Null(void* self, std::int32_t index) {
    auto* vec = static_cast<Vector24Header*>(self);
    if (index < 0) {
        return nullptr;
    }
    const auto bytes = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vec->End_8) -
                                                 reinterpret_cast<std::uintptr_t>(vec->Begin_0));
    const auto count = static_cast<std::int32_t>(bytes / 24);
    if (index < count) {
        return vec->Begin_0 + static_cast<std::int64_t>(index) * 24;
    }
    return nullptr;
}
REIMPL_REPLACE(0x14014e760, Element24_At_Or_Null);

// ---- 0x14016f500 ------------------------------------------------------------
// Original name unknown. Appends an 8-byte record {byte flag at +0, float
// value at +4} to a vector of records (begin +0, end +8, capacity +0x10). When
// the vector is full the grow helper 0x14016bdd0 places it. Then it runs the
// fixup 0x14016e840(begin, end, count, 0) and tail-calls 0x14016fa40 with
// (self, self+0x2c, 0x20), returning its rax.
struct Record8 {
    std::uint8_t Flag_0;
    std::uint8_t Pad1[3];
    float Value_4;
};
static_assert(sizeof(Record8) == 8);

struct RecordVector {
    Record8* Begin_0;
    Record8* End_8;
    Record8* Cap_10;
    std::uint8_t Pad18[0x14];
    std::uint8_t Sub_2c[4];  // sub-object passed to 0x14016fa40; size not known
};
static_assert(offsetof(RecordVector, End_8) == 0x8);
static_assert(offsetof(RecordVector, Cap_10) == 0x10);
static_assert(offsetof(RecordVector, Sub_2c) == 0x2c);

std::uint64_t Append_Flag_Value_Record(void* self, std::uint8_t flag, float value) {
    auto* vec = static_cast<RecordVector*>(self);
    Record8 record{};
    record.Flag_0 = flag;
    record.Value_4 = value;
    if (vec->End_8 == vec->Cap_10) {
        leaf::Insert_Qword_TE(self, vec->End_8, &record);
    } else {
        *vec->End_8 = record;
        vec->End_8 += 1;
    }
    const auto count = static_cast<std::int64_t>(vec->End_8 - vec->Begin_0);
    leaf::Sort_Ascending_Values_VT(vec->Begin_0, vec->End_8, count, std::uint32_t{0});
    return static_cast<std::uint64_t>(leaf::Sample_Byte_Curve_KV(self, vec->Sub_2c, std::int32_t{0x20}));
}
REIMPL_REPLACE(0x14016f500, Append_Flag_Value_Record);

// ---- 0x1401731a0 ------------------------------------------------------------
// Original name unknown. Unless the calling thread is the thread in global
// 0x140a155d0 while the flag at 0x140a62740 is set, calls 0x140163c40 on each
// pointer of the vector at +0xd0 (begin) / +0xd8 (end). The count is re-read
// after every call, as the original does.
struct PtrVectorOwner {
    std::uint8_t Pad0[0xd0];
    void** Begin_d0;
    void** End_d8;
};
static_assert(offsetof(PtrVectorOwner, Begin_d0) == 0xd0);
static_assert(offsetof(PtrVectorOwner, End_d8) == 0xd8);

std::uint64_t Element_Count(const PtrVectorOwner* owner) {
    return static_cast<std::uint64_t>(owner->End_d8 - owner->Begin_d0);
}

// ---- 0x140177800 ------------------------------------------------------------
// Original name unknown. Calls slot 0x160 (index 44) of the object held in the
// global at 0x140a6d480 with (object, a, b) and returns the callee's rax.


// ---- 0x140177b60 ------------------------------------------------------------
// Original name unknown. Increments the counter at 0x140a72754, then calls
// slot 0x218 (index 67) of the global object at 0x140a6d480 with
// (object, a, b, c) and returns the callee's rax.


// ---- 0x140197540 ------------------------------------------------------------
// Original name unknown. One-time setup guarded by the byte at 0x140a7055c:
// when it is clear, it is set while calls 0x140177a30 and 0x140177bf0 set up
// three entries, then 0x140197df0 and 0x140177bd0 run for entries 0..2 with a
// shared 120-byte scratch buffer. The guard is cleared on every exit.
void One_Time_Setup_Table() { engine::graphics::Apply_Lighting_Workaround(); }
REIMPL_REPLACE(0x140197540, One_Time_Setup_Table);

// ---- 0x1400b1c00 ------------------------------------------------------------
// Original name unknown. When the flag at 0x140a61f20 is set, forgets seven
// routine pointers held by the object at 0x140b2ba20: each of 0x1400b2a50,
// 0x1400b2fa0, 0x1400b3360, 0x1400b3950 (twice), 0x1400b3830 and 0x1400b3950
// is cleared from its field when it matches (statics::Forget_If_Equal with
// the offsets 0x1a0, 0x1a8, 0x1b0, 0x1c8, 0x1b8, 0x1c0, 0x1d0 in that order).
// Then 0x1401c1d20 runs on the object at 0x140a78510 with the int at
// 0x140a116b0 and 1, the int is set to -1 and the flag is cleared.
void Forget_Handler_Pointers_If_Flagged() {
    if (engine::ui::Menu_Dialogs().Lan_Lobby == 0) {
        return;
    }
    void* table = engine::net::Broadcaster_Field<void>(0x0);
    statics::Forget_If_Equal<0x1a0>(table, reimpl::at<void>(0x1400b2a50));
    statics::Forget_If_Equal<0x1a8>(table, reimpl::at<void>(0x1400b2fa0));
    statics::Forget_If_Equal<0x1b0>(table, reimpl::at<void>(0x1400b3360));
    statics::Forget_If_Equal<0x1c8>(table, reimpl::at<void>(0x1400b3950));
    statics::Forget_If_Equal<0x1b8>(table, reimpl::at<void>(0x1400b3950));
    statics::Forget_If_Equal<0x1c0>(table, reimpl::at<void>(0x1400b3830));
    statics::Forget_If_Equal<0x1d0>(table, reimpl::at<void>(0x1400b3950));
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                       *reimpl::at<std::int32_t>(0x140a116b0), std::uint8_t{1});
    *reimpl::at<std::int32_t>(0x140a116b0) = -1;
    engine::ui::Menu_Dialogs().Lan_Lobby = 0;
}
REIMPL_REPLACE(0x1400b1c00, Forget_Handler_Pointers_If_Flagged);

}  // namespace

// ---- 0x14017fc10 (leaf API) -------------------------------------------------
// Original name unknown. Stores 0x1401854d0(global 0x140a6fe48, a) into
// *first, then 0x1401ace10(global 0x140a6fe60, b) into *second; returns true.
namespace leaf {

bool Store_Two_Global_Lookups(std::int32_t a, std::uint64_t* first, std::uint32_t b,
                              std::uint64_t* second) {
    *first = reinterpret_cast<std::uint64_t>(leaf::Lock_Vertex_Stream24_BY(*engine::graphics::Primitive_Buffer_Field<void*,0x48>(), a));
    *second = reinterpret_cast<std::uintptr_t>(leaf::Lock_Index_Buffer_Range_BS(*engine::graphics::Primitive_Buffer_Field<void*,0x60>(), b));
    return true;
}

}  // namespace leaf

namespace {

REIMPL_REPLACE(0x14017fc10, leaf::Store_Two_Global_Lookups);

}  // namespace





namespace leaf { void One_Time_Setup_Table() { ::One_Time_Setup_Table(); } }  // 0x140197540
namespace leaf { void Forward_Flags_Tail_Entry(std::uint8_t flags, std::uint8_t set_bit1, std::uint8_t set_bit2, void* fourth, void* fifth) { Forward_Flags_Tail(flags, set_bit1, set_bit2, fourth, fifth); } }  // 0x14013d030

namespace engine::application {void Reset_Demo_Timer(void* self){::Timer_Stamp_Reset(self);}}
