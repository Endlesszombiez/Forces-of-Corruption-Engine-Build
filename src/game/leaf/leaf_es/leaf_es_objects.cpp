#include "game/behaviors/planetary_update.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/leaf/leaf_es/leaf_api_es.hpp"
#include "game/events/queue.hpp"
// Leaf group es: small object routines (maps, flags, object pairs, records).
// Original names are unknown for all of them; the names describe what each
// routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"

#include <cstddef>
#include <cstdint>

#include "game/core/debug.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"

namespace leaf_es {
namespace {

// ---- 0x1403d2720 -----------------------------------------------------------
// Original name unknown. The object keeps a std::map<std::uint64_t, Target*>
// header node at +0x660. Finds the lower bound of key (the first node whose
// key is not below it); when that node has exactly this key, stores the byte
// argument at +0x179 of its mapped Target. Nothing happens otherwise.
// Node layout is the MSVC tree node: links at +0/+8/+0x10, color +0x18, isnil
// +0x19, pair (key, mapped) at +0x20/+0x28.
struct MapTarget {
    std::uint8_t Pad0[0x179];
    std::uint8_t Flag_179;
};
static_assert(offsetof(MapTarget, Flag_179) == 0x179);

struct MapNode {
    MapNode* Left;          // +0x00
    MapNode* Parent;        // +0x08
    MapNode* Right;         // +0x10
    std::uint8_t Color;     // +0x18
    std::uint8_t IsNil;     // +0x19
    std::uint8_t Pad1a[6];
    std::uint64_t Key;      // +0x20
    MapTarget* Value;       // +0x28
};
static_assert(offsetof(MapNode, Left) == 0x00);
static_assert(offsetof(MapNode, Parent) == 0x08);
static_assert(offsetof(MapNode, Right) == 0x10);
static_assert(offsetof(MapNode, IsNil) == 0x19);
static_assert(offsetof(MapNode, Key) == 0x20);
static_assert(offsetof(MapNode, Value) == 0x28);
static_assert(sizeof(MapNode) == 0x30);

struct MapOwner {
    std::uint8_t Pad0[0x660];
    MapNode* Header;
};
static_assert(offsetof(MapOwner, Header) == 0x660);

void Set_Target_Flag_By_Key(void* self, std::uint64_t key, std::uint8_t flag) {
    auto* owner = static_cast<MapOwner*>(self);
    MapNode* header = owner->Header;
    // Lower-bound walk from the root. A node with a smaller key only moves the
    // walk right; any other node becomes the candidate and the walk goes left.
    MapNode* candidate = header;
    MapNode* node = header->Parent;
    while (node->IsNil == 0) {
        if (node->Key < key) {
            node = node->Right;
        } else {
            candidate = node;
            node = node->Left;
        }
    }
    if (candidate->IsNil == 0 && candidate->Key <= key && candidate != header) {
        candidate->Value->Flag_179 = flag;
    }
}

// ---- 0x1403d7390 -----------------------------------------------------------
// Original name unknown. The first parameter is unused. False when either
// object is null. True when 0x14039a230(a, current id, 0) is nonzero (the
// current id is the list at 0x140a16fd0 read by 0x140294a70). Otherwise true
// only when 0x14050b5a0(b, -1) returns exactly 1 and 0x1403a9760(a) returns a
// zero low byte.
bool Check_Object_Pair(void*, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    const std::int32_t id = leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if (static_cast<char>(leaf::Relate_Flag_Owner_Pair_Entry(a, id, std::int32_t{0})) != 0) {
        return true;
    }
    const std::uint8_t b_result = static_cast<std::uint8_t>(leaf::Object_Is_Visible_Or_Special_OR(b, std::int32_t{-1}));
    return b_result == 1 && (leaf::Get_Object_Gate(a) & 0xffu) == 0;
}

// ---- 0x1403dd740 -----------------------------------------------------------
// Original name unknown. When the pointer at +0xfa8 is set and the byte at
// +0xfa0 is nonzero: calls virtual slot 6 of the object at +0xfc8 (its only
// argument is that object), calls 0x140264c80 (+0xfa8, 1) and clears the byte.
struct ResetObject {
    std::uint8_t Pad0[0xfa0];
    std::uint8_t Flag_fa0;
    std::uint8_t Pad_fa1[7];
    void* Ptr_fa8;
    std::uint8_t Pad_fb0[0xfc8 - 0xfb0];
    void* Ptr_fc8;
};
static_assert(offsetof(ResetObject, Flag_fa0) == 0xfa0);
static_assert(offsetof(ResetObject, Ptr_fa8) == 0xfa8);
static_assert(offsetof(ResetObject, Ptr_fc8) == 0xfc8);

void Reset_Flag_And_Notify(void* self) {
    auto* owner = static_cast<ResetObject*>(self);
    if (owner->Ptr_fa8 != nullptr && owner->Flag_fa0 != 0) {
        // The object's class is not recovered; slot 6 is read from its vtable.
        void* object = owner->Ptr_fc8;
        void** vtable = *static_cast<void***>(object);
        reinterpret_cast<void (*)(void*)>(vtable[6])(object);
        leaf::Set_Flag_Pair(owner->Ptr_fa8, 1);
        owner->Flag_fa0 = 0;
    }
}

// ---- 0x1403dd840 and 0x1403de0a0 -------------------------------------------
// Original names unknown. Each walks one pointer list of the object (data
// pointer and int32 count) and calls virtual slot 13 (+0x68) of every element,
// with the element as its only argument. The two copies differ only in the
// list they use (+0x2940/+0x2948 and +0x2958/+0x2960).
struct ItemListHost {
    std::uint8_t Pad0[0x2940];
    void** Items_2940;
    std::int32_t Count_2948;
    std::uint8_t Pad_294c[0x2958 - 0x294c];
    void** Items_2958;
    std::int32_t Count_2960;
};
static_assert(offsetof(ItemListHost, Items_2940) == 0x2940);
static_assert(offsetof(ItemListHost, Count_2948) == 0x2948);
static_assert(offsetof(ItemListHost, Items_2958) == 0x2958);
static_assert(offsetof(ItemListHost, Count_2960) == 0x2960);

void Call_Slot13_For_Each_Item_2958(void* self) {
    auto* host = static_cast<ItemListHost*>(self);
    for (std::int32_t i = 0; i < host->Count_2960; ++i) {
        void* item = host->Items_2958[i];
        void** vtable = *static_cast<void***>(item);
        reinterpret_cast<void (*)(void*)>(vtable[13])(item);
    }
}

void Call_Slot13_For_Each_Item_2940(void* self) {
    auto* host = static_cast<ItemListHost*>(self);
    for (std::int32_t i = 0; i < host->Count_2948; ++i) {
        void* item = host->Items_2940[i];
        void** vtable = *static_cast<void***>(item);
        reinterpret_cast<void (*)(void*)>(vtable[13])(item);
    }
}

// ---- 0x1403df840 -----------------------------------------------------------
// Original name unknown. The first parameter is unused. Does nothing when the
// source is null. Otherwise allocates a 0x50-byte object (0x140769c58), runs
// 0x1405b05a0 on it (null when the allocation failed), initializes it with
// 0x1405b06b0(object, source->+0x50, value) and registers it with
// 0x1403b01f0(&0x140b2ed18, object).
struct SourceRecord {
    std::uint8_t Pad0[0x50];
    std::int32_t Int_50;
};
static_assert(offsetof(SourceRecord, Int_50) == 0x50);

void Create_Source_Record(void*, const void* source, std::int32_t value) {
    if (source == nullptr) {
        return;
    }
    const auto* record = static_cast<const SourceRecord*>(source);
    void* memory = reimpl::call<void*>(0x140769c58, std::size_t{0x50});
    void* object = nullptr;
    if (memory != nullptr) {
        object = leaf::Construct_SetMarkerID_Event(memory);
    }
    leaf::Set_Dword_Pair_RV(object, record->Int_50, value);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), object);
}

