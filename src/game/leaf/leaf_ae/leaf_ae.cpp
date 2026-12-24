#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_ae/record13.hpp"
#include "game/leaf/leaf_ae/entry12_lookup.hpp"
#include "game/players/credit_queues.hpp"
#include "game/modes/movement_system.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group ae: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"

namespace {

std::int32_t Float_Bits(float value) {
    std::int32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

float Bits_Float(std::int32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

// ---- 0x1403f2340 ------------------------------------------------------------
// Original name unknown. Pushes an item into a 1-based max heap of pointers
// keyed by the float at +0xc of each item. Slot 0 is unused, so the capacity
// is the slot count minus one, computed from the 8-byte span of the slot array.
// Returns false (and inserts nothing) when the heap is full. The sift-up uses
// comiss with the break taken on "parent <= key or unordered".
struct KeyedItem {
    std::uint8_t Pad0[0xc];
    float Key_c;
};
static_assert(offsetof(KeyedItem, Key_c) == 0xc);

struct KeyedHeap {
    std::uint8_t Pad0[0x20];
    KeyedItem** Slots_20;
    KeyedItem** End_28;
    std::uint8_t Pad30[0x38 - 0x30];
    std::uint32_t Count_38;
};
static_assert(offsetof(KeyedHeap, Slots_20) == 0x20);
static_assert(offsetof(KeyedHeap, End_28) == 0x28);
static_assert(offsetof(KeyedHeap, Count_38) == 0x38);

bool Keyed_Heap_Push(void* self, void* item_ptr) {
    auto* heap = static_cast<KeyedHeap*>(self);
    auto* item = static_cast<KeyedItem*>(item_ptr);
    const std::int64_t span =
        static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(heap->End_28) -
                                  reinterpret_cast<std::uintptr_t>(heap->Slots_20)) >>
        3;
    const std::uint64_t capacity = static_cast<std::uint64_t>(span - 1);
    if (capacity <= heap->Count_38) {
        return false;
    }
    std::uint32_t index = heap->Count_38 + 1;
    heap->Count_38 = index;
    const float key = item->Key_c;
    while (index > 1) {
        KeyedItem* parent = heap->Slots_20[index >> 1];
        // comiss parent, key; jbe: stop when parent <= key or unordered.
        if (!(parent->Key_c > key)) {
            break;
        }
        heap->Slots_20[index] = parent;
        index >>= 1;
    }
    heap->Slots_20[index] = item;
    return true;
}
REIMPL_REPLACE(0x1403f2340, Keyed_Heap_Push);

// ---- 0x1403f6770 ------------------------------------------------------------
// Original name unknown; the log string is "decrease_corruption". Takes
// p2->+0xb8 as a target when it exists and neither of its flag bytes at +0x2e2
// and +0x2e3 is set, then asks 0x1404b7260(target, amount) for permission. On
// success it calls 0x1403ff230(p1, p2, target), logs the event through the
// owner at the global 0x140b15418 (+0xa0), and returns true. The third
// parameter (r8) is never read by the original.
struct CorruptionTarget {
    std::uint8_t Pad0[0x2e2];
    std::uint8_t Byte_2e2;
    std::uint8_t Byte_2e3;
};
static_assert(offsetof(CorruptionTarget, Byte_2e2) == 0x2e2);
static_assert(offsetof(CorruptionTarget, Byte_2e3) == 0x2e3);

struct CorruptionOwner {
    std::uint8_t Pad0[0xb8];
    CorruptionTarget* Target_b8;
};
static_assert(offsetof(CorruptionOwner, Target_b8) == 0xb8);

struct EventLogOwner {
    std::uint8_t Pad0[0xa0];
    std::uint8_t Log_a0;
};
static_assert(offsetof(EventLogOwner, Log_a0) == 0xa0);

bool Try_Decrease_Corruption(void* p1, void* p2, void*, float amount) {
    if (p2 == nullptr) {
        return false;
    }
    auto* owner = static_cast<CorruptionOwner*>(p2);
    CorruptionTarget* target = owner->Target_b8;
    if (target == nullptr || target->Byte_2e2 != 0 || target->Byte_2e3 != 0) {
        return false;
    }
    if (static_cast<std::uint8_t>(leaf::Start_Scaled_Timer(target, amount)) == 0) {
        return false;
    }
    leaf::Update_Planet_Corruption_Links_AAH(p1, p2, target);
    EventLogOwner* logger = *engine::modes::Manager_Field<EventLogOwner*,0x38>();
    leaf::Post_Generic_Story_Trigger_UR(&logger->Log_a0, "decrease_corruption");
    return true;
}
REIMPL_REPLACE(0x1403f6770, Try_Decrease_Corruption);

// ---- 0x1403ff1f0 ------------------------------------------------------------
// Original name unknown. Resets the state block at p->+0x28->+0xb8 when that
// block exists: the -1 marker at +0x200 and zeroed fields after it. The owner
// pointer at +0x28 is not null-checked by the original.
struct B8StateBlock {
    std::uint8_t Pad0[0x200];
    std::int32_t Int_200;
    std::uint32_t Dword_204;
    std::uint32_t Dword_208;  // with Dword_204, the qword store at +0x204
    std::uint32_t Dword_20c;
    std::uint8_t Byte_210;
    std::uint8_t Pad211[0x218 - 0x211];
    void* Ptr_218;
    void* Ptr_220;
};
static_assert(offsetof(B8StateBlock, Int_200) == 0x200);
static_assert(offsetof(B8StateBlock, Dword_204) == 0x204);
static_assert(offsetof(B8StateBlock, Dword_20c) == 0x20c);
static_assert(offsetof(B8StateBlock, Byte_210) == 0x210);
static_assert(offsetof(B8StateBlock, Ptr_218) == 0x218);
static_assert(offsetof(B8StateBlock, Ptr_220) == 0x220);

struct HolderB8 {
    std::uint8_t Pad0[0xb8];
    B8StateBlock* State_b8;
};
static_assert(offsetof(HolderB8, State_b8) == 0xb8);

struct HolderOwner28 {
    std::uint8_t Pad0[0x28];
    HolderB8* Holder_28;
};
static_assert(offsetof(HolderOwner28, Holder_28) == 0x28);

void Reset_Obj_B8_Counters(void* self) {
    auto* owner = static_cast<HolderOwner28*>(self);
    B8StateBlock* state = owner->Holder_28->State_b8;
    if (state != nullptr) {
        state->Int_200 = -1;
        state->Dword_204 = 0;
        state->Dword_208 = 0;
        state->Dword_20c = 0;
        state->Byte_210 = 0;
        state->Ptr_218 = nullptr;
        state->Ptr_220 = nullptr;
    }
}
REIMPL_REPLACE(0x1403ff1f0, Reset_Obj_B8_Counters);

// ---- 0x140404c60 and 0x140405870 -------------------------------------------
// Original names unknown. Both read the table at self->+0x28->+0x110: a list
// of pointers at +0x10 with its count (int32) at +0x18, and 12-byte records
// at +0x78.
struct Table110 {
    std::uint8_t Pad0[0x10];
    void** Items_10;
    std::int32_t Count_18;
    std::uint8_t Pad1c[0x78 - 0x1c];
    std::uint8_t* Entries_78;
};
static_assert(offsetof(Table110, Items_10) == 0x10);
static_assert(offsetof(Table110, Count_18) == 0x18);
static_assert(offsetof(Table110, Entries_78) == 0x78);

struct Sub110 {
    std::uint8_t Pad0[0x110];
    Table110* Table_110;
};
static_assert(offsetof(Sub110, Table_110) == 0x110);

struct TableOwner {
    std::uint8_t Pad0[0x28];
    Sub110* Sub_28;
};
static_assert(offsetof(TableOwner, Sub_28) == 0x28);

// Returns the 12-byte record whose list slot equals `key`, or the address of
// the global dummy record at 0x140b2efe0 when no slot matches.
void* Find_Entry12_For_Key(void* self, void* key) {
    auto* owner = static_cast<TableOwner*>(self);
    Table110* table = owner->Sub_28->Table_110;
    if (table != nullptr && table->Items_10 != nullptr && table->Count_18 > 0) {
        std::int32_t index = 0;
        void** slot = table->Items_10;
        do {
            if (*slot == key) {
                if (index != -1) {
                    return table->Entries_78 + static_cast<std::int64_t>(index) * 12;
                }
                break;
            }
            ++index;
            ++slot;
        } while (index < table->Count_18);
    }
    return reimpl::at<void>(0x140b2efe0);
}
REIMPL_REPLACE(0x140404c60, Find_Entry12_For_Key);

// Returns a random entry of the list at +0x110 (index in [0, count-1] from the
// generator at 0x140a13e24), or null when the list is empty or missing.
} // namespace
namespace leaf {
void* Random_Item_From_Table110(void* self) {
    auto* owner = static_cast<TableOwner*>(self);
    Table110* table = owner->Sub_28->Table_110;
    if (table != nullptr && table->Count_18 > 0) {
        const std::int32_t index = foundation::random_integer(
            engine::simulation::Random_State_Field<std::uint32_t>(), 0, table->Count_18 - 1);
        return table->Items_10[index];
    }
    return nullptr;
}
REIMPL_REPLACE(0x140405870, leaf::Random_Item_From_Table110);
} // namespace leaf
namespace {

// ---- 0x14040aef0 ------------------------------------------------------------
// Original name unknown. Copies 52-byte records (13 dwords each) from
// [first, last) to dest and returns the dest position after the last record.
struct Record52 {
    std::uint32_t Dword[13];
};
static_assert(sizeof(Record52) == 0x34);

Record52* Copy_Records52(Record52* first, Record52* last, Record52* dest) {
    for (; first != last; ++first, ++dest) {
        for (int i = 0; i < 13; ++i) {
            dest->Dword[i] = first->Dword[i];
        }
    }
    return dest;
}
REIMPL_REPLACE(0x14040aef0, Copy_Records52);

// ---- 0x140417490 ------------------------------------------------------------
// Original name unknown. Normalizes the 2D vector v[0], v[1] in place using
// the fast inverse square root (magic 0x5f375a86, two Newton steps) with the
// exact float operation order of the original. Vectors with a squared length
// that is not greater than zero are left unchanged.
void Normalize_Vec2_Fast(float* v) {
    const float len_sq = v[0] * v[0] + v[1] * v[1];
    if (0.0f < len_sq) {
        const float half = len_sq * 0.5f;
        const float y0 = Bits_Float(0x5f375a86 - (Float_Bits(len_sq) >> 1));
        const float y1 = y0 * (1.5f - half * y0 * y0);
        const float y2 = y1 * (1.5f - half * y1 * y1);
        v[1] = y2 * v[1];
        v[0] = y2 * v[0];
    }
}
REIMPL_REPLACE(0x140417490, Normalize_Vec2_Fast);

// ---- 0x14041b260 ------------------------------------------------------------
// Original name unknown. True when the array at self->+0xf8..+0x100 holds
// exactly one 104-byte element (the byte span divided by 104, truncated to
// 32 bits, equals 1).
struct Vec104Owner {
    std::uint8_t Pad0[0xf8];
    std::uint8_t* Begin_f8;
    std::uint8_t* End_100;
};
static_assert(offsetof(Vec104Owner, Begin_f8) == 0xf8);
static_assert(offsetof(Vec104Owner, End_100) == 0x100);

bool Vec104_Count_Is_One(void* self) {
    auto* owner = static_cast<Vec104Owner*>(self);
    const std::int64_t bytes = static_cast<std::int64_t>(
        reinterpret_cast<std::uintptr_t>(owner->End_100) -
        reinterpret_cast<std::uintptr_t>(owner->Begin_f8));
    return static_cast<std::int32_t>(bytes / 0x68) == 1;
}
REIMPL_REPLACE(0x14041b260, Vec104_Count_Is_One);

// ---- 0x14041cf50 ------------------------------------------------------------
// Original name unknown. False when obj is null or obj->+0xa8 is null;
// otherwise true when the qword at +0x1f0 of that object equals value.
struct Obj_A8 {
    std::uint8_t Pad0[0xa8];
    void* Ptr_a8;
};
static_assert(offsetof(Obj_A8, Ptr_a8) == 0xa8);

struct Sub_1f0 {
    std::uint8_t Pad0[0x1f0];
    std::uint64_t Qword_1f0;
};
static_assert(offsetof(Sub_1f0, Qword_1f0) == 0x1f0);

bool Ptr_A8_Field_1f0_Equals(std::uint64_t value, void* obj) {
    if (obj == nullptr) {
        return false;
    }
    void* sub = static_cast<Obj_A8*>(obj)->Ptr_a8;
    if (sub == nullptr) {
        return false;
    }
    return static_cast<Sub_1f0*>(sub)->Qword_1f0 == value;
}
REIMPL_REPLACE(0x14041cf50, Ptr_A8_Field_1f0_Equals);

// ---- 0x140425cf0 ------------------------------------------------------------
// Constructor of MovementCoordinatorSystemClass (RTTI name, vtable
// 0x140869988), taking one dword. Zeroes the three qwords after the vtable,
// stores the argument at +0x20 and zeroes the dword at +0x24. It also sets
// the global dword at 0x140a2bcf0 to 1 (its meaning is unknown). Returns self.
struct MovementCoordinatorSystem {
    void* Vtable_0;
    void* Ptr_8;
    void* Ptr_10;
    void* Ptr_18;
    std::uint32_t Dword_20;
    std::uint32_t Dword_24;
};
static_assert(sizeof(MovementCoordinatorSystem) == 0x28);
static_assert(offsetof(MovementCoordinatorSystem, Dword_20) == 0x20);
static_assert(offsetof(MovementCoordinatorSystem, Dword_24) == 0x24);

void* Construct_MovementCoordinatorSystem(void* self, std::uint32_t value) {
 return engine::modes::Construct_Movement_System(self,value);
}
REIMPL_REPLACE(0x140425cf0, Construct_MovementCoordinatorSystem);

// ---- 0x14042a720 ------------------------------------------------------------
// Original name unknown. Checks a chain of global lookups: the object from
// 0x14028a7a0 (its int32 at +0 keys the next lookup), the object from
// 0x14028aa00 (its +0x18 pointer), then 0x1402aca60 on that pointer with the
// key. The result d must have a non-null +0xb8 whose byte at +0x2c8 is not 1,
// and d->+0x298 must have a nonzero byte at +0xbf. d->+0x298 is dereferenced
// without a null check, as in the original.
struct ChainA {
    std::int32_t Int_0;
};
static_assert(offsetof(ChainA, Int_0) == 0);

struct ChainB {
    std::uint8_t Pad0[0x18];
    void* Ptr_18;
};
static_assert(offsetof(ChainB, Ptr_18) == 0x18);

struct ChainE {
    std::uint8_t Pad0[0x2c8];
    std::uint8_t Byte_2c8;
};
static_assert(offsetof(ChainE, Byte_2c8) == 0x2c8);

struct ChainF {
    std::uint8_t Pad0[0xbf];
    std::uint8_t Byte_bf;
};
static_assert(offsetof(ChainF, Byte_bf) == 0xbf);

struct ChainD {
    std::uint8_t Pad0[0xb8];
    ChainE* Ptr_b8;
    std::uint8_t Pad_c0[0x298 - 0xc0];
    ChainF* Ptr_298;
};
static_assert(offsetof(ChainD, Ptr_b8) == 0xb8);
static_assert(offsetof(ChainD, Ptr_298) == 0x298);

bool Check_Global_Chain_Flags() {
    void* a = static_cast<void*>(leaf::Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>()));
    if (a == nullptr) {
        return false;
    }
    void* global = *engine::modes::Manager_Field<void*,0x38>();
    if (global == nullptr) {
        return false;
    }
    auto* b = static_cast<ChainB*>(leaf_c::Item_After_Match(
        static_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()), global));
    if (b == nullptr || b->Ptr_18 == nullptr) {
        return false;
    }
    auto* d = static_cast<ChainD*>(collision::Find_Object_By_Id(
        b->Ptr_18, static_cast<std::uint32_t>(static_cast<ChainA*>(a)->Int_0)));
    if (d == nullptr || d->Ptr_b8 == nullptr || d->Ptr_b8->Byte_2c8 == 1) {
        return false;
    }
    return d->Ptr_298->Byte_bf != 0;
}
REIMPL_REPLACE(0x14042a720, Check_Global_Chain_Flags);

