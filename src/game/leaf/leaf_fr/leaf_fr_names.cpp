#include "game/render/terrain_geometry_api.hpp"
// Leaf group fr: name comparison, name-table lookups, pair-table lookup, grid
// cell read and an FNV-1a hash. Original names are unknown for all of them; the
// names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf_fr {
namespace {

// Wide string member in the MSVC std::wstring layout: 8 char16 inline while
// Capacity <= 7, otherwise the pointer is stored in the first qword.
struct Wide_String {
    union {
        std::uint16_t Inline[8];
        std::uint16_t* Heap;
    } Buffer;
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(Wide_String) == 0x20);

const std::uint16_t* Wide_Data(const Wide_String& text) {
    return text.Capacity > 7 ? text.Buffer.Heap : text.Buffer.Inline;
}

// Narrow string member in the MSVC std::string layout (0x20 bytes).
struct Narrow_String {
    union {
        char Buffer[16];
        char* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;

    const char* c_str() const { return Capacity > 15 ? Pointer : Buffer; }
};
static_assert(sizeof(Narrow_String) == 0x20);

// ---- 0x1400db5c0 -----------------------------------------------------------
// Original name unknown. Holder for the wide name at +0x140 (reached through
// the pointer at +0x298 of the owner).
struct Name_Holder {
    std::uint8_t Unknown00[0x140];
    Wide_String Name_140;
};
static_assert(offsetof(Name_Holder, Name_140) == 0x140);

struct Name_Owner {
    std::uint8_t Unknown00[0x298];
    Name_Holder* Holder_298;
};
static_assert(offsetof(Name_Owner, Holder_298) == 0x298);

// Original name unknown. Returns 1 when the name of `first` (rdx) sorts before
// the name of `second` (r8), else 0. Characters are compared as unsigned 16-bit
// values up to the shorter length; when one name is a prefix of the other, the
// shorter one is less. rcx is not read.
std::uint32_t Name_298_Less(void*, const Name_Owner* first, const Name_Owner* second) {
    const Wide_String& a = second->Holder_298->Name_140;
    const Wide_String& b = first->Holder_298->Name_140;
    const std::uint16_t* a_data = Wide_Data(a);
    const std::uint16_t* b_data = Wide_Data(b);
    const std::uint64_t common = b.Size < a.Size ? b.Size : a.Size;
    for (std::uint64_t i = 0; i < common; ++i) {
        if (b_data[i] != a_data[i]) {
            return b_data[i] < a_data[i] ? 1u : 0u;
        }
    }
    return b.Size < a.Size ? 1u : 0u;
}

// ---- name table at owner +0xe8 (used by 0x14012d3b0 and 0x14012db30) ------
// Name table object referenced from the owner at +0xe8. Count is read through
// the game's 0x140145fa0 getter (a dword at +8), entries are 0x20-byte strings
// at +0x18, and the 16-bit ids are at +0x30.
// The table object at owner+0xe8: its first qword points to the record arrays
// (fixed in review: the original dereferences it before reading +0x18/+0x30);
// the count at +8 is what 0x140145fa0 returns.
struct Name_Table_Arrays {
    std::uint8_t Unknown00[0x18];
    Narrow_String* Entries_18;
    std::uint8_t Unknown20[0x10];
    std::int16_t* Ids_30;
};
struct Name_Table {
    Name_Table_Arrays* Arrays_00;
    std::int32_t Count_08;
};
static_assert(offsetof(Name_Table, Count_08) == 0x08);
static_assert(offsetof(Name_Table_Arrays, Entries_18) == 0x18);
static_assert(offsetof(Name_Table_Arrays, Ids_30) == 0x30);

// 16-byte pair record: int32 key at +0, value at +8.
struct Pair_Entry {
    std::int32_t Key;
    std::uint8_t Unknown04[4];
    std::uint64_t Value;
};
static_assert(sizeof(Pair_Entry) == 0x10);
static_assert(offsetof(Pair_Entry, Value) == 0x08);

struct Name_Table_Owner {
    std::uint8_t Unknown00[0xe8];
    Name_Table* Table_e8;
    Pair_Entry* Pairs_begin_f0;
    Pair_Entry* Pairs_end_f8;
};
static_assert(offsetof(Name_Table_Owner, Table_e8) == 0xe8);
static_assert(offsetof(Name_Table_Owner, Pairs_begin_f0) == 0xf0);
static_assert(offsetof(Name_Table_Owner, Pairs_end_f8) == 0xf8);

// ---- 0x14012d3b0 -----------------------------------------------------------
// Original name unknown. Returns the text of entry `index` of the name table at
// +0xe8, or null when the count is not above the index. A negative index is not
// rejected by the count test (the original compares signed ints), so it reads
// before the array, as the original does.
const char* Entry_Text_Or_Null(Name_Table_Owner* owner, std::int32_t index) {
    // 0x140145fa0 is the dword getter at +8 (registered as a field getter), so the
    // count is read directly.
    const std::int32_t count = owner->Table_e8->Count_08;
    if (count <= index) {
        return nullptr;
    }
    return owner->Table_e8->Arrays_00->Entries_18[index].c_str();
}

// ---- 0x14012db30 -----------------------------------------------------------
// Original name unknown. Returns the value of the first pair in the vector at
// +0xf0..+0xf8 whose key equals the 16-bit id Ids_30[index] of the name table,
// or 0 when index is 0 or no key matches. The table is read on every pass, as
// in the original loop.


// ---- 0x1401360f0 -----------------------------------------------------------
// Original name unknown. Grid of 32-bit cells: returns the cell at (x, y), or
// -1 when the grid has no cells. The index is computed in 32-bit arithmetic
// (y * width + x) and then sign-extended, as the original does.
struct Cell_Grid {
    std::uint8_t Unknown00[0x10];
    std::int32_t Width_10;
    std::uint8_t Unknown14[0x24];
    std::uint32_t* Cells_38;
    std::int32_t Has_Cells_40;
};
static_assert(offsetof(Cell_Grid, Width_10) == 0x10);
static_assert(offsetof(Cell_Grid, Cells_38) == 0x38);
static_assert(offsetof(Cell_Grid, Has_Cells_40) == 0x40);

std::uint32_t Cell_Value_Or_Minus_One(Cell_Grid* grid, std::int32_t x, std::int32_t y) {
    return engine::graphics::Terrain_Stored_Color(grid,x,y);
}

// ---- 0x14011f750 -----------------------------------------------------------
// Original name unknown. 64-bit FNV-1a hash of `size` bytes at `data`.
std::uint64_t Fnv1a_64_Hash(const std::uint8_t* data, std::uint64_t size) {
    std::uint64_t hash = 0xcbf29ce484222325ull;
    for (std::uint64_t i = 0; i < size; ++i) {
        hash = (hash ^ data[i]) * 0x100000001b3ull;
    }
    return hash;
}

}  // namespace
}  // namespace leaf_fr

REIMPL_REPLACE(0x1400db5c0, leaf_fr::Name_298_Less);
REIMPL_REPLACE(0x14012d3b0, leaf_fr::Entry_Text_Or_Null);
REIMPL_REPLACE(0x14011f750, leaf_fr::Fnv1a_64_Hash);
namespace leaf { std::uint32_t Name_298_Less_KI(void* context, const void* first, const void* second) { return leaf_fr::Name_298_Less(context, static_cast<const leaf_fr::Name_Owner*>(first), static_cast<const leaf_fr::Name_Owner*>(second)); } }  // 0x1400db5c0

namespace engine::graphics {
std::int32_t Hierarchy_Name_Count(void* hierarchy){return static_cast<leaf_fr::Name_Table_Owner*>(hierarchy)->Table_e8->Count_08;}
const char* Hierarchy_Name(void* hierarchy,std::int32_t index){return leaf_fr::Entry_Text_Or_Null(static_cast<leaf_fr::Name_Table_Owner*>(hierarchy),index);}
}
