#include "game/modes/terrain_grid.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include <new>
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/gameobject/spawn_squadron_data.hpp"
#include "game/ai/the_ai.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/modes/manager.hpp"
#include "game/events/factory.hpp"
#include "game/foundation/trigonometry.hpp"
// Leaf group af: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"

namespace {

// ---- 0x14049d400 ------------------------------------------------------------
// Original name unknown. Returns the float at index `index` of the table at
// 0x140b31440 (0x96 entries). An unsigned index above 0x95 returns 0.0f. The
// first argument is not read.
float Float_Table_Lookup_96(void* /*unused*/, std::uint32_t index) {
    if (index > 0x95) {
        return 0.0f;
    }
    return engine::camera::Motion_Curve_Value(index);
}
REIMPL_REPLACE(0x14049d400, Float_Table_Lookup_96);

// ---- 0x1404aa9a0 ------------------------------------------------------------
// Original name unknown. Rotates the pair (+4, +8) of the object by an angle
// given as a float. c is 1.0f when the exponent bits of the angle are at most
// 0x1d000000 (unsigned), otherwise the callee 0x140776150(angle). s is the
// angle itself, or 0x140776650(angle) when the exponent bits exceed 0x1d000000.
// Then +8 = s*(+4) + c*(+8) and +4 = c*(+4) - s*(old +8).
struct FloatPair {
    std::uint8_t Pad0[4];
    float Float_4;
    float Float_8;
};
static_assert(offsetof(FloatPair, Float_4) == 0x4);
static_assert(offsetof(FloatPair, Float_8) == 0x8);

std::uint32_t Float_Exponent_Bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    return bits & 0x7f800000u;
}

void Rotate_Float_Pair_By_Angle(void* self, float angle) {
    auto* pair = static_cast<FloatPair*>(self);
    float cosine = 1.0f;  // 0x1407ffaf8 holds 1.0f
    if (Float_Exponent_Bits(angle) > 0x1d000000u) {
        cosine = foundation::Cosine(angle);
    }
    float sine = angle;
    if (Float_Exponent_Bits(angle) > 0x1d000000u) {
        sine = foundation::Sine(angle);
    }
    const float old_8 = pair->Float_8;
    pair->Float_8 = sine * pair->Float_4 + cosine * pair->Float_8;
    pair->Float_4 = cosine * pair->Float_4 - sine * old_8;
}
REIMPL_REPLACE(0x1404aa9a0, Rotate_Float_Pair_By_Angle);

// ---- 0x1404b3db0 ------------------------------------------------------------
// Original name unknown. Constructor for a record that owns a list: the head
// node (0x40 bytes from operator new, linked to itself) is at +0x18 and the
// count at +0x20. A std::string-shaped block sits at +0x40 (only its first
// qword is zeroed; +0x48 is not written); its size is 0 at +0x50 and its
// capacity 0xf at +0x58. When `source` is non-null, the pointer at
// source->+0x298 is stored at +0 and the int at source->+0x50 at +0x10.
// Returns `self`.
struct ListNode {
    ListNode* Next_00;
    ListNode* Prev_08;
};

struct ListRecord {
    void* Ptr_00;
    void* Ptr_08;
    std::int32_t Int_10;
    std::uint8_t Pad14[4];
    ListNode* Head_18;
    std::uint64_t Size_20;
    std::uint64_t Zero_28;
    std::uint16_t Word_30;
    std::uint8_t Pad32[6];
    std::uint64_t Zero_38;
    std::uint64_t Buf_40;
    std::uint8_t Pad48[8];
    std::uint64_t Size_50;
    std::uint64_t Capacity_58;
    std::uint16_t Word_60;
    std::uint8_t Byte_62;
};
static_assert(offsetof(ListRecord, Int_10) == 0x10);
static_assert(offsetof(ListRecord, Head_18) == 0x18);
static_assert(offsetof(ListRecord, Size_20) == 0x20);
static_assert(offsetof(ListRecord, Word_30) == 0x30);
static_assert(offsetof(ListRecord, Zero_38) == 0x38);
static_assert(offsetof(ListRecord, Buf_40) == 0x40);
static_assert(offsetof(ListRecord, Size_50) == 0x50);
static_assert(offsetof(ListRecord, Capacity_58) == 0x58);
static_assert(offsetof(ListRecord, Word_60) == 0x60);
static_assert(offsetof(ListRecord, Byte_62) == 0x62);