// ---- 0x14048c760 and 0x14048c8b0 --------------------------------------------
// Original names unknown. Zero the 19-byte record: two qwords, a word at +0x10
// and a byte at +0x12. The first returns its argument.
struct Record13 {
    std::uint64_t Qword_0;
    std::uint64_t Qword_8;
    std::uint16_t Word_10;
    std::uint8_t Byte_12;
};
static_assert(offsetof(Record13, Word_10) == 0x10);
static_assert(offsetof(Record13, Byte_12) == 0x12);

void Zero_Record13_Fields(Record13* record) {
    record->Qword_0 = 0;
    record->Qword_8 = 0;
    record->Word_10 = 0;
    record->Byte_12 = 0;
}

void* Zero_Record13_Return_Self(void* self) {
    Zero_Record13_Fields(static_cast<Record13*>(self));
    return self;
}
REIMPL_REPLACE(0x14048c760, Zero_Record13_Return_Self);

void Zero_Record13(void* self) {
    Zero_Record13_Fields(static_cast<Record13*>(self));
}
REIMPL_REPLACE(0x14048c8b0, Zero_Record13);

// ---- 0x14048e0c0 ------------------------------------------------------------
// Original name unknown. The first parameter is unused. False unless both
// pointers are non-null and the byte at b+0x335 is not 0xff. Otherwise true
// when a->+0x58 equals the int32 at +0xc of the object 0x1403956c0(b) returns.
struct Entry58 {
    std::uint8_t Pad0[0x58];
    std::int32_t Int_58;
};
static_assert(offsetof(Entry58, Int_58) == 0x58);

