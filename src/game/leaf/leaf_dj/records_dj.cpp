#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/modes/waypoint_tracking.hpp"
#include "game/foundation/movement_classes.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"

namespace leaf_dj {
namespace {

// Row of 0x18 bytes handed out by Take_Next_Row (original name unknown).
struct Row18 {
    std::uint64_t Words[3];
};
static_assert(sizeof(Row18) == 0x18);

// Object owning a range of Row18 rows plus a 32-bit index of the next row to
// hand out (original name unknown).
struct RowRange {
    std::uint8_t Unknown00[0x48];
    Row18* Rows_48;
    Row18* End_50;
    std::uint8_t Unknown58[0x8];
    std::uint32_t Next_60;
};
static_assert(offsetof(RowRange, Rows_48) == 0x48);
static_assert(offsetof(RowRange, End_50) == 0x50);
static_assert(offsetof(RowRange, Next_60) == 0x60);

// Returns &Rows[index] and advances the index, where index is the unsigned
// 32-bit value at +0x60. Once the index reaches the row count (a signed
// pointer difference, compared unsigned) the result is null and the index is
// left alone. Original name unknown.
Row18* Take_Next_Row(RowRange* self) {
    const std::uint32_t index = self->Next_60;
    const std::ptrdiff_t count = self->End_50 - self->Rows_48;
    if (static_cast<std::uint64_t>(index) >= static_cast<std::uint64_t>(count)) {
        return nullptr;
    }
    self->Next_60 = index + 1;
    return self->Rows_48 + index;
}
REIMPL_REPLACE(0x14059fd40, Take_Next_Row);

// Default-initialized record of 0x54 bytes: the first 0x48 bytes zero, the
// float at +0x4c is 0.1f and the int at +0x50 is -1. Returns the object.
// Original name unknown.
struct DefaultRecord {
    std::uint64_t Words_00[8];
    std::uint64_t Word_40;
    std::uint32_t Dword_48;
    float Float_4c;
    std::int32_t Int_50;
};
static_assert(offsetof(DefaultRecord, Word_40) == 0x40);
static_assert(offsetof(DefaultRecord, Dword_48) == 0x48);
static_assert(offsetof(DefaultRecord, Float_4c) == 0x4c);
static_assert(offsetof(DefaultRecord, Int_50) == 0x50);

DefaultRecord* Init_Default_Record(DefaultRecord* self) {
    for (std::uint64_t& word : self->Words_00) {
        word = 0;
    }
    self->Word_40 = 0;
    self->Dword_48 = 0;
    self->Float_4c = std::bit_cast<float>(std::uint32_t{0x3dcccccd});  // 0.1f
    self->Int_50 = -1;
    return self;
}
REIMPL_REPLACE(0x1405a6700, Init_Default_Record);

// Record with a 32-bit id at +0x20 and a flag byte at +0x24 set to 1.
// Original name unknown. Writes only the named fields; the three bytes at
// +0x25 are left untouched, as the original does.
struct IndexedRecord {
    std::uint64_t Zero_00;
    std::uint64_t Zero_08;
    std::uint64_t Zero_10;
    std::int64_t Minus_18;
    std::uint32_t Id_20;
    std::uint8_t Flag_24;
    std::uint8_t Unknown25[0x3];
    std::uint64_t Zero_28;
    std::uint16_t Zero_30;
};
static_assert(offsetof(IndexedRecord, Minus_18) == 0x18);
static_assert(offsetof(IndexedRecord, Id_20) == 0x20);
static_assert(offsetof(IndexedRecord, Flag_24) == 0x24);
static_assert(offsetof(IndexedRecord, Zero_28) == 0x28);
static_assert(offsetof(IndexedRecord, Zero_30) == 0x30);

IndexedRecord* Init_Indexed_Record(IndexedRecord* self, std::uint32_t id) {
    self->Minus_18 = -1;
    self->Zero_00 = 0;
    self->Zero_08 = 0;
    self->Zero_10 = 0;
    self->Id_20 = id;
    self->Flag_24 = 1;
    self->Zero_28 = 0;
    self->Zero_30 = 0;
    return self;
}
REIMPL_REPLACE(0x1405d7940, Init_Indexed_Record);

// Same as Init_Indexed_Record with id 0.
IndexedRecord* Init_Default_Indexed_Record(IndexedRecord* self) {
    return Init_Indexed_Record(self, 0);
}
REIMPL_REPLACE(0x1405d7970, Init_Default_Indexed_Record);

// Owner whose +0x8 field holds the packed mask-test object (see 0x1405a3b60).
struct MaskOwner {
    std::uint8_t Unknown00[0x128];
    std::int32_t Mask_128;
};
static_assert(offsetof(MaskOwner, Mask_128) == 0x128);

// Flag holder tested against the mask; the flags are at +0x14.
struct FlagHolder {
    std::uint8_t Unknown00[0x14];
    std::uint32_t Flags_14;
};
static_assert(offsetof(FlagHolder, Flags_14) == 0x14);

// Stats block reached through the +0x298 pointer of an owner (original name
// unknown): a float at +0x804 and an int mode at +0x169c.
struct OwnerStats {
    std::uint8_t Unknown00[0x804];
    float Value_804;
    std::uint8_t Unknown808[0x169c - 0x808];
    std::int32_t Mode_169c;
};
static_assert(offsetof(OwnerStats, Value_804) == 0x804);
static_assert(offsetof(OwnerStats, Mode_169c) == 0x169c);

struct StatsOwner {
    std::uint8_t Unknown00[0x298];
    OwnerStats* Stats_298;
};
static_assert(offsetof(StatsOwner, Stats_298) == 0x298);

// Returns whether every bit of holder->Flags_14 is also set in the mask that
// 0x140477b70 derives from self->Mask_128 (the mask helper runs on the
// singleton 0x14004fde0). Original name unknown.
bool Flags_Subset_Of_Mask(MaskOwner* self, FlagHolder* holder) {
    void* singleton = foundation::Get_Movement_Class_Manager();
    const std::uint32_t mask = static_cast<std::uint32_t>(leaf::Find_I32_Value_By_Key_JL(singleton, self->Mask_128));
    const std::uint32_t flags = holder->Flags_14;
    return (flags & mask) == flags;
}
REIMPL_REPLACE(0x1405a3b60, Flags_Subset_Of_Mask);

// Owner that forwards to the object at +0x78. Original name unknown.
struct ForwardOwner {
    std::uint8_t Unknown00[0x78];
    std::uintptr_t Member_78;
};
static_assert(offsetof(ForwardOwner, Member_78) == 0x78);

// Returns 0 when the member at +0x78 is null. Otherwise calls 0x1405c28e0 on
// (a4, a5), then 0x1405c2590 on the member with (a6, a2, a3, result), and
// returns the member. The member is reloaded after the first call, as in the
// original. Original name unknown.
std::uintptr_t Forward_Through_Member_78(ForwardOwner* self, std::uintptr_t a2, std::uintptr_t a3,
                                         std::uintptr_t a4, std::uintptr_t a5, std::uintptr_t a6) {
    if (self->Member_78 == 0) {
        return 0;
    }
    const std::uint32_t code = static_cast<std::uint32_t>(leaf::Classify_Players_KT(reinterpret_cast<void*>(a4), reinterpret_cast<void*>(a5)));
    static_cast<std::uintptr_t>(leaf::Apply_Line_Transition_TZ(reinterpret_cast<void *>(self->Member_78), reinterpret_cast<void *>(a6), reinterpret_cast<const float *>(a2), reinterpret_cast<const float *>(a3), code));
    return self->Member_78;
}
REIMPL_REPLACE(0x1405c37d0, Forward_Through_Member_78);

// Two floats selected by the mode of the owner's stats block: mode 5 gives
// pi and 1.0; any other mode gives (double)pi * 0.75 (rounded to float) and
// 0.75. Original name unknown; the constants are read from .rdata.
struct AngleFields {
    std::uint8_t Unknown00[0x3c];
    float Float_3c;
    float Float_40;
};
static_assert(offsetof(AngleFields, Float_3c) == 0x3c);
static_assert(offsetof(AngleFields, Float_40) == 0x40);

void Set_Angle_Pair_By_Mode(AngleFields* self, StatsOwner* owner) {
    if (owner->Stats_298->Mode_169c == 5) {
        self->Float_3c = std::bit_cast<float>(std::uint32_t{0x40490fdb});  // 3.1415927f
        self->Float_40 = 1.0f;
        return;
    }
    self->Float_3c = static_cast<float>(3.141592653589793 * 0.75);
    self->Float_40 = 0.75f;
}
REIMPL_REPLACE(0x1405c62a0, Set_Angle_Pair_By_Mode);

// Owner-scaled value: 0 for a null owner, otherwise the owner's stats value
// at +0x804 times this object's float at +0x17c, clamped at 0 from below by
// MAXSS (NaN products pass through unchanged). Original name unknown.
struct ScaledAbility {
    std::uint8_t Unknown00[0x17c];
    float Scale_17c;
};
static_assert(offsetof(ScaledAbility, Scale_17c) == 0x17c);

float Scaled_Value_Clamped_At_Zero(ScaledAbility* self, StatsOwner* owner) {
    if (owner == nullptr) {
        return 0.0f;
    }
    const float product = owner->Stats_298->Value_804 * self->Scale_17c;
    return 0.0f > product ? 0.0f : product;
}
REIMPL_REPLACE(0x1405b1730, Scaled_Value_Clamped_At_Zero);

}  // namespace
}  // namespace leaf_dj

namespace engine::modes::tracking {
void* Construct_Collection(void* p,std::uint32_t id){return leaf_dj::Init_Indexed_Record(static_cast<leaf_dj::IndexedRecord*>(p),id);}
}
namespace leaf {
void* Create_Trade_Route_Visual_DJ(void* route,const float* from,const float* to,void* first_player,void* second_player,void* scene) {
    return reinterpret_cast<void*>(leaf_dj::Forward_Through_Member_78(static_cast<leaf_dj::ForwardOwner*>(route),reinterpret_cast<std::uintptr_t>(from),reinterpret_cast<std::uintptr_t>(to),reinterpret_cast<std::uintptr_t>(first_player),reinterpret_cast<std::uintptr_t>(second_player),reinterpret_cast<std::uintptr_t>(scene)));
}
}
namespace leaf {
void Set_Trade_Route_Visible_DJ(void* route,std::uint32_t visible) {
    void* member=*reinterpret_cast<void**>(static_cast<std::uint8_t*>(route)+0x78);
    if(member) TradeRouteLine_Set_Visible_MO(member,static_cast<std::uint8_t>(visible));
}
}