struct ListSourceObject {
    std::uint8_t Pad0[0x50];
    std::int32_t Int_50;
    std::uint8_t Pad54[0x298 - 0x54];
    void* Ptr_298;
};
static_assert(offsetof(ListSourceObject, Int_50) == 0x50);
static_assert(offsetof(ListSourceObject, Ptr_298) == 0x298);

void* Construct_List_Record(void* self, void* source) {
    auto* record = static_cast<ListRecord*>(self);
    record->Int_10 = 0x3fffff;
    record->Ptr_00 = nullptr;
    record->Ptr_08 = nullptr;
    record->Head_18 = nullptr;
    record->Size_20 = 0;
    auto* node = static_cast<ListNode*>(reimpl::call<void*>(0x140769c58, std::size_t{0x40}));
    node->Next_00 = node;
    node->Prev_08 = node;
    record->Head_18 = node;
    record->Zero_28 = 0;
    record->Word_30 = 0;
    record->Buf_40 = 0;
    record->Zero_38 = 0;
    record->Size_50 = 0;
    record->Word_60 = 0;
    record->Capacity_58 = 0xf;
    record->Byte_62 = 0;
    if (source != nullptr) {
        auto* src = static_cast<ListSourceObject*>(source);
        record->Ptr_00 = src->Ptr_298;
        record->Int_10 = src->Int_50;
    }
    return self;
}
REIMPL_REPLACE(0x1404b3db0, Construct_List_Record);

// ---- 0x1404bdf00 ------------------------------------------------------------
// Original name unknown. Copy-assigns a 16-byte record: qword at +0, then
// dwords at +8 and +0xc. The destination is zeroed before the source is read,
// so a self-copy yields zero (kept as in the original). Returns `self`.
struct CopyRecord16 {
    std::uint64_t Value_00;
    std::uint32_t Int_08;
    std::uint32_t Int_0c;
};
static_assert(sizeof(CopyRecord16) == 0x10);

void* Copy_Record_16(void* self, void* source) {
    auto* dst = static_cast<CopyRecord16*>(self);
    auto* src = static_cast<CopyRecord16*>(source);
    dst->Int_08 = 0;  // the original zeroes +8..+0xf with one qword store
    dst->Int_0c = 0;
    dst->Value_00 = 0;
    dst->Value_00 = src->Value_00;
    dst->Int_08 = src->Int_08;
    dst->Int_0c = src->Int_0c;
    return self;
}
REIMPL_REPLACE(0x1404bdf00, Copy_Record_16);

// ---- 0x1404c0dc0 ------------------------------------------------------------
// Original name unknown. Returns 0 when the int at self+0x44 is 0. Otherwise
// returns (count - self->+0x44 - 1) clamped to [0, 15], where count is the int
// at +0x10 of the object in the global at 0x140b15418 (0 when that global is
// null).
struct CountOwner44 {
    std::uint8_t Pad0[0x44];
    std::int32_t Int_44;
};
static_assert(offsetof(CountOwner44, Int_44) == 0x44);

struct CountManager {
    std::uint8_t Pad0[0x10];
    std::int32_t Int_10;
};
static_assert(offsetof(CountManager, Int_10) == 0x10);



// ---- 0x1404d31a0 ------------------------------------------------------------
// Original name unknown. Appends `value` to the vector of qwords at self+0x88
// (begin at +0x88, end at +0x90, capacity at +0x98). When the vector is full,
// calls 0x140045580(&vector, end, &value). The second argument is not read
// (rdx is overwritten before use).
struct ValueVector88 {
    std::uint8_t Pad0[0x88];
    void* Begin_88;
    std::uintptr_t* End_90;
    std::uintptr_t* Cap_98;
};
static_assert(offsetof(ValueVector88, Begin_88) == 0x88);
static_assert(offsetof(ValueVector88, End_90) == 0x90);
static_assert(offsetof(ValueVector88, Cap_98) == 0x98);

