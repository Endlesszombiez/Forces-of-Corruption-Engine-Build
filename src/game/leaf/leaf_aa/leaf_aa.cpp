#include "game/statics/msvc_stl.hpp"
#include "game/ui/component_text.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/modes/manager.hpp"
// Leaf group aa: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <string>

#include <new>

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"

namespace {

// ---- 0x1402813c0 ------------------------------------------------------------
// Original name unknown. Returns self->+0x84, plus the int at +0x2fb0 of the
// object at self->+0x68 when that object exists and the flag test 0x14028afb0
// on the global at 0x140b153e0 does not return 1.
struct Child68 {
    std::uint8_t Pad0[0x2fb0];
    std::int32_t Int_2fb0;
};
static_assert(offsetof(Child68, Int_2fb0) == 0x2fb0);

struct Owner813 {
    std::uint8_t Pad0[0x68];
    Child68* Child_68;
    std::uint8_t Pad70[0x84 - 0x70];
    std::int32_t Int_84;
};
static_assert(offsetof(Owner813, Child_68) == 0x68);
static_assert(offsetof(Owner813, Int_84) == 0x84);

std::int32_t Int_84_Plus_Child_2fb0(void* self) {
    auto* owner = static_cast<Owner813*>(self);
    const std::uint8_t flag =
        static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()));
    if (flag != 1 && owner->Child_68 != nullptr) {
        return owner->Child_68->Int_2fb0 + owner->Int_84;
    }
    return owner->Int_84;
}
REIMPL_REPLACE(0x1402813c0, Int_84_Plus_Child_2fb0);

// ---- 0x140282190 ------------------------------------------------------------
// Original name unknown. Counter with current value at +0x84 and limit at
// +0x88. When current < limit, tail-calls 0x140288980(self, current + 1, 1, 1)
// and returns its result; otherwise returns the current value.
struct Counter84 {
    std::uint8_t Pad0[0x84];
    std::int32_t Int_84;
    std::int32_t Int_88;
};
static_assert(offsetof(Counter84, Int_84) == 0x84);
static_assert(offsetof(Counter84, Int_88) == 0x88);

std::uint32_t Advance_84_If_Below_88(void* self) {
    auto* counter = static_cast<Counter84*>(self);
    if (counter->Int_84 < counter->Int_88) {
        return static_cast<std::uint32_t>(leaf::Set_Technology_Level_YD(self, counter->Int_84 + 1,
                                           std::uint8_t{1}, std::uint8_t{1}));
    }
    return static_cast<std::uint32_t>(counter->Int_84);
}
REIMPL_REPLACE(0x140282190, Advance_84_If_Below_88);

// ---- 0x140282450 ------------------------------------------------------------
// Original name unknown. Walks a std::map-shaped tree (head at +0, size at +8)
// in order. Returns false at the first node whose two pointers at +0x28 and
// +0x30 differ, otherwise true (also true for an empty tree). The traversal
// is the MSVC _Tree increment; nodes use the MSVC layout (left, parent, right,
// isnil byte at +0x19).
struct TreeNode {
    TreeNode* Left_0;
    TreeNode* Parent_8;
    TreeNode* Right_10;
    std::uint8_t Pad18[1];
    std::uint8_t IsNil_19;
    std::uint8_t Pad1a[0x28 - 0x1a];
    void* First_28;
    void* Second_30;
};
static_assert(offsetof(TreeNode, Right_10) == 0x10);
static_assert(offsetof(TreeNode, IsNil_19) == 0x19);
static_assert(offsetof(TreeNode, First_28) == 0x28);
static_assert(offsetof(TreeNode, Second_30) == 0x30);

struct PairTree {
    TreeNode* Head_0;
    std::uint64_t Size_8;
};
static_assert(offsetof(PairTree, Size_8) == 0x8);

TreeNode* Tree_Next(TreeNode* node) {
    if (node->Right_10->IsNil_19 == 0) {
        TreeNode* cur = node->Right_10;
        while (cur->Left_0->IsNil_19 == 0) {
            cur = cur->Left_0;
        }
        return cur;
    }
    TreeNode* child = node;
    TreeNode* cand = node->Parent_8;
    while (cand->IsNil_19 == 0 && child == cand->Right_10) {
        child = cand;
        cand = cand->Parent_8;
    }
    return cand;
}

