#include "game/application/build_version.hpp"
#include "game/localization/database.hpp"
// Leaf group ap: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown for all of them.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// Vector of 16-bit entries with a count and a dirty flag.
struct ShortVectorAp {
    std::uint16_t* Data_0;
    std::uint8_t Pad8[0x4];
    std::int32_t Count_c;
    std::uint8_t Pad10[0x8];
    std::uint8_t Dirty_18;
};
static_assert(offsetof(ShortVectorAp, Count_c) == 0xc);
static_assert(offsetof(ShortVectorAp, Dirty_18) == 0x18);

// Embedded sub object; its first qword is the vtable pointer.
struct EmbeddedObject {
    void** Vtable_0;
};
static_assert(sizeof(EmbeddedObject) == 8);

// Owner of float fields at +0x9c, +0xb0, +0xb4, +0xb8, +0xbc and embedded
// objects at +0xf8, +0x218 and +0x2a8.
struct ScaleOwner {
    std::uint8_t Pad0[0x9c];
    float F9c_9c;
    std::uint8_t Pada0[0x10];
    float Fb0_b0;
    float Fb4_b4;
    float Fb8_b8;
    float Fbc_bc;
    std::uint8_t Padc0[0x38];
    EmbeddedObject Obj_f8;
    std::uint8_t Pad100[0x118];
    EmbeddedObject Obj_218;
    std::uint8_t Pad220[0x88];
    EmbeddedObject Obj_2a8;
};
static_assert(offsetof(ScaleOwner, F9c_9c) == 0x9c);
static_assert(offsetof(ScaleOwner, Fb0_b0) == 0xb0);
static_assert(offsetof(ScaleOwner, Fb4_b4) == 0xb4);
static_assert(offsetof(ScaleOwner, Fb8_b8) == 0xb8);
static_assert(offsetof(ScaleOwner, Fbc_bc) == 0xbc);
static_assert(offsetof(ScaleOwner, Obj_f8) == 0xf8);
static_assert(offsetof(ScaleOwner, Obj_218) == 0x218);
static_assert(offsetof(ScaleOwner, Obj_2a8) == 0x2a8);

// 0x48-byte tree node: three links, a color byte and an is-nil byte.
struct TreeNodeAp {
    void* Left_0;
    void* Parent_8;
    void* Right_10;
    std::uint8_t Color_18;
    std::uint8_t IsNil_19;
    std::uint8_t Pad1a[0x48 - 0x1a];
};
static_assert(sizeof(TreeNodeAp) == 0x48);
static_assert(offsetof(TreeNodeAp, IsNil_19) == 0x19);

// Tree header object: a byte and a dword at the start, three qwords, the head
// node at +0x20 and a 64-bit count at +0x28.
struct TreeHeaderAp {
    std::uint8_t Byte_0;
    std::uint8_t Pad1[0x3];
    std::int32_t Dword_4;
    void* Qword_8;
    void* Qword_10;
    void* Qword_18;
    TreeNodeAp* Head_20;
    std::uint64_t Count_28;
};
static_assert(offsetof(TreeHeaderAp, Dword_4) == 0x4);
static_assert(offsetof(TreeHeaderAp, Head_20) == 0x20);
static_assert(offsetof(TreeHeaderAp, Count_28) == 0x28);

// Index block: eleven int32 fields (set to -1) starting at +0x1ac.
struct IndexBlockAp {
    std::uint8_t Pad0[0x1ac];
    std::int32_t Index_1ac[11];
};
static_assert(offsetof(IndexBlockAp, Index_1ac) == 0x1ac);

// Handler list: function pointer table at +0xf0, count at +0xf8, item array at
// +0x108.
struct HandlerListAp {
    std::uint8_t Pad0[0xf0];
    void** Handlers_f0;
    std::int32_t Count_f8;
    std::uint8_t Padfc[0xc];
    void** Items_108;
};
static_assert(offsetof(HandlerListAp, Handlers_f0) == 0xf0);
static_assert(offsetof(HandlerListAp, Count_f8) == 0xf8);
static_assert(offsetof(HandlerListAp, Items_108) == 0x108);