void Push_Value_Vector_88(void* self, std::uintptr_t /*unused*/, std::uintptr_t value) {
    auto* owner = static_cast<ValueVector88*>(self);
    if (owner->End_90 != owner->Cap_98) {
        *owner->End_90 = value;
        ++owner->End_90;
        return;
    }
    std::uintptr_t local = value;
    leaf::Insert_Qword_Vector_TB(static_cast<void*>(&owner->Begin_88),
                       static_cast<void*>(owner->End_90), &local);
}
REIMPL_REPLACE(0x1404d31a0, Push_Value_Vector_88);

// ---- 0x1404d9c80 ------------------------------------------------------------
// Constructor body of TheAIClass (vtable 0x1408795f8). Stores the vtable,
// sets the int at +8 to 0x01010101 and the int at +0xc to 1. Returns `self`.
struct TheAIHeader {
    void* Vtable_00;
    std::int32_t Int_08;
    std::int32_t Int_0c;
};
static_assert(offsetof(TheAIHeader, Int_08) == 0x8);
static_assert(offsetof(TheAIHeader, Int_0c) == 0xc);

void* Construct_TheAIClass_Header(void* self) {
    auto* object = static_cast<TheAIHeader*>(self);
    object->Vtable_00=const_cast<void*>(static_cast<const void*>(engine::ai::The_AI_Table()));
    object->Int_0c = 1;
    object->Int_08 = 0x01010101;
    return self;
}
REIMPL_REPLACE(0x1404d9c80, Construct_TheAIClass_Header);

// ---- 0x1404fa6f0 ------------------------------------------------------------
// Original name unknown. Computes a cell center for (column, row) on the grid
// at self (origin at +0x1c/+0x20, spacing at +0x28, base at +0x10/+0x14). Only
// when `object` is non-null: stores the object's float at +0xdfc of
// object->+0x298 into the scalar at 0x140b31bf8, and the x/y point at
// 0x140b31bf0/+4. Odd rows add half a spacing to x. Returns the address of
// the point at 0x140b31bf0 in all cases.
void* Cell_Center_Point(void* self, void* object, std::int32_t column, std::uint32_t row) {
    return engine::modes::fighter_cells::Cell_Center_Point(self,object,column,row);
}
REIMPL_REPLACE(0x1404fa6f0, Cell_Center_Point);

// ---- 0x140502c50 ------------------------------------------------------------
// Original name unknown. For a non-null object whose +0x298 sub-object's byte
// at +0xe1 is not 1, appends the object to the global pointer vector at
// 0x140a2bdf0 (items at +8, count at +0x10, capacity at +0x14). When the count
// has reached the capacity, grows it through 0x140047aa0 to capacity +
// max(capacity / 10, 10).
struct FlagSub298 {
    std::uint8_t Pad0[0xe1];
    std::uint8_t Byte_e1;
};
static_assert(offsetof(FlagSub298, Byte_e1) == 0xe1);

struct FlagOwner {
    std::uint8_t Pad0[0x298];
    FlagSub298* Sub_298;
};
static_assert(offsetof(FlagOwner, Sub_298) == 0x298);

void Append_Object_To_Global_Vector(void* self) {
    if (self == nullptr) {
        return;
    }
    auto* owner = static_cast<FlagOwner*>(self);
    if (owner->Sub_298->Byte_e1 == 1) {
        return;
    }
    auto* vec = static_cast<DynamicVectorClass<void*>*>(gameobject::Update_Objects());
    // VectorMax is the low 31 bits of the capacity word (sign-extended).
    const std::int32_t capacity = vec->VectorMax;
    if (capacity <= vec->ActiveCount) {
        std::int32_t grow = capacity / 10;
        if (grow < 10) {
            grow = 10;
        }
        leaf::Resize_Pointer_Vector_BV(static_cast<void*>(vec), capacity + grow,
                           std::int32_t{0}, std::uint8_t{1});
    }
    vec->Vector[vec->ActiveCount] = self;
    ++vec->ActiveCount;
}
REIMPL_REPLACE(0x140502c50, Append_Object_To_Global_Vector);