// ---- 0x1403f23a0 -----------------------------------------------------------
// Original name unknown. The second parameter points at an object pointer.
// Calls virtual slot 2 of the object with argument 3 to get a container, then
// reads the dwords 0x148 and 0x130 through the object's +0xb8 pointer (the
// first nonzero one decides). A nonzero dword gives (dword & ~0xff) | 1: the
// original sets only AL, so the upper bits of EAX stay. Returns 0 when both
// dwords are zero.
std::int32_t Dword_148_Or_130_As_Flag(void*, void** holder) {
    void* object = *holder;
    void** vtable = *static_cast<void***>(object);
    auto get_container = reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2]);
    void* container = get_container(object, 3);
    const std::uint32_t first = tiny::Get_Dword_Through_Second<0xb8, 0x148>(container, object);
    if (first != 0) {
        return static_cast<std::int32_t>((first & 0xffffff00u) | 1u);
    }
    const std::uint32_t second = tiny::Get_Dword_Through_Second<0xb8, 0x130>(container, object);
    if (second != 0) {
        return static_cast<std::int32_t>((second & 0xffffff00u) | 1u);
    }
    return 0;
}

// ---- 0x1403f2860 -----------------------------------------------------------
// Original name unknown. Clears the identity map at the start of the object
// (0x1400db9f0), calls 0x1403ef3f0 on the table at +0x40 and clears the byte
// at +0x12c.
struct ObjectWithTable {
    std::uint8_t Pad0[0x40];
    std::uint8_t Table_40[0x12c - 0x40];
    std::uint8_t Flag_12c;
};
static_assert(offsetof(ObjectWithTable, Table_40) == 0x40);
static_assert(offsetof(ObjectWithTable, Flag_12c) == 0x12c);