bool Tree_All_Pairs_Equal(void* self) {
    auto* tree = static_cast<PairTree*>(self);
    if (tree->Size_8 == 0) {
        return true;
    }
    TreeNode* head = tree->Head_0;
    for (TreeNode* node = head->Left_0; node != head; node = Tree_Next(node)) {
        if (node->First_28 != node->Second_30) {
            return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x140282450, Tree_All_Pairs_Equal);

// ---- 0x14028aec0 ------------------------------------------------------------
// Original name unknown. Returns false for id 0xffffffff. Otherwise looks up
// an entry through 0x14028a7a0 (given self and the id in rdx); the entry's id
// at +8 must be set (not 0xffffffff) and equal to `id`.
struct IdEntry {
    std::uint8_t Pad0[8];
    std::uint32_t Id_8;
};
static_assert(offsetof(IdEntry, Id_8) == 0x8);

bool Entry_Id_Equals(void* self, std::uint32_t id) {
    if (id == 0xffffffffu) {
        return false;
    }
    // The original passes its rdx (the id) through to the lookup.
    void* entry = static_cast<void*>(leaf::Next_Mode_Record_PA(self));
    if (entry == nullptr) {
        return false;
    }
    const std::uint32_t entry_id = static_cast<IdEntry*>(entry)->Id_8;
    if (entry_id == 0xffffffffu) {
        return false;
    }
    return id == entry_id;
}
REIMPL_REPLACE(0x14028aec0, Entry_Id_Equals);

// ---- 0x14029b350 ------------------------------------------------------------
// Original name unknown. Copy assignment: copies three dwords, the sub-object
// at +0x10 (through 0x14029b2c0), the dword at +0x28, the std::string at +0x30
// (through string::assign, skipped when both are the same object) and the byte
// at +0x50. Returns the destination.
struct CopyRec {
    std::int32_t A_0;
    std::int32_t B_4;
    std::int32_t C_8;
    std::uint8_t Pad0c[4];
    std::uint8_t Sub_10[0x18];
    std::int32_t Int_28;
    std::string Name_30;
    std::uint8_t Byte_50;
};
static_assert(sizeof(std::string) == 0x20);
static_assert(offsetof(CopyRec, Sub_10) == 0x10);
static_assert(offsetof(CopyRec, Int_28) == 0x28);
static_assert(offsetof(CopyRec, Name_30) == 0x30);
static_assert(offsetof(CopyRec, Byte_50) == 0x50);

CopyRec* Copy_Assign_CopyRec(CopyRec* self, CopyRec* src) {
    self->A_0 = src->A_0;
    self->B_4 = src->B_4;
    self->C_8 = src->C_8;
    static_cast<void*>(leaf::Assign_Dword_Vector_BT(static_cast<void*>(self->Sub_10),
                        static_cast<void*>(src->Sub_10)));
    self->Int_28 = src->Int_28;
    if (&self->Name_30 != &src->Name_30) {
        leaf::Assign_String_TA(static_cast<void*>(&self->Name_30),
                           src->Name_30.data(), src->Name_30.size());
    }
    self->Byte_50 = src->Byte_50;
    return self;
}
REIMPL_REPLACE(0x14029b350, Copy_Assign_CopyRec);

// ---- 0x1402d0600 ------------------------------------------------------------
// Original name unknown. Clamps `fraction` to [0, 1] and stores it at +0xfc.
// Stores base + (top - base) * clamped at +0x34, where base (+0x44) and top
// (+0x48) come from the FloatRange at +0x148 when the flag at +0x10e is set
// and from the global at 0x140a2a6f0 otherwise. When `commit` is non-zero,
// copies +0x34 into +0x30 and the clamped value into +0xf8.
struct FloatRange {
    std::uint8_t Pad0[0x44];
    float Base_44;
    float Top_48;
};
static_assert(offsetof(FloatRange, Base_44) == 0x44);
static_assert(offsetof(FloatRange, Top_48) == 0x48);

struct Lerp1402d06 {
    std::uint8_t Pad0[0x30];
    float Copy_30;  // raw copy of Value_34 when committed
    float Value_34;
    std::uint8_t Pad38[0xf8 - 0x38];
    float Clamped_f8;
    float Fraction_fc;
    std::uint8_t Pad100[0x10e - 0x100];
    std::uint8_t Use_Alt_10e;
    std::uint8_t Pad10f[0x148 - 0x10f];
    FloatRange* Alt_148;
};
static_assert(offsetof(Lerp1402d06, Copy_30) == 0x30);
static_assert(offsetof(Lerp1402d06, Value_34) == 0x34);
static_assert(offsetof(Lerp1402d06, Clamped_f8) == 0xf8);
static_assert(offsetof(Lerp1402d06, Fraction_fc) == 0xfc);
static_assert(offsetof(Lerp1402d06, Use_Alt_10e) == 0x10e);
static_assert(offsetof(Lerp1402d06, Alt_148) == 0x148);

void Set_Clamped_Fraction_Lerp(void* self, float fraction, std::uint8_t commit) {
    auto* obj = static_cast<Lerp1402d06*>(self);
    // Same compare order as the original: a NaN input passes through as NaN.
    const float clamped = (0.0f > fraction) ? 0.0f : ((1.0f < fraction) ? 1.0f : fraction);
    const FloatRange* range = (obj->Use_Alt_10e != 0)
                                  ? obj->Alt_148
                                  : engine::camera::Tactical_Settings_As<FloatRange>(engine::camera::Tactical_Kind::Unlocked);
    obj->Fraction_fc = clamped;
    obj->Value_34 = (range->Top_48 - range->Base_44) * clamped + range->Base_44;
    if (commit != 0) {
        obj->Copy_30 = obj->Value_34;
        obj->Clamped_f8 = clamped;
    }
}
REIMPL_REPLACE(0x1402d0600, Set_Clamped_Fraction_Lerp);

// ---- 0x1402f4940 ------------------------------------------------------------
// Original name unknown. Unless (`dl` != 0 and the flag at +0x5a2 is 0), copies
// the dword at +0x59c into +0x598. Then, when `r8` is zero, stores 0x0100 at
// +0x5c4; when `r8` is non-zero, tail-calls the cleanup 0x1402e7620.
struct Counters5a2 {
    std::uint8_t Pad0[0x598];
    std::int32_t Int_598;
    std::int32_t Int_59c;
    std::uint8_t Pad5a0[2];
    std::uint8_t Flag_5a2;
    std::uint8_t Pad5a3[0x5c4 - 0x5a3];
    std::uint16_t Word_5c4;
};
static_assert(offsetof(Counters5a2, Int_598) == 0x598);
static_assert(offsetof(Counters5a2, Int_59c) == 0x59c);
static_assert(offsetof(Counters5a2, Flag_5a2) == 0x5a2);
static_assert(offsetof(Counters5a2, Word_5c4) == 0x5c4);

void Reset_Counter_598_And_Cleanup(void* self, std::uintptr_t dl, std::uintptr_t r8) {
    auto* obj = static_cast<Counters5a2*>(self);
    if (static_cast<std::uint8_t>(dl) != 0 && obj->Flag_5a2 == 0) {
        return;
    }
    obj->Int_598 = obj->Int_59c;
    if (static_cast<std::uint8_t>(r8) != 0) {
        // The tail jump leaves rdx and r8 as they came in.
        leaf::Clear_UI_Entries_BW(self);
        return;
    }
    obj->Word_5c4 = 0x0100;
}
REIMPL_REPLACE(0x1402f4940, Reset_Counter_598_And_Cleanup);

}  // namespace
namespace leaf {void Reset_Command_Counter_AA(void* self,std::uintptr_t first,std::uintptr_t second){::Reset_Counter_598_And_Cleanup(self,first,second);}}
namespace leaf {void Set_Clamped_Fraction_Lerp_AA(void* self,float fraction,std::uint8_t commit){::Set_Clamped_Fraction_Lerp(self,fraction,commit);}}

// ---- 0x1402f9c30 (leaf::) ---------------------------------------------------
// Original name unknown. Fetches the factory at table entry 0x218 through
// 0x140347b50. Returns false for a null factory, otherwise true when 0x14034ce60
// reports the factory does not have the flag (its result is zero).
bool leaf::Factory_0x218_Not_Flagged() {
    void* factory = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x218));
    if (factory == nullptr) {
        return false;
    }
    return !leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(factory));
}
REIMPL_REPLACE(0x1402f9c30, leaf::Factory_0x218_Not_Flagged);