// ---- 0x14050bb10 ------------------------------------------------------------
// Original name unknown. Calls 0x14050c550(self, &id) and keeps its result
// (bit 16 is tested at the end). When the byte at +0xbb of object->+0x298 is
// non-zero, looks up 0x140294bc0(0x140a16fd0, id), which must be non-null. It
// must also have a non-null object at +0xb8 whose int at +0x13c is -1 or
// passes 0x1402823c0(entry, that int). Returns true when bit 16 is set.
struct AvailSub298 {
    std::uint8_t Pad0[0xbb];
    std::uint8_t Byte_bb;
};
static_assert(offsetof(AvailSub298, Byte_bb) == 0xbb);

struct AvailB8 {
    std::uint8_t Pad0[0x13c];
    std::int32_t Int_13c;
};
static_assert(offsetof(AvailB8, Int_13c) == 0x13c);

struct AvailOwner {
    std::uint8_t Pad0[0xb8];
    AvailB8* Ptr_b8;
    std::uint8_t Pad_c0[0x298 - 0xc0];
    AvailSub298* Sub_298;
};
static_assert(offsetof(AvailOwner, Ptr_b8) == 0xb8);
static_assert(offsetof(AvailOwner, Sub_298) == 0x298);

bool Flag_Bit16_With_Entry_Check(void* self, std::int32_t id) {
    auto* owner = static_cast<AvailOwner*>(self);
    std::int32_t local = id;
    const std::int32_t flags = static_cast<std::int32_t>(leaf::Get_Player_Visibility_NT(self, &local));
    if (owner->Sub_298->Byte_bb != 0) {
        void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), local);
        if (entry == nullptr) {
            return false;
        }
        if (owner->Ptr_b8 == nullptr) {
            return false;
        }
        const std::int32_t slot = owner->Ptr_b8->Int_13c;
        if (slot != -1 && static_cast<std::uint8_t>(leaf::Flag_Table_Is_Clear(entry, slot)) == 0) {
            return false;
        }
    }
    return ((static_cast<std::uint32_t>(flags) >> 16) & 1u) != 0;
}
REIMPL_REPLACE(0x14050bb10, Flag_Bit16_With_Entry_Check);

// ---- 0x14050e780 ------------------------------------------------------------
// Original name unknown. Converts the float pair at `position` to cell
// indices: x = (0x140b36ba0 + pos.x) / 0x140b36b98 and y = (0x140b36ba4 +
// pos.y) / 0x140b36b9c, each truncated to int. Calls 0x14050e6c0(self, &cells,
// extra), where `self`, `extra` and r9 are passed through untouched (rcx, r8
// and r9 are not set here). Returns the callee's int result.
struct CellScaleGlobals {
    float Divisor_x_00;
    float Divisor_y_04;
    float Offset_x_08;
    float Offset_y_0c;
};
static_assert(offsetof(CellScaleGlobals, Offset_x_08) == 0x8);
static_assert(offsetof(CellScaleGlobals, Offset_y_0c) == 0xc);

std::int32_t Cell_Index_From_Position(void* self, const float* position, std::uint64_t extra,
                                      std::uint64_t /*r9: not read by 0x14050e6c0*/) {
    const auto* scale = reinterpret_cast<CellScaleGlobals*>(&engine::modes::Terrain_Grid().Cell_Width);
    const float fx = (scale->Offset_x_08 + position[0]) / scale->Divisor_x_00;
    const float fy = (scale->Offset_y_0c + position[1]) / scale->Divisor_y_04;
    std::int32_t cells[2];
    cells[0] = static_cast<std::int32_t>(fx);
    cells[1] = static_cast<std::int32_t>(fy);
    return static_cast<std::int32_t>(leaf::Collision_Cell_Index_UP(self, cells, static_cast<std::int32_t>(extra)));
}
REIMPL_REPLACE(0x14050e780, Cell_Index_From_Position);