// 0x18-byte list node holding a pointer to an owned value.
struct ListNodeAp {
    ListNodeAp* Next_0;
    ListNodeAp* Prev_8;
    void* Value_10;
};
static_assert(sizeof(ListNodeAp) == 0x18);

// List holder whose first qword is the head node.
struct ListHolderAp {
    ListNodeAp* Head_0;
};

// Owned value whose embedded object at +0x60 starts with its vtable pointer.
struct OwnedValueAp {
    std::uint8_t Pad0[0x60];
    void** Vtable_60;
};
static_assert(offsetof(OwnedValueAp, Vtable_60) == 0x60);

// Node of a child tree: sibling link at +0, first child at +0x10, count at
// +0x20 and a link at +0x28.
struct ChildNodeAp {
    ChildNodeAp* Next_0;
    std::uint8_t Pad8[0x8];
    ChildNodeAp* FirstChild_10;
    std::uint8_t Pad18[0x8];
    std::int32_t Count_20;
    std::uint8_t Pad24[0x4];
    void* Link_28;
};
static_assert(offsetof(ChildNodeAp, FirstChild_10) == 0x10);
static_assert(offsetof(ChildNodeAp, Count_20) == 0x20);
static_assert(offsetof(ChildNodeAp, Link_28) == 0x28);

// Two-dimensional affine transform: matrix (A, B, C, D) columns, translation
// (Tx, Ty) and input vector (X, Y).
struct Affine2Ap {
    float A_0;
    float B_4;
    float C_8;
    float D_c;
    float Tx_10;
    float Ty_14;
    float X_18;
    float Y_1c;
};
static_assert(sizeof(Affine2Ap) == 0x20);

// Object whose qword at +0x50 is created on demand.
struct Object50Ap {
    std::uint8_t Pad0[0x50];
    void* Object_50;
};
static_assert(offsetof(Object50Ap, Object_50) == 0x50);

// COM reference-counted object.
struct ComRefObjectAp {
    void* Value_0;
    std::uint8_t Pad8[0x48];
    void* Value_50;
    void* Value_58;
    void* Value_60;
    std::uint8_t Pad68[0xc0];
    std::uint8_t Flag_128;
    std::uint8_t Pad129[0x3];
    std::int32_t Dword_12c;
    void* Value_130;
    std::uint8_t Pad138[0x1bc - 0x138];
    std::int32_t Count_1bc;
};
static_assert(offsetof(ComRefObjectAp, Value_50) == 0x50);
static_assert(offsetof(ComRefObjectAp, Flag_128) == 0x128);
static_assert(offsetof(ComRefObjectAp, Dword_12c) == 0x12c);
static_assert(offsetof(ComRefObjectAp, Value_130) == 0x130);
static_assert(offsetof(ComRefObjectAp, Count_1bc) == 0x1bc);

// Voice slot of 0x40 bytes; the stop routine reads the handle at +0.
struct VoiceSlotAp {
    void* Handle_0;
    std::uint8_t Active_8;
    std::uint8_t Stopped_9;
    std::uint8_t Pad_a[0x2];
    std::int32_t Flag_c;
    std::uint8_t Pad10[0x30];
};
static_assert(sizeof(VoiceSlotAp) == 0x40);

// Owner with sixteen voice slots starting at +0x28.
struct VoiceOwnerAp {
    std::uint8_t Pad0[0x28];
    VoiceSlotAp Slots_28[16];
};
static_assert(offsetof(VoiceOwnerAp, Slots_28) == 0x28);

// Vector of uint32 with begin at +0xb0 and end at +0xb8.
struct IntVectorAp {
    std::uint8_t Pad0[0xb0];
    std::uint32_t* Begin_b0;
    std::uint32_t* End_b8;
};
static_assert(offsetof(IntVectorAp, Begin_b0) == 0xb0);
static_assert(offsetof(IntVectorAp, End_b8) == 0xb8);

