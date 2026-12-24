#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/render/task_context.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
// Leaf group ao: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_aw/leaf_api_aw.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_vj/leaf_api_vj.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// Object at +0x118 of AoOwner: flags and a pair of links used by the
// relink routine.
struct AoInner {
    std::uint8_t Pad0[0x410];
    std::int32_t Value_410;
    std::uint8_t Pad414[0x87f - 0x414];
    std::uint8_t Flag_87f;
    std::uint8_t Pad880[0x8a0 - 0x880];
    std::uint8_t Flag_8a0;
    std::uint8_t Pad8a1[0x8c4 - 0x8a1];
    std::int32_t Count_8c4;
    std::uint8_t Pad8c8[0x1107 - 0x8c8];
    std::uint8_t Flag_1107;
    AoInner* Link_1108;
    AoInner* Link_1110;
};
static_assert(offsetof(AoInner, Value_410) == 0x410);
static_assert(offsetof(AoInner, Flag_87f) == 0x87f);
static_assert(offsetof(AoInner, Flag_8a0) == 0x8a0);
static_assert(offsetof(AoInner, Count_8c4) == 0x8c4);
static_assert(offsetof(AoInner, Flag_1107) == 0x1107);
static_assert(offsetof(AoInner, Link_1108) == 0x1108);
static_assert(offsetof(AoInner, Link_1110) == 0x1110);
static_assert(sizeof(AoInner) == 0x1118);

// Object at +0x100 of AoOwner (a small context with one flag at +0xc8).
struct AoCtx {
    std::uint8_t Pad0[0xc8];
    std::uint8_t Flag_c8;
};
static_assert(offsetof(AoCtx, Flag_c8) == 0xc8);

// `this` for the routines that work on the AoCtx/AoInner pair.
struct AoOwner {
    std::uint8_t Pad0[0xf8];
    std::int32_t Count_f8;
    std::uint8_t Padfc[0x4];
    AoCtx* Ctx_100;
    std::uint8_t Pad108[0x10];
    AoInner* Inner_118;
    std::uint8_t Pad120[0x194 - 0x120];
    std::uint8_t Flag_194;
    std::uint8_t Pad195[0x1bd - 0x195];
    std::uint8_t Flag_1bd;
    std::uint8_t Pad1be[0x1c4 - 0x1be];
    float Vec_1c4[3];
    float Vec_1d0[3];
    float Vec_1dc[3];
    float Vec_1e8[3];
    std::uint8_t Pad1f4[0x258 - 0x1f4];
    std::int32_t Int_258;
    std::int32_t Int_25c;
    std::uint8_t Pad260[0x268 - 0x260];
    std::uint8_t Flag_268;
};
static_assert(offsetof(AoOwner, Count_f8) == 0xf8);
static_assert(offsetof(AoOwner, Ctx_100) == 0x100);
static_assert(offsetof(AoOwner, Inner_118) == 0x118);
static_assert(offsetof(AoOwner, Flag_194) == 0x194);
static_assert(offsetof(AoOwner, Flag_1bd) == 0x1bd);
static_assert(offsetof(AoOwner, Vec_1c4) == 0x1c4);
static_assert(offsetof(AoOwner, Vec_1d0) == 0x1d0);
static_assert(offsetof(AoOwner, Vec_1dc) == 0x1dc);
static_assert(offsetof(AoOwner, Vec_1e8) == 0x1e8);
static_assert(offsetof(AoOwner, Int_258) == 0x258);
static_assert(offsetof(AoOwner, Int_25c) == 0x25c);
static_assert(offsetof(AoOwner, Flag_268) == 0x268);

// Two-sided 0x30-byte element; each side is an 0x18-byte sub object.
struct Pair30 {
    std::uint8_t First_0[0x18];
    std::uint8_t Second_18[0x18];
};
static_assert(sizeof(Pair30) == 0x30);

// 16-byte record initialised with fixed defaults.
struct Defaults10 {
    std::uint16_t Flag_0;
    std::uint8_t Pad2[0x2];
    float Value_4;
    float Value_8;
    float Value_c;
};
static_assert(sizeof(Defaults10) == 0x10);
static_assert(offsetof(Defaults10, Value_4) == 0x4);
static_assert(offsetof(Defaults10, Value_c) == 0xc);

