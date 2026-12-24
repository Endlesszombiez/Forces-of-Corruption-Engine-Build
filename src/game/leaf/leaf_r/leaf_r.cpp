#include "game/render/game_scene.hpp"
#include "game/video/playback.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/render/model_hierarchy.hpp"
// Leaf group r: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"

namespace {

// ---- 0x14020a7c0 ----------------------------------------------------------
// Original name unknown. Object whose first word is a kind (6 always passes)
// and whose +0x20 is a parent queried through 0x14023d030 and 0x14023d040.
struct KindedObject {
    std::int32_t Kind_0;
    std::uint8_t Pad4[0x1c];
    void* Parent_20;
};
static_assert(offsetof(KindedObject, Parent_20) == 0x20);

// Returns true for kind 6. Otherwise requires a parent with a nonzero
// 0x14023d030 result and returns whether its second 0x14023d030 result is
// below 0x14023d040 (unsigned compares; the original calls 0x14023d040 before
// the second 0x14023d030).
// Entry implemented by game/net/connection_manager.cpp.


// ---- 0x14020d710 ----------------------------------------------------------
// Two objects each carry a 2D float position at +0x10 (x) and +0x14 (y).
struct AxisBox {
    std::uint8_t Pad0[0x10];
    float X_10;
    float Y_14;
};
static_assert(offsetof(AxisBox, X_10) == 0x10);
static_assert(offsetof(AxisBox, Y_14) == 0x14);

}  // namespace

namespace leaf {

// Separating-axis test (see leaf_api_r.hpp). The two radii come from
// 0x14020d140 (float results in xmm0). Comparisons are written so that a NaN
// projection passes, as the original's ja/comiss sequence does.
bool Separating_Axis_Test(void* first, void* second, const float* direction) {
    auto* a = static_cast<AxisBox*>(first);
    auto* b = static_cast<AxisBox*>(second);
    float radius_a = static_cast<float>(leaf::Abs_Weighted_Pair_Sum(first, direction));
    float radius_b = static_cast<float>(leaf::Abs_Weighted_Pair_Sum(second, direction));
    float reach = radius_b + radius_a;
    float projection = (b->Y_14 - a->Y_14) * direction[1] + (b->X_10 - a->X_10) * direction[0];
    if (projection > reach) {
        return false;
    }
    if (-reach > projection) {
        return false;
    }
    return true;
}
REIMPL_REPLACE(0x14020d710, leaf::Separating_Axis_Test);

}  // namespace leaf