namespace {


// ---- 0x140309a80 ------------------------------------------------------------
// Original name unknown. Looks up the factory at table entry `index` through
// 0x140347b50 and, when it exists, calls 0x1403095c0 with self, the factory,
// the two 64-bit values (r8, r9) and the four stack arguments (an int and three
// bytes), in that order.
void Create_From_Factory_Table(void* self, std::int32_t index, std::uintptr_t p3,
                               std::uintptr_t p4, std::int32_t p5, std::uint8_t p6,
                               std::uint8_t p7, std::uint8_t p8) {
    void* factory = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
    if (factory != nullptr) {
        leaf::Configure_Object_Icon_TS(reinterpret_cast<std::uintptr_t>(self), factory, reinterpret_cast<void *>(p3), reinterpret_cast<void *>(p4), p5, p6, p7, p8);
    }
}
REIMPL_REPLACE(0x140309a80, Create_From_Factory_Table);

// ---- 0x140310830 ------------------------------------------------------------
// Original name unknown. `param` holds a pointer at +8 to an object with an int
// at +0x10, and a float scale at +0x40. Returns (float)count * self->+0x1000 *
// param->+0x40, or 0 when the pointer at +8 is null. Before that, the value
// returned by 0x14025e960 (as a float) is compared with self->+0x1008; when they
// differ (or are unordered), self->+0x1000 is set to self->+0xff8 divided by a
// second call to 0x14025e960. The cached +0x1008 value is never written here.
struct Scale310 {
    std::uint8_t Pad0[0xff8];
    float Base_ff8;
    std::uint8_t Padffc[4];
    float Scale_1000;
    std::uint8_t Pad1004[4];
    float Cached_1008;
};
static_assert(offsetof(Scale310, Base_ff8) == 0xff8);
static_assert(offsetof(Scale310, Scale_1000) == 0x1000);
static_assert(offsetof(Scale310, Cached_1008) == 0x1008);

struct Count310 {
    std::uint8_t Pad0[0x10];
    std::int32_t Count_10;
};
static_assert(offsetof(Count310, Count_10) == 0x10);

struct Param310 {
    std::uint8_t Pad0[8];
    Count310* Count_8;
    std::uint8_t Pad10[0x40 - 0x10];
    float Scale_40;
};
static_assert(offsetof(Param310, Count_8) == 0x8);
static_assert(offsetof(Param310, Scale_40) == 0x40);

float Count_Times_Scale_Fraction(void* self, void* param) {
    auto* p = static_cast<Param310*>(param);
    if (p->Count_8 == nullptr) {
        return 0.0f;
    }
    auto* scale = static_cast<Scale310*>(self);
    const float first = static_cast<float>(leaf::Read_First_Of_Zeroed_Pair());
    if (!(first == scale->Cached_1008)) {
        const float second = static_cast<float>(leaf::Read_First_Of_Zeroed_Pair());
        scale->Scale_1000 = scale->Base_ff8 / second;
    }
    return static_cast<float>(p->Count_8->Count_10) * scale->Scale_1000 * p->Scale_40;
}
REIMPL_REPLACE(0x140310830, Count_Times_Scale_Fraction);

// ---- 0x14034c130 ------------------------------------------------------------
// Original name unknown. self->+0x80 holds a string at +0x1f0 and a vector of
// strings (begin +0x210, end +0x218). When the index at self->+0xb8 is in range
// and not the string itself, the string at +0x1f0 is assigned from that element.
// Returns the string's data when it is non-empty, otherwise null.
struct NameObj80 {
    std::uint8_t Pad0[0x1f0];
    std::string Name_1f0;
    std::string* Begin_210;
    std::string* End_218;
};
static_assert(offsetof(NameObj80, Name_1f0) == 0x1f0);
static_assert(offsetof(NameObj80, Begin_210) == 0x210);
static_assert(offsetof(NameObj80, End_218) == 0x218);

struct Index34c {
    std::uint8_t Pad0[0x80];
    NameObj80* Obj_80;
    std::uint8_t Pad88[0xb8 - 0x88];
    std::int32_t Index_b8;
};
static_assert(offsetof(Index34c, Obj_80) == 0x80);
static_assert(offsetof(Index34c, Index_b8) == 0xb8);

const char* Assign_Indexed_Name_Return_CStr(void* self) {return engine::ui::Indexed_Component_Font_Name(self);}
REIMPL_REPLACE(0x14034c130, Assign_Indexed_Name_Return_CStr);

// ---- 0x140374da0 ------------------------------------------------------------
// Original name unknown. Returns true when (end - begin), taken at +0x1aa0 and
// +0x1a98, has any bit set above bit 2 (the test is `diff & ~7`, not `diff != 0`).
struct Range1a98 {
    std::uint8_t Pad0[0x1a98];
    std::uint64_t Begin_1a98;
    std::uint64_t End_1aa0;
};
static_assert(offsetof(Range1a98, Begin_1a98) == 0x1a98);
static_assert(offsetof(Range1a98, End_1aa0) == 0x1aa0);

bool Range_Diff_Has_Bits_Above_7(void* self) {
    auto* range = static_cast<Range1a98*>(self);
    const std::uint64_t diff = range->End_1aa0 - range->Begin_1a98;
    return (diff & ~std::uint64_t{7}) != 0;
}
REIMPL_REPLACE(0x140374da0, Range_Diff_Has_Bits_Above_7);

// ---- 0x1403751f0 ------------------------------------------------------------
// Original name unknown. Fills a 0x30-byte local through 0x14025e500 (which
// returns the buffer) and returns true when the float at +0x14 of that result
// is greater than the float at self->+0x1818.
struct Sample48 {
    std::uint8_t Pad0[0x14];
    float Value_14;
};
static_assert(offsetof(Sample48, Value_14) == 0x14);

struct Threshold1818 {
    std::uint8_t Pad0[0x1818];
    float Threshold_1818;
};
static_assert(offsetof(Threshold1818, Threshold_1818) == 0x1818);

bool Sample_Above_Threshold_1818(void* self) {
    alignas(16) std::uint8_t buffer[0x30];
    auto* sample = static_cast<Sample48*>(static_cast<void*>(leaf::Get_Current_Graphics_Detail_VR(buffer)));
    return sample->Value_14 > static_cast<Threshold1818*>(self)->Threshold_1818;
}
REIMPL_REPLACE(0x1403751f0, Sample_Above_Threshold_1818);

// ---- 0x140382510 ------------------------------------------------------------
// Original name unknown. When `target` is non-null and differs from *slot, and
// target is not one of self's pointers at +0x40, +0x50, +0xa8 or +0xc0, calls
// 0x140220e90 twice on target+0x38 (with self and the flags 0x28 and 1, each
// time after 0x140058570 supplies the first argument). Then stores target in *slot.
struct NotifyOwner {
    std::uint8_t Pad0[0x40];
    void* Ptr_40;
    std::uint8_t Pad48[0x50 - 0x48];
    void* Ptr_50;
    std::uint8_t Pad58[0xa8 - 0x58];
    void* Ptr_a8;
    std::uint8_t Padb0[0xc0 - 0xb0];
    void* Ptr_c0;
};
static_assert(offsetof(NotifyOwner, Ptr_40) == 0x40);
static_assert(offsetof(NotifyOwner, Ptr_50) == 0x50);
static_assert(offsetof(NotifyOwner, Ptr_a8) == 0xa8);
static_assert(offsetof(NotifyOwner, Ptr_c0) == 0xc0);

struct NotifyTarget {
    std::uint8_t Pad0[0x38];
    std::uint8_t Sub_38[1];  // sub-object passed to 0x140220e90 (size unknown)
};
static_assert(offsetof(NotifyTarget, Sub_38) == 0x38);

void Set_Slot_Notify_On_Change(void* self, void* target, void** slot) {
    if (target != nullptr && *slot != target) {
        auto* owner = static_cast<NotifyOwner*>(self);
        if (target != owner->Ptr_c0 && target != owner->Ptr_a8 && target != owner->Ptr_40 &&
            target != owner->Ptr_50) {
            auto* sub = static_cast<NotifyTarget*>(target)->Sub_38;
            void* manager = statics::Signal_Generator();
            leaf::Attach_Signal_If_Present_QP(manager, static_cast<void*>(sub), self,
                               std::int32_t{0x28});
            manager = statics::Signal_Generator();
            leaf::Attach_Signal_If_Present_QP(manager, static_cast<void*>(sub), self,
                               std::int32_t{1});
        }
        *slot = target;
    }
}
REIMPL_REPLACE(0x140382510, Set_Slot_Notify_On_Change);

// ---- 0x14038f9a0 ------------------------------------------------------------
// Original name unknown. Both objects have a pointer at +0x298 to a record whose
// mask at +0x1658 is compared. Returns false when either object or record is
// missing; otherwise true when either mask is zero or the masks share a bit.
struct Mask1658 {
    std::uint8_t Pad0[0x1658];
    std::uint64_t Mask_1658;
};
static_assert(offsetof(Mask1658, Mask_1658) == 0x1658);

struct Holder298 {
    std::uint8_t Pad0[0x298];
    Mask1658* Mask_298;
};
static_assert(offsetof(Holder298, Mask_298) == 0x298);

bool Masks_Overlap_Or_Unset(void* self, void* other) {
    if (other == nullptr) {
        return false;
    }
    Mask1658* theirs = static_cast<Holder298*>(other)->Mask_298;
    if (theirs == nullptr) {
        return false;
    }
    Mask1658* mine = static_cast<Holder298*>(self)->Mask_298;
    if (mine == nullptr) {
        return false;
    }
    const std::uint64_t theirs_mask = theirs->Mask_1658;
    if (theirs_mask == 0) {
        return true;
    }
    const std::uint64_t mine_mask = mine->Mask_1658;
    if (mine_mask == 0) {
        return true;
    }
    return (mine_mask & theirs_mask) != 0;
}
REIMPL_REPLACE(0x14038f9a0, Masks_Overlap_Or_Unset);

}  // namespace

