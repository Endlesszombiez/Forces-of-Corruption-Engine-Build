#include "game/saves/metadata_storage.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/render/mesh_queries.hpp"
// Leaf group y: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_y/leaf_api_y.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"

namespace {

// ---- 0x140025b30 ------------------------------------------------------------
// Original name unknown. Sets (0, -1, flag 0) in a 13-byte record and returns it.
struct IndexFlagRecord {
    std::int32_t Index_0;
    std::int32_t Value_4;
    std::uint8_t Pad8[4];
    std::uint8_t Flag_c;
};
static_assert(offsetof(IndexFlagRecord, Value_4) == 0x4);
static_assert(offsetof(IndexFlagRecord, Flag_c) == 0xc);

void* Init_Index_Flag_Record(void* self) {
    auto* record = static_cast<IndexFlagRecord*>(self);
    record->Index_0 = 0;
    record->Value_4 = -1;
    record->Flag_c = 0;
    return self;
}
REIMPL_REPLACE(0x140025b30, Init_Index_Flag_Record);

// ---- 0x140044280 ------------------------------------------------------------
// Original name unknown. Gets the sub-object 0x140038290(self, 1); unless the
// manager's +0x30 session (0x1403400c0) reports the sub-object's id at +0x50,
// looks up the sub-object's item through its +0x298 record (0x1403739a0) and
// hands it to 0x1402d5320 with the global at 0x140b27e60 and the sub-object.
// Every read after the first call is on the sub-object, not on self.
struct NotifyObject {
    std::uint8_t Pad0[0x50];
    std::int32_t Int_50;
    std::uint8_t Pad54[0x298 - 0x54];
    void* Ptr_298;
};
static_assert(offsetof(NotifyObject, Int_50) == 0x50);
static_assert(offsetof(NotifyObject, Ptr_298) == 0x298);

struct NotifyManager {
    std::uint8_t Pad0[0x30];
    void* Ptr_30;
};
static_assert(offsetof(NotifyManager, Ptr_30) == 0x30);

void Notify_Subobject_If_Idle(void* self) {
    auto* sub = static_cast<NotifyObject*>(static_cast<void*>(leaf::Select_Minimum_Ranked_OK(self, std::uint8_t{1})));
    if (sub == nullptr) {
        return;
    }
    auto* manager = *engine::modes::Manager_Field<NotifyManager*,0x38>();
    if (manager == nullptr) {
        return;
    }
    if (manager->Ptr_30 != nullptr) {
        if (collision::Session_Contains_Object_Id(manager->Ptr_30, sub->Int_50)) {
            return;
        }
    }
    void* item = leaf::Select_Type_Sound_CI_Variant(sub->Ptr_298, static_cast<void*>(sub));
    if (item == nullptr) {
        return;
    }
    // Fourth argument is a float (xmm3 = 0.0f), fifth is a byte on the stack (0).
    leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), item, static_cast<void*>(sub), 0.0f,
                       std::uint8_t{0});
}
REIMPL_REPLACE(0x140044280, Notify_Subobject_If_Idle);

// ---- 0x14007fa80 ------------------------------------------------------------
// Original name unknown. Asks 0x14013e800 for a pointer and an int through
// out-parameters; when both are set, passes them with the global at 0x140a10b18
// to 0x140056400. The original returns with rax holding whatever the last
// callee left there; the caller side is not verified (see report).
void Query_Global_Pair_And_Notify(void) {
    void* ptr = nullptr;
    std::int32_t flag = 0;
    leaf::Capture_Back_Buffer_SB(&ptr, reinterpret_cast<std::uint32_t*>(&flag));
    if (ptr != nullptr && flag != 0) {
        leaf::Replace_Owned_Ptr_And_Count(&engine::saves::Metadata(), ptr, flag);
    }
}
REIMPL_REPLACE(0x14007fa80, Query_Global_Pair_And_Notify);

// ---- 0x14012d730 ------------------------------------------------------------
// Original name unknown. Returns the int at the start of element `index` of
// the 16-byte-element vector at +0xf0..+0xf8, or 0 when the index is negative
// or past the end. The count is the byte span shifted right by 4, compared as
// a 32-bit signed value.
struct Vec16Entry {
    std::int32_t Value_0;
    std::uint8_t Pad4[0xc];
};
static_assert(sizeof(Vec16Entry) == 0x10);

struct Vec16Owner {
    std::uint8_t Pad0[0xf0];
    Vec16Entry* Begin_f0;
    Vec16Entry* End_f8;
};
static_assert(offsetof(Vec16Owner, Begin_f0) == 0xf0);
static_assert(offsetof(Vec16Owner, End_f8) == 0xf8);


// ---- 0x140132070 ------------------------------------------------------------
// Original name unknown. Returns the float at +0x9c.
struct Float9c {
    std::uint8_t Pad0[0x9c];
    float Value_9c;
};
static_assert(offsetof(Float9c, Value_9c) == 0x9c);

