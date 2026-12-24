#include "game/events/ev_b/facing_event.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/leaf/leaf_bc/leaf_api_bc.hpp"
#include "game/ui/tooltip.hpp"
#include "game/events/queue.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/asset_manager_state.hpp"
// Leaf group bc: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. The routine at
// 0x14040bb70 (vector teardown with an inlined STL deallocation tail) is not
// reproduced; see the group report.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/events/event.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"

namespace {

// Signed byte difference of two pointers (the original subtracts, then
// divides or shifts as signed 64-bit values).
std::int64_t Byte_Diff(const void* end, const void* begin) {
    return static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(end) -
                                     reinterpret_cast<std::uintptr_t>(begin));
}

// ---- layouts ----------------------------------------------------------------

// Object reached through a pointer at +0xb8 of another object. Only the fields
// the group reads are named.
struct SubB8 {
    std::uint8_t Pad0[0x130];
    std::int32_t Count_130;
    std::uint8_t Pad134[0x14];
    std::int32_t Count_148;
    std::uint8_t Pad14c[0x14];
    std::int32_t Value_160;
    std::uint8_t Pad164[0x14];
    std::int32_t Value_178;
    std::uint8_t Pad17c[0x9c];
    std::uint64_t Value_218;
    std::uint8_t Pad220[0xa9];
    std::uint8_t Flag_2c9;
};
static_assert(offsetof(SubB8, Count_130) == 0x130);
static_assert(offsetof(SubB8, Count_148) == 0x148);
static_assert(offsetof(SubB8, Value_160) == 0x160);
static_assert(offsetof(SubB8, Value_178) == 0x178);
static_assert(offsetof(SubB8, Value_218) == 0x218);
static_assert(offsetof(SubB8, Flag_2c9) == 0x2c9);

struct ObjB8 {
    std::uint8_t Pad0[0xb8];
    SubB8* Sub_b8;
};
static_assert(offsetof(ObjB8, Sub_b8) == 0xb8);

// Holder of an ObjB8 pointer at +0x28.
struct HolderObj28 {
    std::uint8_t Pad0[0x28];
    ObjB8* Obj_28;
};
static_assert(offsetof(HolderObj28, Obj_28) == 0x28);

// Sub object holding a float at +0x88.
struct SubFloat88 {
    std::uint8_t Pad0[0x88];
    float Value_88;
};
static_assert(offsetof(SubFloat88, Value_88) == 0x88);

// Object with a sub object pointer at +0x110.
struct Obj110 {
    std::uint8_t Pad0[0x110];
    SubFloat88* Sub_110;
};
static_assert(offsetof(Obj110, Sub_110) == 0x110);

struct HolderObj110 {
    std::uint8_t Pad0[0x28];
    Obj110* Obj_28;
};
static_assert(offsetof(HolderObj110, Obj_28) == 0x28);

// Owner with two object pointers at +0xc0 and +0xc8.
struct Owner_C0 {
    std::uint8_t Pad0[0xc0];
    void* Obj_c0;
    void* Obj_c8;
};
static_assert(offsetof(Owner_C0, Obj_c8) == 0xc8);

// Owner with a flag at +0x35.
struct Owner35 {
    std::uint8_t Pad0[0x35];
    std::uint8_t Flag_35;
};
static_assert(offsetof(Owner35, Flag_35) == 0x35);

// Owner with a dword at +8 copied to +0x14 when the pointer at +0x18 is set.
struct Pair_8_14_18 {
    std::uint8_t Pad0[8];
    std::int32_t Value_8;
    std::uint8_t Pad_c[8];
    std::int32_t Out_14;
    void* Ptr_18;
};
static_assert(offsetof(Pair_8_14_18, Value_8) == 0x8);
static_assert(offsetof(Pair_8_14_18, Out_14) == 0x14);
static_assert(offsetof(Pair_8_14_18, Ptr_18) == 0x18);