// ---- 0x140522f90 ------------------------------------------------------------
// Original name unknown. Copy-constructs a record into `self` from `source`:
// words at +0 and +4, a 0x18-byte vector copied through 0x140046b30 at +8,
// dwords at +0x20/+0x24/+0x28, a second 0x18-byte vector through 0x140046b30
// at +0x30, and a string at +0x48 (size at +0x58, capacity at +0x60) assigned
// through 0x140022730 unless it is the same address. Returns `self`.
struct CopyRecord522 {
    std::uint32_t Word_00;
    std::uint32_t Word_04;
    std::uint8_t Vector_08[0x18];
    std::uint32_t Int_20;
    std::uint32_t Int_24;
    std::uint32_t Int_28;
    std::uint8_t Pad2c[4];
    std::uint8_t Vector_30[0x18];
    std::uint8_t Buf_48[0x10];
    std::uint64_t Size_58;
    std::uint64_t Capacity_60;
};
static_assert(offsetof(CopyRecord522, Vector_08) == 0x08);
static_assert(offsetof(CopyRecord522, Int_20) == 0x20);
static_assert(offsetof(CopyRecord522, Vector_30) == 0x30);
static_assert(offsetof(CopyRecord522, Buf_48) == 0x48);
static_assert(offsetof(CopyRecord522, Size_58) == 0x58);
static_assert(offsetof(CopyRecord522, Capacity_60) == 0x60);

void* Copy_Record_522(void* self, void* source) {
    auto* dst = static_cast<CopyRecord522*>(self);
    auto* src = static_cast<CopyRecord522*>(source);
    dst->Word_00 = src->Word_00;
    dst->Word_04 = src->Word_04;
    static_cast<void>(leaf::Assign_Pointer_Vector_BP(static_cast<void*>(dst->Vector_08),
                                static_cast<void*>(src->Vector_08)));
    dst->Int_20 = src->Int_20;
    dst->Int_24 = src->Int_24;
    dst->Int_28 = src->Int_28;
    static_cast<void>(leaf::Assign_Pointer_Vector_BP(static_cast<void*>(dst->Vector_30),
                                static_cast<void*>(src->Vector_30)));
    if (static_cast<void*>(dst->Buf_48) != static_cast<void*>(src->Buf_48)) {
        const void* text = static_cast<const void*>(src->Buf_48);
        if (src->Capacity_60 >= 0x10) {
            void* heap = nullptr;
            std::memcpy(&heap, src->Buf_48, sizeof heap);
            text = heap;
        }
        leaf::Assign_String_TA(static_cast<void*>(dst->Buf_48), reinterpret_cast<const char *>(text), src->Size_58);
    }
    return self;
}
REIMPL_REPLACE(0x140522f90, Copy_Record_522);

// ---- 0x140528970 ------------------------------------------------------------
// Original name unknown. Returns false when self's first byte is 0, when the
// byte at 0x140b15490 is set, or when 0x14028afb0(0x140b153e0) returns true
// while bit 2 of the byte at 0x140b154bc is clear. Otherwise checks entry
// `index` of the 0x48-byte table at self->+0x20: returns true only when its
// byte at +0x20 is not 1, its byte at +1 is non-zero and its byte at +0 is
// non-zero.
struct FlagEntry48 {
    std::uint8_t Byte_00;
    std::uint8_t Byte_01;
    std::uint8_t Pad02[0x1e];
    std::uint8_t Byte_20;
    std::uint8_t Pad21[0x48 - 0x21];
};
static_assert(sizeof(FlagEntry48) == 0x48);
static_assert(offsetof(FlagEntry48, Byte_20) == 0x20);

struct FlagTableOwner {
    std::uint8_t Byte_00;
    std::uint8_t Pad01[0x1f];
    FlagEntry48* Table_20;
};
static_assert(offsetof(FlagTableOwner, Table_20) == 0x20);

bool Flag_Table_Entry_Permits(void* self, std::int32_t index) {
    auto* owner = static_cast<FlagTableOwner*>(self);
    if (owner->Byte_00 == 0) {
        return false;
    }
    if (*engine::modes::Manager_Field<std::uint8_t,0xb0>() != 0) {
        return false;
    }
    const std::uint8_t flag = static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()));
    if (flag != 0 && (*engine::modes::Manager_Field<std::uint8_t,0xdc>() & 4u) == 0) {
        return false;
    }
    const FlagEntry48& entry = owner->Table_20[index];
    return entry.Byte_20 != 1 && entry.Byte_01 != 0 && entry.Byte_00 != 0;
}
REIMPL_REPLACE(0x140528970, Flag_Table_Entry_Permits);