// Record written by Init_Kind_Record.
// The original clears the 8-byte gaps with qword stores; they are spelled as
// dword pairs here so the struct keeps 4-byte alignment at offset 0x14.
struct KindRecord {
    std::int32_t Kind_0;
    std::uint32_t Pad_4;
    std::uint32_t Zero_8;
    std::uint32_t Zero_c;
    std::int32_t Value_10;
    std::uint32_t Zero_14;
    std::uint32_t Zero_18;
};
static_assert(offsetof(KindRecord, Zero_8) == 0x8);
static_assert(offsetof(KindRecord, Value_10) == 0x10);
static_assert(offsetof(KindRecord, Zero_14) == 0x14);
static_assert(sizeof(KindRecord) == 0x1c);

// Record written by Init_Create_Record.
struct CreateRecord {
    std::uint64_t Zero_0;
    std::uint32_t Value_8;
    std::uint32_t Zero_c;
    std::uint32_t Zero_10;
    std::uint8_t Flag_14;
};
static_assert(offsetof(CreateRecord, Value_8) == 0x8);
static_assert(offsetof(CreateRecord, Zero_10) == 0x10);
static_assert(offsetof(CreateRecord, Flag_14) == 0x14);

// Object whose +0x30 field is a kind number.
struct KindObject {
    std::uint8_t Pad0[0x30];
    std::int32_t Kind_30;
};
static_assert(offsetof(KindObject, Kind_30) == 0x30);

// Owner of the entry list used by the lookup routines.
struct EntryListNode;
struct EntryRecord;

struct EntryListOwner {
    std::uint8_t Pad0[0x90];
    EntryListNode* Sentinel_90;
    std::uint64_t Active_98;
};
static_assert(offsetof(EntryListOwner, Sentinel_90) == 0x90);
static_assert(offsetof(EntryListOwner, Active_98) == 0x98);

struct EntryListNode {
    EntryListNode* Next_0;
    std::uint8_t Pad8[0x8];
    EntryRecord* Entry_10;
};
static_assert(offsetof(EntryListNode, Entry_10) == 0x10);

struct EntryRecord {
    std::int32_t Key_0;
    std::uint8_t Pad4[0xe0 - 0x4];
    std::uint8_t Flag_e0;
    std::uint8_t Pade1[0x108 - 0xe1];
    std::uint8_t Byte_108;
    std::uint8_t Pad109[0x138 - 0x109];
    float Value_138;
    std::uint8_t Byte_13c;
};
static_assert(offsetof(EntryRecord, Key_0) == 0x0);
static_assert(offsetof(EntryRecord, Flag_e0) == 0xe0);
static_assert(offsetof(EntryRecord, Byte_108) == 0x108);
static_assert(offsetof(EntryRecord, Value_138) == 0x138);
static_assert(offsetof(EntryRecord, Byte_13c) == 0x13c);

// Global list in .bss at 0x140a12a28 (a sentinel node whose +8 is the head).
struct GlobalListNode;
struct GlobalListObject;

struct GlobalListNode {
    GlobalListNode* Prev_0;
    GlobalListNode* Next_8;
    std::uint8_t Pad10[0x8];
    GlobalListObject* Object_18;
};
static_assert(offsetof(GlobalListNode, Next_8) == 0x8);
static_assert(offsetof(GlobalListNode, Object_18) == 0x18);

struct GlobalListObject {
    std::uint8_t Pad0[0x14];
    std::int32_t Type_14;
    std::uint8_t Pad18[0x48];
    std::uint64_t Value_60;
};
static_assert(offsetof(GlobalListObject, Type_14) == 0x14);
static_assert(offsetof(GlobalListObject, Value_60) == 0x60);

// Vtable of the object in the global at 0x140a6d480 is indexed by slot / 8.
using GlobalSetVoid2 = void (*)(void*, void*);

}  // namespace