// Large owner: flag bytes and pointers used by the busy check.
struct Busy_Owner {
    std::uint8_t Pad0[0x28e0];
    void* Ptr_28e0;
    std::uint8_t Pad28e8[0x20];
    void* Ptr_2908;
    std::uint8_t Pad2910[0x20];
    void* Ptr_2930;
    std::uint8_t Pad2938[0xfc];
    std::uint8_t Flag_2a34;
    std::uint8_t Pad2a35[0xd3];
    std::uint8_t Flag_2b08;
    std::uint8_t Pad2b09[0x4f];
    std::uint8_t Flag_2b58;
    std::uint8_t Pad2b59[0x17];
    std::uint8_t Flag_2b70;
};
static_assert(offsetof(Busy_Owner, Ptr_28e0) == 0x28e0);
static_assert(offsetof(Busy_Owner, Ptr_2908) == 0x2908);
static_assert(offsetof(Busy_Owner, Ptr_2930) == 0x2930);
static_assert(offsetof(Busy_Owner, Flag_2a34) == 0x2a34);
static_assert(offsetof(Busy_Owner, Flag_2b08) == 0x2b08);
static_assert(offsetof(Busy_Owner, Flag_2b58) == 0x2b58);
static_assert(offsetof(Busy_Owner, Flag_2b70) == 0x2b70);

// Owner with an identity map at +0x348. Its sentinel (+0x350) is the list head
// and each node's value (+0x18) is the payload pointer.
struct Payload_List_Owner {
    std::uint8_t Pad0[0x348];
    foundation::IdentityMap Map_348;
};
static_assert(offsetof(Payload_List_Owner, Map_348) == 0x348);
static_assert(offsetof(foundation::IdentityMap, sentinel) == 0x8);

// Owner with a pointer at +0x2150.
struct Owner_2150 {
    std::uint8_t Pad0[0x2150];
    void* Ptr_2150;
};
static_assert(offsetof(Owner_2150, Ptr_2150) == 0x2150);

// 0x188-byte record whose first qword is an object pointer.
struct Record188 {
    void* Object_0;
    std::uint8_t Pad8[0x180];
};
static_assert(sizeof(Record188) == 0x188);

struct Owner_De0 {
    std::uint8_t Pad0[0xde0];
    Record188* Records_de0;
    std::int32_t Count_de8;
};
static_assert(offsetof(Owner_De0, Records_de0) == 0xde0);
static_assert(offsetof(Owner_De0, Count_de8) == 0xde8);

// Vector of object pointers (8-byte elements).
struct Object_Vector {
    void** Begin_0;
    void** End_8;
};
static_assert(offsetof(Object_Vector, End_8) == 0x8);

// Handle record of 0x1e bytes: a qword value, two zero qwords, then flag bytes.
struct Handle_Record {
    std::uint64_t Value_0;
    std::uint64_t Zero_8;
    std::uint64_t Zero_10;
    std::uint32_t Bytes_18;
    std::uint16_t Word_1c;
};
static_assert(offsetof(Handle_Record, Zero_8) == 0x8);
static_assert(offsetof(Handle_Record, Zero_10) == 0x10);
static_assert(offsetof(Handle_Record, Bytes_18) == 0x18);
static_assert(offsetof(Handle_Record, Word_1c) == 0x1c);

// Ring of 0x18-byte records with a next index at +0xb0.
struct Record24_Ring {
    std::uint8_t Pad0[0x98];
    std::uint8_t* Begin_98;
    std::uint8_t* End_a0;
    std::uint8_t Pad_a8[0x8];
    std::uint32_t Next_b0;
};
static_assert(offsetof(Record24_Ring, Begin_98) == 0x98);
static_assert(offsetof(Record24_Ring, End_a0) == 0xa0);
static_assert(offsetof(Record24_Ring, Next_b0) == 0xb0);

// Three qwords (0x18 bytes).
struct Triple_Qword {
    std::uint64_t Word[3];
};
static_assert(sizeof(Triple_Qword) == 0x18);

// Owner with a pointer array at +0x30 and a count at +0x38.
struct Pointer_Array_Owner {
    std::uint8_t Pad0[0x30];
    void** Items_30;
    std::int32_t Count_38;
};
static_assert(offsetof(Pointer_Array_Owner, Items_30) == 0x30);
static_assert(offsetof(Pointer_Array_Owner, Count_38) == 0x38);

