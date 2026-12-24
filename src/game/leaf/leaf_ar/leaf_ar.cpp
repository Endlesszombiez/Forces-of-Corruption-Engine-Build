#include "game/behaviors/planetary_rewards.hpp"
#include "game/leaf/leaf_ar/flagged_child.hpp"
#include "game/leaf/leaf_ar/flagged_registry_release.hpp"
#include "game/leaf/leaf_ar/object_list_finalization.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
// Leaf group ar: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown. Routines that could not be
// reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <windows.h>

#include "core/hook.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// Pointer array at +0x48 with count at +0x50 (0x14028a570).
struct PairEntryOwner {
    std::uint8_t Pad0[0x48];
    void** Entries_48;
    std::int32_t Count_50;
};
static_assert(offsetof(PairEntryOwner, Entries_48) == 0x48);
static_assert(offsetof(PairEntryOwner, Count_50) == 0x50);

// Entry of PairEntryOwner: two object pointers released by 0x1402a62d0.
struct PairEntry {
    std::uint8_t Pad0[0x18];
    void* First_18;
    void* Second_20;
};
static_assert(offsetof(PairEntry, First_18) == 0x18);
static_assert(offsetof(PairEntry, Second_20) == 0x20);

// Object that the global at 0x140b15418 points to (0x1402a62d0, 0x1402bd2f0).
struct SystemObject {
    std::uint8_t Pad0[0x18];
    void* A_18;
    void* B_20;
    std::uint8_t Pad28[0x78];
    std::uint8_t Sub_a0[0x8];
};
static_assert(offsetof(SystemObject, A_18) == 0x18);
static_assert(offsetof(SystemObject, B_20) == 0x20);
static_assert(offsetof(SystemObject, Sub_a0) == 0xa0);

// DynamicVectorClass of object pointers at +0x3d8: data +0x3e0, count +0x3e8.
struct ItemListOwner3d8 {
    std::uint8_t Pad0[0x3d8];
    DynamicVectorClass<void*> Items_3d8;
};
static_assert(offsetof(ItemListOwner3d8, Items_3d8) == 0x3d8);
static_assert(sizeof(DynamicVectorClass<void*>) == 0x18);

// Item of that vector: the byte flag at +0x3a5 selects the two calls.
struct FlaggedItem {
    std::uint8_t Pad0[0x3a5];
    std::uint8_t Flag_3a5;
};
static_assert(offsetof(FlaggedItem, Flag_3a5) == 0x3a5);

// Pointer array at +0x20 with count at +0x28 (0x140291d40).
struct FloatItemList {
    std::uint8_t Pad0[0x20];
    void** Items_20;
    std::int32_t Count_28;
};
static_assert(offsetof(FloatItemList, Items_20) == 0x20);
static_assert(offsetof(FloatItemList, Count_28) == 0x28);

struct FloatItem {
    std::uint8_t Pad0[0x70];
    float Value_70;
};
static_assert(offsetof(FloatItem, Value_70) == 0x70);

// Holder of a child pointer at +0x68 (0x140294e10); the child has a flag at +0x108.
struct FlagChild {
    std::uint8_t Pad0[0x108];
    std::uint8_t Flag_108;
};
static_assert(offsetof(FlagChild, Flag_108) == 0x108);

struct ChildHolder {
    std::uint8_t Pad0[0x68];
    FlagChild* Child_68;
};
static_assert(offsetof(ChildHolder, Child_68) == 0x68);

// Intrusive list with a sentinel node at +0x40 whose next link is at +0x48
// (0x1402a8730). A node's payload at +0x18 points 0x18 bytes into its element.
struct ListNode {
    void* Prev_0;
    ListNode* Next_8;
    std::uint8_t Pad10[0x8];
    void* Payload_18;
};
static_assert(sizeof(ListNode) == 0x20);
static_assert(offsetof(ListNode, Next_8) == 0x8);
static_assert(offsetof(ListNode, Payload_18) == 0x18);

struct ListOwner {
    std::uint8_t Pad0[0x40];
    ListNode Head_40;
};
static_assert(offsetof(ListOwner, Head_40) == 0x40);

// Table of 0x58-byte records led by an int32 key (0x1402b0310).
struct KeyedRecord {
    std::int32_t Key_0;
    std::uint8_t Pad4[0x54];
};
static_assert(sizeof(KeyedRecord) == 0x58);

