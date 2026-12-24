#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "core/hook.hpp"
namespace leaf_d { namespace {
// Owner of a list-like node pointer and count.
struct NodeListOwner {
    std::uint8_t Unknown00[0x10];
    void** Head;           // +0x10 node pointer; node[0] is its first link
    std::int32_t Count;    // +0x18
};
static_assert(offsetof(NodeListOwner, Head) == 0x10);
static_assert(offsetof(NodeListOwner, Count) == 0x18);


}
void* Get_First_Node_Link_Impl(NodeListOwner* owner) {
    if (owner->Count != 0) return *owner->Head;
    return nullptr;
}
}
void* leaf::Get_First_Node_Link(void* owner) {
    return leaf_d::Get_First_Node_Link_Impl(static_cast<leaf_d::NodeListOwner*>(owner));
}
REIMPL_REPLACE(0x1404ec820, leaf::Get_First_Node_Link);
namespace leaf_f {
void* Get_Head_If_Count(HeadOwner* self) {
    if (self->Count_490 < 1) {
        return nullptr;
    }
    return self->Head_488;
}
REIMPL_REPLACE(0x1402ac5a0, Get_Head_If_Count);
}
namespace leaf { void* Get_Head_If_Count_Entry(void* self) { return leaf_f::Get_Head_If_Count(static_cast<leaf_f::HeadOwner*>(self)); } }  // 0x1402ac5a0
namespace {
struct ItemOwner470 {
    std::uint8_t Pad0[0x470];
    void* Item_470;         // +0x470
    std::int32_t Count_478; // +0x478
};
static_assert(offsetof(ItemOwner470, Item_470) == 0x470);
static_assert(offsetof(ItemOwner470, Count_478) == 0x478);


void* Get_Item_470_If_Count_Positive(void* self) {
    auto* owner = static_cast<ItemOwner470*>(self);
    if (owner->Count_478 < 1) {
        return nullptr;
    }
    return owner->Item_470;
}
REIMPL_REPLACE(0x1402ad0e0, Get_Item_470_If_Count_Positive);
}
namespace leaf { void* Get_Item_470_If_Count_Positive_Entry(void* self) { return Get_Item_470_If_Count_Positive(self); } }  // 0x1402ad0e0
