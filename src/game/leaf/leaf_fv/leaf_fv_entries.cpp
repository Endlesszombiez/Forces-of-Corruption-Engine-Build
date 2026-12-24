// Leaf group fv: small table and global lookups. Original names are unknown for
// both routines; the names describe what each one does.

#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"

namespace leaf {
namespace {

// ---- 0x140208380 -----------------------------------------------------------
// Original name unknown. The owner holds a pointer array at +8 and a count at
// +0x10. For each item in order it tests the sub-object at item+0x40 with
// 0x140202490(sub, key). The first item that passes decides the result: when
// that item's dword at +0 is 4 the routine returns true, otherwise false. The
// loop stops at the first passing item in both cases. A null key returns false.
struct Entry_Item_Kind {
    std::int32_t Kind_0;
    std::uint8_t Pad_4[0x3c];
};
static_assert(sizeof(Entry_Item_Kind) == 0x40);

struct Entry_Item_List {
    std::uint8_t Pad_0[8];
    Entry_Item_Kind** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(Entry_Item_List, Items_8) == 0x8);
static_assert(offsetof(Entry_Item_List, Count_10) == 0x10);

// ---- 0x140208b10 -----------------------------------------------------------
// Original name unknown. Works on the global address table at 0x140a14b70 with
// its count at 0x140a14b78 (filled by 0x140208bd0 when empty). Returns the dword
// at the first address that is in a private IPv4 range: a value whose top byte
// is 0x0a, or whose top byte is 0xac with the second byte in 16..31, or whose
// top two bytes are 0xc0a8. Returns 0 when none matches. The count is read
// once after the optional initialisation, as the original does.

}  // namespace

// 0x140208380: see the comment on Entry_Item_List above.
// Entry implemented by game/net/connection_manager.cpp.


// 0x140208b10: see the comment above.


}  // namespace leaf
