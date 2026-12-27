#include "game/story/queued_events.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/gameobject/type_dependencies.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group gp: small routines on object fields and tables. Original names
// are unknown for all of them; the names describe what each routine does.

#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"

namespace game {
std::uint32_t crc32_bytes(const void*, std::uint32_t, std::uint32_t) noexcept;  // 0x140215a30
}  // namespace game

namespace leaf {
namespace {

// ---- 0x140370230 -----------------------------------------------------------
// Original name unknown. Adds a pointer to one of six pointer sets (kind 0-5)
// or to the catch-all set (kind 6 and above) unless it is already there.
// Sets are DynamicVectorClass<void*> objects; the catch-all set sits at +0x1c88
// and the six kind sets at +0x1ca0 with stride 0x18.
struct Pointer_Set_Owner {
    std::uint8_t Pad_0[0x1c88];
    DynamicVectorClass<void*> Catch_All_1c88;
    DynamicVectorClass<void*> Kind_Sets_1ca0[6];
};
static_assert(offsetof(Pointer_Set_Owner, Catch_All_1c88) == 0x1c88);
static_assert(offsetof(Pointer_Set_Owner, Kind_Sets_1ca0) == 0x1ca0);
static_assert(sizeof(Pointer_Set_Owner) == 0x1d30);

void Add_Unique_Pointer(void* self_v, void* item, std::uint32_t kind) {
    auto* self = static_cast<Pointer_Set_Owner*>(self_v);
    DynamicVectorClass<void*>* set = &self->Catch_All_1c88;
    if (kind < 6) {
        set = &self->Kind_Sets_1ca0[kind];
    }

    void** data = set->Vector;
    for (int i = 0; i < set->ActiveCount; ++i) {
        if (data[i] == item) {
            return;
        }
    }

    // Grow when the count reaches the capacity: new capacity is the old one
    // plus max(capacity / 10, 10), through the game's vector grow routine
    // (recovered as leaf::Resize_Pointer_Vector_BV, activate 0, preserve 1).
    const std::int32_t capacity = set->VectorMax;
    if (capacity <= set->ActiveCount) {
        std::int32_t step = capacity / 10;
        if (step < 10) {
            step = 10;
        }
        leaf::Resize_Pointer_Vector_BV(set, static_cast<std::uint32_t>(step + capacity), 0, 1);
    }

    set->Vector[set->ActiveCount] = item;
    set->ActiveCount = set->ActiveCount + 1;
}

// ---- 0x14032aa70 -----------------------------------------------------------
// Original name unknown. Removes the first record whose name equals the given
// game string from the record vector at +0xb8, returning its index or -1.
// When the flag byte is nonzero it also calls the global lock routine
// 0x1402fdef0 (with 0) after the removal.
struct Keyed_Record {
    statics::GameString Name_0;
    std::uint8_t Pad_20[0x30];
};
static_assert(sizeof(Keyed_Record) == 0x50);

struct Keyed_Record_Owner {
    std::uint8_t Pad_0[0xb8];
    DynamicVectorClass<Keyed_Record> Records_b8;
};
static_assert(offsetof(Keyed_Record_Owner, Records_b8) == 0xb8);

std::int32_t Erase_Keyed_Record(void* self_v, const statics::GameString* name,
                                std::uint8_t lock_flag) {
    auto* self = static_cast<Keyed_Record_Owner*>(self_v);
    const std::int32_t count = self->Records_b8.ActiveCount;
    Keyed_Record* records = self->Records_b8.Vector;

    std::int32_t index = 0;
    for (; index < count; ++index) {
        Keyed_Record* record = &records[index];
        if (record->Name_0.Size == name->Size &&
            foundation::Compare_Byte_Spans( record->Name_0.c_str(), name->c_str(),
                                       static_cast<std::uint64_t>(name->Size)) == 0) {
            if (index >= 0 && index < self->Records_b8.ActiveCount) {
                leaf::Move_Element_Range_JZ(&self->Records_b8, index, index + 1,
                                   static_cast<std::uint32_t>(self->Records_b8.ActiveCount -
                                                              index - 1));
                self->Records_b8.ActiveCount = self->Records_b8.ActiveCount - 1;
            }
            if (lock_flag != 0) {
                leaf::Rebuild_Objective_Panel_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>(), std::uint8_t{0});
            }
            return index;
        }
    }
    return -1;
}

// ---- 0x140327d00 -----------------------------------------------------------
// Original name unknown. Upper-cases a name, hashes it (0x140215a30 with seed
// 0), and looks the hash up in a global bucket table. Each bucket holds a
// sorted node list; the value is at +0x34 of the matching node. Returns the
// value, or 0xfa0a1f01 when the name is not found.
struct Symbol_Node {
    Symbol_Node* Prev_0;
    Symbol_Node* Next_8;
    std::uint32_t Key_10;
    std::uint8_t Pad_14[0x20];
    std::uint32_t Value_34;
};
static_assert(offsetof(Symbol_Node, Next_8) == 0x8);
static_assert(offsetof(Symbol_Node, Key_10) == 0x10);
static_assert(offsetof(Symbol_Node, Value_34) == 0x34);

struct Symbol_Bucket {
    Symbol_Node* First_0;
    Symbol_Node* Start_8;
};
static_assert(sizeof(Symbol_Bucket) == 0x10);

// Bucket index for a 32-bit hash: the key is xored with 0xdeadbeef and masked
// to 31 bits, reduced through 0x1f31d; a negative result gets 0x7fffffff added.
std::int32_t Symbol_Bucket_Index(std::uint32_t key) {
    const std::uint32_t folded = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = folded / 0x1f31du;
    const std::uint32_t remainder = folded % 0x1f31du;
    auto index = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (index < 0) {
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 0x7fffffffu);
    }
    return index;
}

}  // namespace