// Event subclass layouts for the two constructors.
struct SpecialWeaponFire {
    std::uint8_t Pad0[0x20];
    std::int32_t Type_20;
    std::uint8_t Pad24[0x24];
    std::int32_t Mask_48;
    std::int32_t Mask_4c;
    std::int32_t Field_50;
};
static_assert(offsetof(SpecialWeaponFire, Type_20) == 0x20);
static_assert(offsetof(SpecialWeaponFire, Mask_48) == 0x48);
static_assert(offsetof(SpecialWeaponFire, Mask_4c) == 0x4c);
static_assert(offsetof(SpecialWeaponFire, Field_50) == 0x50);

// Vector of 0x34-byte elements (leaf_h::ToolTipInfo): end at +8, capacity end
// at +0x10.
struct ToolTipVector {
    std::uint8_t Pad0[0x8];
    std::uint8_t* End_8;
    std::uint8_t* Cap_10;
};
static_assert(offsetof(ToolTipVector, End_8) == 0x8);
static_assert(offsetof(ToolTipVector, Cap_10) == 0x10);

// Sub object at +0x10 of an owner: a 0xa0-byte prefix, a sub object at +0xa0
// (cleared by 0x140141700, size not known), and two vectors.
struct Array_Sub {
    std::uint8_t Pad0[0xa0];
    std::uint8_t Sub_a0[0x18];
    void* Begin_b8;
    void* End_c0;
    std::uint8_t Pad_c8[0x8];
    void* Begin_d0;
    void* End_d8;
};
static_assert(offsetof(Array_Sub, Sub_a0) == 0xa0);
static_assert(offsetof(Array_Sub, Begin_b8) == 0xb8);
static_assert(offsetof(Array_Sub, End_c0) == 0xc0);
static_assert(offsetof(Array_Sub, Begin_d0) == 0xd0);
static_assert(offsetof(Array_Sub, End_d8) == 0xd8);

struct Owner_Sub10 {
    std::uint8_t Pad0[0x10];
    Array_Sub Sub_10;
    std::uint8_t Pad_f0[0xe0];
    std::int32_t Mode_1d0;
};
static_assert(offsetof(Owner_Sub10, Sub_10) == 0x10);
static_assert(offsetof(Owner_Sub10, Mode_1d0) == 0x1d0);

// Entry whose flag at +0x140 is cleared; reached through +0xf0 of an item.
struct FlagEntry {
    std::uint8_t Pad0[0x140];
    std::uint8_t Flag_140;
};
static_assert(offsetof(FlagEntry, Flag_140) == 0x140);

struct FlagItem {
    std::uint8_t Pad0[0xf0];
    FlagEntry* Entry_f0;
};
static_assert(offsetof(FlagItem, Entry_f0) == 0xf0);

// Vector of item pointers (8-byte elements).
struct FlagItem_Vector {
    FlagItem** Begin_0;
    FlagItem** End_8;
};
static_assert(offsetof(FlagItem_Vector, End_8) == 0x8);

// 0x68-byte entries with a begin pointer at +0xe8 and an end pointer at +0xf0.
struct Entry104 {
    std::uint8_t Bytes[0x68];
};
static_assert(sizeof(Entry104) == 0x68);

struct Entry_Owner {
    std::uint8_t Pad0[0xe8];
    Entry104* Begin_e8;
    Entry104* End_f0;
};
static_assert(offsetof(Entry_Owner, Begin_e8) == 0xe8);
static_assert(offsetof(Entry_Owner, End_f0) == 0xf0);

// ---- helpers ----------------------------------------------------------------

// Base constructor of the event classes below: 0x140512c50 is the recovered
// ScheduledEventClass() (game/events/event.cpp), so it is constructed directly.
void Construct_Scheduled_Base(void* self) {
    new (self) ScheduledEventClass();
}

// Constructor of 0x1405aef30 (vtable 0x1408a3a40): base constructor, the dword
// 32 at +0x20, then the vtable. Used by 0x1403c0f60 as its allocation step.
struct Scheduled_Field20 {
    std::uint8_t Pad0[0x20];
    std::int32_t Value_20;
};
static_assert(offsetof(Scheduled_Field20, Value_20) == 0x20);