namespace leaf {

// ---- 0x140160410 ------------------------------------------------------------
// Original name unknown. Looks up the object for this->Ctx_100 with
// key this->Int_258 (0x140172d60, flag 0) and, when found, points this->Inner's
// link at +0x1108 to the found object's inner and sets that inner's flag at
// +0x1107. Repeats with this->Int_25c into +0x1110, then calls 0x140168130(this,0).
// Returns without doing anything when Ctx_100 is null.


// ---- 0x140161520 -----------------------------------------------------------
// Original name unknown. Stores value at this->Inner->+0x410, then calls
// 0x140168130(this, 1) unless both this->+0x268 and Inner->+0x87f are zero.


// ---- 0x1401639e0 -----------------------------------------------------------
// Original name unknown. When Inner->+0x1107 is set, or Inner->+0x8a0 and
// Inner->+0x8c4 are both nonzero, calls 0x1401610d0(this) and clears this->+0x194.


// ---- 0x140163b50 -----------------------------------------------------------
// Original name unknown. Runs when Ctx_100->+0xc8 is zero or the global byte at
// 0x140a12648 is set. Clears this->+0x1bd. If the count at +0xf8 is positive it
// tail-calls 0x14016f660(Vec_1c4, Vec_1dc, Vec_1e8). Otherwise it stores 0.5 into
// Vec_1c4 and Vec_1d0. The original first writes 1.0 to each of those six
// floats, takes their absolute values (a no-op on 1.0) and multiplies by 0.5,
// so the final values are 0.5.


// ---- 0x140177790 -----------------------------------------------------------
// Original name unknown. Calls 0x14017f780 (a bool), bumps the counter at
// 0x140a72754 and sets the global mode at 0x140a70b88 to 3 (flag set) or 2
// (flag clear). When the mode changes, calls slot 0x1c8 (index 57) of the
// object in the global at 0x140a6d480 with (object, 0x16, mode). The tail
// call's rax is not used (the function is void).


// ---- 0x140177820 -----------------------------------------------------------
// Original name unknown. When value differs from the global at 0x140a70a50 it
// bumps the counter at 0x140a70a6c, stores value there and calls slot 0x2e0
// (index 92) of the object in the global at 0x140a6d480 with (object, value).
// Otherwise it bumps the counter at 0x140a70f2c. The tail call's rax is not
// used (the function is void).


// ---- 0x140178010 -----------------------------------------------------------
// Original name unknown. Tail-forwards its six arguments to slot 0x158 (index
// 43) of the object in the global at 0x140a6d480 as (object, a, b, c, d, e, f).
// The fifth argument is a float (passed on the stack, like the callee's).
std::uint64_t Forward_Six_Args_To_Global_Slot43(std::int32_t a, void* b, std::int32_t c,
                                                std::int32_t d, float e, std::int32_t f) {
    using Method = std::uint64_t (*)(void*, std::int32_t, void*, std::int32_t, std::int32_t,
                                     float, std::int32_t);
    void* object = *engine::graphics::Device_Field<void*>();
    return (*static_cast<Method**>(object))[43](object, a, b, c, d, e, f);
}

// ---- 0x14017f860 ----------------------------------------------------------
// Original name unknown. Returns the address of a 4x4 matrix global at
// 0x140a6f35c. When the dirty byte at 0x140a6eb63 is set, it first computes the
// inverse of the matrix at 0x140a6eea4 into that global with D3DXMatrixInverse
// (no determinant) and clears the byte.
// ---- 0x14018b090 -----------------------------------------------------------
// Original name unknown. Walks the circular list whose sentinel node is the
// global at 0x140a12a28. For every node whose object has a type of 5 or 6 it
// records a match and ANDs the object's qword at +0x60 into a running "all
// nonzero" flag. Sets the global byte at 0x140a6fec9 to (any match and all
// nonzero). A null object makes the original read address 0x24 (type) or 0x70
// (value); that crash is kept.


// ---- 0x14019d010 -----------------------------------------------------------
// Original name unknown. For each 0x30-byte element in [first, last), calls
// 0x140141700(element, 0), 0x140141700(element+0x18, 0), 0x1401415b0(element+0x18)
// and 0x1401415b0(element). The first argument is unused.
void Destroy_Pair30_Range(void* unused, Pair30* first, Pair30* last) {
    (void)unused;
    for (Pair30* p = first; p != last; ++p) {
        leaf::Resize_Uninitialized_Triples_SV(p, std::uint64_t{0});
        leaf::Resize_Uninitialized_Triples_SV(p->Second_18, std::uint64_t{0});
        statics::Tidy_Vector<0xc>(reinterpret_cast<std::uint8_t**>(p->Second_18));
        statics::Tidy_Vector<0xc>(reinterpret_cast<std::uint8_t**>(p));
    }
}

// ---- 0x1401a2080 -----------------------------------------------------------
// Original name unknown. Sets the 16-bit flag to 0 and the three floats to
// 0.9, 1.0 and 0.25 (bit patterns 0x3f666666, 0x3f800000, 0x3e800000).
Defaults10* Init_Defaults_10(Defaults10* self) {
    return static_cast<Defaults10*>(engine::graphics::Initialize_Render_Context_Defaults(self));
}

// ---- 0x1401a8290 -----------------------------------------------------------
// Original name unknown. Stores kind, zeroes the two qword gaps and stores
// 8 when kind == 1, otherwise the fallback, at +0x10.


// ---- 0x1401acd60 -----------------------------------------------------------
// Original name unknown. Zeroes the record, calls 0x140177fa0(0x1fffe, 0x208,
// 0x65, 0, this) and sets the dword at +8 to 0xffff. On a negative result it
// logs the message of 0x140001000(result) and a newline with OutputDebugStringA
// (through its import slot at 0x1407fd258).
void* Init_Create_Record(void* self_) {return engine::graphics::Construct_Dynamic_Index_Buffer(self_);}

// Finds the first entry in the list of this that has flag +0xe0 == 0 and key
// (int at +0) equal to key. Returns null when the list is inactive (qword at
// +0x98 is zero) or nothing matches.
EntryRecord* Find_Entry(EntryListOwner* owner, std::int32_t key) {
    if (owner->Active_98 == 0) {
        return nullptr;
    }
    EntryListNode* sentinel = owner->Sentinel_90;
    for (EntryListNode* node = sentinel->Next_0; node != sentinel; node = node->Next_0) {
        EntryRecord* entry = node->Entry_10;
        if (entry->Flag_e0 == 0 && entry->Key_0 == key) {
            return entry;
        }
    }
    return nullptr;
}

// ---- 0x1401c0fc0 -----------------------------------------------------------
// Original name unknown. Finds the entry for key. If none, returns
// 0xffffffff. Otherwise calls 0x1401e1ef0(entry, arg); if that returns null,
// returns 0xffffffff, else tail-calls 0x1401e84f0(result) and returns its eax
// (zero extended).
std::uint64_t Lookup_Entry_Forward(EntryListOwner* self, std::int32_t key, void* arg) {
    EntryRecord* entry = Find_Entry(self, key);
    if (entry == nullptr) {
        return 0xffffffffu;
    }
    void* result = leaf::Find_Entry_By_Name(entry, static_cast<const std::string*>(arg));
    if (result == nullptr) {
        return 0xffffffffu;
    }
    // mov eax: the int32 index is zero-extended into rax.
    return static_cast<std::uint32_t>(leaf::Get_Index_D8_Or_Minus_One(result));
}

// ---- 0x1401c1e40 -----------------------------------------------------------
// Original name unknown. True when the entry for key exists and its float at
// +0x138 equals 1.0. The original uses ucomiss, which sets ZF for NaN as well,
// so a NaN value also counts as equal; the expression below keeps that.
bool Entry_Float_Is_One(void* self, std::int32_t key) {
    EntryRecord* entry = Find_Entry(static_cast<EntryListOwner*>(self), key);
    if (entry == nullptr) {
        return false;
    }
    const float value = entry->Value_138;
    return !(1.0f < value) && !(1.0f > value);
}

// ---- 0x1401c1ec0 -----------------------------------------------------------
// Original name unknown. Stores value at +0x13c of the entry for key, if any.
void Set_Entry_Byte_13c(EntryListOwner* self, std::int32_t key, std::uint8_t value) {
    EntryRecord* entry = Find_Entry(self, key);
    if (entry == nullptr) {
        return;
    }
    entry->Byte_13c = value;
}

// ---- 0x1401c41a0 -----------------------------------------------------------
// Original name unknown. For a non-null object of kind 0xb, tail-calls
// 0x1401ce3e0(object). The first argument is unused.
// rdx (the object), r8 and r9 are untouched at the tail jump: 0x1401ce3e0
// (statics::Call_Then_Call) receives them.
void Dispatch_If_Kind_B(void* unused, KindObject* object, std::uint64_t r8, std::uint64_t r9) {
    if(object && object->Kind_30==0xb)leaf::Refresh_Listbox_Frame_OU(object);
}

// ---- 0x1401c4740 -----------------------------------------------------------
// Original name unknown. For a non-null object of kind 0xb, tail-calls
// 0x1401d0fc0(object, value). The first argument is unused.
std::uint64_t Dispatch_If_Kind_B_With_Value(void* unused, KindObject* object,
                                            std::uint32_t value) {
    (void)unused;
    if (object != nullptr && object->Kind_30 == 0xb) {
        return static_cast<std::uint64_t>(leaf::Ensure_Owner_Pointer_Capacity_LL(object, value));
    }
    return reinterpret_cast<std::uintptr_t>(object);  // mov rax, rdx at entry
}

// ---- 0x1401c7b70 -----------------------------------------------------------
// Original name unknown. Stores value at +0x108 of the entry for key, if any.
void Set_Entry_Byte_108(EntryListOwner* self, std::int32_t key, std::uint8_t value) {
    EntryRecord* entry = Find_Entry(self, key);
    if (entry == nullptr) {
        return;
    }
    entry->Byte_108 = value;
}

// ---- 0x1401cb4e0 -----------------------------------------------------------
// Original name unknown. Thunk to 0x1401cb500 with the same nine arguments
// (four register arguments and five stack arguments). The original also stores
// the low byte of stack arguments 7 and 8 back into their own slots; that is a
// no-op, so it is not repeated.
std::uint64_t Forward_Nine_To_1401cb500(std::uintptr_t a1, void* a2, std::uint32_t a3, void* a4,
                                        void* a5, std::uint32_t a6, std::uint8_t a7,
                                        std::uint8_t a8, std::uintptr_t a9) {
    // 0x1401cb500 is recovered as void (its rax is a leftover), so 0.
    leaf::Add_List_Image_Row_VJ(reinterpret_cast<void *>(a1), a2, a3, reinterpret_cast<const float *>(a4), reinterpret_cast<const float *>(a5), a6, a7, a8, reinterpret_cast<const char *>(a9));
    return 0;
}

}  // namespace leaf