std::uint32_t Lookup_Upper_Name_Value(const char* name) {
    // The original copies the name through its terminator into a 264-byte
    // stack buffer and upper-cases it in place with the CRT _strupr.
    char buffer[264];
    const std::size_t length = std::strlen(name);
    std::memcpy(buffer, name, length + 1);
    foundation::Uppercase(buffer);

    const std::uint32_t hash = game::crc32_bytes(
        buffer, static_cast<std::uint32_t>(std::strlen(buffer)), std::uint32_t{0});

    const std::int32_t index = Symbol_Bucket_Index(hash);
    const auto slot = static_cast<std::int64_t>(index) &
                      *story::Field<std::int64_t,0x30>();
    const auto* buckets = *story::Field<Symbol_Bucket*,0x18>();
    const Symbol_Bucket* bucket = &buckets[slot];
    Symbol_Node* const end = *story::Field<Symbol_Node*,8>();

    Symbol_Node* node = bucket->Start_8;
    if (node != end) {
        std::uint32_t node_key = node->Key_10;
        if (hash < node_key) {
            do {
                if (node == bucket->First_0) {
                    return 0xfa0a1f01u;
                }
                node = node->Next_8;
            } while (hash < node->Key_10);
            node_key = node->Key_10;
        }
        if (hash <= node_key && node != end) {
            return node->Value_34;
        }
    }
    return 0xfa0a1f01u;
}

namespace {
// ---- 0x14032e7d0 -----------------------------------------------------------
// Original name unknown. Appends the flagged entries of an owner and of the
// owners in its list to a collector (0x14032e5f0 with size 8). Entries are the
// object pointers at +0x298; an entry counts when its byte at +0x13 is set and
// it differs from the owner's own entry.
struct Entry_Ref {
    std::uint8_t Pad_0[0x13];
    std::uint8_t Enabled_13;
};
static_assert(offsetof(Entry_Ref, Enabled_13) == 0x13);

struct Entry_Owner {
    std::uint8_t Pad_0[0x298];
    Entry_Ref* Entry_298;
    std::uint8_t Pad_2a0[0x337 - 0x2a0];
    std::int8_t Flag_337;
};
static_assert(offsetof(Entry_Owner, Entry_298) == 0x298);
static_assert(offsetof(Entry_Owner, Flag_337) == 0x337);

void Append_Owner_Entries(void* collector, void* owner_v) {
    auto* owner = static_cast<Entry_Owner*>(owner_v);
    Entry_Ref* own = owner->Entry_298;
    leaf::Dispatch_Or_Queue_Story_Event_TY(collector, std::uint32_t{8}, nullptr, own,
                       nullptr);

    Entry_Ref* other = static_cast<Entry_Ref*>(leaf::GameObject_Get_Effective_Type_OV(owner));
    if (other != own) {
        leaf::Dispatch_Or_Queue_Story_Event_TY(collector, std::uint32_t{8}, nullptr, other,
                           nullptr);
    }

    if (owner->Flag_337 == -1) {
        return;
    }
    auto* list = static_cast<DynamicVectorClass<Entry_Owner*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>( owner))));
    for (int i = 0; i < list->ActiveCount; ++i) {
        Entry_Ref* entry = list->Vector[i]->Entry_298;
        if (entry->Enabled_13 != 0 && entry != other) {
            leaf::Dispatch_Or_Queue_Story_Event_TY(collector, std::uint32_t{8}, nullptr, entry,
                               nullptr);
        }
    }
}

}  // namespace
void Add_Type_Dependency(void* self,void* item,std::uint32_t kind){Add_Unique_Pointer(self,item,kind);}
std::int32_t Remove_Objective_GP(void* story,const void* key,std::uint8_t rebuild) {
    return Erase_Keyed_Record(story,static_cast<const statics::GameString*>(key),rebuild);
}
}  // namespace leaf

REIMPL_REPLACE(0x140370230, leaf::Add_Type_Dependency);
REIMPL_REPLACE(0x14032aa70, leaf::Erase_Keyed_Record);
REIMPL_REPLACE(0x140327d00, leaf::Lookup_Upper_Name_Value);
REIMPL_REPLACE(0x14032e7d0, leaf::Append_Owner_Entries);

void engine::story::Post_Removed_Object_Types(void* collector,void* object) {
 leaf::Append_Owner_Entries(collector,object);
}
