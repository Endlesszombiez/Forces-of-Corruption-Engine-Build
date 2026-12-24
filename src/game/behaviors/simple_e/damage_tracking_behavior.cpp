#include <cstddef>
#include "game/foundation/memory.hpp"

#include "game/behaviors/simple_e/damage_tracking_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"

DamageTrackingBehaviorClass::DamageTrackingBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

DamageTrackingBehaviorClass::~DamageTrackingBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14058b860, DamageTrackingBehaviorClass);

void* DamageTrackingBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14058bb80, DamageTrackingBehaviorClass, Get_Behavior_Interface);

// Forwards to 0x14058bd80 (leaf_ui), which passes the frame to BehaviorClass::Update; not registered.
std::uint32_t DamageTrackingBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Timed_Entries_UI(this, object, frame));
}

void DamageTrackingBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Damage_Tracking_Data(object);
}
REIMPL_METHOD(0x14058b8c0, DamageTrackingBehaviorClass, Initialize_Object);

const char* DamageTrackingBehaviorClass::Get_Name() {
    return "DamageTrackingBehaviorClass";
}
REIMPL_METHOD(0x14058ba30, DamageTrackingBehaviorClass, Get_Name);

namespace {
// Entries of the damage-tracking table (owner+0x1a0). Each is a 0x18-byte node:
// +0 next, +8 prev, +0x10 key (the sender's GameObjectClass::Unknown50). Bucket i
// is a {first, last} pair of a list sorted by ascending key; the sentinel node at
// table+0x18 terminates every list. The table layout beyond these fields is not
// recovered, so the fields are read through byte offsets.
struct DamageTrackingNode {
    DamageTrackingNode* next;
    DamageTrackingNode* prev;
    std::int32_t key;
};
static_assert(offsetof(DamageTrackingNode, key) == 0x10);

struct DamageTrackingBucket {
    DamageTrackingNode* first;
    DamageTrackingNode* last;
};
static_assert(sizeof(DamageTrackingBucket) == 0x10);
}  // namespace

// 0x14058b920: removes the entry for `sender` from owner's damage-tracking table.
// Table fields: +0x18 sentinel node, +0x20 entry count (decremented), +0x28 bucket
// array, +0x40 bucket mask (8 buckets). The bucket index is a Park-Miller step of
// (key ^ 0xdeadbeef) & 0x7fffffff (16807 * seed mod 2^31-1, via Schrage's method),
// masked. The search walks back from the bucket's last node while node.key > key;
// nothing changes when the key is absent. The unlinked node is freed with the
// sized delete (0x18). A null owner is dereferenced, as in the original.
void DamageTrackingBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    if (sender == nullptr) return;
    const std::int32_t key = static_cast<GameObjectClass*>(sender)->Unknown50;
    auto* table = reinterpret_cast<std::uint8_t*>(owner->DamageTrackingData);
    if (table == nullptr) return;

    auto* sentinel = *reinterpret_cast<DamageTrackingNode**>(table + 0x18);
    auto* count = reinterpret_cast<std::int64_t*>(table + 0x20);
    auto* buckets = *reinterpret_cast<DamageTrackingBucket**>(table + 0x28);
    const auto mask = *reinterpret_cast<std::int64_t*>(table + 0x40);

    const std::uint32_t seed = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t q = seed / 127773u;
    const std::uint32_t r = seed - q * 127773u;
    std::int32_t step = static_cast<std::int32_t>(16807u * r - 2836u * q);
    if (step < 0) step += 0x7fffffff;
    const std::int64_t index = static_cast<std::int64_t>(step) & mask;

    DamageTrackingBucket* bucket = &buckets[index];
    DamageTrackingNode* node = bucket->last;
    if (node == sentinel) return;
    while (node->key > key) {
        if (node == bucket->first) return;
        node = node->prev;
    }
    if (node->key != key) return;

    if (bucket->last == node) {
        if (bucket->first == node) {
            bucket->first = sentinel;
            bucket->last = sentinel;
        } else {
            bucket->last = node->prev;
        }
    } else if (bucket->first == node) {
        bucket->first = node->next;
    }
    DamageTrackingNode* following = node->next;
    *count -= 1;
    node->prev->next = following;
    following->prev = node->prev;
    foundation::Deallocate_Sized(node, std::uint64_t{0x18});
}
REIMPL_METHOD(0x14058b920, DamageTrackingBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_DamageTracking_Behavior() {
    return new DamageTrackingBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14058b8d0, behaviors::Create_DamageTracking_Behavior);