// ---- helpers ----------------------------------------------------------------

// Calls the virtual method at vtable index slot of the object (rcx = object)
// and returns its float result. Used where the callee's class is not declared.
float Call_Float_Vslot(void* object, std::size_t slot) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<float (*)(void*)>(vtable[slot])(object);
}

// Original import signatures, called through their IAT slots.
using CoInitializeFn = std::int32_t (*)(void*);
using AilStopSampleFn = void (*)(void*);
// AIL_set_sample_volume_pan(HSAMPLE, F32 volume, F32 pan): volume stays in xmm1.
using HandlerFn = void (*)(void*, void*, std::uint64_t);

// Number of entries in the string table at 0x140a14190 (0x160 bytes of 0x20).
constexpr int kNameCount = 11;

}  // namespace

namespace leaf {

// ---- 0x1401d2340 -----------------------------------------------------------
// Original name unknown. Clears the 16-bit vector: data[0] is zeroed, the count
// becomes 0 and the dirty byte at +0x18 is set. Only the first element is
// written; the rest of the buffer is left alone.
void Clear_Short_Vector_Mark_Dirty(void* self) {
    auto* vector = static_cast<ShortVectorAp*>(self);
    vector->Data_0[0] = 0;
    vector->Count_c = 0;
    vector->Dirty_18 = 1;
}

// ---- 0x1401d5c50 -----------------------------------------------------------
// Original name unknown. The two virtual calls on the embedded object at +0xf8
// use vtable slot 16 (0x80) and the one on +0x218 uses slot 14 (0x70). Reads of
// fields happen after the calls that precede them, as in the original.
float Scaled_Clamped_Offset_A(void* self) {
    auto* owner = static_cast<ScaleOwner*>(self);
    const float f9c = owner->F9c_9c;
    // minss(f9c, 1.0): dest < src ? dest : src.
    const float clamped = (f9c < 1.0f) ? f9c : 1.0f;
    const float fb8_before = owner->Fb8_b8;
    const float v1 = Call_Float_Vslot(&owner->Obj_f8, 16);
    const float fb8_after = owner->Fb8_b8;
    float product = (fb8_before - v1) * clamped;
    // maxss(product, 0.0): product > 0 ? product : 0.
    product = (product > 0.0f) ? product : 0.0f;
    const float v2 = Call_Float_Vslot(&owner->Obj_f8, 16);
    const float remaining = fb8_after - v2;
    // minss(remaining, product): remaining < product ? remaining : product.
    const float limited = (remaining < product) ? remaining : product;
    const float v3 = Call_Float_Vslot(&owner->Obj_218, 14);
    return (v3 + owner->Fb0_b0) + limited;
}

// ---- 0x1401d5e20 -----------------------------------------------------------
// Original name unknown. Vtable slot 17 (0x88) on the embedded object at +0xf8
// and slot 15 (0x78) on the one at +0x2a8. The clamp to zero uses comiss, so a
// NaN product becomes 0; the recompute happens when the limit is <= the product
// (an unordered compare skips it).
float Scaled_Offset_B(void* self) {
    auto* owner = static_cast<ScaleOwner*>(self);
    const float v1 = Call_Float_Vslot(&owner->Obj_f8, 17);
    float product = (owner->Fbc_bc - v1) * owner->F9c_9c;
    if (!(product > 0.0f)) {
        product = 0.0f;
    }
    const float v2 = Call_Float_Vslot(&owner->Obj_f8, 17);
    const float limit = owner->Fbc_bc - v2;
    if (limit <= product) {
        const float v3 = Call_Float_Vslot(&owner->Obj_f8, 17);
        product = owner->Fbc_bc - v3;
    }
    const float v4 = Call_Float_Vslot(&owner->Obj_2a8, 15);
    return (v4 + owner->Fb4_b4) + product;
}

// ---- 0x1401f9610 -----------------------------------------------------------
// Original name unknown. Splits a 0xAARRGGBB value into four floats in [0, 1]
// (red, green, blue, alpha at out[0..3]); each byte is divided by 255.0.
void Unpack_ARGB_To_Floats(float* out, std::uint32_t color) {
    constexpr float kScale = 255.0f;  // .rdata constant at 0x1408054e8
    out[0] = static_cast<float>((color >> 16) & 0xff) / kScale;
    out[1] = static_cast<float>((color >> 8) & 0xff) / kScale;
    out[2] = static_cast<float>(color & 0xff) / kScale;
    out[3] = static_cast<float>(color >> 24) / kScale;
}

// ---- 0x1401f99b0 -----------------------------------------------------------
// Original name unknown. Initializes a tree-like header object: head and count
// cleared, a 0x48-byte self-linked sentinel node allocated with operator new
// (0x140769c58), and the remaining header fields zeroed. Returns self.


// ---- 0x140200180 -----------------------------------------------------------
// Original name unknown. Returns the index of name in the table of 11
// std::string entries at 0x140a14190, compared with _stricmp (0x140775fec),
// or -1 when name is null or absent.


// ---- 0x140203b20 -----------------------------------------------------------
// Original name unknown. Fills the 44 bytes at +0x1ac (eleven int32 fields,
// written as five qwords and a dword in the original) with -1.


// ---- 0x140206d90 -----------------------------------------------------------
// Original name unknown. For i in [0, count) reads count at +0xf8 each time,
// then calls the handler at table +0xf0 [i] as (self, items +0x108 [i], arg).


// ---- 0x140207250 -----------------------------------------------------------
// Original name unknown. Destroys a list of owned values: the head holder's
// head node (*self) has its prev node's link cleared, then every node from the
// first one is visited; each non-null value gets virtual slot 1 called on its
// embedded object at +0x60, and each node is freed with size 0x18. Finally the
// head node itself is freed.
void Destroy_Owned_Value_List(void* self) {
    auto* holder = static_cast<ListHolderAp*>(self);
    ListNodeAp* head = holder->Head_0;
    head->Prev_8->Next_0 = nullptr;
    ListNodeAp* node = head->Next_0;
    while (node != nullptr) {
        ListNodeAp* next = node->Next_0;
        auto* value = static_cast<OwnedValueAp*>(node->Value_10);
        if (value != nullptr) {
            void** vtable = value->Vtable_60;
            reinterpret_cast<void (*)(void*)>(vtable[1])(&value->Vtable_60);
        }
        reimpl::call<void>(0x140769c94, node, std::uint64_t{0x18});
        node = next;
    }
    reimpl::call<void>(0x140769c94, head, std::uint64_t{0x18});
}

// ---- 0x14020d1c0 -----------------------------------------------------------
// Original name unknown. out = M * (x, y) + t with M = [A C; B D]:
//   out[0] = (y*C + x*A) + Tx,  out[1] = (x*B + y*D) + Ty.


// ---- 0x14020d210 -----------------------------------------------------------
// Original name unknown. Same as Affine2_Apply_Plus with the y products
// subtracted: out[0] = (x*A - y*C) + Tx, out[1] = (x*B - y*D) + Ty.


// ---- 0x14020d260 -----------------------------------------------------------
// Original name unknown. Same as Affine2_Apply_Plus with x negated:
//   out[0] = (y*C + (-x)*A) + Tx, out[1] = ((-x)*B + y*D) + Ty.


// ---- 0x14020d2b0 -----------------------------------------------------------
// Original name unknown. Same as Affine2_Apply_Plus with both inputs negated:
//   out[0] = ((-y)*C + (-x)*A) + Tx, out[1] = ((-x)*B + (-y)*D) + Ty.


// ---- 0x140215dd0 -----------------------------------------------------------
// Original name unknown. Null-safe. Sets the count at +0x20 to 0 and the link
// at +0x28 to null, then resets every child reached through +0x10 and the
// sibling links at +0.
void Reset_Child_Tree_Recursive(void* self) {
    if (self == nullptr) {
        return;
    }
    auto* node = static_cast<ChildNodeAp*>(self);
    ChildNodeAp* child = node->FirstChild_10;
    node->Count_20 = 0;
    node->Link_28 = nullptr;
    while (child != nullptr) {
        Reset_Child_Tree_Recursive(child);
        child = child->Next_0;
    }
}

// ---- 0x14021d440 -----------------------------------------------------------
// Native void Miles initialization wrapper lives in game/audio/miles_samples.cpp.

// ---- 0x14021d530 -----------------------------------------------------------
// Original name unknown (Miles sound wrapper). Does nothing for a null sample;
// otherwise calls AIL_set_sample_volume_pan (import slot 0x1407fdb98) with the
// caller's second argument and the constant 0.5 (0x3f000000) as the float.

// ---- 0x14021dae0 -----------------------------------------------------------
// Original name unknown. Formats the "%d.%02d.%03d" version string into the
// 0x80-byte buffer at 0x140a7e210 the first time it is called (flag byte at
// 0x140a7e200), using the int globals at 0x140a7e0d8, 0x140a7e0e0 and
// 0x140a7e0e8 and the formatter at 0x14021dc70. The four 0x14021dbe0 calls
// keep their original order around the global reads. Returns the buffer.
char* Format_Version_String_Once() {
    return engine::build::Current().Version();
}

// ---- 0x140223140 -----------------------------------------------------------
// Original name unknown. The first call (count at +0x1bc is zero) clears the
// pointer at +0, calls CoInitialize(NULL) (import slot 0x1407fdc58), clears the
// qwords at +0x50, +0x58, +0x60 and +0x130, the byte at +0x128 and the dword at
// +0x12c. Every call increments the count at +0x1bc.
// Native implementation in game/net/nat_utility.cpp.

// ---- 0x140223940 -----------------------------------------------------------
// Original name unknown. If the pointer at +0x50 is null, calls 0x140223a60 on
// self, then returns whether the pointer is non-null.
// Entry implemented by game/net/firewall.cpp.


// ---- 0x140228630 -----------------------------------------------------------
// Original name unknown (Miles sound wrapper). For each of the 16 slots at +0x28
// with stride 0x40: when the dword at slot+0xc is zero, the byte at slot+8 is 1
// and the byte at slot+9 is not 1, calls AIL_stop_sample (import slot
// 0x1407fdb78) on the handle at slot+0 and sets slot+9 to 1.


// ---- 0x140230920 -----------------------------------------------------------
// Original name unknown. The element count is (end - begin) / 4 truncated to
// 32 bits; when the count is greater than index, returns the element at index
// (sign-extended), otherwise returns 0.
std::uint32_t Get_Int_Vector_Item_Or_Zero(void* self, std::int32_t index) {
    auto* vector = static_cast<IntVectorAp*>(self);
    const auto bytes = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vector->End_b8) -
                                                 reinterpret_cast<std::uintptr_t>(vector->Begin_b0));
    const auto count = static_cast<std::int32_t>(bytes >> 2);
    if (count <= index) {
        return 0;
    }
    return vector->Begin_b0[static_cast<std::int64_t>(index)];
}

}  // namespace leaf

REIMPL_REPLACE(0x1401d2340, leaf::Clear_Short_Vector_Mark_Dirty);
REIMPL_REPLACE(0x1401d5c50, leaf::Scaled_Clamped_Offset_A);
REIMPL_REPLACE(0x1401d5e20, leaf::Scaled_Offset_B);
REIMPL_REPLACE(0x1401f9610, leaf::Unpack_ARGB_To_Floats);
REIMPL_REPLACE(0x140207250, leaf::Destroy_Owned_Value_List);
REIMPL_REPLACE(0x140215dd0, leaf::Reset_Child_Tree_Recursive);
REIMPL_REPLACE(0x14021dae0, leaf::Format_Version_String_Once);

REIMPL_REPLACE(0x140230920, leaf::Get_Int_Vector_Item_Or_Zero);
