#include "game/application/tactical_controls.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/modes/fogged_models.hpp"
// Leaf group an: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/event.hpp"
#include "game/events/ev_b/retreat_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"

namespace {

// Element of the 52-byte record vectors used by several routines below.
constexpr std::uintptr_t kRecord52Size = 0x34;

struct Record52Vector {
    std::uint8_t* Begin_0;
    std::uint8_t* End_8;
};
static_assert(offsetof(Record52Vector, End_8) == 0x8);

// Number of 52-byte records between begin and end (signed division, as in the
// original).
std::int64_t Record52_Count(const Record52Vector* vec) {
    const auto bytes = static_cast<std::int64_t>(
        reinterpret_cast<std::uintptr_t>(vec->End_8) -
        reinterpret_cast<std::uintptr_t>(vec->Begin_0));
    return bytes / static_cast<std::int64_t>(kRecord52Size);
}

// ---- 0x1404ec5f0 ------------------------------------------------------------
// Original name unknown. When both pointers at +0x10 and +0x18 are set, calls
// 0x1404eae10 on the object and clears both pointers.
struct PtrPair_10_18 {
    std::uint8_t Pad0[0x10];
    void* Ptr_10;
    void* Ptr_18;
};
static_assert(offsetof(PtrPair_10_18, Ptr_10) == 0x10);
static_assert(offsetof(PtrPair_10_18, Ptr_18) == 0x18);

void Release_Pointer_Pair(void* self) {engine::modes::fog::Release(self);}
REIMPL_REPLACE(0x1404ec5f0, Release_Pointer_Pair);

// ---- 0x1404f2fb0 ------------------------------------------------------------
// Original name unknown. Resets two sub-objects (at +0x0 and +0x40) through
// 0x1404f3290, then zeroes the qword at +0x80 and sets the qword at +0xa0 to -1.
struct ResetPair_80_a0 {
    std::uint8_t Pad0[0x80];
    std::int64_t Value_80;
    std::uint8_t Pad88[0x18];
    std::int64_t Value_a0;
};
static_assert(offsetof(ResetPair_80_a0, Value_80) == 0x80);
static_assert(offsetof(ResetPair_80_a0, Value_a0) == 0xa0);

void Reset_Two_Sub_Objects(void* self) {
    leaf::Clear_Persistent_Units_RG(self);
    leaf::Clear_Persistent_Units_RG(static_cast<std::uint8_t*>(self) + 0x40);
    auto* obj = static_cast<ResetPair_80_a0*>(self);
    obj->Value_80 = 0;
    obj->Value_a0 = -1;
}
REIMPL_REPLACE(0x1404f2fb0, Reset_Two_Sub_Objects);

// ---- 0x14050b2f0 ------------------------------------------------------------
// Original name unknown. Runs 0x14050c550 on the id (its out-parameter is the
// id itself, which is then looked up). Returns true when the owner found for
// the id (global 0x140a16fd0) has a flag at +0x68 -> +0x10b equal to 1;
// otherwise returns bit 14 of the 0x14050c550 result.
struct OwnerFlagHolder {
    std::uint8_t Pad0[0x68];
    void* Ptr_68;
};
static_assert(offsetof(OwnerFlagHolder, Ptr_68) == 0x68);

struct OwnerFlagTarget {
    std::uint8_t Pad0[0x10b];
    std::uint8_t Flag_10b;
};
static_assert(offsetof(OwnerFlagTarget, Flag_10b) == 0x10b);

struct ObjB8 {
    std::uint8_t Pad0[0xb8];
    void* Ptr_b8;
};
static_assert(offsetof(ObjB8, Ptr_b8) == 0xb8);

struct ObjB8Target {
    std::uint8_t Pad0[0x2f4];
    std::int32_t Int_2f4;
};
static_assert(offsetof(ObjB8Target, Int_2f4) == 0x2f4);

bool Check_Id_Owner_Flag(void* self, std::int32_t id) {
    std::int32_t value = id;
    const std::uint32_t flags = static_cast<std::uint32_t>(leaf::Get_Player_Visibility_NT(self, &value));
    if (self != nullptr) {
        auto* obj = static_cast<ObjB8*>(self);
        if (obj->Ptr_b8 != nullptr &&
            static_cast<ObjB8Target*>(obj->Ptr_b8)->Int_2f4 != -1) {
            // The id is re-read after 0x14050c550, which may have changed it.
            void* owner = collision::Find_Owner_By_Index(collision::Owner_Manager(), value);
            if (owner != nullptr) {
                auto* holder = static_cast<OwnerFlagHolder*>(owner);
                if (holder->Ptr_68 != nullptr &&
                    static_cast<OwnerFlagTarget*>(holder->Ptr_68)->Flag_10b == 1) {
                    return true;
                }
            }
        }
    }
    return ((flags >> 14) & 1u) != 0;
}
REIMPL_REPLACE(0x14050b2f0, Check_Id_Owner_Flag);

// ---- 0x14050b820 ------------------------------------------------------------
// Original name unknown. Runs 0x14050c550 on the id and returns bit 17 of its
// result.
bool Check_Id_Bit17(void* self, std::int32_t id) {
    std::int32_t value = id;
    const std::uint32_t flags = static_cast<std::uint32_t>(leaf::Get_Player_Visibility_NT(self, &value));
    return ((flags >> 0x11) & 1u) != 0;
}
REIMPL_REPLACE(0x14050b820, Check_Id_Bit17);

// ---- 0x140512c10 ------------------------------------------------------------
// Returns the name of an event type. The table at 0x14087bdb0 has 61 entries of
// 16 bytes: an int32 event type at +0 and a name pointer at +8. Unknown types
// give "UNKNOWN EVENT TYPE" (the string at 0x14087c730).
const char* Event_Type_Name(std::int32_t event_type) {
    constexpr std::uintptr_t kTableBegin = 0x14087bdb0;
    constexpr std::uintptr_t kTableEnd = 0x14087c180;
    for (std::uintptr_t entry = kTableBegin; entry < kTableEnd; entry += 0x10) {
        if (*reimpl::at<std::int32_t>(entry) == event_type) {
            return *reimpl::at<const char*>(entry + 8);
        }
    }
    return reimpl::at<const char>(0x14087c730);
}
REIMPL_REPLACE(0x140512c10, Event_Type_Name);

// ---- 0x1405237b0 ------------------------------------------------------------
// Original name unknown. Returns false for a null object (second argument).
// When the field at +0x24 is not -1 and the limit at +0x28 is positive, the
// value 0x140281740(object, field at +0x24) is stored to *out when out is not
// null and the result is true when it reaches the limit. Otherwise true.
struct LimitedSlot {
    std::uint8_t Pad0[0x24];
    std::int32_t Slot_24;
    std::int32_t Limit_28;
};
static_assert(offsetof(LimitedSlot, Slot_24) == 0x24);
static_assert(offsetof(LimitedSlot, Limit_28) == 0x28);

bool Lookup_Slot_And_Check_Limit(void* self, void* object, std::int32_t* out) {
    if (object == nullptr) {
        return false;
    }
    auto* obj = static_cast<LimitedSlot*>(self);
    if (obj->Slot_24 != -1 && obj->Limit_28 > 0) {
        // 0x140281740 takes the slot index in edx (the field at +0x24) and
        // returns 0 for indices above 7.
        const std::int32_t value =
            static_cast<std::int32_t>(leaf::Get_Dword_Entry_Or_Zero(object, obj->Slot_24));
        if (out != nullptr) {
            *out = value;
        }
        return obj->Limit_28 <= value;
    }
    return true;
}
REIMPL_REPLACE(0x1405237b0, Lookup_Slot_And_Check_Limit);

// ---- 0x14054fc40 ------------------------------------------------------------
// Original name unknown. Returns the address of record `index` of the 52-byte
// record vector (begin at +0, end at +8), or the global dummy record at
// 0x140a43ac8 when the index is out of range.
void* Record52_At_Or_Dummy(void* self, std::uint32_t index) {
    auto* vec = static_cast<Record52Vector*>(self);
    if (static_cast<std::uint64_t>(index) <
        static_cast<std::uint64_t>(Record52_Count(vec))) {
        return vec->Begin_0 + static_cast<std::uintptr_t>(index) * kRecord52Size;
    }
    return reimpl::at<void>(0x140a43ac8);
}
REIMPL_REPLACE(0x14054fc40, Record52_At_Or_Dummy);

// ---- 0x14054feb0 ------------------------------------------------------------
// Original name unknown. Copies the first 8 bytes of record `index` (an int32
// at +0 and a float at +4) into out and returns out. For an out-of-range index
// the qword at out is set to zero instead.
// The same 8-byte head layout is used for the record and the output pair.
struct Record52Head {
    std::int32_t Int_0;
    float Float_4;
};
static_assert(offsetof(Record52Head, Float_4) == 4);
static_assert(sizeof(Record52Head) == 8);

void* Copy_Record52_Head(void* self, void* out, std::uint32_t index) {
    auto* vec = static_cast<Record52Vector*>(self);
    if (static_cast<std::uint64_t>(index) <
        static_cast<std::uint64_t>(Record52_Count(vec))) {
        const auto* record = reinterpret_cast<const Record52Head*>(
            vec->Begin_0 + static_cast<std::uintptr_t>(index) * kRecord52Size);
        auto* pair = static_cast<Record52Head*>(out);
        pair->Int_0 = record->Int_0;
        pair->Float_4 = record->Float_4;
        return out;
    }
    *static_cast<std::uint64_t*>(out) = 0;
    return out;
}
REIMPL_REPLACE(0x14054feb0, Copy_Record52_Head);

// ---- 0x140550670 ------------------------------------------------------------
// Original name unknown. Removes record `index` from the 52-byte record vector
// by moving the records after it down one slot (0x14040aef0 is Copy_Records52:
// first, last, dest), then shrinks the end pointer by one record. Does nothing
// when the index is out of range.
void Erase_Record52_At(void* self, std::uint32_t index) {
    auto* vec = static_cast<Record52Vector*>(self);
    if (static_cast<std::uint64_t>(index) <
        static_cast<std::uint64_t>(Record52_Count(vec))) {
        std::uint8_t* elem = vec->Begin_0 + static_cast<std::uintptr_t>(index) * kRecord52Size;
        // Copy_Records52 (0x14040aef0, recovered in leaf_ae): copies the 13
        // dwords of each record from [first, last) to dest, in order.
        const std::uint8_t* first = elem + kRecord52Size;
        for (std::uint8_t* dest = elem; first != vec->End_8;
             first += kRecord52Size, dest += kRecord52Size) {
            for (std::size_t i = 0; i < 13; ++i) {
                reinterpret_cast<std::uint32_t*>(dest)[i] =
                    reinterpret_cast<const std::uint32_t*>(first)[i];
            }
        }
        vec->End_8 -= kRecord52Size;
    }
}
REIMPL_REPLACE(0x140550670, Erase_Record52_At);

// ---- 0x140565de0 ------------------------------------------------------------
// Original name unknown. When the pending record at +0xf0 of the object at
// +0x28 has a non-null pointer at +0x148 and a non-zero int at +0x150, and the
// object at +0x100 of that owner is set, calls 0x14037b8a0 (object+8, the int,
// the pointer, 0, and the pointer at +0x10 as a stack argument). If it accepts,
// the pending record is cleared: +0x154 = -1, +0x148 = 0, +0x150 = 0.
struct PendingRecord {
    std::uint8_t Pad0[0x10];
    void* Ptr_10;
    std::uint8_t Pad18[0x130];
    void* Ptr_148;
    std::int32_t Int_150;
    std::int32_t Int_154;
};
static_assert(offsetof(PendingRecord, Ptr_10) == 0x10);
static_assert(offsetof(PendingRecord, Ptr_148) == 0x148);
static_assert(offsetof(PendingRecord, Int_150) == 0x150);
static_assert(offsetof(PendingRecord, Int_154) == 0x154);

struct PendingOwner {
    std::uint8_t Pad0[0xf0];
    PendingRecord* Pending_f0;
    std::uint8_t Pad_f8[0x8];
    void* Obj_100;
};
static_assert(offsetof(PendingOwner, Pending_f0) == 0xf0);
static_assert(offsetof(PendingOwner, Obj_100) == 0x100);

struct PendingHolder {
    std::uint8_t Pad0[0x28];
    PendingOwner* Owner_28;
};
static_assert(offsetof(PendingHolder, Owner_28) == 0x28);

void Clear_Pending_Record(void* self) {
    auto* holder = static_cast<PendingHolder*>(self);
    PendingRecord* pending = holder->Owner_28->Pending_f0;
    if (pending == nullptr || pending->Ptr_148 == nullptr || pending->Int_150 == 0) {
        return;
    }
    void* owner_obj = holder->Owner_28->Obj_100;
    if (owner_obj == nullptr) {
        return;
    }
    engine::application::Observe_Ion_Pending("consume",holder->Owner_28,pending);
    const bool accepted = static_cast<std::uint8_t>(leaf::Execute_Ability_By_Id_ZH(static_cast<std::uint8_t*>(owner_obj) + 8, pending->Int_150,
        pending->Ptr_148, std::uint8_t{0}, pending->Ptr_10)) != 0;
    if (accepted) {
        pending->Int_154 = -1;
        pending->Ptr_148 = nullptr;
        pending->Int_150 = 0;
    }
}
REIMPL_REPLACE(0x140565de0, Clear_Pending_Record);

// ---- 0x140568df0 ------------------------------------------------------------
// Original name unknown. Stores the float argument at +0x158 of the object at
// +0xf0 of the object at +0x28, when that object exists.
struct FloatTarget158 {
    std::uint8_t Pad0[0x158];
    float Value_158;
};
static_assert(offsetof(FloatTarget158, Value_158) == 0x158);

struct FloatHolderF0 {
    std::uint8_t Pad0[0xf0];
    FloatTarget158* Target_f0;
};
static_assert(offsetof(FloatHolderF0, Target_f0) == 0xf0);

struct FloatHolder28 {
    std::uint8_t Pad0[0x28];
    FloatHolderF0* Holder_28;
};
static_assert(offsetof(FloatHolder28, Holder_28) == 0x28);

void Set_Float_158_Of_Sub(void* self, float value) {
    FloatTarget158* target = static_cast<FloatHolder28*>(self)->Holder_28->Target_f0;
    if (target != nullptr) {
        target->Value_158 = value;
    }
}
REIMPL_REPLACE(0x140568df0, Set_Float_158_Of_Sub);

// ---- 0x1405a17d0 ------------------------------------------------------------
// Original name unknown. Calls 0x1405a17f0 on the object, then clears the byte
// at +0x164.
struct FlagObj164 {
    std::uint8_t Pad0[0x164];
    std::uint8_t Flag_164;
};
static_assert(offsetof(FlagObj164, Flag_164) == 0x164);

void Reset_Flag_164(void* self) {
    leaf::Clear_Path_Attachments_PN(self);
    static_cast<FlagObj164*>(self)->Flag_164 = 0;
}
REIMPL_REPLACE(0x1405a17d0, Reset_Flag_164);

// ---- 0x1405b0160 ------------------------------------------------------------
// Original name unknown. Returns the int32 at +0x118 when the flag argument is
// non-zero, otherwise the int32 at +0x58.
struct IntPair58_118 {
    std::uint8_t Pad0[0x58];
    std::int32_t Int_58;
    std::uint8_t Pad5c[0xbc];
    std::int32_t Int_118;
};
static_assert(offsetof(IntPair58_118, Int_58) == 0x58);
static_assert(offsetof(IntPair58_118, Int_118) == 0x118);

std::int32_t Select_Int_58_Or_118(void* self, std::uint8_t use_118) {
    auto* obj = static_cast<IntPair58_118*>(self);
    return use_118 != 0 ? obj->Int_118 : obj->Int_58;
}
REIMPL_REPLACE(0x1405b0160, Select_Int_58_Or_118);

// ---- 0x1405c5dc0 ------------------------------------------------------------
// Original name unknown. Sets the int32 at +0x60 to the last index (record
// count minus one) of the 52-byte record vector at +0x18 (begin) and +0x20
// (end). Leaves it alone when the count is zero.
struct RecordCountObj {
    std::uint8_t Pad0[0x18];
    std::uint8_t* Begin_18;
    std::uint8_t* End_20;
    std::uint8_t Pad28[0x38];
    std::int32_t Last_60;
};
static_assert(offsetof(RecordCountObj, Begin_18) == 0x18);
static_assert(offsetof(RecordCountObj, End_20) == 0x20);
static_assert(offsetof(RecordCountObj, Last_60) == 0x60);

void Set_Last_Record_Index(void* self) {
    auto* obj = static_cast<RecordCountObj*>(self);
    const Record52Vector vec{obj->Begin_18, obj->End_20};
    // The original takes the low 32 bits of the count.
    const auto count = static_cast<std::int32_t>(Record52_Count(&vec));
    if (count != 0) {
        obj->Last_60 = count - 1;
    }
}
REIMPL_REPLACE(0x1405c5dc0, Set_Last_Record_Index);

// ---- 0x1405c7900 ------------------------------------------------------------
// Original name unknown. Searches the qword pointer list at +0x40 (end at
// +0x48) for the value and returns true when it is found.
struct QwordList {
    std::uint8_t Pad0[0x40];
    std::uint64_t* Begin_40;
    std::uint64_t* End_48;
};
static_assert(offsetof(QwordList, Begin_40) == 0x40);
static_assert(offsetof(QwordList, End_48) == 0x48);

bool Qword_List_Contains(void* self, std::uint64_t value) {
    auto* list = static_cast<QwordList*>(self);
    std::uint64_t* it = list->Begin_40;
    std::uint64_t* end = list->End_48;
    for (; it != end; ++it) {
        if (*it == value) {
            break;
        }
    }
    return it != end;
}
REIMPL_REPLACE(0x1405c7900, Qword_List_Contains);

// ---- 0x140532570 ------------------------------------------------------------
// RetreatEventClass constructor (RTTI-confirmed vtable 0x140890ef8). Runs the
// ScheduledEventClass base constructor 0x140512c50, installs the vtable, sets
// the event type 0x16 (22) at +0x20 and PlayerID -1 at +0x24, clears Mode at
// +0x48, and returns the object.
struct RetreatEventRaw {
    std::uint8_t Pad0[0x20];
    std::int32_t Type_20;
    std::int32_t PlayerId_24;
    std::uint8_t Pad28[0x20];
    std::uint8_t Mode_48;
};
static_assert(offsetof(RetreatEventRaw, Type_20) == 0x20);
static_assert(offsetof(RetreatEventRaw, PlayerId_24) == 0x24);
static_assert(offsetof(RetreatEventRaw, Mode_48) == 0x48);

void* Construct_Retreat_Event(void* self) {
    // Preserve the scheduled base and raw layout through its native C++ owner.
    // Both this real UI allocation path and the factory now share one lifetime.
    return new (self) RetreatEventClass();
}
REIMPL_REPLACE(0x140532570, Construct_Retreat_Event);

}  // namespace