void* Construct_Scheduled_Field20(void* self) {
    Construct_Scheduled_Base(self);
    static_cast<Scheduled_Field20*>(self)->Value_20 = 32;
    reimpl::use_original_vtable(self, 0x1408a3a40);
    return self;
}

// Clears the element count of the 12-byte-element vector at +0xb8 and the
// 4-byte-element vector at +0xd0 (see 0x140421fc0).
void Clear_Two_Vectors_Keep_Capacity(Array_Sub* self);

}  // namespace

// ---- 0x1403b1af0 ------------------------------------------------------------
// Original name unknown. Releases the objects at +0xc0 and +0xc8 through
// 0x140260f10 (the lock global 0x140b0a130 is the first argument, the object
// the second), then clears both pointers.
namespace {
void Release_Objects_C0_C8(Owner_C0* self) {engine::ui::Release_Tooltip_Fonts(self);}

REIMPL_REPLACE(0x1403b1af0, Release_Objects_C0_C8);
}  // namespace

// ---- 0x1403b74c0 ------------------------------------------------------------
// Original name unknown. Walks the identity map's node ring (sentinel at
// +0x350). Each node's value (+0x18) is taken as a pointer and, when non-null,
// destroyed through 0x140526d00 and freed with size 0x2f8. The value is then
// cleared. The original tail-jumps to 0x1400db9f0, which is
// foundation::clear_identity_map.
namespace {
}  // namespace

// ---- 0x1403c0f60 ------------------------------------------------------------
// Original name unknown. When the flag at +0x35 is clear, allocates a 0x48-byte
// object, constructs it with 0x1405aef30 and registers it through 0x1403b01f0
// with the global at 0x140b2ed18. A failed allocation registers null instead.
// The original tail-jumps to 0x1403b01f0; its bool result is dropped here
// because both callers (0x140061fe0, 0x1402e7e80) ignore rax.
namespace {
void Create_And_Register_Child(Owner35* self) {
    if (self->Flag_35 != 0) {
        return;
    }
    void* obj = reimpl::call<void*>(0x140769c58, std::uint64_t{0x48});
    if (obj != nullptr) {
        obj = Construct_Scheduled_Field20(obj);
        static_cast<bool>(leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), obj));
        return;
    }
    void* null_obj = nullptr;
    static_cast<bool>(leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), null_obj));
}
REIMPL_REPLACE(0x1403c0f60, Create_And_Register_Child);
}  // namespace

// ---- 0x1403c2be0 ------------------------------------------------------------
// Original name unknown. When the pointer at +0x18 is set, copies the dword at
// +8 into +0x14.
namespace {
void Copy_Value_8_To_14_If_Ptr_18(Pair_8_14_18* self) {
    if (self->Ptr_18 != nullptr) {
        self->Out_14 = self->Value_8;
    }
}
REIMPL_REPLACE(0x1403c2be0, Copy_Value_8_To_14_If_Ptr_18);
}  // namespace

// ---- 0x1403d4130 ------------------------------------------------------------
// Original name unknown. Returns true when any of seven pointer or flag fields
// of the owner is set (the busy check), false when all are clear.
namespace {
bool Any_Busy_Field_Set(Busy_Owner* self) {
    return !(self->Flag_2b58 == 0 && self->Ptr_2908 == nullptr && self->Flag_2b08 == 0 &&
             self->Ptr_28e0 == nullptr && self->Ptr_2930 == nullptr && self->Flag_2a34 == 0 &&
             self->Flag_2b70 == 0);
}
REIMPL_REPLACE(0x1403d4130, Any_Busy_Field_Set);
}  // namespace

// ---- 0x1403d4460 ------------------------------------------------------------
// Original name unknown. Looks up the entry at index 0 of the object through
// 0x14034c770 and tail-calls 0x1403d5640 with (owner, entry, owner+0x2150).
// 0x1403d5640 is void, so nothing is returned.
namespace {
void Forward_Lookup_With_Field_2150(void* self, void* obj) {
    std::uint64_t entry = leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(obj), 0);
    auto* owner = static_cast<Owner_2150*>(self);
    leaf::Issue_Transport_Orders_SS(self, reinterpret_cast<void*>(entry), owner->Ptr_2150);
}
REIMPL_REPLACE(0x1403d4460, Forward_Lookup_With_Field_2150);
}  // namespace

