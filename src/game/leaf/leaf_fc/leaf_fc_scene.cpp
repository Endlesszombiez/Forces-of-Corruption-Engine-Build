#include "game/leaf/leaf_fc/minimap_bounds.hpp"
// Leaf group fc: scene, environment and record-table routines. Original names
// are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"

namespace leaf_fc {
namespace {

// The 0x18-byte fields of SceneClass read by 0x140267030 and 0x140267050. The
// constructor 0x1402668c0 writes 1000.0f and 10000.0f at 0x60 and 0x64 and 1.0f
// at 0x68..0x70; the routines below copy those words as raw dwords.
struct SceneClassFields {
    std::uint8_t Unknown00[0x60];
    std::uint32_t Dword_60;
    std::uint32_t Dword_64;
    std::uint32_t Dwords_68[3];
};
static_assert(offsetof(SceneClassFields, Dword_60) == 0x60);
static_assert(offsetof(SceneClassFields, Dword_64) == 0x64);
static_assert(offsetof(SceneClassFields, Dwords_68) == 0x68);

// ---- 0x140267030 -----------------------------------------------------------
// Original name unknown. Copies the three dwords at +0x68 to out, unless out
// is null (copy-out of an RGB-like triple). Returns nothing.
void Read_Scene_Dwords_68(void* self, std::uint32_t* out) {
    const auto* scene = static_cast<const SceneClassFields*>(self);
    if (out == nullptr) {
        return;
    }
    out[0] = scene->Dwords_68[0];
    out[1] = scene->Dwords_68[1];
    out[2] = scene->Dwords_68[2];
}

// ---- 0x140267050 -----------------------------------------------------------
// Original name unknown. Copies the dword at +0x60 to out1 and the dword at
// +0x64 to out2; each pointer is checked for null on its own.
void Read_Scene_Dwords_60_64(void* self, std::uint32_t* out1, std::uint32_t* out2) {
    const auto* scene = static_cast<const SceneClassFields*>(self);
    if (out1 != nullptr) {
        *out1 = scene->Dword_60;
    }
    if (out2 != nullptr) {
        *out2 = scene->Dword_64;
    }
}

// The environment block is reached as owner+0x78 -> link, link+0x280 ->
// environment. The class names are unknown. Only the fields written by the
// routines in this file are declared; 0x140267a70 (not recovered here) updates
// the environment after these setters.
struct EnvironmentData {
    std::uint8_t Unknown00[0x10];
    std::uint32_t Dwords_10[3];
    float Floats_1c[3];
    std::uint32_t Dwords_28[3][3];  // one 12-byte row per index
    std::uint32_t Dwords_4c[3];
};
static_assert(offsetof(EnvironmentData, Dwords_10) == 0x10);
static_assert(offsetof(EnvironmentData, Floats_1c) == 0x1c);
static_assert(offsetof(EnvironmentData, Dwords_28) == 0x28);
static_assert(offsetof(EnvironmentData, Dwords_4c) == 0x4c);

struct EnvironmentLink {
    std::uint8_t Unknown00[0x280];
    EnvironmentData* Environment_280;
};
static_assert(offsetof(EnvironmentLink, Environment_280) == 0x280);

struct EnvironmentOwner {
    std::uint8_t Unknown00[0x78];
    EnvironmentLink* Link_78;
};
static_assert(offsetof(EnvironmentOwner, Link_78) == 0x78);

// ---- 0x140267ee0 -----------------------------------------------------------
// Original name unknown. Stores the three dwords at values into the
// environment's +0x10 slot, then tail-jumps to 0x140267a70 with the environment
// as its only argument.
void Store_Environment_Dwords_10(void* self, const std::uint32_t* values) {
    EnvironmentData* environment = static_cast<EnvironmentOwner*>(self)->Link_78->Environment_280;
    environment->Dwords_10[0] = values[0];
    environment->Dwords_10[1] = values[1];
    environment->Dwords_10[2] = values[2];
    leaf::Accumulate_Two_SH_Samples(environment);
}

// ---- 0x140268170 -----------------------------------------------------------
// Original name unknown. Stores the three dwords at values into row index of
// the environment's 12-byte row array at +0x28, then tail-jumps to 0x140267a70.
// The original indexes rows as index * 12 bytes; index is the row number.
void Store_Environment_Dwords_28(void* self, std::int32_t index, const std::uint32_t* values) {
    EnvironmentData* environment = static_cast<EnvironmentOwner*>(self)->Link_78->Environment_280;
    environment->Dwords_28[index][0] = values[0];
    environment->Dwords_28[index][1] = values[1];
    environment->Dwords_28[index][2] = values[2];
    leaf::Accumulate_Two_SH_Samples(environment);
}

// ---- 0x1402681a0 -----------------------------------------------------------
// Original name unknown. Stores the float argument into the environment's
// float array at +0x1c at index, then tail-jumps to 0x140267a70.
void Store_Environment_Float_1c(void* self, std::int32_t index, float value) {
    EnvironmentData* environment = static_cast<EnvironmentOwner*>(self)->Link_78->Environment_280;
    environment->Floats_1c[index] = value;
    leaf::Accumulate_Two_SH_Samples(environment);
}

// ---- 0x1402681c0 -----------------------------------------------------------
// Original name unknown. Stores the three dwords at values into the
// environment's +0x4c slot. Unlike its neighbours it does not call 0x140267a70.
void Store_Environment_Dwords_4c(void* self, const std::uint32_t* values) {
    EnvironmentData* environment = static_cast<EnvironmentOwner*>(self)->Link_78->Environment_280;
    environment->Dwords_4c[0] = values[0];
    environment->Dwords_4c[1] = values[1];
    environment->Dwords_4c[2] = values[2];
}

// ---- Record table ----------------------------------------------------------
// The owner keeps a table of 0x198-byte records at +0x90, a record count at
// +0x98 and a default record index at +0xa0. A negative index argument means
// "use the default". The three record views below overlap in the original
// (34 twelve-byte entries, 102 dwords, and the byte and text fields); each
// routine reads only the view it needs.
struct GameStringLayout {
    union {
        char Buffer[16];
        char* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(GameStringLayout) == 0x20);

struct Entry12 {
    std::uint32_t Dwords[3];
};
static_assert(sizeof(Entry12) == 12);

struct RecordFlagView {
    std::uint8_t Unknown00[0xf8];
    std::uint8_t Byte_F8;
};
static_assert(offsetof(RecordFlagView, Byte_F8) == 0xf8);

struct RecordTextView {
    std::uint8_t Unknown00[0x148];
    GameStringLayout Text_148;
};
static_assert(offsetof(RecordTextView, Text_148) == 0x148);

union TableRecord {
    Entry12 Entries[34];           // entry k at +0x0 + 12 * k
    std::uint32_t Dwords[102];     // dword k at +0x0 + 4 * k
    RecordFlagView Flag_View;
    RecordTextView Text_View;
};
static_assert(sizeof(TableRecord) == 0x198);

struct RecordTableOwner {
    std::uint8_t Unknown00[0x90];
    TableRecord* Records_90;
    std::int32_t Count_98;
    std::uint8_t Unknown9c[0x4];
    std::int32_t Default_A0;
};
static_assert(offsetof(RecordTableOwner, Records_90) == 0x90);
static_assert(offsetof(RecordTableOwner, Count_98) == 0x98);
static_assert(offsetof(RecordTableOwner, Default_A0) == 0xa0);

// ---- 0x140273310 -----------------------------------------------------------
// Original name unknown. For record index (default when negative) reads
// dword p2 of the record at +0xa8 into out1 and the dword three places later
// (+0xb4) into out2. Each out pointer is checked for null on its own.
void Read_Record_Dword_Pair(void* self, std::int32_t p2, std::uint32_t* out1, std::uint32_t* out2,
                            std::int32_t index) {
    auto* owner = static_cast<RecordTableOwner*>(self);
    if (index < 0) {
        index = owner->Default_A0;
    }
    const TableRecord& record = owner->Records_90[index];
    // +0xa8 is dword 42 of the record and +0xb4 is dword 45.
    if (out1 != nullptr) {
        *out1 = record.Dwords[42 + p2];
    }
    if (out2 != nullptr) {
        *out2 = record.Dwords[45 + p2];
    }
}

// ---- 0x140273370 -----------------------------------------------------------
// Original name unknown. Returns the address of 12-byte entry p2 + 11 of the
// record (default when index is negative). The original does not range-check
// p2 against the entry count.
void* Record_Entry_Pointer(void* self, std::int32_t p2, std::int32_t index) {
    auto* owner = static_cast<RecordTableOwner*>(self);
    if (index < 0) {
        index = owner->Default_A0;
    }
    return &owner->Records_90[index].Entries[p2 + 11];
}

// ---- 0x140273440 -----------------------------------------------------------
// Original name unknown. Copies the text at +0x148 of the record (default when
// index is negative) into dest and returns dest. An index at or past the count
// (signed compare) gives an empty std::string instead.
void* Copy_Record_Text(void* self, void* dest, std::int32_t index) {
    auto* owner = static_cast<RecordTableOwner*>(self);
    auto* out = static_cast<GameStringLayout*>(dest);
    if (index < 0) {
        index = owner->Default_A0;
    }
    if (owner->Count_98 <= index) {
        out->Pointer = nullptr;
        out->Size = 0;
        out->Capacity = 0xf;
        return dest;
    }
    leaf::Copy_String_Construct(dest, &owner->Records_90[index].Text_View.Text_148);
    return dest;
}

// ---- 0x140276b00 -----------------------------------------------------------
// Original name unknown. Stores value into the byte at +0xf8 of the record
// (default when index is negative). No count check.
void Set_Record_Flag_F8(void* self, std::uint8_t value, std::int32_t index) {
    auto* owner = static_cast<RecordTableOwner*>(self);
    if (index < 0) {
        index = owner->Default_A0;
    }
    owner->Records_90[index].Flag_View.Byte_F8 = value;
}

// ---- 0x140276ac0 -----------------------------------------------------------
// Original name unknown. Stores two floats at +0xa8 and +0xac, three dwords
// from triple at +0xb0, and the byte flag at +0xbc.
struct FloatPairSetting {
    std::uint8_t Unknown00[0xa8];
    float Float_A8;
    float Float_AC;
    std::uint32_t Dwords_B0[3];
    std::uint8_t Byte_BC;
};
static_assert(offsetof(FloatPairSetting, Float_A8) == 0xa8);
static_assert(offsetof(FloatPairSetting, Dwords_B0) == 0xb0);
static_assert(offsetof(FloatPairSetting, Byte_BC) == 0xbc);

void Set_Float_Pair_And_Triple(void* self, float a, float b, const std::uint32_t* triple,
                               std::uint8_t flag) {
    auto* setting = static_cast<FloatPairSetting*>(self);
    setting->Float_A8 = a;
    setting->Float_AC = b;
    setting->Dwords_B0[0] = triple[0];
    setting->Dwords_B0[1] = triple[1];
    setting->Dwords_B0[2] = triple[2];
    setting->Byte_BC = flag;
}

// ---- 0x14026a640 -----------------------------------------------------------
// Original name unknown. Copies six dwords from a to +0x70 and six dwords from
// b to +0x88 (the two blocks are contiguous: +0x70..+0x9c).
struct SixDwordBlocks {
    std::uint8_t Unknown00[0x70];
    std::uint32_t Dwords_70[6];
    std::uint32_t Dwords_88[6];
};
static_assert(offsetof(SixDwordBlocks, Dwords_70) == 0x70);
static_assert(offsetof(SixDwordBlocks, Dwords_88) == 0x88);

void Store_Two_Six_Dword_Blocks(void* self, const std::uint32_t* a, const std::uint32_t* b) {
    auto* blocks = static_cast<SixDwordBlocks*>(self);
    for (int i = 0; i < 6; ++i) {
        blocks->Dwords_70[i] = a[i];
    }
    for (int i = 0; i < 6; ++i) {
        blocks->Dwords_88[i] = b[i];
    }
}

}  // namespace
}  // namespace leaf_fc

REIMPL_REPLACE(0x140267030, leaf_fc::Read_Scene_Dwords_68);
REIMPL_REPLACE(0x140267050, leaf_fc::Read_Scene_Dwords_60_64);
REIMPL_REPLACE(0x140267ee0, leaf_fc::Store_Environment_Dwords_10);
REIMPL_REPLACE(0x140268170, leaf_fc::Store_Environment_Dwords_28);
REIMPL_REPLACE(0x1402681a0, leaf_fc::Store_Environment_Float_1c);
REIMPL_REPLACE(0x1402681c0, leaf_fc::Store_Environment_Dwords_4c);
REIMPL_REPLACE(0x14026a640, leaf_fc::Store_Two_Six_Dword_Blocks);
REIMPL_REPLACE(0x140273310, leaf_fc::Read_Record_Dword_Pair);
REIMPL_REPLACE(0x140273370, leaf_fc::Record_Entry_Pointer);
REIMPL_REPLACE(0x140273440, leaf_fc::Copy_Record_Text);
REIMPL_REPLACE(0x140276ac0, leaf_fc::Set_Float_Pair_And_Triple);
REIMPL_REPLACE(0x140276b00, leaf_fc::Set_Record_Flag_F8);

namespace leaf_fc {
void Store_Two_Six_Dword_Blocks_Entry(void* self, const void* a, const void* b) {
    Store_Two_Six_Dword_Blocks(self, static_cast<const std::uint32_t*>(a), static_cast<const std::uint32_t*>(b));
}
}

namespace leaf_fc {
void Store_Environment_Dwords_10_Entry(void* self, const std::uint32_t* values) {
    Store_Environment_Dwords_10(self, values);
}
void Store_Environment_Dwords_28_Entry(void* self, std::int32_t index, const std::uint32_t* values) {
    Store_Environment_Dwords_28(self, index, values);
}
void Store_Environment_Float_1c_Entry(void* self, std::int32_t index, float value) {
    Store_Environment_Float_1c(self, index, value);
}
void Store_Environment_Dwords_4c_Entry(void* self, const std::uint32_t* values) {
    Store_Environment_Dwords_4c(self, values);
}
void Read_Record_Dword_Pair_Entry(void* self, std::int32_t p2, std::uint32_t* out1, std::uint32_t* out2, std::int32_t index) {
    Read_Record_Dword_Pair(self, p2, out1, out2, index);
}
void* Record_Entry_Pointer_Entry(void* self, std::int32_t p2, std::int32_t index) {
    return Record_Entry_Pointer(self, p2, index);
}
}  // namespace leaf_fc