float Get_Float_9c(void* self) {
    return static_cast<Float9c*>(self)->Value_9c;
}
REIMPL_REPLACE(0x140132070, Get_Float_9c);

// Grid layout shared by the two grid routines below. Original names unknown.
struct GridSample {
    std::int16_t Value_0;
    std::uint16_t Pad2;
};
static_assert(sizeof(GridSample) == 0x4);

struct Grid {
    std::uint8_t Pad0[0x10];
    std::int32_t Width_10;
    std::int32_t Height_14;
    std::uint8_t Pad18[0x8];
    GridSample* Samples_20;   // 4-byte stride, int16 value at the start
    std::uint8_t Pad28[0x10];
    std::int32_t* Ints_38;
    std::int32_t Count_40;
    std::uint8_t Pad44[0x9c - 0x44];
    float Scale_9c;
    std::uint8_t Pad_a0[4];
    float Scale_a4;
};
static_assert(offsetof(Grid, Width_10) == 0x10);
static_assert(offsetof(Grid, Height_14) == 0x14);
static_assert(offsetof(Grid, Samples_20) == 0x20);
static_assert(offsetof(Grid, Ints_38) == 0x38);
static_assert(offsetof(Grid, Count_40) == 0x40);
static_assert(offsetof(Grid, Scale_9c) == 0x9c);
static_assert(offsetof(Grid, Scale_a4) == 0xa4);

// ---- 0x140135a70 ------------------------------------------------------------
// Original name unknown. Writes out[0] = x * scale, out[1] = y * scale (scale
// at +0x9c, using the unclamped inputs), then out[2] = the int16 sample at
// (column, row) times the scale at +0xa4. Column is clamped to [0, Width-1],
// row to [0, Height-1]; a negative input becomes 0.
void Grid_Scaled_Sample_Int16(void* self, std::int32_t x, std::int32_t y, float* out) { engine::graphics::Terrain_Grid_Point(self,x,y,out); }

// ---- 0x140136120 ------------------------------------------------------------
// Original name unknown. Stores `value` at cell (column, row) of the int grid
// at +0x38 (count at +0x40, width at +0x10). Out-of-range cells are ignored.
void Grid_Set_Int_Cell(void* self, std::int32_t column, std::int32_t row, std::int32_t value) {
    auto* grid = static_cast<Grid*>(self);
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(row) *
                                                     static_cast<std::uint32_t>(grid->Width_10) +
                                                 static_cast<std::uint32_t>(column));
    if (index >= 0 && index < grid->Count_40) {
        grid->Ints_38[index] = value;
    }
}
REIMPL_REPLACE(0x140136120, Grid_Set_Int_Cell);

// ---- 0x14014e100 ------------------------------------------------------------
// Original name unknown. Stores the segment start, end, delta (end - start),
// the squared length (dx*dx + dy*dy) + dz*dz, the length, and the unit
// direction (delta * (1 / length)). Division by zero is not guarded.
struct SegmentFrame {
    float Start_0[3];
    float End_c[3];
    float Delta_18[3];
    float Unit_24[3];
    float LengthSq_30;
    float Length_34;
};
static_assert(offsetof(SegmentFrame, End_c) == 0xc);
static_assert(offsetof(SegmentFrame, Delta_18) == 0x18);
static_assert(offsetof(SegmentFrame, Unit_24) == 0x24);
static_assert(offsetof(SegmentFrame, LengthSq_30) == 0x30);
static_assert(offsetof(SegmentFrame, Length_34) == 0x34);
static_assert(sizeof(SegmentFrame) == 0x38);

void Segment_Set_Delta_And_Unit(void* out,const float* start,const float* end){engine::graphics::Set_Query_Segment(out,start,end);}

// ---- 0x1401981b0 (leaf::) ---------------------------------------------------
// Original name unknown. Sets the parameter block fields, then tail-jumps to
// 0x140198540 (see leaf_api_y.hpp). The argument registers are passed on as
// the original does: rdx/r8/r9 are untouched before the jump.
struct ParamBlockA {
    std::uint8_t Pad0[0x4c];
    std::int32_t Int_4c;
    std::int32_t Int_50;
    std::int32_t Int_54;
    float Float_58;
    float Float_5c;
    std::int32_t Int_60;
};
static_assert(offsetof(ParamBlockA, Int_4c) == 0x4c);
static_assert(offsetof(ParamBlockA, Int_50) == 0x50);
static_assert(offsetof(ParamBlockA, Float_58) == 0x58);
static_assert(offsetof(ParamBlockA, Int_60) == 0x60);

}  // namespace