struct KeyedTable {
    std::uint8_t Pad0[0x488];
    KeyedRecord* Records_488;
    std::int32_t Count_490;
};
static_assert(offsetof(KeyedTable, Records_488) == 0x488);
static_assert(offsetof(KeyedTable, Count_490) == 0x490);

struct KeyedObject {
    std::uint8_t Pad0[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(KeyedObject, Key_50) == 0x50);

// Index cache (0x14033e4d0). The query sub-objects are passed by address only.
struct IndexCache {
    std::uint8_t Pad0[0x2818];
    std::uint8_t Query_2818[0x20];
    std::int32_t Index_2838;
    std::uint8_t Pad283c[0x2c];
    std::uint8_t Query_2868[0x20];
    std::int32_t Index_2888;
};
static_assert(offsetof(IndexCache, Query_2818) == 0x2818);
static_assert(offsetof(IndexCache, Index_2838) == 0x2838);
static_assert(offsetof(IndexCache, Query_2868) == 0x2868);
static_assert(offsetof(IndexCache, Index_2888) == 0x2888);

// Int32 table: count at +0x16a8, values at +0x16b0 (0x1402c7990).
struct IntTable {
    std::uint8_t Pad0[0x16a8];
    std::int32_t Count_16a8;
    std::uint8_t Pad16ac[0x4];
    std::int32_t* Values_16b0;
};
static_assert(offsetof(IntTable, Count_16a8) == 0x16a8);
static_assert(offsetof(IntTable, Values_16b0) == 0x16b0);

// Float array pointer at +0x11ed8 (0x1402c8140).
struct FloatTable {
    std::uint8_t Pad0[0x11ed8];
    float* Values_11ed8;
};
static_assert(offsetof(FloatTable, Values_11ed8) == 0x11ed8);

// Position query object (0x1402e7430): mode int at +0x211c, position at +0x212c.
struct PositionQuery {
    std::uint8_t Pad0[0x211c];
    std::int32_t Mode_211c;
    std::uint8_t Pad2120[0xc];
    float X_212c;
    float Y_2130;
};
static_assert(offsetof(PositionQuery, Mode_211c) == 0x211c);
static_assert(offsetof(PositionQuery, X_212c) == 0x212c);
static_assert(offsetof(PositionQuery, Y_2130) == 0x2130);

struct FloatPair {
    float X;
    float Y;
};
static_assert(sizeof(FloatPair) == 8);

// Int pair and float ratio (0x140307830).
struct RatioFields {
    std::uint8_t Pad0[0x1010];
    std::int32_t A_1010;
    std::int32_t B_1014;
    float Ratio_1018;
};
static_assert(offsetof(RatioFields, A_1010) == 0x1010);
static_assert(offsetof(RatioFields, B_1014) == 0x1014);
static_assert(offsetof(RatioFields, Ratio_1018) == 0x1018);

// Table of 16-byte entries whose qword at +8 is the value (0x14033e310).
struct TableEntry16 {
    std::uint8_t Pad0[0x8];
    std::uint64_t Value_8;
};
static_assert(sizeof(TableEntry16) == 0x10);

struct ValueTable {
    std::uint8_t Pad0[0x3070];
    TableEntry16* Entries_3070;
    std::int32_t Count_3078;
};
static_assert(offsetof(ValueTable, Entries_3070) == 0x3070);
static_assert(offsetof(ValueTable, Count_3078) == 0x3078);

// Counter at +0x5c (0x140341fe0).
struct CounterOwner {
    std::uint8_t Pad0[0x5c];
    std::int32_t Count_5c;
};
static_assert(offsetof(CounterOwner, Count_5c) == 0x5c);

// Flag byte at +0x20 (0x14037ccf0).
struct FlagOwner {
    std::uint8_t Pad0[0x20];
    std::uint8_t Flag_20;
};
static_assert(offsetof(FlagOwner, Flag_20) == 0x20);

// Two pointer arrays with counts (0x1404b8170).
struct TwoListOwner {
    std::uint8_t Pad0[0x158];
    void** First_158;
    std::int32_t FirstCount_160;
    std::uint8_t Pad164[0xc];
    void** Second_170;
    std::int32_t SecondCount_178;
};
static_assert(offsetof(TwoListOwner, First_158) == 0x158);
static_assert(offsetof(TwoListOwner, FirstCount_160) == 0x160);
static_assert(offsetof(TwoListOwner, Second_170) == 0x170);
static_assert(offsetof(TwoListOwner, SecondCount_178) == 0x178);

// List with a pointer array at +0x10 and count at +0x18 (0x1404f3930).
struct ElementList {
    std::uint8_t Pad0[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(ElementList, Items_10) == 0x10);
static_assert(offsetof(ElementList, Count_18) == 0x18);

struct ListOwnerC8 {
    std::uint8_t Pad0[0xc8];
    ElementList* List_c8;
};
static_assert(offsetof(ListOwnerC8, List_c8) == 0xc8);

// Element with a key qword at +0x298 (0x1404b8170).
struct KeyedElement {
    std::uint8_t Pad0[0x298];
    std::uintptr_t Key_298;
};
static_assert(offsetof(KeyedElement, Key_298) == 0x298);

}  // namespace

// ---- 0x1402a62d0 ------------------------------------------------------------
// Original name unknown. For each item of the vector at +0x3d8 whose flag byte
// at +0x3a5 is set, calls 0x1402a6a00 with the system object's first pointer,
// then with its second pointer; the third argument is always 0. Then 0x14029c770
// releases the vector's storage (tail call).
namespace {

// Opt-in observation only. Failed reads affect the log, never removal/release.
struct CameraLifetimeState_AR {
    std::uint8_t Pad[0x360];
    void* Object;
    std::uint32_t Id;
};
static_assert(offsetof(CameraLifetimeState_AR, Object) == 0x360);
static_assert(offsetof(CameraLifetimeState_AR, Id) == 0x368);
bool Camera_Lifetime_Trace_Enabled_AR() {
    static const bool enabled = [] {
        const DWORD saved_error = GetLastError();
        wchar_t value[2]{};
        const bool result = GetEnvironmentVariableW(L"REIMPL_CAMERA_LIFETIME_TRACE", value, 2) == 1 && value[0] == L'1';
        SetLastError(saved_error);
        return result;
    }();
    return enabled;
}
void Trace_Queued_Camera_Target_AR(const char* phase, void* registry, void* object, std::int32_t index) {
    const DWORD saved_error = GetLastError();
    const auto* camera = engine::camera::Motion_Field<CameraLifetimeState_AR,0x0>();
    std::uint32_t refcount = 0, id = 0;
    std::uint8_t flag = 0;
    void* owner = nullptr;
    unsigned readable = 0;
    auto read = [&](std::size_t offset, void* output, std::size_t size, unsigned bit) {
        SIZE_T count = 0;
        if (ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(object) + offset),
                              output, size, &count) && count == size) readable |= bit;
    };
    // RootClass refcount+0x10; id+0x50; registry+0x2b8; cleanup flag+0x3a5.
    read(0x10, &refcount, sizeof(refcount), 1);
    read(0x50, &id, sizeof(id), 2);
    read(0x2b8, &owner, sizeof(owner), 4);
    read(0x3a5, &flag, sizeof(flag), 8);
    reimpl::log("camera queued target: phase=%s cleanup_registry=%p object=%p index=%d object_id=%u refcount=%u owner=%p flag=%u readable=%u selected=%u stored_id=%u thread=%lu",
                phase, registry, object, index, id, refcount, owner, static_cast<unsigned>(flag), readable,
                static_cast<unsigned>(camera->Object == object), camera->Id, GetCurrentThreadId());
    SetLastError(saved_error);
}