struct Entry335 {
    std::uint8_t Pad0[0x335];
    std::uint8_t Byte_335;
};
static_assert(offsetof(Entry335, Byte_335) == 0x335);

struct InfoC {
    std::uint8_t Pad0[0xc];
    std::int32_t Int_c;
};
static_assert(offsetof(InfoC, Int_c) == 0xc);

bool Entry58_Matches_Info_C(void*, void* a, void* b) {
    if (a == nullptr || b == nullptr || static_cast<Entry335*>(b)->Byte_335 == 0xff) {
        return false;
    }
    auto* info = static_cast<InfoC*>(static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(b)));
    return static_cast<Entry58*>(a)->Int_58 == info->Int_c;
}
REIMPL_REPLACE(0x14048e0c0, Entry58_Matches_Info_C);

// ---- 0x14048e810 ------------------------------------------------------------
// Original name unknown. The first parameter is unused (rcx is overwritten).
// False unless a and b are both non-null. When the byte at b+0x2a is 1 it
// calls 0x1402d5290(global, b, 0.0f, 0, 0) (the 3rd argument is a float in
// xmm2); otherwise 0x1402d5320(global, b, a, 0.0f, 0) with the byte flag 0.
// Both return an index, and the result is true unless it is -1. The global
// table is at 0x140b27e60.
struct Entry2a {
    std::uint8_t Pad0[0x2a];
    std::uint8_t Byte_2a;
};
static_assert(offsetof(Entry2a, Byte_2a) == 0x2a);