// ---- 0x140539710 ------------------------------------------------------------
// Original name unknown. Resets a record: the int at +0 becomes -1, the
// container at +8 is reset through 0x140141700(container, 0), 0x1405380a0 runs
// on the record, then the byte at +0x54 and the int at +0x50 are cleared.
struct ResetRecord {
    std::int32_t Id_00;
    std::uint8_t Pad04[4];
    std::uint8_t Sub_08[0x48];
    std::int32_t Int_50;
    std::uint8_t Byte_54;
};
static_assert(offsetof(ResetRecord, Sub_08) == 0x8);
static_assert(offsetof(ResetRecord, Int_50) == 0x50);
static_assert(offsetof(ResetRecord, Byte_54) == 0x54);

}  // namespace

namespace leaf {
void Reset_Id_Record(void* self) {
    auto* record = static_cast<ResetRecord*>(self);
    record->Id_00 = -1;
    leaf::Resize_Uninitialized_Triples_SV(static_cast<void*>(record->Sub_08), std::uint64_t{0});
    leaf::Clear_Waypoint_Pairs_UR(self);
    record->Byte_54 = 0;
    record->Int_50 = 0;
}
REIMPL_REPLACE(0x140539710, Reset_Id_Record);

}  // namespace

namespace leaf {

// ---- 0x1405528e0 (leaf::) ---------------------------------------------------
// Data-pack constructor of FleetDataPackClass. Stores the class vtable, the
// DynamicVectorClass<GameObjectClass*> vtable at +8 and the partial state the
// original writes. Returns `self`.
struct FleetDataPackLayout {
    void* Vtable_00;
    void* Vector_Vtable_08;
    std::uint64_t Zero_10;
    std::int32_t Zero_18;
    std::int32_t Int_1c;
    std::uint64_t Zero_20;
    std::uint8_t Pad28[8];
    std::uint64_t Zero_30;
    std::uint64_t Count_38;
    std::uint64_t Zero_40;
    std::int32_t Int_48;
    std::int32_t Int_4c;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
    std::uint64_t Zero_60;
    std::int32_t Zero_68;
    std::uint8_t Pad6c[4];
    std::uint64_t Zero_70;
    std::int32_t Zero_78;
    std::uint16_t Zero_7c;
    std::uint8_t Pad7e[2];
    std::uint64_t Zero_80;
    std::uint64_t Zero_88;
    std::int32_t Int_90;
    std::uint16_t Word_94;
    std::uint8_t Byte_96;
};
static_assert(offsetof(FleetDataPackLayout, Int_1c) == 0x1c);
static_assert(offsetof(FleetDataPackLayout, Zero_30) == 0x30);
static_assert(offsetof(FleetDataPackLayout, Count_38) == 0x38);
static_assert(offsetof(FleetDataPackLayout, Int_48) == 0x48);
static_assert(offsetof(FleetDataPackLayout, Zero_70) == 0x70);
static_assert(offsetof(FleetDataPackLayout, Zero_80) == 0x80);
static_assert(offsetof(FleetDataPackLayout, Int_90) == 0x90);
static_assert(offsetof(FleetDataPackLayout, Byte_96) == 0x96);

void* Initialize_FleetDataPack_Fields(void* self) {
    auto* object = static_cast<FleetDataPackLayout*>(self);
    object->Int_1c = static_cast<std::int32_t>(0x80000000u);
    object->Zero_10 = 0;
    object->Zero_18 = 0;
    object->Zero_20 = 0;
    object->Zero_30 = 0;
    object->Count_38 = 7;
    object->Zero_40 = 0;
    object->Int_48 = -2;
    object->Int_4c = -2;
    object->Zero_50 = 0;
    object->Zero_58 = 0;
    object->Zero_60 = 0;
    object->Zero_68 = 0;
    object->Zero_70 = 0;
    object->Zero_78 = 0;
    object->Zero_7c = 0;
    object->Zero_80 = 0;
    object->Zero_88 = 0;
    object->Int_90 = -2;
    object->Word_94 = 1;
    object->Byte_96 = 0;
    return self;
}
void* Construct_FleetDataPack(void* self) {
    return ::new (self) FleetDataPackClass();
}

// ---- 0x14055b4d0 (leaf::) ---------------------------------------------------
// Data-pack constructor of ProjectileDataPackClass (vtable 0x1408998f8). Sets
// the fixed sentinels 0xdd5e0b6b and -1 and zeroes the remaining fields the
// original writes. Returns `self`.
struct ProjectileDataPackLayout {
    void* Vtable_00;
    std::uint64_t Zero_08;
    std::int32_t MinusOne_10;
    std::uint8_t Pad14[4];
    std::uint64_t Zero_18;
    std::int32_t MinusOne_20;
    std::uint32_t Zero_24;  // qword at +0x24 (unaligned), written as two dwords
    std::uint32_t Zero_28;
    std::int32_t Zero_2c;
    std::uint64_t Zero_30;
    std::int32_t Zero_38;
    std::uint32_t Sentinel_3c;
    std::uint32_t Sentinel_40;
    std::uint32_t Sentinel_44;
    std::uint64_t Zero_48;
    std::uint8_t Byte_50;
    std::int32_t Zero_54;
    std::uint64_t Capacity_58;
    std::uint64_t Zero_60;
    std::uint64_t Zero_68;
    std::uint64_t One_70;
    std::uint64_t Zero_78;
    std::uint8_t Pad80[0x8c - 0x80];
    std::uint32_t Zero_8c;  // qwords at +0x8c, +0x94, +0x9c, +0xa4 (unaligned)
    std::uint32_t Zero_90;
    std::uint32_t Zero_94;
    std::uint32_t Zero_98;
    std::uint32_t Zero_9c;
    std::uint32_t Zero_a0;
    std::uint32_t Zero_a4;
    std::uint32_t Zero_a8;
    std::uint8_t Padac[0xb0 - 0xac];
    std::uint64_t Zero_b0;
};
static_assert(offsetof(ProjectileDataPackLayout, MinusOne_20) == 0x20);
static_assert(offsetof(ProjectileDataPackLayout, Zero_24) == 0x24);
static_assert(offsetof(ProjectileDataPackLayout, Zero_2c) == 0x2c);
static_assert(offsetof(ProjectileDataPackLayout, Sentinel_3c) == 0x3c);
static_assert(offsetof(ProjectileDataPackLayout, Zero_48) == 0x48);
static_assert(offsetof(ProjectileDataPackLayout, Byte_50) == 0x50);
static_assert(offsetof(ProjectileDataPackLayout, Capacity_58) == 0x58);
static_assert(offsetof(ProjectileDataPackLayout, One_70) == 0x70);
static_assert(offsetof(ProjectileDataPackLayout, Zero_8c) == 0x8c);
static_assert(offsetof(ProjectileDataPackLayout, Zero_b0) == 0xb0);

void* Construct_ProjectileDataPack(void* self) {
    auto* object = static_cast<ProjectileDataPackLayout*>(self);
    Install_Projectile_Data_Table(self);
    object->MinusOne_10 = -1;
    object->Zero_08 = 0;
    object->Zero_18 = 0;
    object->MinusOne_20 = -1;
    object->Zero_24 = 0;
    object->Zero_28 = 0;
    object->Zero_2c = 0;
    object->Zero_30 = 0;
    object->Zero_38 = 0;
    object->Sentinel_3c = 0xdd5e0b6bu;
    object->Sentinel_40 = 0xdd5e0b6bu;
    object->Sentinel_44 = 0xdd5e0b6bu;
    object->Zero_48 = 0;
    object->Byte_50 = 0;
    object->Zero_54 = 0;
    object->Capacity_58 = 0x3fffff;
    object->Zero_60 = 0;
    object->Zero_68 = 0;
    object->One_70 = 1;
    object->Zero_78 = 0;
    object->Zero_8c = 0;
    object->Zero_90 = 0;
    object->Zero_94 = 0;
    object->Zero_98 = 0;
    object->Zero_9c = 0;
    object->Zero_a0 = 0;
    object->Zero_a4 = 0;
    object->Zero_a8 = 0;
    object->Zero_b0 = 0;
    return self;
}

// ---- 0x14055c540 (leaf::) ---------------------------------------------------
// Data-pack constructor of SpawnSquadronDataPackClass (vtable 0x140899950).
// Returns `self`.
struct SpawnSquadronLayout {
    void* Vtable_00;
    std::uint64_t Zero_08[9];
    std::int32_t Zero_50;
    std::uint8_t Pad54[4];
    std::uint64_t Zero_58;
    std::int32_t MinusOne_60;
    std::int32_t Zero_64;
};
static_assert(offsetof(SpawnSquadronLayout, Zero_08) == 0x08);
static_assert(offsetof(SpawnSquadronLayout, Zero_50) == 0x50);
static_assert(offsetof(SpawnSquadronLayout, Zero_58) == 0x58);
static_assert(offsetof(SpawnSquadronLayout, MinusOne_60) == 0x60);
static_assert(offsetof(SpawnSquadronLayout, Zero_64) == 0x64);

void* Construct_SpawnSquadronDataPack(void* self) {
    auto* object = static_cast<SpawnSquadronLayout*>(self);
    gameobject::Install_Spawn_Squadron_Data_Table(self);
    object->MinusOne_60 = -1;
    for (auto& word : object->Zero_08) {
        word = 0;
    }
    object->Zero_50 = 0;
    object->Zero_58 = 0;
    object->Zero_64 = 0;
    return self;
}

// 0x140512be0 removes the first matching membership; the historical name is retained for ABI callers.
std::uint64_t Register_Factory_Pointer(void*,void* object) { return events::Unregister_Factory(static_cast<events::Factory*>(object)); }

}  // namespace leaf

