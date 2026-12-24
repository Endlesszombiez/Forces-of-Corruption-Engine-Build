// Leaf group ei: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"

namespace leaf_ei {
namespace {

// Table whose byte at +0xb gates the lookup (0x1404d9f80). The entries start
// at +0x8 and continue past the three bytes named here; the index is not
// bounded in the original either.
struct GatedByteTable {
    std::uint8_t Unknown00[0x8];
    std::uint8_t Entries08[0x3];
    std::uint8_t Enabled0B;
};
static_assert(offsetof(GatedByteTable, Entries08) == 0x8);
static_assert(offsetof(GatedByteTable, Enabled0B) == 0xb);

// Object whose two dwords at +0xc and +0x10 hold the ratio operands (0x1404e1e10).
struct RatioOperands {
    std::uint8_t Unknown00[0xe8];
    std::int32_t Denominator_E8;
    std::int32_t Dividend_EC;
};
static_assert(offsetof(RatioOperands, Denominator_E8) == 0xe8);
static_assert(offsetof(RatioOperands, Dividend_EC) == 0xec);

// Owner of a list (sentinel pointer at +0x10, flag byte at +0x60) whose nodes
// point at objects with two dwords (0x1404e67d0).
struct DwordPairObject {
    std::uint8_t Unknown00[0x48];
    std::int32_t Dword48;
    std::int32_t Dword4C;
};
static_assert(offsetof(DwordPairObject, Dword4C) == 0x4c);

struct DwordPairListNode {
    DwordPairListNode* Next00;
    std::uint8_t Unknown08[0x10];
    DwordPairObject* Object18;
};
static_assert(offsetof(DwordPairListNode, Object18) == 0x18);

struct DwordPairListOwner {
    std::uint8_t Unknown00[0x10];
    DwordPairListNode* Sentinel10;
    std::uint8_t Unknown18[0x48];
    std::uint8_t Flag60;
};
static_assert(offsetof(DwordPairListOwner, Sentinel10) == 0x10);
static_assert(offsetof(DwordPairListOwner, Flag60) == 0x60);

// Block of configuration fields written by 0x1404ee200.
struct ConfigBlock {
    std::uint8_t Unknown00[0x50];
    std::int32_t Value50;
    std::uint8_t Unknown54[0x6c];
    float FloatC0;
    float FloatC4;
    std::uint8_t FlagC8;
    std::uint8_t FlagC9;
};
static_assert(offsetof(ConfigBlock, Value50) == 0x50);
static_assert(offsetof(ConfigBlock, FloatC0) == 0xc0);
static_assert(offsetof(ConfigBlock, FloatC4) == 0xc4);
static_assert(offsetof(ConfigBlock, FlagC8) == 0xc8);
static_assert(offsetof(ConfigBlock, FlagC9) == 0xc9);

// Object that stores a source pointer at +0x48 and copies a dword from it into
// the target at +0x70 (0x1404ee230).
struct SourceDwordRecord {
    std::uint8_t Unknown00[0x11c];
    std::int32_t Dword11c;
};
static_assert(offsetof(SourceDwordRecord, Dword11c) == 0x11c);

struct CopyTargetRecord {
    std::uint8_t Unknown00[0x30];
    std::int32_t Dword30;
};
static_assert(offsetof(CopyTargetRecord, Dword30) == 0x30);

struct SourcePointerOwner {
    std::uint8_t Unknown00[0x48];
    const void* Source48;
    std::uint8_t Unknown50[0x20];
    CopyTargetRecord* Target70;
};
static_assert(offsetof(SourcePointerOwner, Source48) == 0x48);
static_assert(offsetof(SourcePointerOwner, Target70) == 0x70);

// Object initialised by 0x1404f2ec0: two embedded subobjects (each run through
// 0x1404f2e40) followed by counters.
struct PairInitOwner {
    std::uint8_t Subobject00[0x40];
    std::uint8_t Subobject40[0x40];
    void* Pointer80;
    std::int64_t Index88;
    std::uint64_t Zero90;
    std::int32_t Zero98;
    std::uint8_t Unknown9c[0x4];
    std::int64_t Index_A0;
};
static_assert(offsetof(PairInitOwner, Subobject40) == 0x40);
static_assert(offsetof(PairInitOwner, Pointer80) == 0x80);
static_assert(offsetof(PairInitOwner, Index88) == 0x88);
static_assert(offsetof(PairInitOwner, Zero90) == 0x90);
static_assert(offsetof(PairInitOwner, Zero98) == 0x98);
static_assert(offsetof(PairInitOwner, Index_A0) == 0xa0);

// Owner with a child at +0x28 whose object at +0x6a in the callee's result
// matters, and whose +0x28 object's child at +0x108 has a byte at +0x38 (0x1404f5780).
struct FlagQueryResult {
    std::uint8_t Unknown00[0x6a];
    std::uint8_t Flag6A;
};
static_assert(offsetof(FlagQueryResult, Flag6A) == 0x6a);

struct FlagChild {
    std::uint8_t Unknown00[0x38];
    std::uint8_t Byte38;
};
static_assert(offsetof(FlagChild, Byte38) == 0x38);

struct FlagParent {
    std::uint8_t Unknown00[0x108];
    FlagChild* Child108;
};
static_assert(offsetof(FlagParent, Child108) == 0x108);

struct FlagOwner {
    std::uint8_t Unknown00[0x28];
    FlagParent* Parent28;
};
static_assert(offsetof(FlagOwner, Parent28) == 0x28);

}  // namespace

// 0x1404d9f80. Original name unknown. When the byte at +0xb is zero, returns 0.
// Otherwise returns the table byte at the signed index, zero-extended to 32 bits
// (the original's movzx eax).
std::uint32_t Gated_Table_Byte(const void* self, std::int32_t index) {
    const auto* table = static_cast<const GatedByteTable*>(self);
    if (table->Enabled0B == 0) {
        return 0;
    }
    return table->Entries08[index];
}

// 0x1404e1e10. Original name unknown. Returns Dividend_EC / Denominator_E8 as a
// double, or 0.0 when either field is -1 or 0.
double Ratio_Of_Dividend_To_Denominator(const void* self) {
    const auto* operands = static_cast<const RatioOperands*>(self);
    const std::int32_t denominator = operands->Denominator_E8;
    const std::int32_t dividend = operands->Dividend_EC;
    if (denominator == -1 || dividend == -1 || denominator == 0 || dividend == 0) {
        return 0.0;
    }
    return static_cast<double>(dividend) / static_cast<double>(denominator);
}

// 0x1404ee200. Original name unknown. Stores the dword at +0x50 and the two floats
// at +0xc0 and +0xc4, the byte argument at +0xc9, and clears +0xc8.
void Set_Config_Block_Fields(void* self, std::int32_t value, float first, float second, std::uint8_t flag) {
    auto* block = static_cast<ConfigBlock*>(self);
    block->FlagC9 = flag;
    block->FloatC0 = first;
    block->FloatC4 = second;
    block->Value50 = value;
    block->FlagC8 = 0;
}

// 0x1404ee230. Original name unknown. Stores the source pointer at +0x48. When both
// the source and the target at +0x70 are non-null, copies the source dword at
// +0x11c into the target's dword at +0x30.
void Set_Source_And_Copy_Dword_To_Target(void* self, const void* source) {
    auto* owner = static_cast<SourcePointerOwner*>(self);
    owner->Source48 = source;
    if (source == nullptr) {
        return;
    }
    CopyTargetRecord* target = owner->Target70;
    if (target == nullptr) {
        return;
    }
    target->Dword30 = static_cast<const SourceDwordRecord*>(source)->Dword11c;
}

// 0x1404f2ec0. Original name unknown. Initialises the two embedded subobjects at
// +0x0 and +0x40 through 0x1404f2e40, then zeroes the pointer at +0x80, the
// dword at +0x98, the qword at +0x90, and sets the qwords at +0x88 and +0xa0 to -1.
// Returns self (rax keeps the object).
void* Init_Two_Subobjects_And_Counters(void* self) {
    auto* owner = static_cast<PairInitOwner*>(self);
    // 0x1404f2e40 is statics::Construct_Hash_Map<0x30>, already recovered.
    statics::Construct_Hash_Map<0x30>(owner->Subobject00);
    statics::Construct_Hash_Map<0x30>(owner->Subobject40);
    owner->Index88 = -1;
    owner->Pointer80 = nullptr;
    owner->Zero98 = 0;
    owner->Zero90 = 0;
    owner->Index_A0 = -1;
    return self;
}

// 0x1404f5780. Original name unknown. Passes the object at +0x28 to 0x1403973b0.
// If the returned object's byte at +0x6a is non-zero, returns 1. Otherwise returns
// the byte at +0x38 of the child at +0x108 of the object at +0x28, zero-extended.
std::uint32_t Flag6A_Or_Child_Byte38(void* self) {
    auto* owner = static_cast<FlagOwner*>(self);
    auto* result = static_cast<FlagQueryResult*>(static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(static_cast<void*>(owner->Parent28))));
    if (result->Flag6A != 0) {
        return 1;
    }
    return owner->Parent28->Child108->Byte38;
}

}  // namespace leaf_ei

REIMPL_REPLACE(0x1404d9f80, leaf_ei::Gated_Table_Byte);
REIMPL_REPLACE(0x1404e1e10, leaf_ei::Ratio_Of_Dividend_To_Denominator);
REIMPL_REPLACE(0x1404ee200, leaf_ei::Set_Config_Block_Fields);
REIMPL_REPLACE(0x1404ee230, leaf_ei::Set_Source_And_Copy_Dword_To_Target);
REIMPL_REPLACE(0x1404f2ec0, leaf_ei::Init_Two_Subobjects_And_Counters);
REIMPL_REPLACE(0x1404f5780, leaf_ei::Flag6A_Or_Child_Byte38);