// ---- 0x1403d7400 ------------------------------------------------------------
// Original name unknown. The first argument is not read. Both pointers must be
// non-null. Returns true when 0x14039a230(a, id(0x140a16fd0), false) is true,
// or when 0x14050b3f0(b, -1) returns 1 and 0x1403a9760(a) is false.
namespace {
bool Pair_Check_Helper(void* /*rcx: not read by the original*/, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    std::uint32_t id = static_cast<std::uint32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
    if (static_cast<bool>(leaf::Relate_Flag_Owner_Pair_Entry(a, id, false))) {
        return true;
    }
    std::uint8_t r = static_cast<std::uint8_t>(leaf::Object_Is_Visible_To_Owner_BU(b, std::uint32_t{0xffffffffu}));
    if (r == 1 && leaf::Get_Object_Gate(a) == 0) {
        return true;
    }
    return false;
}
REIMPL_REPLACE(0x1403d7400, Pair_Check_Helper);
}  // namespace

// ---- 0x1403de970 ------------------------------------------------------------
// Original name unknown. For an index in range (0 <= index < count), takes the
// object at the record's first qword; when that object's sub object has its
// flag at +0x2c9 set, calls 0x1403de570(owner, object, false). The original
// tail-jumps there; its bool result is dropped because both callers
// (0x140346a10, 0x1403477f0) ignore rax.
namespace {
void Notify_Record_If_Flag_Set(Owner_De0* self, std::int32_t index) {
    if (index < 0 || index >= self->Count_de8) {
        return;
    }
    Record188* record = &self->Records_de0[index];
    auto* obj = static_cast<ObjB8*>(record->Object_0);
    if (obj == nullptr || obj->Sub_b8 == nullptr || obj->Sub_b8->Flag_2c9 == 0) {
        return;
    }
    static_cast<bool>(leaf::Select_Campaign_Planet_AAO(self, obj, false));
}
REIMPL_REPLACE(0x1403de970, Notify_Record_If_Flag_Set);
extern "C" void* Owned_Named_Method_1403de970() noexcept {return reinterpret_cast<void*>(&Notify_Record_If_Flag_Set);}
}  // namespace

// ---- 0x1403eefd0 ------------------------------------------------------------
// Original name unknown. Initializes a handle record: the value, two zero
// qwords, dword 0x01010101 at +0x18, word 0x0101 at +0x1c. Returns the record.
namespace {
void* Init_Handle_Record(void* self, std::uint64_t value) {
    auto* rec = static_cast<Handle_Record*>(self);
    rec->Value_0 = value;
    rec->Zero_8 = 0;
    rec->Zero_10 = 0;
    rec->Bytes_18 = 0x01010101;
    rec->Word_1c = 0x0101;
    return self;
}
REIMPL_REPLACE(0x1403eefd0, Init_Handle_Record);
}  // namespace

// ---- 0x1403ef3a0 ------------------------------------------------------------
// Original name unknown. Hands out the next 0x18-byte record of the ring: when
// the next index is below the record count (end - begin) / 0x18 (signed), the
// index is incremented and the record address returned; otherwise null.
namespace {
void* Next_Record_24_Bytes(Record24_Ring* self) {
    std::uint32_t index = self->Next_b0;
    std::int64_t count = Byte_Diff(self->End_a0, self->Begin_98) / 24;
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count)) {
        self->Next_b0 = index + 1;
        return self->Begin_98 + static_cast<std::uint64_t>(index) * 24;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1403ef3a0, Next_Record_24_Bytes);
}  // namespace