namespace leaf {

// Entry point for other groups (0x140532570 is registered above).
void* Construct_Retreat_Event(void* self) {
    return ::Construct_Retreat_Event(self);
}

}  // namespace leaf
namespace leaf { void Reset_Two_Sub_Objects_Entry(void* self) { Reset_Two_Sub_Objects(self); } }  // 0x1404f2fb0
namespace leaf { bool Qword_List_Contains_Entry(void* self, std::uint64_t value) { return Qword_List_Contains(self, value); } }  // 0x1405c7900
namespace leaf { void Set_Float_158_Of_Sub_Entry(void* self, float value) { ::Set_Float_158_Of_Sub(self, value); } }  // 0x140568df0
namespace leaf { void* Copy_Record52_Head_MD_Entry(void* self, void* out, std::uint32_t index) { return ::Copy_Record52_Head(self, out, index); } }  // 0x14054feb0
namespace leaf { void Clear_Pending_Record_Entry(void* self) { ::Clear_Pending_Record(self); } }  // Existing 0x140565de0 owner.

namespace leaf {
std::int32_t Select_Int_58_Or_118_Entry(void* self, std::uint8_t use_118) {
    return ::Select_Int_58_Or_118(self, use_118);
}
}  // namespace leaf

void behaviors::Set_Locomotor_Path_To_Last(void* path){::Set_Last_Record_Index(path);}

namespace leaf {bool Object_Has_Owner_Visibility_Flag_AN(void* self,std::int32_t id){return ::Check_Id_Owner_Flag(self,id);}}

namespace leaf {bool Object_Has_Visibility_Bit17_AN(void* self,std::int32_t id){return ::Check_Id_Bit17(self,id);}}