void Release_Flagged_Items(void* self) {
    auto* owner = static_cast<ItemListOwner3d8*>(self);
    for (std::int32_t i = 0; i < owner->Items_3d8.Count(); ++i) {
        void* item = owner->Items_3d8[i];
        const bool trace = Camera_Lifetime_Trace_Enabled_AR() &&
            engine::camera::Motion_Field<CameraLifetimeState_AR,0x0>()->Object == item;
        if (trace) Trace_Queued_Camera_Target_AR("before-removals", self, item, i);
        if (static_cast<FlaggedItem*>(item)->Flag_3a5 != 0) {
            auto* system = static_cast<SystemObject*>(*engine::modes::Manager_Field<void*,0x38>());
            leaf::Remove_Registry_Object_AAA(system->A_18, item);
            if (trace) Trace_Queued_Camera_Target_AR("after-registry-a", self, item, i);
            system = static_cast<SystemObject*>(*engine::modes::Manager_Field<void*,0x38>());
            leaf::Remove_Registry_Object_AAA(system->B_20, item);
            if (trace) Trace_Queued_Camera_Target_AR("after-registry-b", self, item, i);
        }
    }
    if (Camera_Lifetime_Trace_Enabled_AR()) {
        void* selected = engine::camera::Motion_Field<CameraLifetimeState_AR,0x0>()->Object;
        for (std::int32_t i = 0; i < owner->Items_3d8.Count(); ++i) {
            if (selected && owner->Items_3d8[i] == selected)
                Trace_Queued_Camera_Target_AR("before-vector-clear", self, selected, i);
        }
    }
    leaf::DynamicVectorRefClass_Clear_OY(&owner->Items_3d8);
}
REIMPL_REPLACE(0x1402a62d0, Release_Flagged_Items);

