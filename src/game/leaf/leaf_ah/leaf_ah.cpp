#include "game/ui/control_images.hpp"
#include "game/input/ime_state.hpp"
#include "game/text/mutable_text.hpp"
#include "game/audio/stream_pool.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/radical_inverse.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/effect_cache.hpp"
// Leaf group ah: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted.
#include "game/timing/clock.hpp"
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_aca/leaf_api_aca.hpp"

namespace {

// ---- 0x1401a20e0 ------------------------------------------------------------
// Original name unknown. Resets the object to its default values (two floats
// are 1.0) and returns it.
struct Defaults_1a20e0 {
    std::uint64_t Qword_0;
    std::int32_t Int_8;
    float Float_c;
    float Float_10;
    float Float_14;
    std::uint64_t Qword_18;
    std::uint64_t Qword_20;
    std::uint64_t Qword_28;
    std::uint64_t Qword_30;
    std::uint64_t Qword_38;
    std::uint64_t Qword_40;
    std::uint64_t Qword_48;
    std::int32_t Int_50;
    std::uint64_t Qword_58;
};
static_assert(offsetof(Defaults_1a20e0, Qword_0) == 0x0);
static_assert(offsetof(Defaults_1a20e0, Int_8) == 0x8);
static_assert(offsetof(Defaults_1a20e0, Float_c) == 0xc);
static_assert(offsetof(Defaults_1a20e0, Float_10) == 0x10);
static_assert(offsetof(Defaults_1a20e0, Float_14) == 0x14);
static_assert(offsetof(Defaults_1a20e0, Qword_18) == 0x18);
static_assert(offsetof(Defaults_1a20e0, Qword_40) == 0x40);
static_assert(offsetof(Defaults_1a20e0, Qword_48) == 0x48);
static_assert(offsetof(Defaults_1a20e0, Int_50) == 0x50);
static_assert(offsetof(Defaults_1a20e0, Qword_58) == 0x58);
static_assert(sizeof(Defaults_1a20e0) == 0x60);

void* Init_Defaults_1a20e0(void* self) { return engine::graphics::Initialize_Mesh_Collision_Data(self); }

// ---- Named-entry list walked by 0x1401c1f00, 0x1401c2c90, 0x1401c9020 -------
// The owner keeps a circular list: the sentinel head at +0x90 and a non-null
// pointer at +0x98 when the list is in use. Each node's payload (+0x10) is an
// entry with an id at +0 and an excluded flag at +0xe0. The search returns the
// first non-excluded entry whose id matches, or null.
struct NamedEntry_c1f00 {
    std::int32_t Id_0;
    std::uint8_t Pad4[0xe0 - 0x4];
    std::uint8_t Excluded_e0;
    std::uint8_t Pad_e1[0xf2 - 0xe1];
    std::uint8_t Flag_f2;
};
static_assert(offsetof(NamedEntry_c1f00, Excluded_e0) == 0xe0);
static_assert(offsetof(NamedEntry_c1f00, Flag_f2) == 0xf2);

struct ListNode_c1f00 {
    ListNode_c1f00* Next_0;
    ListNode_c1f00* Prev_8;
    NamedEntry_c1f00* Item_10;
};
static_assert(offsetof(ListNode_c1f00, Item_10) == 0x10);

struct ListOwner_c1f00 {
    std::uint8_t Pad0[0x90];
    ListNode_c1f00* Head_90;
    std::uintptr_t Ptr_98;
};
static_assert(offsetof(ListOwner_c1f00, Head_90) == 0x90);
static_assert(offsetof(ListOwner_c1f00, Ptr_98) == 0x98);

NamedEntry_c1f00* Find_Unexcluded_By_Id(void* self, std::int32_t id) {
    auto* owner = static_cast<ListOwner_c1f00*>(self);
    if (owner->Ptr_98 == 0) return nullptr;
    ListNode_c1f00* head = owner->Head_90;
    for (ListNode_c1f00* node = head->Next_0; node != head; node = node->Next_0) {
        NamedEntry_c1f00* item = node->Item_10;
        if (item->Excluded_e0 == 0 && item->Id_0 == id) return item;
    }
    return nullptr;
}

// Result of leaf::Find_Entry_By_Name: two dwords at +0x4c and +0x50 and a flag
// byte at +0x98.
struct FoundEntry_c1f00 {
    std::uint8_t Pad0[0x4c];
    std::int32_t Int_4c;
    std::int32_t Int_50;
    std::uint8_t Pad54[0x98 - 0x54];
    std::uint8_t Byte_98;
};
static_assert(offsetof(FoundEntry_c1f00, Int_4c) == 0x4c);
static_assert(offsetof(FoundEntry_c1f00, Int_50) == 0x50);
static_assert(offsetof(FoundEntry_c1f00, Byte_98) == 0x98);

// ---- 0x1401c1f00 ------------------------------------------------------------
// Original name unknown. Sets flag +0xf2 on the first matching entry.
void Set_Entry_Flag_F2(void* self, std::int32_t id) {
    NamedEntry_c1f00* item = Find_Unexcluded_By_Id(self, id);
    if (item != nullptr) item->Flag_f2 = 1;
}
REIMPL_REPLACE(0x1401c1f00, Set_Entry_Flag_F2);

// ---- 0x1401c2c90 ------------------------------------------------------------
// Original name unknown. Writes a zero pair to out, then if a matching entry
// exists and leaf::Find_Entry_By_Name finds a result for it, copies that
// result's dwords at +0x4c and +0x50 into out. Returns out.
struct Int_Pair_c2c90 {
    std::int32_t First_0;
    std::int32_t Second_4;
};

Int_Pair_c2c90* Find_Entry_Pair(void* self, void* out_pair, std::int32_t id, const std::string* key) {
    auto* out = static_cast<Int_Pair_c2c90*>(out_pair);
    out->First_0 = 0;
    out->Second_4 = 0;
    NamedEntry_c1f00* item = Find_Unexcluded_By_Id(self, id);
    if (item != nullptr) {
        auto* found = static_cast<FoundEntry_c1f00*>(leaf::Find_Entry_By_Name(item, key));
        if (found != nullptr) {
            const auto first = found->Int_4c;
            const auto second = found->Int_50;
            out->Second_4 = second;
            out->First_0 = first;
        }
    }
    return out;
}
REIMPL_REPLACE(0x1401c2c90, Find_Entry_Pair);

// ---- 0x1401c9020 ------------------------------------------------------------
// Original name unknown. Stores the byte value at +0x98 of the leaf entry that
// leaf::Find_Entry_By_Name returns for the first matching entry.
void Set_Entry_Byte_98(void* self, std::int32_t id, const std::string* key, std::uint8_t value) {
    NamedEntry_c1f00* item = Find_Unexcluded_By_Id(self, id);
    if (item != nullptr) {
        auto* found = static_cast<FoundEntry_c1f00*>(leaf::Find_Entry_By_Name(item, key));
        if (found != nullptr) found->Byte_98 = value;
    }
}
REIMPL_REPLACE(0x1401c9020, Set_Entry_Byte_98);

// ---- 0x1401d2180 and 0x1401d2200 --------------------------------------------
// Original names unknown. A buffer of 16-bit elements: the element pointer at
// +0, the element count at +8, a zero dword at +0xc, a flag byte at +0x18 and a
// zero qword at +0x20.
struct WordBuffer_d2180 {
    std::uint16_t* Data_0;
    std::int32_t Count_8;
    std::int32_t Int_c;
    std::uint8_t Pad10[0x18 - 0x10];
    std::uint8_t Flag_18;
    std::uint8_t Pad19[0x20 - 0x19];
    std::uint64_t Qword_20;
};
static_assert(offsetof(WordBuffer_d2180, Data_0) == 0x0);
static_assert(offsetof(WordBuffer_d2180, Count_8) == 0x8);
static_assert(offsetof(WordBuffer_d2180, Int_c) == 0xc);
static_assert(offsetof(WordBuffer_d2180, Flag_18) == 0x18);
static_assert(offsetof(WordBuffer_d2180, Qword_20) == 0x20);
static_assert(sizeof(WordBuffer_d2180) == 0x28);

// Allocates count * 2 bytes (the multiply overflows for negative counts, which
// the original turns into SIZE_MAX), zeroes the first element and returns self.
WordBuffer_d2180* Init_Word_Buffer(void* self, std::int32_t count) {
    return static_cast<WordBuffer_d2180*>(engine::text::Construct(self,count));
}

// Sets the flag at +0x18 and returns the address of element `index`.
std::uint16_t* Word_Buffer_Element(void* self, std::int32_t index) {
    auto* buffer = static_cast<WordBuffer_d2180*>(self);
    buffer->Flag_18 = 1;
    return buffer->Data_0 + index;
}
REIMPL_REPLACE(0x1401d2200, Word_Buffer_Element);

// ---- 0x1401d5fd0 ------------------------------------------------------------
// Original name unknown. Quantized interpolation: the scaled difference is
// truncated to an integer step count, then interpolated back from `start`.
// 0.0001f is the constant at 0x140815de4 (bits 0x38d1b717).
float Quantized_Interp_Step(float t, float start, float end, std::int32_t steps) {
    const float scaled = (end - start) * (t + 0.0001f) * static_cast<float>(steps);
    return static_cast<float>(static_cast<std::int32_t>(scaled)) / static_cast<float>(steps) + start;
}
REIMPL_REPLACE(0x1401d5fd0, Quantized_Interp_Step);

// ---- 0x1401f4300 ------------------------------------------------------------
// Original name unknown. Takes lo = min and hi = max of the two int fields at
// +0x2c4 and +0x2cc, calls 0x1401f67f0(self, lo, true), then calls
// 0x1401d2890(self + 0x298, lo) once for each step from lo up to hi.
struct RangeOwner_f4300 {
    std::uint8_t Pad0[0x298];
    std::uint8_t Sub_298[0x2c4 - 0x298];
    std::int32_t Int_2c4;
    std::uint8_t Pad2c8[0x2cc - 0x2c8];
    std::int32_t Int_2cc;
};
static_assert(offsetof(RangeOwner_f4300, Sub_298) == 0x298);
static_assert(offsetof(RangeOwner_f4300, Int_2c4) == 0x2c4);
static_assert(offsetof(RangeOwner_f4300, Int_2cc) == 0x2cc);

void Reinit_Range_Entries(void* self) {
    auto* owner = static_cast<RangeOwner_f4300*>(self);
    const std::int32_t a = owner->Int_2c4;
    const std::int32_t b = owner->Int_2cc;
    const std::int32_t lo = a >= b ? b : a;
    const std::int32_t hi = a <= b ? b : a;
    leaf::Update_Hook_Origin_KW(self, lo, std::uint8_t{1});
    for (std::int32_t i = lo; i < hi; ++i) {
        leaf::Remove_Short_Entry_At(static_cast<void*>(owner->Sub_298), lo);
    }
}
REIMPL_REPLACE(0x1401f4300, Reinit_Range_Entries);

// ---- 0x14020afe0 ------------------------------------------------------------
// Original name unknown. Compares two headings (degrees, float at +8): wraps
// the difference of a and b into [-180, 180], then returns |difference| <
// |limit| using the fabs routine at 0x1407760bc.
struct Heading_20afe0 {
    std::uint8_t Pad0[8];
    float Angle_8;
};
static_assert(offsetof(Heading_20afe0, Angle_8) == 0x8);

bool Angle_Less_Than(void* first, void* second, float limit) {
    const auto* a = static_cast<const Heading_20afe0*>(first);
    const auto* b = static_cast<const Heading_20afe0*>(second);
    float diff = a->Angle_8 - b->Angle_8;
    // 180.0f at 0x1408524f8, 360.0f at 0x1408007f4, -180.0f at 0x1408524fc.
    while (diff > 180.0f) diff = diff - 360.0f;
    while (diff <= -180.0f) diff = diff + 360.0f;
    const double abs_diff = foundation::Absolute(static_cast<double>(diff));
    const double abs_limit = foundation::Absolute(static_cast<double>(limit));
    return abs_diff < abs_limit;
}
REIMPL_REPLACE(0x14020afe0, Angle_Less_Than);

// ---- 0x14020d310 ------------------------------------------------------------
// Original name unknown. Applies a scale and offset to the point (x, y) stored
// at +0 and +4: out = (scale * x + offset_x, scale * y + offset_y), with the
// offsets at +0x10 and +0x14 and the scale at +0x18.
struct ScaleOffset_20d310 {
    float X_0;
    float Y_4;
    std::uint8_t Pad8[8];
    float Offset_X_10;
    float Offset_Y_14;
    float Scale_18;
};
static_assert(offsetof(ScaleOffset_20d310, Offset_X_10) == 0x10);
static_assert(offsetof(ScaleOffset_20d310, Scale_18) == 0x18);



// ---- 0x1402164b0 ------------------------------------------------------------
// Original name unknown. Milliseconds since the start value at 0x140a7bec0,
// from timeGetTime (import slot 0x1407fd900).
std::int32_t Ticks_Since_Start() {
    using TimeGetTime = std::uint32_t (*)();
    const std::uint32_t now = engine::timing::Clock_Ticks();
    return static_cast<std::int32_t>(now - engine::timing::Clock_Origin());
}
REIMPL_REPLACE(0x1402164b0, Ticks_Since_Start);

// ---- 0x140226ff0 ------------------------------------------------------------
// Original name unknown. Looks up the message text for a Winsock error code in
// the table at 0x140853cc0. Records are 16 bytes: a dword code at +0 and a text
// pointer at +8. Record 0 holds the sentinel 10000 and the scan starts at
// record 1; a record whose code is -1 terminates the scan and supplies the
// default text. Returns the text of the record where the scan stopped.
struct WinsockText_Record {
    std::int32_t Code_0;
    std::int32_t Pad4;
    const char* Text_8;
};
static_assert(sizeof(WinsockText_Record) == 0x10);

const char* Winsock_Error_Text(std::int32_t code) {
    WinsockText_Record* table = reimpl::at<WinsockText_Record>(0x140853cc0);
    std::int32_t key = 10000;
    std::int32_t index = 0;
    if (code != 10000) {
        const WinsockText_Record* entry = table;
        do {
            if (key == -1) break;
            entry = entry + 1;
            key = entry->Code_0;
            ++index;
        } while (key != code);
    }
    return table[index].Text_8;
}
REIMPL_REPLACE(0x140226ff0, Winsock_Error_Text);

// ---- 0x140228680 ------------------------------------------------------------
// Original name unknown. For each of 16 slots (40 bytes apart, starting at
// +0x28) that is armed (+8 == 1, +9 != 0, +0xc == 0), resumes the sample handle
// stored at the slot's +0 through the import at 0x1407fdb80 (AIL_resume_sample)
// unless the slot is paused (+0x2c != 0), then clears +9. The import is called
// without a null check, as in the original.
struct SampleSlot_28680 {
    void* Handle_0;
    std::uint8_t Armed_8;
    std::uint8_t Active_9;
    std::uint8_t Pad_a[2];
    std::int32_t Int_c;
    std::uint8_t Pad_10[0x2c - 0x10];
    std::uint8_t Paused_2c;
    std::uint8_t Pad_2d[0x40 - 0x2d];
};
static_assert(sizeof(SampleSlot_28680) == 0x40);
static_assert(offsetof(SampleSlot_28680, Paused_2c) == 0x2c);

struct SampleTable_28680 {
    std::uint8_t Pad0[0x28];
    SampleSlot_28680 Slots_28[16];
};
static_assert(offsetof(SampleTable_28680, Slots_28) == 0x28);



// ---- 0x14022a1c0 ------------------------------------------------------------
// Original name unknown. For each pending slot (80 bytes apart, starting at
// +0x20, count at +0x14) whose armed byte (+8) is 1 and whose done byte (+9)
// is not 1, releases the handle at +0 through the 0x14021d510 routine (the
// import-if-not-null helper for slot 0x1407fdb78) and sets done to 1.
struct PendingSlot_22a1c0 {
    void* Handle_0;
    std::uint8_t Armed_8;
    std::uint8_t Done_9;
    std::uint8_t Pad_a[0x50 - 0xa];
};
static_assert(sizeof(PendingSlot_22a1c0) == 0x50);

struct PendingOwner_22a1c0 {
    std::uint8_t Pad0[0x14];
    std::int32_t Count_14;
    std::uint8_t Pad18[0x20 - 0x18];
    // Further slots follow at 0x50-byte strides; indexed by pointer arithmetic.
    PendingSlot_22a1c0 Slots_20[1];
};
static_assert(offsetof(PendingOwner_22a1c0, Count_14) == 0x14);
static_assert(offsetof(PendingOwner_22a1c0, Slots_20) == 0x20);

void Call_Pending_Handles(void* self) { audio::Hold_Stream_Samples(self); }
REIMPL_REPLACE(0x14022a1c0, Call_Pending_Handles);

// ---- 0x14023d040 ------------------------------------------------------------
// Original name unknown. Returns Int_60 - Int_64 when both are non-zero, else 0.
struct CountPair_23d040 {
    std::uint8_t Pad0[0x60];
    std::int32_t Int_60;
    std::int32_t Int_64;
};
static_assert(offsetof(CountPair_23d040, Int_60) == 0x60);
static_assert(offsetof(CountPair_23d040, Int_64) == 0x64);

}  // namespace