REIMPL_REPLACE(0x140178010, leaf::Forward_Six_Args_To_Global_Slot43);
REIMPL_REPLACE(0x14019d010, leaf::Destroy_Pair30_Range);
REIMPL_REPLACE(0x1401a2080, leaf::Init_Defaults_10);
REIMPL_REPLACE(0x1401c0fc0, leaf::Lookup_Entry_Forward);
REIMPL_REPLACE(0x1401c1e40, leaf::Entry_Float_Is_One);
REIMPL_REPLACE(0x1401c1ec0, leaf::Set_Entry_Byte_13c);
REIMPL_REPLACE(0x1401c41a0, leaf::Dispatch_If_Kind_B);
REIMPL_REPLACE(0x1401c4740, leaf::Dispatch_If_Kind_B_With_Value);
REIMPL_REPLACE(0x1401c7b70, leaf::Set_Entry_Byte_108);
REIMPL_REPLACE(0x1401cb4e0, leaf::Forward_Nine_To_1401cb500);
namespace leaf { void* Init_Defaults_10_LI_Entry(void* self) { return Init_Defaults_10(static_cast<Defaults10*>(self)); } } // 0x1401a2080

namespace engine::ui {
void Refresh_Listbox_If_Kind11(void* unused,void* object,std::uint64_t r8,std::uint64_t r9) {
    leaf::Dispatch_If_Kind_B(unused,static_cast<KindObject*>(object),r8,r9);
}
std::uint64_t Reserve_Listbox_If_Kind11(void* unused,void* object,std::uint32_t capacity) {
    return leaf::Dispatch_If_Kind_B_With_Value(unused,static_cast<KindObject*>(object),capacity);
}
}

namespace engine::ui {
void Set_Dialog_Enabled(void* manager,std::uint32_t id,std::uint8_t value) {
    leaf::Set_Entry_Byte_13c(static_cast<EntryListOwner*>(manager),std::bit_cast<std::int32_t>(id),value);
}
void Set_Dialog_Dirty(void* manager,std::uint32_t id,std::uint8_t value) {
    leaf::Set_Entry_Byte_108(static_cast<EntryListOwner*>(manager),std::bit_cast<std::int32_t>(id),value);
}
std::uint64_t Named_Control_Selection_Index(void* manager,std::uint32_t id,const void* name) {
    return leaf::Lookup_Entry_Forward(static_cast<EntryListOwner*>(manager),std::bit_cast<std::int32_t>(id),const_cast<void*>(name));
}
std::int32_t Named_Control_Selection_Index_Signed(void* manager,std::uint32_t id,const void* name) {
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(Named_Control_Selection_Index(manager,id,name)));
}
}