// ---- 0x14028a570 ------------------------------------------------------------
// Original name unknown. Runs Release_Flagged_Items on both pointers of each
// non-null entry of the pointer array at +0x48 (count at +0x50).
void Release_Pair_Entries(void* self) {
    auto* owner = static_cast<PairEntryOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count_50; ++i) {
        auto* entry = static_cast<PairEntry*>(owner->Entries_48[i]);
        if (entry != nullptr) {
            Release_Flagged_Items(entry->First_18);
            Release_Flagged_Items(entry->Second_20);
        }
    }
}
REIMPL_REPLACE(0x14028a570, Release_Pair_Entries);

// ---- 0x140291d40 ------------------------------------------------------------
// Original name unknown. Stores (float)value at +0x70 of every item of the
// pointer array at +0x20 (count at +0x28).
void Set_Item_Floats_70(void* self, std::int32_t value) {
    auto* list = static_cast<FloatItemList*>(self);
    const float converted = static_cast<float>(value);
    for (std::int32_t i = 0; i < list->Count_28; ++i) {
        static_cast<FloatItem*>(list->Items_20[i])->Value_70 = converted;
    }
}
REIMPL_REPLACE(0x140291d40, Set_Item_Floats_70);

// ---- 0x140294e10 ------------------------------------------------------------
// Original name unknown. True when the child pointer at +0x68 is non-null and
// its flag byte at +0x108 is nonzero.
bool Has_Flagged_Child_68(void* self) {
    auto* holder = static_cast<ChildHolder*>(self);
    FlagChild* child = holder->Child_68;
    return child != nullptr && child->Flag_108 != 0;
}
REIMPL_REPLACE(0x140294e10, Has_Flagged_Child_68);

// ---- 0x1402a8730 ------------------------------------------------------------
// Original name unknown. For each node of the list at +0x40, calls 0x140394510
// with the element (payload minus 0x18, or null when the payload is null);
// then calls 0x14025fb20 (no arguments) and tail-calls 0x1402aada0(self).
void Release_List_Elements(void* self) {
    auto* owner = static_cast<ListOwner*>(self);
    ListNode* node = owner->Head_40.Next_8;
    while (node != &owner->Head_40) {
        void* element = nullptr;
        if (node->Payload_18 != nullptr) {
            element = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node->Payload_18) - 0x18);
        }
        leaf::Notify_Behaviors_And_Players_RI(element);
        node = node->Next_8;
    }
    leaf::Evict_Managed_Resources_RX();
    leaf::Reposition_Off_Grid_Units_VX(self);
}
REIMPL_REPLACE(0x1402a8730, Release_List_Elements);