namespace {

// ---- 0x14025c220 ------------------------------------------------------------
// Appends a child to the vector at +0x88 and sets the child's owner (+0x38).
// Identical to statics::Add_Child_To_Vector<0x88> (see static_templates.hpp).
REIMPL_REPLACE(0x14025c220, (statics::Add_Child_To_Vector<0x88>));

// ---- 0x140241830 ------------------------------------------------------------
// Original name unknown. Radical-inverse (Halton-style) sample for the counter
// at +4 in base +0: sums digit / base^k over the digits of the index, then
// increments the index.
struct RadicalState_241830 {
    std::uint32_t Base_0;
    std::uint32_t Index_4;
};
static_assert(offsetof(RadicalState_241830, Index_4) == 0x4);

float Radical_Inverse_Next(void* self) {return foundation::Next_Radical_Inverse(self);}
REIMPL_REPLACE(0x140241830, Radical_Inverse_Next);

}  // namespace

// ---- 0x14025de50 ------------------------------------------------------------
// Original name unknown. Returns 0 when the byte at 0x14013ed10 is set;
// otherwise returns the byte result of 0x14013f420 (which tail-jumps to
// 0x14018acb0, a no-argument byte getter).
namespace leaf {

}  // namespace leaf



// ---- 0x1401f70d0 (added in review; callee in this file) --------------------
// Original name unknown. Feeds every character of the wide-string buffer at
// 0x140a7baa0 (length from lstrlenW, import slot 0x1407fd5c8, re-read each
// iteration) to 0x1401f4fa0(self, character, 0); 0x1401d2200 supplies each
// element pointer.
void Feed_Global_Wide_Text(void* self) {
    using Lstrlen_W = std::int32_t (*)(const std::uint16_t*);
    auto* text = engine::ime::State_Alias<WordBuffer_d2180>(engine::ime::Shared_State().Composition);
    for (std::int32_t index = 0; index < (*reimpl::at<Lstrlen_W>(reimpl::Import::KERNEL32_lstrlenW))(text->Data_0);
         ++index) {
        const std::uint16_t character = *Word_Buffer_Element(text, index);
        leaf::Handle_Editbox_Character_ACA(self, std::uint64_t{character}); // r8 is never read by 0x1401f4fa0
    }
}
REIMPL_REPLACE(0x1401f70d0, Feed_Global_Wide_Text);