namespace leaf {



// ---- 0x140198aa0 (leaf::) ---------------------------------------------------
// Original name unknown. Same shape as Set_Params_A_Tail_Call with the fields
// at +0x48..+0x5c and a tail jump to 0x140198c00.
struct ParamBlockB {
    std::uint8_t Pad0[0x48];
    std::int32_t Int_48;
    std::int32_t Int_4c;
    std::int32_t Int_50;
    float Float_54;
    float Float_58;
    std::int32_t Int_5c;
};
static_assert(offsetof(ParamBlockB, Int_48) == 0x48);
static_assert(offsetof(ParamBlockB, Int_4c) == 0x4c);
static_assert(offsetof(ParamBlockB, Float_54) == 0x54);
static_assert(offsetof(ParamBlockB, Int_5c) == 0x5c);



}  // namespace leaf

namespace {

// ---- 0x1401aeed0 -------------------------------------------------------------
// Original name unknown. Returns the pointer at +0x78 when the one at +0x70 is
// set, otherwise null.
struct PtrPair70 {
    std::uint8_t Pad0[0x70];
    std::uint64_t Ptr_70;
    void* Ptr_78;
};
static_assert(offsetof(PtrPair70, Ptr_70) == 0x70);
static_assert(offsetof(PtrPair70, Ptr_78) == 0x78);

void* Get_Ptr_78_If_70_Set(void* self) {
    auto* object = static_cast<PtrPair70*>(self);
    if (object->Ptr_70 == 0) {
        return nullptr;
    }
    return object->Ptr_78;
}
REIMPL_REPLACE(0x1401aeed0, Get_Ptr_78_If_70_Set);

// ---- 0x1401c29a0 -------------------------------------------------------------
// Original name unknown. If the list at +0x90 (sentinel node) is non-empty and
// has a node whose entry has flag +0xe0 clear and key +0 equal to `key`, returns
// leaf::Find_Entry_By_Name(entry, arg3) (0x1401e1ef0). Otherwise null. The
// entry is dereferenced before its null check, as in the original.
struct ListEntry {
    std::int32_t Key_0;
    std::uint8_t Pad4[0xe0 - 4];
    std::uint8_t Flag_e0;
};
static_assert(offsetof(ListEntry, Flag_e0) == 0xe0);

struct ListNode {
    ListNode* Next_0;
    std::uint8_t Pad8[8];
    ListEntry* Entry_10;
};
static_assert(offsetof(ListNode, Entry_10) == 0x10);

struct ListOwner {
    std::uint8_t Pad0[0x90];
    ListNode* Sentinel_90;
    std::uint64_t Ptr_98;
};
static_assert(offsetof(ListOwner, Sentinel_90) == 0x90);
static_assert(offsetof(ListOwner, Ptr_98) == 0x98);

void* Find_Entry_In_Keyed_List(void* self, std::int32_t key, const std::string* arg3) {
    auto* owner = static_cast<ListOwner*>(self);
    if (owner->Ptr_98 == 0) {
        return nullptr;
    }
    ListNode* sentinel = owner->Sentinel_90;
    for (ListNode* node = sentinel->Next_0; node != owner->Sentinel_90; node = node->Next_0) {
        ListEntry* entry = node->Entry_10;
        if (entry->Flag_e0 == 0 && entry->Key_0 == key) {
            if (entry == nullptr) {
                return nullptr;
            }
            return leaf::Find_Entry_By_Name(entry, arg3);
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1401c29a0, Find_Entry_In_Keyed_List);

}  // namespace

namespace leaf {

// ---- 0x1401b5580 -------------------------------------------------------------
// Base constructor of ValShaderInstance: primary vtable at +0 and a secondary
// vtable at +0x10 (both RTTI ValShaderInstance). Returns self.
struct ShaderInstanceBase {
    void* Vtable_0;
    std::int32_t Int_08;
    std::uint8_t Pad0c[4];
    void* Vtable_10;
    std::uint64_t Qword_18;
    std::int64_t Qword_20;
    std::uint64_t Qword_28;
};
static_assert(offsetof(ShaderInstanceBase, Vtable_10) == 0x10);
static_assert(offsetof(ShaderInstanceBase, Qword_18) == 0x18);
static_assert(offsetof(ShaderInstanceBase, Qword_20) == 0x20);
static_assert(offsetof(ShaderInstanceBase, Qword_28) == 0x28);


}  // namespace leaf
namespace leaf { void* Get_Ptr_78_If_70_Set_Entry(void* self) { return Get_Ptr_78_If_70_Set(self); } }  // 0x1401aeed0
namespace leaf { void Grid_Scaled_Sample_Int16_Entry(void* self, std::int32_t x, std::int32_t y, float* out) { Grid_Scaled_Sample_Int16(self, x, y, out); } }  // 0x140135a70

namespace engine::ui {
void* Borrow_Named_Control(void* manager,std::uint32_t id,const void* name) {
    return ::Find_Entry_In_Keyed_List(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
}
