#include "leaf_api_fb.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/model_access.hpp"
// Leaf group fb: list, record, name-table and hook-forwarding routines. Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/application/background_cursor.hpp"
#include "game/leaf/leaf_ha/leaf_api_ha.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"

namespace game {
// CRC-32 over bytes (0x140215a30), defined in game/crc32.cpp.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_fb {
namespace {

// Flips the sign bit of a float (the original xors the dword with 0x80000000,
// the constant at 0x140800860).
float Flip_Sign(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    bits ^= 0x80000000u;
    std::memcpy(&value, &bits, sizeof value);
    return value;
}

// ---- 0x14025acf0 ------------------------------------------------------------
// Original name unknown. Fills count 16-byte records at records: each gets an
// empty list head (a new self-linked 0x18-byte sentinel node) and a zero size.
// Then 0x140259c50 is called with (end, end, owner); with an empty range that
// call does nothing. Returns the end of the records.
struct ListNode24 {
    ListNode24* Next_00;
    ListNode24* Prev_08;
    std::uint8_t Value_10[8];
};
static_assert(sizeof(ListNode24) == 0x18);
static_assert(offsetof(ListNode24, Prev_08) == 0x08);

struct ListHeadRecord {
    ListNode24* Head_00;
    std::uint64_t Size_08;
};
static_assert(sizeof(ListHeadRecord) == 0x10);

ListHeadRecord* Init_Empty_List_Records(void* owner, ListHeadRecord* records, std::uintptr_t count) {
    (void)owner;
    return reinterpret_cast<ListHeadRecord*>(engine::lua::Construct_Event_Lists(reinterpret_cast<game_stl::List*>(records),count));
}

// ---- 0x14025d890 ------------------------------------------------------------
// Original name unknown. Compares the product of two global ints (0x140b0a118
// and 0x140b0a114, read as int32) with 1.3 * self.Pair_24 * self.Pair_28, using
// double arithmetic. The product is stored into the owner's pair (Pair_24 gets
// the second global, Pair_28 the first) unless the product is at least the
// scaled value; a NaN from the scaled value stores, as the original's jae does
// not jump on unordered. Returns the product as an unsigned 32-bit value (the
// original leaves it in eax on both paths).
struct PairOwner {
    std::uint8_t Unknown00[0x24];
    std::int32_t Pair_24;
    std::int32_t Pair_28;
};
static_assert(offsetof(PairOwner, Pair_24) == 0x24);
static_assert(offsetof(PairOwner, Pair_28) == 0x28);

constexpr double kPairScale = 1.3;  // double at 0x140858810

// ---- 0x140260630 ------------------------------------------------------------
// Original name unknown. Assigns the game string argument to the owner's name
// (skipped when the argument is the name itself), finds or creates the object
// for the name through 0x14025e990(name, true, false), and replaces the
// owner's object at +0x78: the old object gets vtable slot 1, the new one slot
// 0 (the same pattern as Replace_Object_140 in leaf_ez).
struct NameObjectOwner {
    std::uint8_t Unknown00[0x50];
    statics::GameString Name_50;
    std::uint8_t Unknown70[0x8];
    void* Object_78;
};
static_assert(offsetof(NameObjectOwner, Name_50) == 0x50);
static_assert(offsetof(NameObjectOwner, Object_78) == 0x78);

void Set_Name_And_Object(void* self_void, const statics::GameString* name) {
    engine::graphics::Set_Texture_Rect_Name(self_void,name);
}

// ---- 0x140260c20 ------------------------------------------------------------
// Original name unknown. Calls the hook at global 0x140b0a120 with
// (p2, uint32 p3, p4, p5); when the global is null it returns 0. A non-zero
// result is passed on with p6 to 0x140260a00 (p1, p6, 0), and the result is
// returned.
using Hook_0x140b0a120 = std::intptr_t (*)(void*, std::uint32_t, std::uintptr_t, std::uintptr_t);

std::intptr_t Call_Hook_And_Attach(void* p1, void* p2, std::uint32_t p3, std::uintptr_t p4, std::uintptr_t p5,
                                   void* p6) {
    return engine::text::Add_Memory_Font(p1,p2,p3,reinterpret_cast<void*>(p4),reinterpret_cast<std::uint32_t*>(p5),static_cast<const char*>(p6));
}

// ---- 0x140260c90 ------------------------------------------------------------
// Original name unknown. Searches the circular list at self+8 for a node whose
// key (+0x10) equals the argument. When found, its count at +0x3c is
// incremented and true is returned; otherwise false.
struct KeyedNode {
    KeyedNode* Next_00;
    KeyedNode* Prev_08;
    void* Key_10;
    std::uint8_t Unknown18[0x24];
    std::int32_t Count_3c;
};
static_assert(sizeof(KeyedNode) == 0x40);
static_assert(offsetof(KeyedNode, Key_10) == 0x10);
static_assert(offsetof(KeyedNode, Count_3c) == 0x3c);

struct KeyedListOwner {
    std::uint8_t Unknown00[0x8];
    KeyedNode* Head_08;
};
static_assert(offsetof(KeyedListOwner, Head_08) == 0x08);

bool Find_Key_And_Bump_Count(void* self_void, void* key) {
    return engine::text::Retain_Font(self_void,key);
}

// ---- 0x140261370 ------------------------------------------------------------
// Original name unknown. When the list at +8 has entries (count at +0x10), each
// node's object (+0x10, a 0x98-byte object) is destroyed through 0x14026ff60,
// freed with the sized delete and cleared. Then the list is tidied through
// 0x1402613f0 and the byte at +0 is cleared.
struct OwnedObjectNode {
    OwnedObjectNode* Next_00;
    OwnedObjectNode* Prev_08;
    void* Object_10;
};
static_assert(offsetof(OwnedObjectNode, Object_10) == 0x10);

struct OwnedObjectList {
    std::uint8_t Flag_00;
    std::uint8_t Unknown01[0x7];
    OwnedObjectNode* Head_08;
    std::uintptr_t Count_10;
};
static_assert(offsetof(OwnedObjectList, Head_08) == 0x08);
static_assert(offsetof(OwnedObjectList, Count_10) == 0x10);

void Clear_Owned_Object_List(void* self_void) {
    engine::text::Shutdown_Font_Manager(self_void);
}

// ---- 0x140261590 ------------------------------------------------------------
// Original name unknown. Copies the pointer-sized value at +0x40 through
// 0x140140510 (dst.+40 from src.+40), then copies the twelve dwords at +0x10
// to +0x3c. Returns dst.
struct RecordCopy {
    std::uint8_t Unknown00[0x10];
    std::uint32_t Dword_10[12];
    void* Pointer_40;
};
static_assert(offsetof(RecordCopy, Dword_10) == 0x10);
static_assert(offsetof(RecordCopy, Pointer_40) == 0x40);

void* Copy_Record_Fields(void* dst_void, const void* src_void) {
    auto* dst = static_cast<RecordCopy*>(dst_void);
    const auto* src = static_cast<const RecordCopy*>(src_void);
    leaf::Copy_View_State_QI(dst->Pointer_40, src->Pointer_40);
    for (int i = 0; i < 12; ++i) {
        dst->Dword_10[i] = src->Dword_10[i];
    }
    return dst;
}

// ---- 0x1402616d0 ------------------------------------------------------------
// Original name unknown. Writes the negated values of three floats of the block
// at owner+0x40 (at +8, +0x18 and +0x28) to out[0..2] (sign bit flipped).
struct SparseFloatBlock {
    std::uint8_t Unknown00[0x8];
    float X_08;
    std::uint8_t Unknown0c[0xc];
    float Y_18;
    std::uint8_t Unknown1c[0xc];
    float Z_28;
};
static_assert(offsetof(SparseFloatBlock, X_08) == 0x08);
static_assert(offsetof(SparseFloatBlock, Y_18) == 0x18);
static_assert(offsetof(SparseFloatBlock, Z_28) == 0x28);

struct SparseFloatOwner {
    std::uint8_t Unknown00[0x40];
    SparseFloatBlock* Block_40;
};
static_assert(offsetof(SparseFloatOwner, Block_40) == 0x40);

void Negate_Block_Components(void* self_void, float* out) {
    const SparseFloatBlock* block = static_cast<SparseFloatOwner*>(self_void)->Block_40;
    out[0] = Flip_Sign(block->X_08);
    out[1] = Flip_Sign(block->Y_18);
    out[2] = Flip_Sign(block->Z_28);
}

// ---- 0x140261b50 ------------------------------------------------------------
// Original name unknown. Stores four floats (a, b, c, d) into the target at
// owner+0x40 (+0x50, +0x54, +0x58, +0x5c), sets its dword at +0x44 to 1 and
// calls 0x140141260 and 0x1401417c0 on it. Then stores e and f at +0x30 and +0x34
// of the target (re-read from the owner) and makes the same two calls. Both
// callees return void.
struct RefreshTarget {
    std::uint8_t Unknown00[0x30];
    float E_30;
    float F_34;
    std::uint8_t Unknown38[0xc];
    std::uint32_t Flag_44;
    std::uint8_t Unknown48[0x8];
    float A_50;
    float B_54;
    float C_58;
    float D_5c;
};
static_assert(offsetof(RefreshTarget, E_30) == 0x30);
static_assert(offsetof(RefreshTarget, Flag_44) == 0x44);
static_assert(offsetof(RefreshTarget, A_50) == 0x50);
static_assert(offsetof(RefreshTarget, D_5c) == 0x5c);

struct RefreshOwner {
    std::uint8_t Unknown00[0x40];
    RefreshTarget* Target_40;
};
static_assert(offsetof(RefreshOwner, Target_40) == 0x40);

void Set_Target_Floats_And_Refresh(void* self_void, float a, float b, float c, float d, float e, float f) {
    RefreshTarget* target = static_cast<RefreshOwner*>(self_void)->Target_40;
    target->A_50 = a;
    target->B_54 = b;
    target->C_58 = c;
    target->D_5c = d;
    target->Flag_44 = 1;
    leaf::Dispatch_Box_Layout_By_Mode(target);
    leaf::Update_Camera_Frusta_QP(target);
    target = static_cast<RefreshOwner*>(self_void)->Target_40;
    target->E_30 = e;
    target->F_34 = f;
    leaf::Dispatch_Box_Layout_By_Mode(target);
    leaf::Update_Camera_Frusta_QP(target);
}

// ---- 0x140264690 ------------------------------------------------------------
// Original name unknown. For the object at owner+0x48: calls its vtable slot 4,
// which returns a node pointer. When that is non-null, the node list is walked
// through +8 until the global sentinel at 0x140a12370 is reached (a null link
// returns without change); then the byte at +0x198 of the object is set to the
// argument.
struct NodeLink {
    std::uint8_t Unknown00[0x8];
    NodeLink* Next_08;
};
static_assert(offsetof(NodeLink, Next_08) == 0x08);

struct FlagObject {
    std::uint8_t Unknown00[0x198];
    std::uint8_t Flag_198;
};
static_assert(offsetof(FlagObject, Flag_198) == 0x198);

struct FlagOwner {
    std::uint8_t Unknown00[0x48];
    FlagObject* Object_48;
};
static_assert(offsetof(FlagOwner, Object_48) == 0x48);

void Set_Flag_198_If_Listed(void* self_void, std::uint8_t value) {
    FlagObject* object = static_cast<FlagOwner*>(self_void)->Object_48;
    if (object == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(object);
    auto* node = static_cast<NodeLink*>(reinterpret_cast<void* (*)(void*)>(vtable[4])(object));
    if (node == nullptr) {
        return;
    }
    const void* sentinel = engine::graphics::Hierarchy_Type<void>();
    while (static_cast<const void*>(node) != sentinel) {
        node = node->Next_08;
        if (node == nullptr) {
            return;
        }
    }
    object->Flag_198 = value;
}

// ---- 0x140264780 -----------------------------------------------------------
// Original name unknown. Returns the dword at +0xc0 when the pointer at +0xb8
// is non-null, otherwise 0.
struct FieldC0Owner {
    std::uint8_t Unknown00[0xb8];
    void* Pointer_B8;
    std::uint32_t Value_C0;
};
static_assert(offsetof(FieldC0Owner, Pointer_B8) == 0xb8);
static_assert(offsetof(FieldC0Owner, Value_C0) == 0xc0);

std::uint32_t Get_Field_C0_If_B8(void* self_void) {
    auto* self = static_cast<FieldC0Owner*>(self_void);
    if (self->Pointer_B8 == nullptr) {
        return 0;
    }
    return self->Value_C0;
}

// ---- 0x140264890 -----------------------------------------------------------
// Original name unknown. For an index below 8, returns whether the int32 at
// +0x20 + index*4 equals 1; false otherwise.
struct IntArrayOwner {
    std::uint8_t Unknown00[0x20];
    std::int32_t Value_20[8];
};
static_assert(offsetof(IntArrayOwner, Value_20) == 0x20);

bool Field_20_Is_One(void* self_void, std::uint32_t index) {
    if (index >= 8) {
        return false;
    }
    return static_cast<IntArrayOwner*>(self_void)->Value_20[index] == 1;
}

// ---- 0x140263410 ------------------------------------------------------------
// Original name unknown. Stores the argument byte at +0x10b8 of the owner. When
// the owner's enabled byte (+0) is set: if the argument is clear or the byte at
// +0x10b9 is clear, +0x10ba is cleared and ShowCursor(0) is called up to 101
// times (until it returns below 1), then 0x14013eac0 is tail-called. Otherwise
// +0x10ba is set, ShowCursor(1) is called up to 101 times (until it returns
// above 0), then 0x14013ea90 is tail-called. ShowCursor is the game's import
// slot 0x1407fd850. Both tail targets return void.
using Show_Cursor_Fn = int (*)(int);

struct CursorOwner {
    std::uint8_t Enabled_00;
    std::uint8_t Unknown01[0x10b7];
    std::uint8_t Visible_10b8;
    std::uint8_t Flag_10b9;
    std::uint8_t Flag_10ba;
};
static_assert(offsetof(CursorOwner, Visible_10b8) == 0x10b8);
static_assert(offsetof(CursorOwner, Flag_10b9) == 0x10b9);
static_assert(offsetof(CursorOwner, Flag_10ba) == 0x10ba);

void Update_Cursor_Visibility(void* self_void, std::uint8_t visible) {
    auto* self = static_cast<CursorOwner*>(self_void);
    self->Visible_10b8 = visible;
    if (self->Enabled_00 == 0) {
        return;
    }
    if(!engine::application::Desktop_Cursor_Allowed()){self->Flag_10ba=visible!=0&&self->Flag_10b9!=0;return;}
    const Show_Cursor_Fn show_cursor = *reimpl::at<Show_Cursor_Fn>(reimpl::Import::USER32_ShowCursor);
    if (visible == 0 || self->Flag_10b9 == 0) {
        self->Flag_10ba = 0;
        for (int attempt = 0; attempt <= 100; ++attempt) {
            if (show_cursor(0) < 1) {
                break;
            }
        }
        leaf::Hide_Device_Cursor_LZ();
        return;
    }
    self->Flag_10ba = 1;
    for (int attempt = 0; attempt <= 100; ++attempt) {
        if (show_cursor(1) > 0) {
            break;
        }
    }
    leaf::Show_Device_Cursor_LY();
}

}  // namespace
}  // namespace leaf_fb

REIMPL_REPLACE(0x14025acf0, leaf_fb::Init_Empty_List_Records);
REIMPL_REPLACE(0x140260630, leaf_fb::Set_Name_And_Object);
REIMPL_REPLACE(0x140260c20, leaf_fb::Call_Hook_And_Attach);
REIMPL_REPLACE(0x140260c90, leaf_fb::Find_Key_And_Bump_Count);
REIMPL_REPLACE(0x140261370, leaf_fb::Clear_Owned_Object_List);
REIMPL_REPLACE(0x140261590, leaf_fb::Copy_Record_Fields);
REIMPL_REPLACE(0x1402616d0, leaf_fb::Negate_Block_Components);
REIMPL_REPLACE(0x140261b50, leaf_fb::Set_Target_Floats_And_Refresh);

REIMPL_REPLACE(0x140264690, leaf_fb::Set_Flag_198_If_Listed);
REIMPL_REPLACE(0x140264780, leaf_fb::Get_Field_C0_If_B8);
REIMPL_REPLACE(0x140264890, leaf_fb::Field_20_Is_One);
REIMPL_REPLACE(0x140263410, leaf_fb::Update_Cursor_Visibility);
namespace leaf { void Set_Flag_198_If_Listed_Entry(void* self_void, std::uint8_t value) { leaf_fb::Set_Flag_198_If_Listed(self_void, value); } }  // 0x140264690

namespace leaf {void Set_Camera_Orthographic_FB(void* p,float left,float right,float bottom,float top,float near_z,float far_z){leaf_fb::Set_Target_Floats_And_Refresh(p,left,right,bottom,top,near_z,far_z);}}

namespace leaf {void* Copy_Camera_Record_FB(void* destination,const void* source){return leaf_fb::Copy_Record_Fields(destination,source);}}

namespace leaf {
std::uint32_t Get_Field_C0_If_B8_FB(void* self) {
    return leaf_fb::Get_Field_C0_If_B8(self);
}
}

namespace leaf {
bool Field_20_Is_One_FB(void* self, std::int32_t index) {
    return leaf_fb::Field_20_Is_One(self, static_cast<std::uint32_t>(index));
}
}

namespace leaf {void Update_Cursor_Visibility_FB(void* self,std::uint8_t value){leaf_fb::Update_Cursor_Visibility(self,value);}}