namespace {



// Native sample-slot release: game/audio/sample_pool.cpp (0x140228ac0).

// ---- 0x1402364c0 ----------------------------------------------------------
// Original name unknown. Zeroes a 0x6c-byte block (13 qwords and a dword).
void Zero_Object_6c(void* self) {
    std::memset(self, 0, 0x6c);
}
REIMPL_REPLACE(0x1402364c0, Zero_Object_6c);

// ---- 0x14025de30 ----------------------------------------------------------
// Original name unknown. Calls 0x14013ce10 with arguments (0, 0, 1, 1, 1) and
// returns its rax. The fifth argument is a single byte on the stack. 0x14013ce10
// is already replaced in leaf_i (Forward_With_Zero_Word), which passes its first
// five arguments to 0x140178060 with a zero sixth argument; the same call is made
// here directly so the replaced address is not forwarded to.
std::uint64_t Call_Forward_Zero_Word_Defaults() {
    return static_cast<std::uint64_t>(leaf::Begin_Render_Frame_ZO(nullptr, nullptr, std::uint8_t{1},
                                       std::uint8_t{1}, std::uint8_t{1}, std::uint32_t{0}));
}
REIMPL_REPLACE(0x14025de30, Call_Forward_Zero_Word_Defaults);

// ---- 0x1402619f0, 0x140261a40, 0x140261e00 --------------------------------
// Owner whose +0x40 pointer is a transform block (4x4 row-major floats).
struct TransformBlock {
    float Matrix_0[12];  // rows 0..2 of the 4x4 matrix (the 4th row is not stored)
    std::uint8_t Pad30[0x44];
    float F74;
    float F78;
    float F7c;
    float F80;
};
static_assert(offsetof(TransformBlock, F74) == 0x74);
static_assert(offsetof(TransformBlock, F78) == 0x78);
static_assert(offsetof(TransformBlock, F7c) == 0x7c);
static_assert(offsetof(TransformBlock, F80) == 0x80);

struct TransformOwner {
    std::uint8_t Pad0[0x40];
    TransformBlock* Transform_40;
};
static_assert(offsetof(TransformOwner, Transform_40) == 0x40);

// Copies the 0x30-byte upper 3x4 part of the transform into `out`; does
// nothing when `out` is null.
void Copy_Transform_3x4(void* owner, void* out) {
    if (out == nullptr) {
        return;
    }
    TransformBlock* transform = static_cast<TransformOwner*>(owner)->Transform_40;
    std::memcpy(out, transform->Matrix_0, sizeof(transform->Matrix_0));
}
REIMPL_REPLACE(0x1402619f0, Copy_Transform_3x4);

// Writes the translation column (cells 3, 7 and 11) to out[0..2]. No null check.
void Get_Transform_Translation(void* owner, float* out) {
    TransformBlock* transform = static_cast<TransformOwner*>(owner)->Transform_40;
    out[0] = transform->Matrix_0[3];
    out[1] = transform->Matrix_0[7];
    out[2] = transform->Matrix_0[11];
}
REIMPL_REPLACE(0x140261a40, Get_Transform_Translation);

// Stores a and b, and the complements 1 - c and 1 - d, in the transform's
// tail fields. The fifth argument is on the stack; the 1.0 constant is the
// .rdata value 0x3f800000.
void Set_Transform_Tail(void* owner, float a, float b, float c, float d) {
    TransformBlock* transform = static_cast<TransformOwner*>(owner)->Transform_40;
    transform->F74 = a;
    transform->F7c = b;
    transform->F80 = 1.0f - d;
    transform->F78 = 1.0f - c;
}
REIMPL_REPLACE(0x140261e00, Set_Transform_Tail);

// ---- 0x1402768f0 ----------------------------------------------------------
// Owner with an array of 0x198-byte elements at +0x90 and its count at +0xa0.
struct VecArrayOwner {
    std::uint8_t Pad0[0x90];
    std::uint8_t* Elements_90;
    std::uint8_t Pad98[8];
    std::int32_t Count_a0;
};
static_assert(offsetof(VecArrayOwner, Elements_90) == 0x90);
static_assert(offsetof(VecArrayOwner, Count_a0) == 0xa0);

struct VecElement {
    std::uint8_t Pad0[0x6c];
    std::uint32_t Vec_6c[3];
    std::uint8_t Tail[0x198 - 0x78];
};
static_assert(sizeof(VecElement) == 0x198);
static_assert(offsetof(VecElement, Vec_6c) == 0x6c);

// Copies three dwords from `source` into element `index`. A negative index
// selects the owner's count (one past the last element). The source is read
// as raw dwords, so float and integer data copy the same way.
void Set_Element_Vec3(void* self, const std::uint32_t* source, std::int32_t index) {
    auto* owner = static_cast<VecArrayOwner*>(self);
    if (index < 0) {
        index = owner->Count_a0;
    }
    auto* element = reinterpret_cast<VecElement*>(owner->Elements_90 +
                                                  static_cast<std::int64_t>(index) * sizeof(VecElement));
    for (std::size_t i = 0; i < 3; ++i) {
        element->Vec_6c[i] = source[i];
    }
}
REIMPL_REPLACE(0x1402768f0, Set_Element_Vec3);

// ---- 0x140331d10 ----------------------------------------------------------
// Pointer list at +0x10 with count at +0x18. Each element has an active flag
// at +0x20a8.
struct ActiveFlagObject {
    std::uint8_t Pad0[0x20a8];
    std::uint8_t Active_20a8;
};
static_assert(offsetof(ActiveFlagObject, Active_20a8) == 0x20a8);

struct PointerListOwner {
    std::uint8_t Pad0[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(PointerListOwner, Items_10) == 0x10);
static_assert(offsetof(PointerListOwner, Count_18) == 0x18);

// Returns the n-th (0-based) active element, or null when there are not
// enough active elements.
void* Find_Nth_Active_Item(void* self, std::int32_t n) {
    auto* owner = static_cast<PointerListOwner*>(self);
    std::int32_t active_seen = 0;
    for (std::int32_t i = 0; i < owner->Count_18; ++i) {
        void* item = owner->Items_10[i];
        if (static_cast<ActiveFlagObject*>(item)->Active_20a8 != 0) {
            if (n == active_seen) {
                return owner->Items_10[i];
            }
            ++active_seen;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140331d10, Find_Nth_Active_Item);

// ---- 0x140342dc0 ----------------------------------------------------------
struct CountFlagOwner {
    std::uint8_t Pad0[0x20];
    std::uint8_t Flag_20;
    std::uint8_t Pad21[3];
    std::int32_t Count_24;
    std::uint8_t Pad28[0x34];
    std::int32_t Count_5c;
};
static_assert(offsetof(CountFlagOwner, Flag_20) == 0x20);
static_assert(offsetof(CountFlagOwner, Count_24) == 0x24);
static_assert(offsetof(CountFlagOwner, Count_5c) == 0x5c);

// True when Count_5c and Count_24 are both <= 0 and Flag_20 equals 1.
bool Counts_Clear_And_Flag20_Set(void* self) {
    auto* owner = static_cast<CountFlagOwner*>(self);
    return owner->Count_5c <= 0 && owner->Flag_20 == 1 && owner->Count_24 <= 0;
}
REIMPL_REPLACE(0x140342dc0, Counts_Clear_And_Flag20_Set);

// ---- 0x14030ac40 ----------------------------------------------------------
// Original name unknown. Session-like object. When the debug flag at
// 0x140b30690 is set, the debug string at 0x140b306dd is logged through
// 0x14044f130. Then 0x14025c490 gets the pointers at +0xff0 and +0xdd0, the
// two flags are cleared and the string at +0x26b8 is resized to 0 with
// character 0 (string::resize(n, ch) at 0x140201910).
struct SessionTextObject {
    std::uint8_t Pad0[0xdd0];
    void* Pointer_dd0;
    std::uint8_t Pad_dd8[0xff0 - 0xdd8];
    void* Pointer_ff0;
    std::uint8_t Pad_ff8[0x26b1 - 0xff8];
    std::uint8_t Flag_26b1;
    std::uint8_t Pad_26b2[0x26b8 - 0x26b2];
    std::uint8_t Text_26b8[0x20];  // MSVC std::string (0x20 bytes)
    std::uint8_t Flag_26d8;
};
static_assert(offsetof(SessionTextObject, Pointer_dd0) == 0xdd0);
static_assert(offsetof(SessionTextObject, Pointer_ff0) == 0xff0);
static_assert(offsetof(SessionTextObject, Flag_26b1) == 0x26b1);
static_assert(offsetof(SessionTextObject, Text_26b8) == 0x26b8);
static_assert(offsetof(SessionTextObject, Flag_26d8) == 0x26d8);

void Reset_Text_And_Flags(void* self) {
    auto* object = static_cast<SessionTextObject*>(self);
    if (*engine::video::Field<std::uint64_t,0x140b30690>() != 0) {
        leaf::Stop_Movie_Rendering_RN();  // 0x14044f130 ignores rcx
    }
    leaf::Remove_From_Six_Render_Lists_CE(object->Pointer_ff0, object->Pointer_dd0);
    object->Flag_26b1 = 0;
    object->Flag_26d8 = 0;
    leaf::Resize_String_UA(object->Text_26b8, std::uintptr_t{0}, std::uintptr_t{0});
}
REIMPL_REPLACE(0x14030ac40, Reset_Text_And_Flags);

// ---- 0x140354c80 ----------------------------------------------------------
// Owner with a pointer at +0xc8. When it is set, 0x1402648b0 maps it to the
// record owner that receives the record (leaf::Store_Record_And_Set_Flag20).
struct RecordForwardOwner {
    std::uint8_t Pad0[0xc8];
    void* Owner_c8;
};
static_assert(offsetof(RecordForwardOwner, Owner_c8) == 0xc8);

void Store_Record_Via_Field_C8(void* self, std::int32_t index, const void* record) {
    auto* owner = static_cast<RecordForwardOwner*>(self);
    if (owner->Owner_c8 == nullptr) {
        return;
    }
    void* target = game::Get_Hierarchy_Model( owner->Owner_c8);
    leaf::Store_Record_And_Set_Flag20(target, index, record);
}
REIMPL_REPLACE(0x140354c80, Store_Record_Via_Field_C8);

}  // namespace

namespace leaf {

} // namespace leaf

// ---- 0x140288850 (added in review; callee in this file) --------------------
// Original name unknown. Looks up the n-th active item of the global list at
// 0x140a172d0 (0x140331d10, n passed through in edx) and stores it at +0x68
// when found. Returns the lookup result left in rax.
struct ActiveItemHolder {
    std::uint8_t Pad0[0x68];
    void* Item_68;
};
static_assert(offsetof(ActiveItemHolder, Item_68) == 0x68);

void* Select_Nth_Active_Item(void* self, std::int32_t n) {
    void* item = Find_Nth_Active_Item((&engine::factions::Primary()), n);
    if (item != nullptr) {
        static_cast<ActiveItemHolder*>(self)->Item_68 = item;
    }
    return item;
}
REIMPL_REPLACE(0x140288850, Select_Nth_Active_Item);
namespace leaf { void Set_Transform_Tail(void* owner, float a, float b, float c, float d) { ::Set_Transform_Tail(owner, a, b, c, d); } }  // 0x140261e00
namespace leaf { void Reset_Text_And_Flags_Entry(void* self) { ::Reset_Text_And_Flags(self); } }  // 0x14030ac40
namespace leaf { void Zero_Object_6c_Entry(void* self) { Zero_Object_6c(self); } }  // 0x1402364c0
namespace leaf { void Get_Transform_Translation_Entry(void* owner, float* out) { ::Get_Transform_Translation(owner, out); } }  // 0x140261a40
namespace leaf { bool Counts_Clear_And_Flag20_Set_R(void* self) { return ::Counts_Clear_And_Flag20_Set(self); } } // 0x140342dc0

namespace leaf {void Store_Record_Via_Field_C8_R(void* self,std::int32_t index,const void* record){::Store_Record_Via_Field_C8(self,index,record);}}

namespace engine::graphics {void Set_Game_Scene_Ambient(void* scene,const void* words,std::int32_t index){::Set_Element_Vec3(scene,static_cast<const std::uint32_t*>(words),index);}}