// ---- 0x1403f2890 ------------------------------------------------------------
// Original name unknown. The first argument is not read. Returns false when
// some non-null element of the object vector has a non-null sub object whose
// flag at +0x2c9 is clear; true otherwise.
namespace {
bool All_Vector_Entries_Flag_Set(void* /*rcx: not read by the original*/, Object_Vector* vec) {
    std::int64_t count = Byte_Diff(vec->End_8, vec->Begin_0) >> 3;
    std::uint32_t count32 = static_cast<std::uint32_t>(count);
    if (count32 != 0) {
        std::uint32_t i = 0;
        do {
            if (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(count)) {
                auto* obj = static_cast<ObjB8*>(vec->Begin_0[i]);
                if (obj != nullptr && obj->Sub_b8 != nullptr && obj->Sub_b8->Flag_2c9 == 0) {
                    return false;
                }
            }
            ++i;
        } while (i < count32);
    }
    return true;
}
REIMPL_REPLACE(0x1403f2890, All_Vector_Entries_Flag_Set);
}  // namespace

// ---- 0x1403f2e60 ------------------------------------------------------------
// Original name unknown. Swaps two 0x18-byte triples of qwords. Does nothing
// when both pointers are equal.
namespace {
void Swap_Triple_Qword(Triple_Qword* a, Triple_Qword* b) {
    if (a == b) {
        return;
    }
    for (int i = 0; i < 3; ++i) {
        std::uint64_t tmp = a->Word[i];
        a->Word[i] = b->Word[i];
        b->Word[i] = tmp;
    }
}
REIMPL_REPLACE(0x1403f2e60, Swap_Triple_Qword);
}  // namespace

// ---- 0x1403f8ac0 ------------------------------------------------------------
// Original name unknown. The first argument is not read. Returns the sum of
// the sub object's counts: +0x160 when the count at +0x130 is positive, plus
// +0x178 when the count at +0x148 is positive (returns int32).
namespace {
std::int32_t Sum_Sub_Counts(void* /*rcx: not read by the original*/, ObjB8* obj) {
    SubB8* sub = obj->Sub_b8;
    std::int32_t total = 0;
    if (sub->Count_130 > 0) {
        total = sub->Value_160;
    }
    if (sub->Count_148 > 0) {
        total += sub->Value_178;
    }
    return total;
}
REIMPL_REPLACE(0x1403f8ac0, Sum_Sub_Counts);
}  // namespace

// ---- 0x1403f94a0 ------------------------------------------------------------
// Original name unknown. Returns the qword at +0x218 of the sub object of the
// object at +0x28, or 0 when that sub object pointer is null.
namespace {
std::uint64_t Get_Sub_Value_218_Or_Zero(HolderObj28* self) {
    SubB8* sub = self->Obj_28->Sub_b8;
    if (sub == nullptr) {
        return 0;
    }
    return sub->Value_218;
}
REIMPL_REPLACE(0x1403f94a0, Get_Sub_Value_218_Or_Zero);
}  // namespace

// ---- 0x140404f00 ------------------------------------------------------------
// Original name unknown. Returns the float at +0x88 of the sub object (at +0x110
// of the object at +0x28). When that sub object pointer is null, returns the
// float with bit pattern 0x5d5e0b6b (about 1e18, read from the image).
namespace {
float Get_Sub_Float_88_Or_Default(HolderObj110* self) {
    SubFloat88* sub = self->Obj_28->Sub_110;
    if (sub == nullptr) {
        return 9.999999843067494e+17f;
    }
    return sub->Value_88;
}
REIMPL_REPLACE(0x140404f00, Get_Sub_Float_88_Or_Default);
}  // namespace

// ---- 0x140409130 ------------------------------------------------------------
// Original name unknown. Calls 0x1403789e0 on each pointer of the array at
// +0x30 (count at +0x38, re-read each iteration), then tail-calls 0x140143960
// with the value of the global at 0x140a62700.
namespace {
void Release_Items_Then_Global(Pointer_Array_Owner* self) {
    for (std::int32_t i = 0; i < self->Count_38; ++i) {
        leaf::Release_All_References_RG(self->Items_30[i]);
    }
    leaf::Compact_Resource_Collection_TH(*engine::graphics::Asset_Manager_Field<void*>());
}
REIMPL_REPLACE(0x140409130, Release_Items_Then_Global);
}  // namespace