// ---- 0x140390ad0 (leaf::) ---------------------------------------------------
// Original name unknown. When the pointer at self->+0xa8 is null, allocates
// 0x2c0 bytes (the game's operator new), constructs the object through
// 0x140553f00 and stores it there. A failed allocation stores null.
struct HolderA8 {
    std::uint8_t Pad0[0xa8];
    void* Ptr_a8;
};
static_assert(offsetof(HolderA8, Ptr_a8) == 0xa8);

void leaf::Ensure_Sub_A8(void* self) {
    auto* holder = static_cast<HolderA8*>(self);
    if (holder->Ptr_a8 != nullptr) {
        return;
    }
    void* memory = game_stl::Game_New(0x2c0);
    if (memory != nullptr) {
        // 0x140553f00 is the LocomotorDataPackClass constructor (returns this).
        try {holder->Ptr_a8 = new (memory) LocomotorDataPackClass();}
        catch(...) {game_stl::Game_Delete(memory,0x2c0);throw;}
        return;
    }
    holder->Ptr_a8 = nullptr;
}
REIMPL_REPLACE(0x140390ad0, leaf::Ensure_Sub_A8);

namespace {


}  // namespace

// ---- 0x140397060 (leaf::) ---------------------------------------------------
// Original name unknown. Looks for `self` in the pointer list at
// self->+0x2b0->+0xc8 (items at +0x10, count at +0x18). Returns false when any
// link is missing or the items pointer is null.
struct PointerList397 {
    std::uint8_t Pad0[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(PointerList397, Items_10) == 0x10);
static_assert(offsetof(PointerList397, Count_18) == 0x18);

struct Holder397c8 {
    std::uint8_t Pad0[0xc8];
    PointerList397* List_c8;
};
static_assert(offsetof(Holder397c8, List_c8) == 0xc8);

struct Holder397 {
    std::uint8_t Pad0[0x2b0];
    Holder397c8* Holder_2b0;
};
static_assert(offsetof(Holder397, Holder_2b0) == 0x2b0);

bool leaf::Is_In_2b0_C8_List(void* self) {
    auto* owner = static_cast<Holder397*>(self);
    Holder397c8* holder = owner->Holder_2b0;
    if (holder == nullptr || holder->List_c8 == nullptr) {
        return false;
    }
    PointerList397* list = holder->List_c8;
    if (list->Items_10 == nullptr) {
        return false;
    }
    for (std::int32_t i = 0; i < list->Count_18; ++i) {
        if (list->Items_10[i] == self) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140397060, leaf::Is_In_2b0_C8_List);

namespace {


// ---- 0x140398670 ------------------------------------------------------------
// Original name unknown. Returns false when self->+0x100 is null. Otherwise
// returns true when 0x14037bf50 (on the object at +0x100 plus 8, with 6 and the
// argument) returns a positive value.
struct Target100 {
    std::uint8_t Pad0[8];
    std::uint8_t Sub_8[1];  // sub-object passed to 0x14037bf50 (size unknown)
};
static_assert(offsetof(Target100, Sub_8) == 8);

struct Holder100 {
    std::uint8_t Pad0[0x100];
    Target100* Target_100;
};
static_assert(offsetof(Holder100, Target_100) == 0x100);

bool Sub_Query_Greater_Than_Zero(void* self, std::uintptr_t arg) {
    Target100* target = static_cast<Holder100*>(self)->Target_100;
    if (target == nullptr) {
        return false;
    }
    return static_cast<std::int32_t>(leaf::Count_Matching_Events_UP(static_cast<void*>(target->Sub_8),
                                      std::int32_t{6}, reinterpret_cast<void*>(arg))) > 0;
}
REIMPL_REPLACE(0x140398670, Sub_Query_Greater_Than_Zero);

// ---- 0x1403a84f0 ------------------------------------------------------------
// Original name unknown. Stores the three floats at `value` into self->+0x90 when
// they differ from the stored ones (an unordered compare counts as different),
// and sets bit 0 of the byte at +0x3a1 in that case.
struct Vec90Dirty {
    std::uint8_t Pad0[0x90];
    float V_90[3];
    std::uint8_t Pad9c[0x3a1 - 0x9c];
    std::uint8_t Dirty_3a1;
};
static_assert(offsetof(Vec90Dirty, V_90) == 0x90);
static_assert(offsetof(Vec90Dirty, Dirty_3a1) == 0x3a1);

void Set_Vec3_90_If_Changed(void* self, const float* value) {
    auto* obj = static_cast<Vec90Dirty*>(self);
    if (obj->V_90[0] == value[0] && obj->V_90[1] == value[1] && obj->V_90[2] == value[2]) {
        return;
    }
    obj->V_90[0] = value[0];
    obj->V_90[1] = value[1];
    obj->Dirty_3a1 |= 1;
    obj->V_90[2] = value[2];
}
REIMPL_REPLACE(0x1403a84f0, Set_Vec3_90_If_Changed);

// ---- 0x1403eeff0 ------------------------------------------------------------
// Original name unknown. Zeroes the three pointer-sized fields and sets the six
// bytes at +0x18 to 1 (written as a dword and a word of 0x01 bytes). Returns self.
struct Init1eff {
    void* A_0;
    void* B_8;
    void* C_10;
    std::uint8_t Flags_18[6];
};
static_assert(offsetof(Init1eff, C_10) == 0x10);
static_assert(offsetof(Init1eff, Flags_18) == 0x18);

void* Init_Null_Pointers_And_Set_Flags(void* self) {
    auto* obj = static_cast<Init1eff*>(self);
    obj->A_0 = nullptr;
    obj->B_8 = nullptr;
    obj->C_10 = nullptr;
    for (std::uint8_t& flag : obj->Flags_18) {
        flag = 1;
    }
    return self;
}
REIMPL_REPLACE(0x1403eeff0, Init_Null_Pointers_And_Set_Flags);

}  // namespace
namespace leaf { bool Tree_All_Pairs_Equal_Entry(void* self){return ::Tree_All_Pairs_Equal(self);} }
namespace leaf { bool Masks_Overlap_Or_Unset_Entry(void* self, void* other) { return ::Masks_Overlap_Or_Unset(self, other); } }  // 0x14038f9a0
namespace leaf { std::uint32_t Advance_84_If_Below_88_Entry(void* self) { return ::Advance_84_If_Below_88(self); } }  // 0x140282190
namespace leaf { bool Sub_Query_Greater_Than_Zero_Entry(void* self, std::uintptr_t arg) { return ::Sub_Query_Greater_Than_Zero(self, arg); } }  // 0x140398670

namespace leaf { void Set_Slot_Notify_On_Change_Entry(void* self, void* target, void** slot) { Set_Slot_Notify_On_Change(self, target, slot); } }  // 0x140382510

namespace leaf {bool Type_Has_Special_Abilities_AA(void* self){return Range_Diff_Has_Bits_Above_7(self);}}

// Public facade retains the registered private implementation and its float order.
namespace leaf {float Count_Times_Scale_Fraction(void* self,void* param){return ::Count_Times_Scale_Fraction(self,param);}}

namespace leaf {void Set_Secondary_Orientation_AA(void* self,const void* value){::Set_Vec3_90_If_Changed(self,static_cast<const float*>(value));}}