// ---- 0x1402b0310 ------------------------------------------------------------
// Original name unknown. False when the table at +0x490 is empty; true when
// the object is null; otherwise true when some record (0x58 bytes, key at +0)
// in the array at +0x488 has the object's key at +0x50.
bool Has_Record_For_Key(void* self, void* object) {
    auto* table = static_cast<KeyedTable*>(self);
    if (table->Count_490 == 0) {
        return false;
    }
    if (object == nullptr) {
        return true;
    }
    if (table->Count_490 <= 0) {
        return false;
    }
    const std::int32_t key = static_cast<KeyedObject*>(object)->Key_50;
    for (std::int32_t i = 0; i < table->Count_490; ++i) {
        if (table->Records_488[i].Key_0 == key) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1402b0310, Has_Record_For_Key);

// ---- 0x1402bd2f0 ------------------------------------------------------------
// Original name unknown. Looks up the object with the given id (the low 32 bits
// are passed to 0x1402aca60). When found, calls 0x1402bd360(self, object, flag)
// and 0x14032f1b0(system+0xa0, object, flag) and returns the object; otherwise
// returns null.
void* Lookup_And_Attach(void* self, std::uint64_t key, std::int32_t flag) {
    void* object = collision::Find_Object_By_Id(self, static_cast<std::uint32_t>(key));
    if (object != nullptr) {
        leaf::Register_Object_And_Children_OR(self, object, flag);
        auto* system = static_cast<SystemObject*>(*engine::modes::Manager_Field<void*,0x38>());
        leaf::Post_Tutorial_Selection_UP(system->Sub_a0, object, flag);
        return object;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402bd2f0, Lookup_And_Attach);

// ---- 0x1402c7990 ------------------------------------------------------------
// Original name unknown. Index of the first int32 in the table at +0x16b0
// (count at +0x16a8) equal to value, or -1.
std::int32_t Find_Int_Index(void* self, std::int32_t value) {
    auto* table = static_cast<IntTable*>(self);
    for (std::int32_t i = 0; i < table->Count_16a8; ++i) {
        if (table->Values_16b0[i] == value) {
            return i;
        }
    }
    return -1;
}
REIMPL_REPLACE(0x1402c7990, Find_Int_Index);

// ---- 0x1402c8140 ------------------------------------------------------------
// Original name unknown. Float entry index of the array at +0x11ed8, for an
// unsigned index up to 7; 0.0f otherwise.
float Get_Float_Entry_Or_Zero(void* self, std::int32_t index) {
    auto* table = static_cast<FloatTable*>(self);
    if (static_cast<std::uint32_t>(index) > 7) {
        return 0.0f;
    }
    return table->Values_11ed8[index];
}
REIMPL_REPLACE(0x1402c8140, Get_Float_Entry_Or_Zero);

// ---- 0x1402e7430 ------------------------------------------------------------
// Original name unknown. Asks 0x1402fbc70 with the position at +0x212c (copied
// to a local pair) and a zeroed 64-bit output. When it succeeds, compares the
// output with 0x140347b50(1 if mode at +0x211c is 1, else 0xe2). Note: the
// first call's rcx is the object itself (the Ghidra pseudocode shows a stray
// argument there).
bool Position_Query_Matches_Mode(void* self) {
    auto* query = static_cast<PositionQuery*>(self);
    FloatPair position{query->X_212c, query->Y_2130};
    std::uint64_t result = 0;
    if (static_cast<bool>(leaf::Select_Mouse_Widget_XP(self, reinterpret_cast<const float*>(&position), reinterpret_cast<void**>(&result)))) {
        const std::uint32_t mode = query->Mode_211c == 1 ? 1u : 0xe2u;
        const std::uint64_t expected = leaf_c::Global_Table72_Value(static_cast<std::int32_t>(mode));
        return result == expected;
    }
    return false;
}
REIMPL_REPLACE(0x1402e7430, Position_Query_Matches_Mode);

// ---- 0x140307830 ------------------------------------------------------------
// Original name unknown. Stores both ints and their float ratio a / b.
void Set_Int_Pair_And_Ratio(void* self, std::int32_t a, std::int32_t b) {
    auto* fields = static_cast<RatioFields*>(self);
    fields->A_1010 = a;
    fields->B_1014 = b;
    fields->Ratio_1018 = static_cast<float>(a) / static_cast<float>(b);
}
REIMPL_REPLACE(0x140307830, Set_Int_Pair_And_Ratio);

// ---- 0x14033e310 ------------------------------------------------------------
// Original name unknown. Value at +8 of entry index in the table at +0x3070
// (count at +0x3078); indexes above 7 or at or past the count give 0.
std::uint64_t Get_Table_Value(void* self, std::uint32_t index) {
    auto* table = static_cast<ValueTable*>(self);
    if (index > 7 || static_cast<std::int32_t>(index) >= table->Count_3078) {
        return 0;
    }
    return table->Entries_3070[index].Value_8;
}
REIMPL_REPLACE(0x14033e310, Get_Table_Value);

// ---- 0x14033e4d0 ------------------------------------------------------------
// Original name unknown. Lazily caches the id that 0x140427410 returns for the
// query sub-object (first pair when the flag is 0, second pair otherwise). The
// cached int stays -1 until it is computed.
// Returns the cached index in eax on every path (callers read it).
std::int32_t Cache_Index_For_Query(void* self, std::uint8_t second_slot) {
    auto* cache = static_cast<IndexCache*>(self);
    void* global = engine::graphics::Shadow_Materials();
    if (second_slot == 0) {
        if (cache->Index_2838 == -1) {
            cache->Index_2838 = static_cast<std::int32_t>(leaf::Lookup_Name_Index_KL(global, cache->Query_2818));
        }
        return cache->Index_2838;
    }
    if (cache->Index_2888 == -1) {
        cache->Index_2888 = static_cast<std::int32_t>(leaf::Lookup_Name_Index_KL(global, cache->Query_2868));
    }
    return cache->Index_2888;
}
REIMPL_REPLACE(0x14033e4d0, Cache_Index_For_Query);

// ---- 0x140341fe0 ------------------------------------------------------------
// Original name unknown. Adds one to the counter at +0x5c, clamping the result
// to zero when it is not positive.
void Increment_Count_5c(void* self) {
    auto* owner = static_cast<CounterOwner*>(self);
    std::int32_t next = static_cast<std::int32_t>(static_cast<std::uint32_t>(owner->Count_5c) + 1u);
    if (next <= 0) {
        next = 0;
    }
    owner->Count_5c = next;
}
REIMPL_REPLACE(0x140341fe0, Increment_Count_5c);

}  // namespace

namespace leaf {

// Original name unknown; see leaf_api_ar.hpp.
std::int32_t Count_Entries_With_Key(void* self, std::uintptr_t key) {
    auto* owner = static_cast<TwoListOwner*>(self);
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < owner->FirstCount_160; ++i) {
        auto* element = static_cast<KeyedElement*>(owner->First_158[i]);
        if (element != nullptr && element->Key_298 == key) {
            ++count;
        }
    }
    for (std::int32_t i = 0; i < owner->SecondCount_178; ++i) {
        auto* element = static_cast<KeyedElement*>(owner->Second_170[i]);
        if (element != nullptr && element->Key_298 == key) {
            ++count;
        }
    }
    return count;
}
REIMPL_REPLACE(0x1404b8170, leaf::Count_Entries_With_Key);

// Original name unknown; see leaf_api_ar.hpp. The key is passed through to
// 0x14037b580 and 0x14037bf50 untouched.
bool Query_Count_With_Out_Flag(void* self, std::uint64_t key, bool* out) {
    auto* owner = static_cast<FlagOwner*>(self);
    if (owner->Flag_20 == 1) {
        return false;
    }
    const std::int32_t count = static_cast<std::int32_t>(leaf::Execute_Matching_Abilities_AAC(self, std::int32_t{6}, reinterpret_cast<void*>(key),
                                                          nullptr, nullptr,
                                                          std::uint8_t{1}));
    if (out != nullptr) {
        const std::int32_t second = static_cast<std::int32_t>(leaf::Count_Matching_Events_UP(self, std::int32_t{6}, reinterpret_cast<void *>(key)));
        *out = second == 0;
    }
    return count > 0;
}
REIMPL_REPLACE(0x14037ccf0, leaf::Query_Count_With_Out_Flag);

// Original name unknown; see leaf_api_ar.hpp. Unused rcx argument, as in the
// original.
bool Any_Entry_Accepts_Object(void* unused, void* owner) {
    (void)unused;
    if (owner == nullptr) {
        return false;
    }
    auto* holder = static_cast<ListOwnerC8*>(owner);
    ElementList* list = holder->List_c8;
    if (list == nullptr || list->Count_18 <= 0) {
        return false;
    }
    for (std::int32_t i = 0; i < list->Count_18; ++i) {
        void* element = list->Items_10[i];
        if (element != nullptr && static_cast<std::uint8_t>(leaf::Dispatch_By_Flags_Or_Vcall(element)) == 1) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1404f3930, leaf::Any_Entry_Accepts_Object);

}  // namespace leaf
namespace leaf { void* Lookup_And_Attach_Entry(void* self, std::uint64_t key, std::int32_t flag) { return ::Lookup_And_Attach(self, key, flag); } }  // 0x1402bd2f0

namespace leaf { void Set_Display_Dimensions_AR(void* self, std::int32_t width, std::int32_t height) { ::Set_Int_Pair_And_Ratio(self,width,height); } }

namespace leaf { std::int32_t Find_Int_Index(void* self,std::int32_t value) { return ::Find_Int_Index(self,value); } }

namespace leaf { void Release_Object_List_Elements_AR(void* self) { ::Release_List_Elements(self); } }

namespace leaf { void Release_Flagged_Registry_Items_AR(void* self) { ::Release_Flagged_Items(self); } }

namespace leaf { bool Has_Flagged_Child_68_AR(void* self) { return ::Has_Flagged_Child_68(self); } }

namespace behaviors {void* Faction_Planet_Reward(void* faction,std::uint32_t index){return reinterpret_cast<void*>(::Get_Table_Value(faction,index));}}