// ---- 0x140409b40 ------------------------------------------------------------
// FacingEventClass (RTTI, vtable 0x140869758). Runs the ScheduledEventClass
// constructor, installs the vtable, sets the type 0x14 and zeroes two fields.
namespace {
void* Construct_Facing_Event(void* self) {
    return ::new (self) FacingEventClass();
}
REIMPL_REPLACE(0x140409b40, Construct_Facing_Event);
}  // namespace

// ---- 0x14040a130 ------------------------------------------------------------
// SpecialWeaponFireEventClass (RTTI, vtable 0x1408697d0), the out-of-line copy
// of the constructor in game/events/ev_a/special_weapon_fire_event.cpp.
namespace {
void* Construct_Special_Weapon_Fire_Event(void* self) {
    Construct_Scheduled_Base(self);
    reimpl::use_original_vtable(self, 0x1408697d0);
    auto* obj = static_cast<SpecialWeaponFire*>(self);
    obj->Mask_48 = 0x3fffff;
    obj->Mask_4c = 0x3fffff;
    obj->Field_50 = -1;
    obj->Type_20 = 0x19;
    return self;
}
REIMPL_REPLACE(0x14040a130, Construct_Special_Weapon_Fire_Event);
}  // namespace

// 0x14040bb70 is not reproduced: it is the teardown of a 0x30-byte object with
// an inlined std::vector whose element type is unknown, and its deallocation
// tail (aligned-block header check, 0x1407711cc) is STL internal code.

// ---- 0x14040ed70 ------------------------------------------------------------
// Original name unknown. Builds a 0x34-byte tooltip entry from the 12-byte
// source (rdx) with a zero 12-byte key (0x14054e4a0). If the vector's end
// (+8) is not its capacity (+0x10), assigns into the end slot (0x14054e450) and
// advances the end by 0x34; otherwise inserts at the end (0x14040b910).
namespace {
void Append_ToolTip_Info(void* self, const std::uint32_t* src) {
    std::uint32_t key[3] = {0, 0, 0};
    leaf_h::Record52 built{};
    leaf_h::Construct_Record52(&built, src, key);
    auto* vec = static_cast<ToolTipVector*>(self);
    auto* built_info = reinterpret_cast<const leaf_h::ToolTipInfo*>(&built);
    if (vec->End_8 != vec->Cap_10) {
        leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(vec->End_8), built_info);
        vec->End_8 = vec->End_8 + sizeof(leaf_h::ToolTipInfo);
        return;
    }
    static_cast<void*>(leaf::Insert_Record52_SZ(self, static_cast<void*>(vec->End_8), &built));
}
REIMPL_REPLACE(0x14040ed70, Append_ToolTip_Info);
}  // namespace

// ---- 0x140419ee0 ------------------------------------------------------------
// Original name unknown. Clears the two vectors of the sub object at +0x10
// (0x140421fc0), runs 0x1404100b0 on the same sub object, then sets the mode at
// +0x1d0 to 3.
namespace {
void Reset_Sub_Vectors_Set_Mode_3(Owner_Sub10* self) {
    Clear_Two_Vectors_Keep_Capacity(&self->Sub_10);
    leaf::Append_Empty_Parallel_Records_UA(&self->Sub_10);
    self->Mode_1d0 = 3;
}
REIMPL_REPLACE(0x140419ee0, Reset_Sub_Vectors_Set_Mode_3);
}  // namespace

namespace leaf {
void Reset_Sub_Vectors_Set_Mode_3_BC(void* self) {
    ::Reset_Sub_Vectors_Set_Mode_3(static_cast<Owner_Sub10*>(self));
}
}  // namespace leaf

// ---- 0x14041b170 ------------------------------------------------------------
// Original name unknown. Gets two floats from 0x140371be0 and a value from
// 0x140371b10 (the object at self), then writes (a * 2) / 20 + value and
// (b * 2) / 20 + value. A null object writes zero to both outputs first; the
// original then continues with the same calls.
namespace {
void Scaled_Pair_Plus_Value(void* self, float* out1, float* out2) {
    if (self == nullptr) {
        *out1 = 0.0f;
        *out2 = 0.0f;
    }
    float a = 0.0f;
    float b = 0.0f;
    leaf::Get_Type_Dimensions_YX(self, &a, &b);
    float value = static_cast<float>(tiny::Get_Float_Field<0x16d4>(self));
    *out1 = (a * 2.0f) / 20.0f + value;
    *out2 = (b * 2.0f) / 20.0f + value;
}
REIMPL_REPLACE(0x14041b170, Scaled_Pair_Plus_Value);
}  // namespace