REIMPL_REPLACE(0x1405528e0, leaf::Construct_FleetDataPack);
REIMPL_REPLACE(0x14055b4d0, leaf::Construct_ProjectileDataPack);
REIMPL_REPLACE(0x14055c540, leaf::Construct_SpawnSquadronDataPack);
REIMPL_REPLACE(0x140512be0, leaf::Register_Factory_Pointer);


namespace leaf {
// Native runtime provider in game/visibility/count_runtime.cpp.
}

namespace leaf {
std::int32_t Cell_Index_From_Position_AF(void* self, const float* position, std::uint64_t extra, std::uint64_t r9) {
    return ::Cell_Index_From_Position(self, position, extra, r9);
}
}

void leaf::Push_Value_Vector_88_AF(void* self,std::uintptr_t unused,std::uintptr_t value) { ::Push_Value_Vector_88(self,unused,value); }

namespace leaf { void* Copy_Record_522(void* self, void* source) { return ::Copy_Record_522(self, source); } }  // 0x140522f90
namespace leaf { bool Flag_Table_Entry_Permits_Entry(void* self, std::int32_t index) { return Flag_Table_Entry_Permits(self, index); } }  // 0x140528970

namespace leaf { bool Flag_Bit16_With_Entry_Check_Entry(void* self, std::int32_t id) { return Flag_Bit16_With_Entry_Check(self, id); } }  // 0x14050bb10
namespace leaf { void Rotate_Float_Pair_By_Angle_KS_Entry(void* value, float angle) { Rotate_Float_Pair_By_Angle(value, angle); } }  // 0x1404aa9a0
namespace leaf { void* Construct_List_Record_LE_Entry(void* self, void* source) { return ::Construct_List_Record(self, source); } }  // 0x1404b3db0
namespace leaf { void Append_Object_To_Global_Vector_LU_Entry(void* self) { ::Append_Object_To_Global_Vector(self); } }  // 0x140502c50

namespace engine::ai {void* Construct_The_AI(void* p){return ::Construct_TheAIClass_Header(p);}}

namespace leaf {
const void* Projectile_Data_Table() noexcept {
    static void* const table[]={reinterpret_cast<void*>(&ProjectileDataPackClass_Save),reinterpret_cast<void*>(&Load_Movement_Data_XV)};
    return table;
}
void Install_Projectile_Data_Table(void* object) noexcept {
    *static_cast<const void**>(object)=Projectile_Data_Table();
}
}