namespace leaf { void Call_Pending_Handles(void* self) { ::Call_Pending_Handles(self); } }  // 0x14022a1c0
namespace leaf { void* Init_Word_Buffer_Entry(void* self, std::int32_t count) { return ::Init_Word_Buffer(self, count); } }  // 0x1401d2180
namespace leaf { float Quantized_Interp_Step_KI(float t, float start, float end, std::int32_t steps) { return ::Quantized_Interp_Step(t, start, end, steps); } }  // 0x1401d5fd0
namespace leaf { std::int32_t Ticks_Since_Start_KI() { return ::Ticks_Since_Start(); } }  // 0x1402164b0

namespace leaf { void Feed_Global_Wide_Text_AH(void* self) { ::Feed_Global_Wide_Text(self); } }

namespace engine::ui {float* Query_Control_Extent(void* gui,float* output,std::int32_t dialog,const void* name){return static_cast<float*>(Query_Named_Control_Extent(gui,output,std::bit_cast<std::uint32_t>(dialog),name));}}

namespace leaf {
std::uint16_t* IME_Buffer_Element_AH(void* p,std::int32_t index){return Word_Buffer_Element(p,index);}
void Erase_IME_Selection_AH(void* p){Reinit_Range_Entries(p);}
}

namespace engine::ui {
void Set_Named_Slider_Mode(void* manager,std::uint32_t id,const void* name,std::uint8_t mode) {
    ::Set_Entry_Byte_98(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),mode);
}
}

namespace engine::ui {
void Mark_Dialog_Flag_F2(void* manager,std::uint32_t id) {
    ::Set_Entry_Flag_F2(manager,std::bit_cast<std::int32_t>(id));
}
void* Query_Named_Control_Extent(void* manager,void* output,std::uint32_t id,const void* name) {
    return ::Find_Entry_Pair(manager,output,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
}
