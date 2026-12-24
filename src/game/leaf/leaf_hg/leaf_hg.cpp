#include "game/ui/dialog_activity.hpp"
#include "game/ui/audio_options.hpp"
#include "game/leaf/leaf_hg/leaf_api_hg.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/audio/lifecycle.hpp"
// Leaf group hg: small original routines called from one or two places each.
// Original names are unknown for all of them; the names describe what each
// routine does. Routines that could not be reproduced exactly are listed in
// the group report, not written here.

#include "core/hook.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"

#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"

namespace leaf {
void Update_Sum_Of_Spans_Div_472(void* object);  // 0x14006deb0 (leaf_i)
}

namespace {

// Span owner: two arrays of 0x1d8-byte records (+0x2b8..+0x2c0 and
// +0x2d0..+0x2d8), a dword at +0x254, and the flag bytes at +0x344..+0x346.
struct Span_Record_1d8 {
    std::uint8_t Pad_0[0x60];
    std::uint32_t Flags_60;
    std::uint8_t Pad_64[4];
    std::uint64_t Key_68;
    std::uint8_t Pad_70[0x20];
    std::uint32_t Field_90;
    std::uint32_t Field_94;
    std::uint32_t Field_98;
    std::uint8_t Pad_9c[4];
    std::int32_t Key_a0;
    std::uint8_t Pad_a4[0x1d];
    std::uint8_t Flag_c1;
    std::uint8_t Pad_c2[0x1d8 - 0xc2];
};
static_assert(sizeof(Span_Record_1d8) == 0x1d8);
static_assert(offsetof(Span_Record_1d8, Flags_60) == 0x60);
static_assert(offsetof(Span_Record_1d8, Key_68) == 0x68);
static_assert(offsetof(Span_Record_1d8, Field_90) == 0x90);
static_assert(offsetof(Span_Record_1d8, Field_94) == 0x94);
static_assert(offsetof(Span_Record_1d8, Field_98) == 0x98);
static_assert(offsetof(Span_Record_1d8, Key_a0) == 0xa0);
static_assert(offsetof(Span_Record_1d8, Flag_c1) == 0xc1);

struct Span_Owner {
    std::uint8_t Pad_0[0x254];
    std::uint32_t Dword_254;
    std::uint8_t Pad_258[0x2b8 - 0x258];
    Span_Record_1d8* Begin_2b8;
    Span_Record_1d8* End_2c0;
    std::uint8_t Pad_2c8[0x2d0 - 0x2c8];
    Span_Record_1d8* Begin_2d0;
    Span_Record_1d8* End_2d8;
    std::uint8_t Pad_2e0[0x344 - 0x2e0];
    std::uint8_t Enabled_344;
    std::uint8_t Flag_345;
    std::uint8_t Flag_346;
};
static_assert(offsetof(Span_Owner, Dword_254) == 0x254);
static_assert(offsetof(Span_Owner, Begin_2b8) == 0x2b8);
static_assert(offsetof(Span_Owner, End_2c0) == 0x2c0);
static_assert(offsetof(Span_Owner, Begin_2d0) == 0x2d0);
static_assert(offsetof(Span_Owner, End_2d8) == 0x2d8);
static_assert(offsetof(Span_Owner, Enabled_344) == 0x344);
static_assert(offsetof(Span_Owner, Flag_345) == 0x345);
static_assert(offsetof(Span_Owner, Flag_346) == 0x346);

// Last record of [begin, end) whose dword key at +0xa0 equals key (the
// original's cmove keeps the last match); count is (end - begin) / 0x1d8.
Span_Record_1d8* Find_Last_Span_Match(Span_Record_1d8* begin, Span_Record_1d8* end, std::int32_t key) {
    Span_Record_1d8* match = nullptr;
    const std::ptrdiff_t count = end - begin;
    for (std::ptrdiff_t i = 0; i < count; ++i) {
        Span_Record_1d8* record = begin + i;
        if (record->Key_a0 == key) {
            match = record;
        }
    }
    return match;
}

// ---- 0x14006c560 ------------------------------------------------------------
// Original name unknown. Predicate on an entry with an int32 count at +0 and
// flags at +4. The top byte of the flags must be 1..4 and the type field
// (flags & 0xf00000) selects the test: 0x100000 needs a nonzero count and a low
// part <= 4, 0x700000 needs a nonzero count and a zero low part, 0x300000 needs
// a nonzero count, and other types pass.
struct Typed_Entry_Flags {
    std::int32_t Count_0;
    std::uint32_t Flags_4;
};
static_assert(offsetof(Typed_Entry_Flags, Flags_4) == 4);


// ---- 0x14006d690 ------------------------------------------------------------
// Original name unknown. Searches the 0xd0-byte records between the pointers
// at +0x310 and +0x318 for the first record whose int32 key at +0 equals the
// 64-bit argument, and returns the byte at +0xcc of that record (0 if none).
struct Text_Record_D0 {
    std::int32_t Key_0;
    std::uint32_t Flags_4;
    std::uint64_t Word_8;
    std::uint8_t Text_10[0x20];
    std::uint8_t Text_30[0x20];
    std::uint8_t Text_50[0x20];
    std::uint8_t Text_70[0x20];
    std::uint8_t Text_90[0x20];
    std::uint32_t Dwords_b0[7];
    std::uint8_t Flag_cc;
    std::uint8_t Pad_cd[3];
};
static_assert(sizeof(Text_Record_D0) == 0xd0);
static_assert(offsetof(Text_Record_D0, Text_10) == 0x10);
static_assert(offsetof(Text_Record_D0, Text_90) == 0x90);
static_assert(offsetof(Text_Record_D0, Dwords_b0) == 0xb0);
static_assert(offsetof(Text_Record_D0, Flag_cc) == 0xcc);

struct Record_D0_Owner {
    std::uint8_t Pad_0[0x310];
    Text_Record_D0* Begin_310;
    Text_Record_D0* End_318;
};
static_assert(offsetof(Record_D0_Owner, Begin_310) == 0x310);
static_assert(offsetof(Record_D0_Owner, End_318) == 0x318);

std::uint8_t Find_Record_Flag_CC_By_Key(void* self, std::int64_t key) {
    auto* owner = static_cast<Record_D0_Owner*>(self);
    const std::ptrdiff_t count = owner->End_318 - owner->Begin_310;
    for (std::ptrdiff_t i = 0; i < count; ++i) {
        const Text_Record_D0* record = owner->Begin_310 + i;
        if (static_cast<std::int64_t>(record->Key_0) == key) {
            return record->Flag_cc;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x14006d690, Find_Record_Flag_CC_By_Key);

// ---- 0x14006df30 and 0x14006e830 --------------------------------------------
// Original names unknown. Both call 0x140078040 with an empty std::string
// (SSO buffer, size 0, capacity 15) as the last argument. The string never
// needs deallocation, so the temporary has no destructor work.
struct Empty_Game_String {
    std::uint8_t Buffer_0[16];
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(Empty_Game_String) == 0x20);

void Call_With_Empty_Text(void* self, std::int32_t mode) {
    Empty_Game_String text{};
    text.Capacity_18 = 0xf;
    leaf::Send_Steam_Chat_UU(self, mode, std::uint64_t{0}, &text);
}

// Original name unknown. Calls 0x140078040(self, 2, 0, "").
void Call_Empty_Text_Mode_2(void* self) {
    Call_With_Empty_Text(self, 2);
}
REIMPL_REPLACE(0x14006df30, Call_Empty_Text_Mode_2);

// Original name unknown. When the owner is enabled (+0x344), calls
// 0x140078040(self, 7, 0, "") and then sets the byte at +0x345 to 1 and the
// dword at +0x254 to 8.
void Call_Empty_Text_Mode_7_And_Mark(void* self) {
    auto* owner = static_cast<Span_Owner*>(self);
    if (owner->Enabled_344 == 0) {
        return;
    }
    Call_With_Empty_Text(self, 7);
    owner->Flag_345 = 1;
    owner->Dword_254 = 8;
}
REIMPL_REPLACE(0x14006e830, Call_Empty_Text_Mode_7_And_Mark);

// ---- 0x14006e730 and 0x14006e7b0 --------------------------------------------
// Original names unknown. When enabled (+0x344), finds the last 0x1d8-byte
// record of the array at +0x2b8..+0x2c0 whose dword key at +0xa0 equals edx,
// stores r8d at +0x90 (0x14006e730) or +0x98 (0x14006e7b0), sets its byte at
// +0xc1 to 1, and calls Update_Sum_Of_Spans_Div_472 on the owner.
void Store_Field_90_For_Span_Key(void* self, std::int32_t key, std::uint32_t value) {
    auto* owner = static_cast<Span_Owner*>(self);
    if (owner->Enabled_344 == 0) {
        return;
    }
    Span_Record_1d8* match = Find_Last_Span_Match(owner->Begin_2b8, owner->End_2c0, key);
    if (match == nullptr) {
        return;
    }
    match->Field_90 = value;
    match->Flag_c1 = 1;
    leaf::Update_Sum_Of_Spans_Div_472(self);
}
REIMPL_REPLACE(0x14006e730, Store_Field_90_For_Span_Key);

void Store_Field_98_For_Span_Key(void* self, std::int32_t key, std::uint32_t value) {
    auto* owner = static_cast<Span_Owner*>(self);
    if (owner->Enabled_344 == 0) {
        return;
    }
    Span_Record_1d8* match = Find_Last_Span_Match(owner->Begin_2b8, owner->End_2c0, key);
    if (match == nullptr) {
        return;
    }
    match->Field_98 = value;
    match->Flag_c1 = 1;
    leaf::Update_Sum_Of_Spans_Div_472(self);
}
REIMPL_REPLACE(0x14006e7b0, Store_Field_98_For_Span_Key);

// ---- 0x140070800 ------------------------------------------------------------
// Original name unknown. Maps the int32 mode at +0x210 to an index: 1 -> 0,
// 2 -> 1, 3 -> 2, 4 -> 1, anything else -> -1.
struct Mode_Owner {
    std::uint8_t Pad_0[0x210];
    std::int32_t Mode_210;
};
static_assert(offsetof(Mode_Owner, Mode_210) == 0x210);

std::int32_t Map_Mode_210_To_Index(void* self) {
    const std::int32_t mode = static_cast<Mode_Owner*>(self)->Mode_210;
    if (mode == 1) {
        return 0;
    }
    if (mode == 2) {
        return 1;
    }
    if (mode == 3) {
        return 2;
    }
    if (mode == 4) {
        return 1;
    }
    return -1;
}
REIMPL_REPLACE(0x140070800, Map_Mode_210_To_Index);

// ---- 0x1400715a0 ------------------------------------------------------------
// Original name unknown. Finds the last 0x1d8-byte record of the array at
// +0x2b8..+0x2c0 whose dword key at +0xa0 equals r8d. When the owner is enabled
// and a record is found, stores edx at +0x94, sets its byte at +0xc1 to 1, and
// calls Update_Sum_Of_Spans_Div_472 on the owner.
void Store_Field_94_For_Span_Key(void* self, std::uint32_t value, std::int32_t key) {
    auto* owner = static_cast<Span_Owner*>(self);
    Span_Record_1d8* match = Find_Last_Span_Match(owner->Begin_2b8, owner->End_2c0, key);
    if (owner->Enabled_344 == 0 || match == nullptr) {
        return;
    }
    match->Field_94 = value;
    match->Flag_c1 = 1;
    leaf::Update_Sum_Of_Spans_Div_472(self);
}
REIMPL_REPLACE(0x1400715a0, Store_Field_94_For_Span_Key);

// ---- 0x14007a5c0 ------------------------------------------------------------
// Original name unknown. Copy-constructs a 0xd0-byte record: two qwords, five
// game strings through the game's copy constructor (0x14001e680), then seven
// dwords and the byte at +0xcc. The record arrives in rdx and the source in
// r8; rcx is not read (fixed in round 93: the old two-argument entry wrote
// through the caller's rcx).



// ---- 0x140078510 ------------------------------------------------------------
// Original name unknown. When the owner is enabled (+0x344), finds the first
// 0x1d8-byte record of the array at +0x2d0..+0x2d8 whose qword key at +0x68
// equals the argument. Sets (flag != 0) or clears bit 8 of its dword at +0x60,
// then calls Update_Sum_Of_Spans_Div_472 on the owner.
void Set_Span_Flag8_For_Key(void* self, std::uint64_t key, std::uint8_t set) {
    auto* owner = static_cast<Span_Owner*>(self);
    if (owner->Enabled_344 == 0) {
        return;
    }
    Span_Record_1d8* found = nullptr;
    const std::ptrdiff_t count = owner->End_2d8 - owner->Begin_2d0;
    for (std::ptrdiff_t i = 0; i < count; ++i) {
        Span_Record_1d8* record = owner->Begin_2d0 + i;
        if (record->Key_68 == key) {
            found = record;
            break;
        }
    }
    if (found == nullptr) {
        return;
    }
    std::uint32_t flags = found->Flags_60;
    if (set != 0) {
        flags = flags | 0x8u;
    } else {
        flags = flags & 0xfffffff7u;
    }
    found->Flags_60 = flags;
    leaf::Update_Sum_Of_Spans_Div_472(self);
}
REIMPL_REPLACE(0x140078510, Set_Span_Flag8_For_Key);

// ---- 0x1400825d0 ------------------------------------------------------------
// Original name unknown. For slots 0..3 calls the recovered
// Set_Audio_Volume_Ramp_BZ on the object at 0x140a7d0a0 with the slot index,
// the float table entry at 0x140a61c00 + 4 * index (read at run time, the
// table is in .data), and a duration of 0.0.
void Ramp_Four_Slots_From_Table() {
    void* object = audio::Primary_Audio_Field<void,0x0>();
    const float* table = engine::ui::Audio_Options().Saved_Scales;
    for (std::uint32_t i = 0; i < 4; ++i) {
        leaf::Set_Audio_Volume_Ramp_BZ(object, i, table[i], 0.0f);
    }
}
REIMPL_REPLACE(0x1400825d0, Ramp_Four_Slots_From_Table);

// ---- 0x140081610 ------------------------------------------------------------
// Original name unknown. Float expression of (x, a, b, c). With d = b - a:
// returns 0 when d == 0 (NaN continues), else computes
// t = ((d / (2c) + (x - a)) * (c / d)), truncates t to int32 (cvttss2si) and
// returns (float)q / (c / d).
float Quantize_Between_Steps(float x, float a, float b, float c) {
    const float d = b - a;
    if (d == 0.0f) {
        return 0.0f;
    }
    const float scaled = c * 2.0f;  // constant at 0x1408007d4 is 2.0
    const float q1 = d / scaled;
    const float ratio = c / d;
    const float t = (q1 + (x - a)) * ratio;
    const std::int32_t q = _mm_cvttss_si32(_mm_set_ss(t));
    return static_cast<float>(q) / ratio;
}
REIMPL_REPLACE(0x140081610, Quantize_Between_Steps);

// ---- 0x140081bd0 ------------------------------------------------------------
// Original name unknown. When the flag byte at 0x140a61bf8 is set: closes the
// ambient stream on the object at 0x140a7dfe0, disables the entry whose id is
// the int32 at 0x140a10fa0 (defer = 1), sets that id to -1, and clears the flag.
void Close_Ambient_And_Disable_Entry() {
    if (engine::ui::Audio_Options().Active == 0) {
        return;
    }
    leaf::Close_Queued_Ambient_Stream(audio::Primary_Audio_Field<void,0xf40>());
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Audio_Options().Id, 1);
    engine::ui::Audio_Options().Id = -1;
    engine::ui::Audio_Options().Active = 0;
}
REIMPL_REPLACE(0x140081bd0, Close_Ambient_And_Disable_Entry);

// ---- 0x140086cf0 ------------------------------------------------------------
// Original name unknown. When the flag byte at 0x140a61c38 is set: disables the
// entry whose id is the int32 at 0x140a11038 (defer = 1), sets that id to -1,
// clears the flag byte, and clears the dword at 0x140a61c3c.
void Disable_Entry_And_Clear_Flag() {
    if (engine::ui::Auto_Resolve_Vote().Active == 0) {
        return;
    }
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Auto_Resolve_Vote().Dialog, 1);
    engine::ui::Auto_Resolve_Vote().Dialog = -1;
    engine::ui::Auto_Resolve_Vote().Active = 0;
    engine::ui::Auto_Resolve_Vote().Started = 0;
}
REIMPL_REPLACE(0x140086cf0, Disable_Entry_And_Clear_Flag);

}  // namespace

namespace leaf {
float Quantize_Between_Steps_HG(float x,float a,float b,float c) {return Quantize_Between_Steps(x,a,b,c); }
}

namespace leaf {
void Restore_Audio_Options_HG(){::Ramp_Four_Slots_From_Table();}
void Close_Audio_Options_HG(){::Close_Ambient_And_Disable_Entry();}
}
