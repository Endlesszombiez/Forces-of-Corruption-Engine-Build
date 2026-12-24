#include "game/application/space_restore_trace.hpp"
#include "game/video/playback.hpp"
// Leaf group gk: small routines on object tables, hash maps and global lists.
// Original names are unknown for all of them; the names describe what each
// routine does.

#include "core/hook.hpp"
#include "game/foundation/hash_map_layout.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

// Bucket index shared by the hash-map lookup below. The low 32 bits of the key
// are xored with 0xdeadbeef and masked to 31 bits, then reduced through
// 0x1f31d: index = 0x41a7 * remainder - 0xb14 * quotient (32-bit wrap). A
// negative index gets 0x7fffffff added.
std::int32_t Hash_Bucket_Index(std::uint32_t key) {
    const std::uint32_t folded = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = folded / 0x1f31du;
    const std::uint32_t remainder = folded % 0x1f31du;
    auto index = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (index < 0) {
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 0x7fffffffu);
    }
    return index;
}

// Two iterators per bucket: First is the stop marker, Start is where the
// search begins.
template <class Node>
struct Hash_Bucket {
    Node* First_0;
    Node* Start_8;
};
static_assert(sizeof(Hash_Bucket<foundation::HashMapNode<std::int32_t, std::uint8_t>>) == 0x10);

// ---- 0x14041c0d0 -----------------------------------------------------------
// Original name unknown. Looks up the int32 id stored at +0x50 of the object
// passed as the second argument in the hash map at +0x180 of the owner. When
// the id is found, the byte stored in the node's value (+0x14) is written to
// the third argument and the result is true. A null object returns false
// without writing.
struct Flag_Map_Owner {
    std::uint8_t Pad_0[0x180];
    foundation::HashMapLayout<std::int32_t, std::uint8_t> Map_180;
};
static_assert(offsetof(Flag_Map_Owner, Map_180) == 0x180);

struct Flag_Key_Object {
    std::uint8_t Pad_0[0x50];
    std::int32_t Id_50;
};
static_assert(offsetof(Flag_Key_Object, Id_50) == 0x50);

bool Lookup_Flag_By_Object_Id(void* self, void* object, std::uint8_t* out) {
    if (object == nullptr) {
        return false;
    }
    using Map = foundation::HashMapLayout<std::int32_t, std::uint8_t>;
    using Node = Map::Node;
    auto& map = static_cast<Flag_Map_Owner*>(self)->Map_180;
    const std::int32_t key = static_cast<Flag_Key_Object*>(object)->Id_50;
    auto* buckets = reinterpret_cast<Hash_Bucket<Node>*>(map.BucketsBegin);
    const std::uint64_t index = static_cast<std::uint64_t>(Hash_Bucket_Index(static_cast<std::uint32_t>(key)));
    Hash_Bucket<Node>& bucket = buckets[index & map.Mask];
    Node* node = bucket.Start_8;
    if (node == map.Head) {
        return false;
    }
    if (key < node->Key) {
        do {
            if (node == bucket.First_0) {
                return false;
            }
            node = node->Prev;
        } while (key < node->Key);
    }
    if (node->Key < key) {
        return false;
    }
    if (node == nullptr) {
        node = map.Head;
    }
    if (node == map.Head) {
        return false;
    }
    *out = node->Value;
    return true;
}

// ---- 0x140420930 -----------------------------------------------------------
// Original name unknown. Walks the table of 0x68-byte records at +0xf8 (begin)
// and +0x100 (end) and, in every record whose int32 type at +0x24 is 3 and
// whose qword key at +0x28 equals the key argument, stores the pointer argument
// at +0x30. The record count is taken once, from the byte size divided by
// 0x68, before the walk.
struct Entry_Record {
    std::uint8_t Pad_0[0x24];
    std::int32_t Type_24;
    std::uint64_t Key_28;
    void* Pointer_30;
    std::uint8_t Pad_38[0x30];
};
static_assert(sizeof(Entry_Record) == 0x68);
static_assert(offsetof(Entry_Record, Pointer_30) == 0x30);

struct Entry_Table_Owner {
    std::uint8_t Pad_0[0xf8];
    Entry_Record* Begin_f8;
    Entry_Record* End_100;
};
static_assert(offsetof(Entry_Table_Owner, End_100) == 0x100);

void Set_Entry_Pointer_By_Key(void* self, std::uint64_t key, void* value) {
    auto* owner = static_cast<Entry_Table_Owner*>(self);
    const std::int64_t bytes = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(owner->End_100)) -
                               static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(owner->Begin_f8));
    const std::int64_t count = bytes / 0x68;
    for (std::int64_t i = 0; i < count; ++i) {
        Entry_Record* record = &owner->Begin_f8[i];
        if (record->Type_24 == 3 && record->Key_28 == key) {
            record->Pointer_30 = value;
            if(engine::application::space_trace::hardpoints)
                engine::application::space_trace::Observe_Formation(self,"assign",static_cast<int>(i));
        }
    }
}

// ---- 0x14044d780 -----------------------------------------------------------
// Original name unknown. Takes no arguments. Two global intrusive lists are
// walked (heads in the globals at 0x140b306f8 and 0x140b30708). For every node
// the object at +0x10 is asked for a float through its vtable slot 0x78 (slot
// 15). The running maximum starts at the .rdata constant at 0x140819834, which
// is -FLT_MAX (0xff7fffff). An object's value is taken only when it is greater
// than the running maximum (ordered compare, so NaN is skipped), and in that
// case the slot is called a second time and that second result is stored.
// Returns true when the final maximum is not greater than zero.
struct Value_List_Node {
    Value_List_Node* Next_0;
    Value_List_Node* Prev_8;
    void* Object_10;
};
static_assert(offsetof(Value_List_Node, Object_10) == 0x10);

using Object_Value_Fn = float (*)(void*);

// Calls the object's vtable slot 0x78 (float result, no arguments besides this).
float Call_Object_Value_Slot_78(void* object) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<Object_Value_Fn>(vtable[15])(object);
}

void Scan_Value_List(std::uintptr_t head_global, float& best) {
    Value_List_Node* head = *static_cast<Value_List_Node**>(engine::video::Storage_At(head_global));
    Value_List_Node* node = head->Next_0;
    if (node == head) {
        return;
    }
    do {
        void* object = node->Object_10;
        if (Call_Object_Value_Slot_78(object) > best) {
            best = Call_Object_Value_Slot_78(object);
        }
        node = node->Next_0;
    } while (node != *static_cast<Value_List_Node**>(engine::video::Storage_At(head_global)));
}

bool Max_Item_Value_Not_Positive() {
    // -FLT_MAX, the float at .rdata 0x140819834.
    float best = -3.40282346638528859812e+38f;
    Scan_Value_List(0x140b306f8, best);
    Scan_Value_List(0x140b30708, best);
    return !(best > 0.0f);
}

}  // namespace
}  // namespace leaf

REIMPL_REPLACE(0x14041c0d0, leaf::Lookup_Flag_By_Object_Id);
REIMPL_REPLACE(0x140420930, leaf::Set_Entry_Pointer_By_Key);
REIMPL_REPLACE(0x14044d780, leaf::Max_Item_Value_Not_Positive);