void Clear_Identity_Map_And_Table_40(void* self) {
    foundation::clear_identity_map(static_cast<foundation::IdentityMap*>(self));
    auto* object = static_cast<ObjectWithTable*>(self);
    leaf::Clear_Holder_Pointer_Vector(static_cast<void*>(object->Table_40));
    object->Flag_12c = 0;
}

}  // namespace

}  // namespace leaf_es

REIMPL_REPLACE(0x1403d2720, leaf_es::Set_Target_Flag_By_Key);
REIMPL_REPLACE(0x1403d7390, leaf_es::Check_Object_Pair);
REIMPL_REPLACE(0x1403dd740, leaf_es::Reset_Flag_And_Notify);
REIMPL_REPLACE(0x1403dd840, leaf_es::Call_Slot13_For_Each_Item_2958);
REIMPL_REPLACE(0x1403de0a0, leaf_es::Call_Slot13_For_Each_Item_2940);
REIMPL_REPLACE(0x1403df840, leaf_es::Create_Source_Record);
REIMPL_REPLACE(0x1403f23a0, leaf_es::Dword_148_Or_130_As_Flag);
REIMPL_REPLACE(0x1403f2860, leaf_es::Clear_Identity_Map_And_Table_40);
namespace leaf { void Reset_Flag_And_Notify_Entry(void* self) { leaf_es::Reset_Flag_And_Notify(self); } } // 0x1403dd740

namespace leaf {
void Render_Component_List_2940_ES(void* self) { leaf_es::Call_Slot13_For_Each_Item_2940(self); }
void Render_Component_List_2958_ES(void* self) { leaf_es::Call_Slot13_For_Each_Item_2958(self); }
}
namespace engine::modes {
void Clear_Galactic_Pathfinder(void* owner){leaf_es::Clear_Identity_Map_And_Table_40(owner);}
}

namespace engine::ui {void Set_Planet_Target_Flag(void* command_bar,std::uint64_t key,std::uint8_t flag){leaf_es::Set_Target_Flag_By_Key(command_bar,key,flag);}}
