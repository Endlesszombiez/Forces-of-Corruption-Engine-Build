#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "perception_access.hpp"
namespace engine::behaviors {
// Holder of the table pointer at +0x108, reached through the owner's +0x28.
struct TableHolder {
    std::uint8_t Pad0[0x108];
    void* Table_108;
};
static_assert(offsetof(TableHolder, Table_108) == 0x108);

struct TableOwner {
    std::uint8_t Pad0[0x28];
    TableHolder* Holder_28;
};
static_assert(offsetof(TableOwner, Holder_28) == 0x28);

// ---- 0x1404f57d0 ----------------------------------------------------------
// Original name unknown. False for a null object. Otherwise, with the table at
// holder+0x108: returns 1 when the object's int at +0x48 is at least the table's
// count at +0x60 (signed compare), else the byte at table+0x58 plus that index.
struct ByteTable {
    std::uint8_t Pad0[0x58];
    std::uint8_t* Bytes_58;
    std::int32_t Count_60;
};
static_assert(offsetof(ByteTable, Bytes_58) == 0x58);
static_assert(offsetof(ByteTable, Count_60) == 0x60);

struct IndexedRecord {
    std::uint8_t Pad0[0x48];
    std::int32_t Index_48;
};
static_assert(offsetof(IndexedRecord, Index_48) == 0x48);

std::uint32_t Byte_Table_Lookup_Or_One(void* self, void* object) {
    if (object == nullptr) {
        return 0;
    }
    auto* table = static_cast<ByteTable*>(static_cast<TableOwner*>(self)->Holder_28->Table_108);
    const std::int32_t index = static_cast<IndexedRecord*>(object)->Index_48;
    if (index >= table->Count_60) {
        return 1;
    }
    return table->Bytes_58[static_cast<std::int64_t>(index)];
}
REIMPL_REPLACE(0x1404f57d0, Byte_Table_Lookup_Or_One);

// ---- 0x1404f58e0 ----------------------------------------------------------
// Original name unknown. Entry `index` of the pointer array at table+0x10, where
// the table is holder+0x108; null when there is no table.
struct PointerTable {
    std::uint8_t Pad0[0x10];
    void** Items_10;
};
static_assert(offsetof(PointerTable, Items_10) == 0x10);

void* Pointer_Table_Entry_Or_Null(void* self, std::int32_t index) {
    auto* table = static_cast<PointerTable*>(static_cast<TableOwner*>(self)->Holder_28->Table_108);
    if (table == nullptr) {
        return nullptr;
    }
    return table->Items_10[static_cast<std::int64_t>(index)];
}
REIMPL_REPLACE(0x1404f58e0, Pointer_Table_Entry_Or_Null);

// ---- 0x1404f5900 ----------------------------------------------------------
// Original name unknown. The int at +0x18 of the table (holder+0x108), or 0
// when there is no table.
struct CountTable {
    std::uint8_t Pad0[0x18];
    std::int32_t Count_18;
};
static_assert(offsetof(CountTable, Count_18) == 0x18);

std::int32_t Table_Count_18_Or_Zero(void* self) {
    auto* table = static_cast<CountTable*>(static_cast<TableOwner*>(self)->Holder_28->Table_108);
    if (table == nullptr) {
        return 0;
    }
    return table->Count_18;
}
REIMPL_REPLACE(0x1404f5900, Table_Count_18_Or_Zero);

}