// ---- 0x140421fc0 ------------------------------------------------------------
// Original name unknown. Calls 0x140141700 on the sub object at +0xa0 (flag 0).
// Then sets the end of the 12-byte-element vector at +0xb8 to its begin when
// they differ (count nonzero), and the end of the 4-byte-element vector at +0xd0
// to its begin when that vector is not empty.
namespace {
void Clear_Two_Vectors_Keep_Capacity(Array_Sub* self) {
    leaf::Resize_Uninitialized_Triples_SV(static_cast<void*>(self->Sub_a0), std::uint64_t{0});
    if (Byte_Diff(self->End_c0, self->Begin_b8) / 12 != 0) {
        self->End_c0 = self->Begin_b8;
    }
    if ((Byte_Diff(self->End_d8, self->Begin_d0) >> 2) != 0) {
        self->End_d8 = self->Begin_d0;
    }
}
REIMPL_REPLACE(0x140421fc0, Clear_Two_Vectors_Keep_Capacity);
}  // namespace
namespace leaf {
void Clear_Two_Vectors_Keep_Capacity_BC(void* self) {
    Clear_Two_Vectors_Keep_Capacity(static_cast<Array_Sub*>(self));
}
}

// ---- 0x1404220d0 ------------------------------------------------------------
// Original name unknown. For every item of the vector (begin +0, end +8) that is
// non-null and has an entry at +0xf0 that is non-null, clears the entry's flag
// at +0x140.
namespace {
void Clear_Entry_Flags_140(FlagItem_Vector* self) {
    std::int64_t count = Byte_Diff(self->End_8, self->Begin_0) >> 3;
    if (static_cast<std::int32_t>(count) != 0) {
        std::uint32_t count32 = static_cast<std::uint32_t>(count);
        std::uint32_t i = 0;
        do {
            if (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(count)) {
                FlagItem* item = self->Begin_0[i];
                if (item != nullptr && item->Entry_f0 != nullptr) {
                    item->Entry_f0->Flag_140 = 0;
                }
            }
            ++i;
        } while (i < count32);
    }
}
REIMPL_REPLACE(0x1404220d0, Clear_Entry_Flags_140);
}  // namespace
namespace leaf {
void Clear_Entry_Flags_140_BC(void* self) {
    Clear_Entry_Flags_140(static_cast<FlagItem_Vector*>(self));
}
}

// ---- 0x140423e70 ------------------------------------------------------------
// Original name unknown. If the index is below the entry count
// (end - begin) / 0x68 (signed), tail-calls 0x14040d880 with the entry and the
// third argument. Otherwise does nothing. The callers (0x14043b520,
// 0x14043d6a0) ignore the result, so this returns nothing.
namespace {
void Forward_Indexed_Entry_68(Entry_Owner* self, std::uint32_t index, void* arg) {
    std::int64_t count = Byte_Diff(self->End_f0, self->Begin_e8) / 0x68;
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count)) {
        leaf::Copy_Record_64_JR(static_cast<void*>(self->Begin_e8 + index), arg);
    }
}
REIMPL_REPLACE(0x140423e70, Forward_Indexed_Entry_68);
}  // namespace

float gameobject::Team_Formation_Residual(void* team){return ::Get_Sub_Float_88_Or_Default(static_cast<HolderObj110*>(team));}
namespace engine::modes {
bool Validate_Galactic_Path(void* ignored,const void* path){return ::All_Vector_Entries_Flag_Set(ignored,static_cast<Object_Vector*>(const_cast<void*>(path)));}
void* Next_Galactic_Path_Record(void* owner){return ::Next_Record_24_Bytes(static_cast<Record24_Ring*>(owner));}
}
