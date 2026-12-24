#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group en: range ratio and table routines. Original names are unknown;
// the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf_en {
namespace {

// Global pointer at 0x140b15418 to an object whose int32 at +0x10 is a base.
struct RatioGlobal {
    std::uint8_t Unknown00[0x10];
    std::int32_t Value10;
};
static_assert(offsetof(RatioGlobal, Value10) == 0x10);

// Range with a current value at +0x24 and a maximum at +0x28.
struct RatioRange {
    std::uint8_t Unknown00[0x24];
    std::int32_t Cur24;
    std::int32_t Max28;
};
static_assert(offsetof(RatioRange, Cur24) == 0x24);
static_assert(offsetof(RatioRange, Max28) == 0x28);

// Object whose pointer at +0x150 is a RatioRange.
struct RatioSource {
    std::uint8_t Unknown00[0x150];
    RatioRange* Range150;
};
static_assert(offsetof(RatioSource, Range150) == 0x150);

// Table reached through the owner's +0x1e8 pointer. Index 0 is unused; the
// valid indices are 1 to 76.
struct Table {
    std::uint8_t Unknown00[0x8];
    std::int32_t Value08[0x4d];
    std::uint8_t Unknown13c[0x270 - 0x13c];
    std::uint8_t Flag270[0x4d];
};
static_assert(offsetof(Table, Value08) == 0x8);
static_assert(offsetof(Table, Flag270) == 0x270);

// Owner link at +0x28 to a holder whose table pointer is at +0x1e8.
struct TableHolder {
    std::uint8_t Unknown00[0x1e8];
    Table* Table1e8;
};
static_assert(offsetof(TableHolder, Table1e8) == 0x1e8);

struct TableLink {
    std::uint8_t Unknown00[0x28];
    TableHolder* Owner28;
};
static_assert(offsetof(TableLink, Owner28) == 0x28);

// Original name unknown. Ignores its first argument. With the object's source
// pointer (+0x150) and its range (cur at +0x24, max at +0x28): 1.0 when cur
// equals max; otherwise the ratio (global base - cur) / (max - cur) clamped to
// [0, 1]. The global base is 0 when the global pointer is null. The clamp is
// max-style then min-style, as maxss/minss compute it (a NaN ratio passes
// through unchanged).
float Clamped_Ratio_From_Source(void*, const void* object) {
    const auto* object_source = static_cast<const RatioSource*>(object);
    if (object_source == nullptr) {
        return 0.0f;
    }
    const RatioRange* range = object_source->Range150;
    if (range == nullptr) {
        return 0.0f;
    }
    if (range->Cur24 == range->Max28) {
        return 1.0f;  // 1.0 in .rdata at 0x1407ffaf8
    }
    const RatioGlobal* global = *engine::modes::Manager_Field<RatioGlobal*,0x38>();
    const std::int32_t base = (global != nullptr) ? global->Value10 : 0;
    const float numerator = static_cast<float>(base - range->Cur24);
    const float denominator = static_cast<float>(range->Max28 - range->Cur24);
    const float ratio = numerator / denominator;
    const float floored = (0.0f > ratio) ? 0.0f : ratio;  // maxss(0, ratio)
    return (1.0f < floored) ? 1.0f : floored;             // minss(1, floored)
}

// Original name unknown. For an index from 1 to 76 (unsigned index - 1 at most
// 0x4b), returns the table value at that index divided by the int32 global at
// 0x140b0a340. Returns 0.0 for other indices, a null owner or a null table.
float Table_Value_Over_Scale(void* self, std::int32_t index) {
    if (static_cast<std::uint32_t>(index) - 1u > 0x4b) {
        return 0.0f;
    }
    const TableLink* link = static_cast<const TableLink*>(self);
    const TableHolder* holder = link->Owner28;
    if (holder == nullptr) {
        return 0.0f;
    }
    const Table* table = holder->Table1e8;
    if (table == nullptr) {
        return 0.0f;
    }
    const float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return static_cast<float>(table->Value08[index]) / scale;
}

// Original name unknown. True when the index is in the range 1 to 76 (as for
// Table_Value_Over_Scale), the table flag at Flag270[index] is set and the
// table value at Value08[index] is above zero. False otherwise.
bool Table_Flag_And_Value_Positive(void* self, std::int32_t index) {
    if (static_cast<std::uint32_t>(index) - 1u > 0x4b) {
        return false;
    }
    const TableLink* link = static_cast<const TableLink*>(self);
    const TableHolder* holder = link->Owner28;
    if (holder == nullptr) {
        return false;
    }
    const Table* table = holder->Table1e8;
    if (table == nullptr) {
        return false;
    }
    if (table->Flag270[index] == 0) {
        return false;
    }
    return table->Value08[index] > 0;
}

}  // namespace
}  // namespace leaf_en

REIMPL_REPLACE(0x14042e210, leaf_en::Clamped_Ratio_From_Source);
REIMPL_REPLACE(0x14042f710, leaf_en::Table_Value_Over_Scale);
REIMPL_REPLACE(0x14042f7e0, leaf_en::Table_Flag_And_Value_Positive);