bool Global_Table_27e60_Find_Ok(void*, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    void* table = audio::Primary_Sound_Manager_Field<void,0x0>();
    if (static_cast<Entry2a*>(b)->Byte_2a == 1) {
        const std::int32_t index = static_cast<std::int32_t>(leaf::Play_SFX_XT(table, b, 0.0f,
                                                              std::uint32_t{0}, std::uint32_t{0}));
        return index != -1;
    }
    const std::int32_t index = static_cast<std::int32_t>(leaf::Play_Object_SFX_XJ(table, b, a, 0.0f,
                                                          std::uint8_t{0}));
    return index != -1;
}
REIMPL_REPLACE(0x14048e810, Global_Table_27e60_Find_Ok);

// ---- 0x14048f4d0 ------------------------------------------------------------
// Original name unknown. Returns the first pointer in the array at +0x8 (count
// int32 at +0x10) for which 0x1405b0110(pointer, value) is nonzero, or null.
struct PtrVector {
    std::uint8_t Pad0[0x8];
    void** Items_8;
    std::int32_t Count_10;
};
static_assert(offsetof(PtrVector, Items_8) == 0x8);
static_assert(offsetof(PtrVector, Count_10) == 0x10);

void* Find_Ptr_Matching_Value(void* self, std::int32_t value) {
    auto* vec = static_cast<PtrVector*>(self);
    for (std::int32_t i = 0; i < vec->Count_10; ++i) {
        void* item = vec->Items_8[i];
        if (static_cast<std::uint8_t>(leaf::Int_Array_Contains(item, value)) != 0) {
            return item;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14048f4d0, Find_Ptr_Matching_Value);

// ---- 0x1404944e0 ------------------------------------------------------------
// Original name unknown. Returns true when any active entry (its byte at +0
// and byte at +0x28 both nonzero) has a list at +0x38 whose first n entries
// (n = int32 at +0x40, when positive) contain `value`. Entries are 0x78 bytes
// in the array at self->+0x20 with count int32 at self->+0x28.
struct Entry78 {
    std::uint8_t Byte_0;
    std::uint8_t Pad1[0x28 - 1];
    std::uint8_t Byte_28;
    std::uint8_t Pad29[0x38 - 0x29];
    void** Items_38;
    std::int32_t Int_40;
    std::uint8_t Pad44[0x78 - 0x44];
};
static_assert(sizeof(Entry78) == 0x78);
static_assert(offsetof(Entry78, Items_38) == 0x38);
static_assert(offsetof(Entry78, Int_40) == 0x40);

struct EntryArray {
    std::uint8_t Pad0[0x20];
    Entry78* Entries_20;
    std::int32_t Count_28;
};
static_assert(offsetof(EntryArray, Entries_20) == 0x20);
static_assert(offsetof(EntryArray, Count_28) == 0x28);

bool Any_Entry_List_Contains(void* self, void* value) {
    auto* array = static_cast<EntryArray*>(self);
    for (std::int32_t i = 0; i < array->Count_28; ++i) {
        Entry78* entry = array->Entries_20 + i;
        if (entry->Byte_0 == 0 || entry->Byte_28 == 0) {
            continue;
        }
        const std::int32_t count = entry->Int_40;
        for (std::int32_t j = 0; j < count; ++j) {
            if (entry->Items_38[j] == value) {
                return true;
            }
        }
    }
    return false;
}
REIMPL_REPLACE(0x1404944e0, Any_Entry_List_Contains);

// ---- 0x1404967a0 ------------------------------------------------------------
// Original name unknown (constructor-shaped). Zeroes six qwords, stores the
// dword argument at +0x30, runs 0x140496730 on the subobjects at +0x38 and
// +0x78, and returns self.
struct PairInit {
    std::uint64_t Qword_0[6];
    std::int32_t Int_30;
    std::uint8_t Pad34[0x38 - 0x34];
    std::uint8_t Sub_38[0x78 - 0x38];
    std::uint8_t Sub_78[1];
};
static_assert(offsetof(PairInit, Int_30) == 0x30);
static_assert(offsetof(PairInit, Sub_38) == 0x38);
static_assert(offsetof(PairInit, Sub_78) == 0x78);

void* Init_Pair_With_Value(void* self,std::int32_t value) {return engine::players::credits::Construct(self,value);}
REIMPL_REPLACE(0x1404967a0, Init_Pair_With_Value);

// ---- 0x140497510 ------------------------------------------------------------
// Original name unknown. For index 2 or 3, returns the element count
// ((end - begin) / 8, truncated to 32 bits) of the 24-byte range at
// table[index - 2]; any other index returns 0.
struct Range24 {
    void* Begin_0;
    void* End_8;
    std::uint8_t Pad10[8];
};
static_assert(sizeof(Range24) == 0x18);

std::uint32_t Range_Count_Index_2_3(void* table, std::int32_t index) {
    if (static_cast<std::uint32_t>(index - 2) < 2u) {
        const Range24& range = static_cast<Range24*>(table)[index - 2];
        const std::int64_t bytes = static_cast<std::int64_t>(
            reinterpret_cast<std::uintptr_t>(range.End_8) -
            reinterpret_cast<std::uintptr_t>(range.Begin_0));
        return static_cast<std::uint32_t>(bytes >> 3);
    }
    return 0;
}
REIMPL_REPLACE(0x140497510, Range_Count_Index_2_3);

// ---- 0x140498fd0 ------------------------------------------------------------
// Original name unknown. Returns 1 - (+0x1c / +0x10), clamped to [0, 1] with
// the original's minss/maxss operand order (NaN handling included).
struct RatioPair {
    std::uint8_t Pad0[0x10];
    float Float_10;
    std::uint8_t Pad14[0x1c - 0x14];
    float Float_1c;
};
static_assert(offsetof(RatioPair, Float_10) == 0x10);
static_assert(offsetof(RatioPair, Float_1c) == 0x1c);

float Remaining_Ratio_Clamped(void* self) {
    const auto* ratio = static_cast<RatioPair*>(self);
    const float remaining = 1.0f - ratio->Float_1c / ratio->Float_10;
    // minss xmm2(1.0), xmm1: (1.0 < remaining) ? 1.0 : remaining
    const float upper = (1.0f < remaining) ? 1.0f : remaining;
    // maxss xmm0(0.0), xmm2: (0.0 > upper) ? 0.0 : upper
    return (0.0f > upper) ? 0.0f : upper;
}
REIMPL_REPLACE(0x140498fd0, Remaining_Ratio_Clamped);

}  // namespace

namespace leaf {

// Entry point for other groups (0x14041cf50 is registered above).
bool Ptr_A8_Field_1f0_Equals(std::uint64_t value, void* obj) {
    return ::Ptr_A8_Field_1f0_Equals(value, obj);
}

}  // namespace leaf

namespace leaf {

// Entry point for other groups (0x140498fd0 is registered above).
float Remaining_Ratio_Clamped(void* self) {
    return ::Remaining_Ratio_Clamped(self);
}

}  // namespace leaf

namespace leaf {
void* Find_Ptr_Matching_Value(void* self, std::int32_t value) { return ::Find_Ptr_Matching_Value(self, value); }
bool Vec104_Count_Is_One(void* self) { return ::Vec104_Count_Is_One(self); }
bool Entry58_Matches_Info_C(void* self, void* a, void* b) { return ::Entry58_Matches_Info_C(self, a, b); }
}
namespace leaf { bool Check_Global_Chain_Flags() { return ::Check_Global_Chain_Flags(); } }  // 0x14042a720

namespace leaf { void Normalize_Vec2_Fast_Entry(float* value) { Normalize_Vec2_Fast(value); } }  // 0x140417490

namespace leaf {
void* Find_Entry12_For_Key(void* self, void* key) { return ::Find_Entry12_For_Key(self, key); }
}

namespace leaf {
void* Zero_Record13_Return_Self_Entry(void* self) { return ::Zero_Record13_Return_Self(self); }
void Zero_Record13_Entry(void* self) { ::Zero_Record13(self); }
}


namespace engine::pathfinding {
bool Push_Search_Queue_Node(void* heap,void* node) {
    return ::Keyed_Heap_Push(heap,node);
}
}

namespace leaf {std::uint32_t Production_Group_Count_AE(void* self,std::int32_t group){return ::Range_Count_Index_2_3(self,group);}}
