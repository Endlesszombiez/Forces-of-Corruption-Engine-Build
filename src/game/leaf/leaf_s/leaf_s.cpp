#include "game/modes/terrain_grid.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group s: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"

namespace {

// Calls the virtual slot at byte offset `slot` (0x10 means slot 2) of an object
// whose class is not recovered. The slot is read from the object's vtable at run
// time; the signature is the one the disassembly shows at each call site.
template <class R, class... Args>
R Call_Virtual_Slot(void* object, std::size_t slot, Args... args) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<R (*)(void*, Args...)>(vtable[slot / sizeof(void*)])(object, args...);
}

// ---- 0x14035e330 ----------------------------------------------------------
// Original name unknown. Returns item `index` of the pointer list at +0x198
// (count at +0x190). Null when the object's virtual slot 0x240 returns false,
// when the global byte 0x140b15490 is set, when the list is empty, or when the
// index is out of range (signed compare).
struct IndexedListOwner {
    std::uint8_t Pad0[0x190];
    std::int32_t Count_190;
    std::uint8_t Pad194[4];
    void** Items_198;
};
static_assert(offsetof(IndexedListOwner, Count_190) == 0x190);
static_assert(offsetof(IndexedListOwner, Items_198) == 0x198);

void* Indexed_Element_Or_Null(void* self, std::int32_t index) {
    const bool active = Call_Virtual_Slot<bool>(self, 0x240);
    if (active && *engine::modes::Manager_Field<std::uint8_t,0xb0>() == 0) {
        auto* owner = static_cast<IndexedListOwner*>(self);
        if (owner->Items_198 != nullptr && index >= 0 && index < owner->Count_190) {
            return owner->Items_198[index];
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14035e330, Indexed_Element_Or_Null);

// ---- 0x140372400 ----------------------------------------------------------
// Original name unknown. Returns min(self+0x92c, 5) when `object` is null or its
// +0xb8 pointer is null. Otherwise tail-calls 0x1404b7eb0 on that +0xb8 record
// (which clamps its field at +0x230 the same way).
struct CappedCountOwner {
    std::uint8_t Pad0[0x92c];
    std::uint32_t Count_92c;
};
static_assert(offsetof(CappedCountOwner, Count_92c) == 0x92c);

struct CappedCountObject {
    std::uint8_t Pad0[0xb8];
    void* Ptr_b8;
};
static_assert(offsetof(CappedCountObject, Ptr_b8) == 0xb8);

std::uint32_t Capped_Value_92c_Or_Delegate(void* self, void* object) {
    if (object == nullptr || static_cast<CappedCountObject*>(object)->Ptr_b8 == nullptr) {
        const std::uint32_t value = static_cast<CappedCountOwner*>(self)->Count_92c;
        return value < 5 ? value : 5;
    }
    // The original tail-jumps with rcx = object->+0xb8 (rdx = object, unread by 0x1404b7eb0).
    return leaf::Count_230_Capped_At_5(static_cast<CappedCountObject*>(object)->Ptr_b8);
}
REIMPL_REPLACE(0x140372400, Capped_Value_92c_Or_Delegate);

// ---- 0x140373f40 ----------------------------------------------------------
// Original name unknown. Six {begin, end, cap} vectors of 24-byte elements at
// self+0xad0. For an index in 0..5 (unsigned compare) walks from `index` down to
// 0 and returns the element count of the first non-empty vector. Returns 0 when
// the index is out of range or every vector up to `index` is empty.
struct SpanTriple {
    std::uint8_t* Begin_0;
    std::uint8_t* End_8;
    std::uint8_t* Cap_10;
};
static_assert(sizeof(SpanTriple) == 0x18);

struct SpanOwner {
    std::uint8_t Pad0[0xad0];
    SpanTriple Spans_ad0[6];
};
static_assert(offsetof(SpanOwner, Spans_ad0) == 0xad0);

std::int64_t Last_Nonempty_Span_Count_Upto(void* self, std::int32_t index) {
    if (static_cast<std::uint32_t>(index) > 5) {
        return 0;
    }
    auto* owner = static_cast<SpanOwner*>(self);
    for (std::int32_t i = index; i >= 0; --i) {
        const SpanTriple& span = owner->Spans_ad0[i];
        const std::int64_t count =
            static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(span.End_8) -
                                      reinterpret_cast<std::uintptr_t>(span.Begin_0)) /
            24;
        if (count != 0) {
            return count;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x140373f40, Last_Nonempty_Span_Count_Upto);

// ---- 0x14037f9d0 ----------------------------------------------------------
// Original name unknown. Vector of 0x74-byte elements at self+0x950 (begin) and
// +0x958 (end). When the byte count is at least one element, calls 0x1401f9440
// on the subobject at +0x10 of each element, then sets end to begin. Nothing
// happens when the count is zero.
struct SubobjectElement {
    std::uint8_t Head0[0x10];
    std::uint8_t Sub_10[0x64];
};
static_assert(sizeof(SubobjectElement) == 0x74);

struct SubobjectVectorOwner {
    std::uint8_t Pad0[0x950];
    SubobjectElement* Begin_950;
    SubobjectElement* End_958;
};
static_assert(offsetof(SubobjectVectorOwner, Begin_950) == 0x950);
static_assert(offsetof(SubobjectVectorOwner, End_958) == 0x958);

void Clear_Element_Subobjects(void* self) {
    auto* owner = static_cast<SubobjectVectorOwner*>(self);
    SubobjectElement* begin = owner->Begin_950;
    SubobjectElement* end = owner->End_958;
    const std::int64_t count =
        static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(end) -
                                  reinterpret_cast<std::uintptr_t>(begin)) /
        0x74;
    if (count == 0) {
        return;
    }
    for (SubobjectElement* element = begin; element != end; ++element) {
        tiny::Do_Nothing();
    }
    owner->End_958 = begin;
}
REIMPL_REPLACE(0x14037f9d0, Clear_Element_Subobjects);

// ---- 0x140387ca0 ----------------------------------------------------------
// Original name unknown. When the byte at +0x4d of the object at self+0x20 is
// clear, returns the float at self+0x28. Otherwise stores `value` clamped to
// [0, limit] in self+0x28, where limit comes from 0x140385ae0(self), runs
// 0x140386660(self, -1, 0), and returns the stored value. The clamps keep the
// maxss/minss operand order: a NaN input becomes 0, and a NaN limit is returned.
struct ScalarTarget {
    std::uint8_t Pad0[0x4d];
    std::uint8_t Flag_4d;
};
static_assert(offsetof(ScalarTarget, Flag_4d) == 0x4d);

struct ScalarOwner {
    std::uint8_t Pad0[0x20];
    ScalarTarget* Target_20;
    float Value_28;
};
static_assert(offsetof(ScalarOwner, Target_20) == 0x20);
static_assert(offsetof(ScalarOwner, Value_28) == 0x28);

float Set_Clamped_Scalar_0_To_Limit(void* self, float value) {
    auto* owner = static_cast<ScalarOwner*>(self);
    if (owner->Target_20->Flag_4d == 0) {
        return owner->Value_28;
    }
    float clamped = (value > 0.0f) ? value : 0.0f;  // maxss xmm6, xmm0 (value, 0)
    owner->Value_28 = clamped;
    const float limit = static_cast<float>(leaf::Get_Modified_Mode_Value_RI(self));
    clamped = (clamped < limit) ? clamped : limit;  // minss xmm6, xmm0 (value, limit)
    owner->Value_28 = clamped;
    leaf::Destroy_Hard_Point_ZI(self, std::int32_t{-1}, std::uint8_t{0});
    return owner->Value_28;
}
REIMPL_REPLACE(0x140387ca0, Set_Clamped_Scalar_0_To_Limit);

// ---- 0x1403912c0 ----------------------------------------------------------
// Original name unknown. When the object at self+0xb0 exists and its byte at
// +0x38 is set, asks self's vtable slot 2 for a child with argument 2. If the
// child is non-null, calls 0x1403c1ce0(child, self, value).
struct FlagHolder {
    std::uint8_t Pad0[0x38];
    std::uint8_t Flag_38;
};
static_assert(offsetof(FlagHolder, Flag_38) == 0x38);

struct FlagChildOwner {
    std::uint8_t Pad0[0xb0];
    FlagHolder* Holder_b0;
};
static_assert(offsetof(FlagChildOwner, Holder_b0) == 0xb0);

void Notify_Child_If_Flag_38(void* self, std::int32_t value) {
    auto* owner = static_cast<FlagChildOwner*>(self);
    if (owner->Holder_b0 == nullptr || owner->Holder_b0->Flag_38 == 0) {
        return;
    }
    void* child = Call_Virtual_Slot<void*>(self, 0x10, std::int32_t{2});
    if (child != nullptr) {
        leaf::Clear_Pending_If_Count_Matches(child, self, value);
    }
}
REIMPL_REPLACE(0x1403912c0, Notify_Child_If_Flag_38);

// ---- 0x1403fa0d0 ----------------------------------------------------------
// Original name unknown. False when the object at self+0x28 has no record at
// +0xb8; otherwise true when the record's int at +0x200 is not -1.
struct IndexRecord {
    std::uint8_t Pad0[0x200];
    std::int32_t Index_200;
};
static_assert(offsetof(IndexRecord, Index_200) == 0x200);

struct RecordHolder {
    std::uint8_t Pad0[0xb8];
    IndexRecord* Record_b8;
};
static_assert(offsetof(RecordHolder, Record_b8) == 0xb8);

struct RecordOwner {
    std::uint8_t Pad0[0x28];
    RecordHolder* Holder_28;
};
static_assert(offsetof(RecordOwner, Holder_28) == 0x28);

bool Owner_Object_Index_Valid(void* self) {
    IndexRecord* record = static_cast<RecordOwner*>(self)->Holder_28->Record_b8;
    if (record == nullptr) {
        return false;
    }
    return record->Index_200 != -1;
}
REIMPL_REPLACE(0x1403fa0d0, Owner_Object_Index_Valid);

// ---- 0x1404914e0 ----------------------------------------------------------
// Original name unknown. Returns (global - self+8) / (self+0xc - self+8), with
// the global a uint at +0x10 of the object at 0x140b15418 (read at run time).
// Returns 1.0 (constant 0x1407ffaf8) when the global is not below self+0xc.
// Otherwise clamps the ratio to [0, 1] with maxss/minss operand order, so a NaN
// ratio passes through. All arithmetic is unsigned 32-bit before the conversion.
struct RangeOwner {
    std::uint8_t Pad0[8];
    std::int32_t Begin_8;
    std::uint32_t End_c;
};
static_assert(offsetof(RangeOwner, Begin_8) == 0x8);
static_assert(offsetof(RangeOwner, End_c) == 0xc);

struct RangeGlobal {
    std::uint8_t Pad0[0x10];
    std::uint32_t Value_10;
};
static_assert(offsetof(RangeGlobal, Value_10) == 0x10);

float Range_Fraction_Of_Global_Clamped(void* self) {
    auto* range = static_cast<RangeOwner*>(self);
    std::uint32_t current = 0;
    if (void* global = *engine::modes::Manager_Field<void*,0x38>()) {
        current = static_cast<RangeGlobal*>(global)->Value_10;
    }
    if (range->End_c <= current) {
        return 1.0f;
    }
    const auto begin = static_cast<std::uint32_t>(range->Begin_8);
    const float numerator = static_cast<float>(current - begin);
    const float denominator = static_cast<float>(range->End_c - begin);
    const float ratio = numerator / denominator;
    const float low = (0.0f > ratio) ? 0.0f : ratio;  // maxss xmm1 (0), xmm2 (ratio)
    return (1.0f < low) ? 1.0f : low;                // minss xmm0 (1.0), xmm1 (low)
}
REIMPL_REPLACE(0x1404914e0, Range_Fraction_Of_Global_Clamped);

// ---- 0x140494410 ----------------------------------------------------------
// Original name unknown. False unless the byte at self+0 is set and the global
// byte 0x140b15490 is clear. Then, when 0x14028afb0(0x140b153e0) is false or the
// global byte 0x140b154bc has bit 2 set, returns true when the 0x78-byte entry
// `index` of the table at self+0x20 has bytes +0 and +1 nonzero and byte +0x28
// not equal to 1.
struct SlotEntry {
    std::uint8_t Live_0;
    std::uint8_t Visible_1;
    std::uint8_t Pad2[0x26];
    std::uint8_t State_28;
    std::uint8_t Pad29[0x78 - 0x29];
};
static_assert(sizeof(SlotEntry) == 0x78);
static_assert(offsetof(SlotEntry, State_28) == 0x28);

struct SlotOwner {
    std::uint8_t Enabled_0;
    std::uint8_t Pad1[0x1f];
    SlotEntry* Table_20;
};
static_assert(offsetof(SlotOwner, Table_20) == 0x20);

bool Entry_Slot_Active(void* self, std::int32_t index) {
    auto* owner = static_cast<SlotOwner*>(self);
    if (owner->Enabled_0 == 0 || *engine::modes::Manager_Field<std::uint8_t,0xb0>() != 0) {
        return false;
    }
    const std::uint8_t probe = static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()));
    if (probe != 0 && (*engine::modes::Manager_Field<std::uint8_t,0xdc>() & 4) == 0) {
        return false;
    }
    const SlotEntry& entry = owner->Table_20[index];
    return entry.State_28 != 1 && entry.Visible_1 != 0 && entry.Live_0 != 0;
}
REIMPL_REPLACE(0x140494410, Entry_Slot_Active);

// ---- 0x1404bda40 ----------------------------------------------------------
// Original name unknown. With a null object: sets +0x138 to -1, +0x140 to null
// and +0x148 to 0. Otherwise stores the object at +0x140 and +0x148 = its int at
// +0x8a0, with a negative value stored as 0 and a value above 5 stored as 5.
// Always returns true.
struct ObjectIndexedOwner {
    std::uint8_t Pad0[0x138];
    std::int64_t Value_138;
    void* Object_140;
    std::int32_t Index_148;
};
static_assert(offsetof(ObjectIndexedOwner, Value_138) == 0x138);
static_assert(offsetof(ObjectIndexedOwner, Object_140) == 0x140);
static_assert(offsetof(ObjectIndexedOwner, Index_148) == 0x148);

struct IndexedObject {
    std::uint8_t Pad0[0x8a0];
    std::int32_t Index_8a0;
};
static_assert(offsetof(IndexedObject, Index_8a0) == 0x8a0);

bool Set_Object_And_Clamped_Index(void* self, void* object) {
    auto* owner = static_cast<ObjectIndexedOwner*>(self);
    if (object == nullptr) {
        owner->Value_138 = -1;
        owner->Object_140 = nullptr;
        owner->Index_148 = 0;
        return true;
    }
    std::int32_t index = static_cast<IndexedObject*>(object)->Index_8a0;
    owner->Object_140 = object;
    if (index < 0) {
        owner->Index_148 = 0;
        return true;
    }
    if (index > 5) {
        index = 5;
    }
    owner->Index_148 = index;
    return true;
}
REIMPL_REPLACE(0x1404bda40, Set_Object_And_Clamped_Index);

// ---- 0x1404c4ec0 ----------------------------------------------------------
// Original name unknown. For a non-null name at +0: when the name is not "None"
// (case-insensitive compare 0x140775fec against the string at 0x140818fd4), sets
// +8 to the result of 0x140407e00(global 0x140b2f020, name). For "None", +8 is
// set to null. A null name leaves +8 unchanged.
struct NameSlot {
    const char* Name_0;
    void* Object_8;
};
static_assert(offsetof(NameSlot, Object_8) == 0x8);

void Resolve_Name_Unless_None(void* self) {
    foundation::Resolve_Primary_Name_Reference(self);
}
REIMPL_REPLACE(0x1404c4ec0, Resolve_Name_Unless_None);

// ---- 0x1404f9b40 ----------------------------------------------------------
// Original name unknown. Zeroes the fields of a 0x70-byte object (the lazy
// singleton of size 0x70 in statics) and returns it. Other bytes are untouched.
struct Object70 {
    void* Ptr_0;
    void* Ptr_8;
    std::uint8_t Pad10[0x18];
    void* Ptr_28;
    std::int32_t Int_30;
    std::uint8_t Pad34[4];
    void* Ptr_38;
    void* Ptr_40;
    std::uint8_t Pad48[0x18];
    void* Ptr_60;
    std::int32_t Int_68;
    std::uint8_t Pad6c[4];
};
static_assert(sizeof(Object70) == 0x70);
static_assert(offsetof(Object70, Ptr_28) == 0x28);
static_assert(offsetof(Object70, Int_30) == 0x30);
static_assert(offsetof(Object70, Ptr_60) == 0x60);
static_assert(offsetof(Object70, Int_68) == 0x68);

void* Zero_Init_Object_70(void* self) {return engine::modes::fighter_cells::Construct(self);}
REIMPL_REPLACE(0x1404f9b40, Zero_Init_Object_70);

// ---- 0x14050ee10 ----------------------------------------------------------
// Original name unknown. Converts two float points (x at +0, y at +4) into
// integer cells: x = trunc((B + p[0]) / D) and y = trunc((A + p[1]) / C), where
// A, B, C, D are the float globals 0x140b36ba4, 0x140b36ba0, 0x140b36b9c and
// 0x140b36b98. Then returns 0x14050ecd0(self, cell(point2), cell(point3), r9, p5)
// with the r9 value passed through unchanged. Returns that call's bool.
struct CellPair {
    std::int32_t X_0;
    std::int32_t Y_4;
};
static_assert(sizeof(CellPair) == 8);

bool Float_Points_To_Cells_And_Forward(void* self, const float* point2, const float* point3,
                                       std::uintptr_t r9, std::int32_t p5) {
    const float a = engine::modes::Terrain_Grid().Offset_Y;
    const float b = engine::modes::Terrain_Grid().Offset_X;
    const float c = engine::modes::Terrain_Grid().Cell_Height;
    const float d = engine::modes::Terrain_Grid().Cell_Width;
    CellPair cell3{static_cast<std::int32_t>((b + point3[0]) / d),
                   static_cast<std::int32_t>((a + point3[1]) / c)};
    CellPair cell2{static_cast<std::int32_t>((b + point2[0]) / d),
                   static_cast<std::int32_t>((a + point2[1]) / c)};
    return static_cast<bool>(leaf::Same_Connectivity_Region_VY(self, &cell2, &cell3, static_cast<std::int32_t>(r9), p5));
}
REIMPL_REPLACE(0x14050ee10, Float_Points_To_Cells_And_Forward);

// ---- 0x1405244e0 ----------------------------------------------------------
// Original name unknown. Stores the first three integer arguments at +0x48,
// +0x4c and +0x50, the fifth argument (a byte) at +0x54, and the sixth and
// seventh stack arguments as ints at +0x58 and +0x5c.
struct Record48 {
    std::uint8_t Pad0[0x48];
    std::int32_t Int_48;
    std::int32_t Int_4c;
    std::int32_t Int_50;
    std::uint8_t Byte_54;
    std::uint8_t Pad55[3];
    std::int32_t Int_58;
    std::int32_t Int_5c;
};
static_assert(offsetof(Record48, Int_48) == 0x48);
static_assert(offsetof(Record48, Byte_54) == 0x54);
static_assert(offsetof(Record48, Int_58) == 0x58);
static_assert(offsetof(Record48, Int_5c) == 0x5c);

void Store_Record_0x48_To_0x5c(void* self, std::int32_t a, std::int32_t b, std::int32_t c,
                               std::uint8_t d, std::int32_t e, std::int32_t f) {
    auto* record = static_cast<Record48*>(self);
    record->Int_48 = a;
    record->Int_4c = b;
    record->Int_50 = c;
    record->Byte_54 = d;
    record->Int_58 = e;
    record->Int_5c = f;
}
REIMPL_REPLACE(0x1405244e0, Store_Record_0x48_To_0x5c);

// ---- Skipped: 0x1404c4800 ----------------------------------------------------
// STL: basic_string tidy (the 0x1400474a0 call is the container-proxy orphaning
// step, the 0x1407711cc/0x1407864b8 tail is the buffer deallocation). Not
// reimplemented.

}  // namespace

// ---- Forwarded from recovered code, so registered under the leaf namespace ----

namespace {
struct PairOwner {
    std::uint8_t Pad0[0x298];
    void* Context_298;
};
static_assert(offsetof(PairOwner, Context_298) == 0x298);

struct MaskContext {
    std::uint8_t Pad0[0x1648];
    std::uint64_t Mask_1648;
};
static_assert(offsetof(MaskContext, Mask_1648) == 0x1648);
}  // namespace

// 0x14039f300. Original name unknown. Context at self+0x298 holds a 64-bit mask
// at +0x1648. The first test is true when `object` is listed for the context
// (leaf::Pair_List_Contains_Key, 0x1404c4e00). Otherwise the result is true when
// mask_in overlaps the mask and mask_out does not, unless skip_object is listed.
bool leaf::Mask_Pair_Filter(void* self, std::uint64_t mask_in, void* object, std::uint64_t mask_out,
                            void* skip_object) {
    void* context = static_cast<PairOwner*>(self)->Context_298;
    if (object != nullptr && leaf::Pair_List_Contains_Key(object, context)) {
        return true;
    }
    const std::uint64_t mask = static_cast<MaskContext*>(context)->Mask_1648;
    if ((mask_in & mask) != 0 && (mask_out & mask) == 0) {
        if (skip_object != nullptr && leaf::Pair_List_Contains_Key(skip_object, context)) {
            return false;
        }
        return true;
    }
    return false;
}
REIMPL_REPLACE(0x14039f300, leaf::Mask_Pair_Filter);

namespace {
struct PlanetCtx {
    std::uint8_t Pad0[0x6c];
    std::int32_t Index_6c;
    std::uint8_t Pad70[0x2c];
    std::int32_t Index_9c;
};
static_assert(offsetof(PlanetCtx, Index_6c) == 0x6c);
static_assert(offsetof(PlanetCtx, Index_9c) == 0x9c);

struct ObjectWithCtx {
    std::uint8_t Pad0[0xb8];
    PlanetCtx* Ctx_b8;
};
static_assert(offsetof(ObjectWithCtx, Ctx_b8) == 0xb8);

struct OwnerEntry {
    std::uint8_t Pad0[0x68];
    void* Target_68;
};
static_assert(offsetof(OwnerEntry, Target_68) == 0x68);

// Owner registry lookup: 0x140294bc0 (collision::Find_Owner_By_Index) on the
// registry global, then the entry's pointer at +0x68.
void* Owner_Target_For_Index(std::int32_t index) {
    auto* entry = static_cast<OwnerEntry*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), index));
    return entry->Target_68;
}
}  // namespace

// 0x1403f8820. Original name unknown. Finds the owner target of `object` (its
// record at +0xb8) through the owner registry. Falls back to 0x140331cc0 on the
// global 0x140a172d0 when no target is found. `unused_self` is the rcx value the
// original never reads.
void* leaf::Find_Object_Owner_Target(void* /*unused_self*/, void* object) {
    PlanetCtx* ctx = static_cast<ObjectWithCtx*>(object)->Ctx_b8;
    if (ctx != nullptr) {
        if (static_cast<std::uint8_t>(leaf::Is_Visible_To_Player_RN(object, std::int32_t{-1})) == 1) {
            // The record is read again here, as in the original.
            PlanetCtx* current = static_cast<ObjectWithCtx*>(object)->Ctx_b8;
            if (current->Index_6c != -1) {
                void* target = Owner_Target_For_Index(current->Index_6c);
                if (target != nullptr) {
                    return target;
                }
            }
        } else if (ctx->Index_9c != -1) {
            return Owner_Target_For_Index(ctx->Index_9c);
        }
    }
    return leaf::First_Element_With_Flag_108((&engine::factions::Primary()));
}
REIMPL_REPLACE(0x1403f8820, leaf::Find_Object_Owner_Target);

namespace {
struct PtrList {
    std::uint8_t Pad0[0x10];
    void** Items_10;
    std::int32_t Count_18;
};
static_assert(offsetof(PtrList, Count_18) == 0x18);

struct PtrListObject {
    std::uint8_t Pad0[0x110];
    PtrList* List_110;
};
static_assert(offsetof(PtrListObject, List_110) == 0x110);

struct PtrListOwner {
    std::uint8_t Pad0[0x28];
    PtrListObject* Object_28;
};
static_assert(offsetof(PtrListOwner, Object_28) == 0x28);
}  // namespace

// 0x140405500. Original name unknown. The pointer list at owner+0x28 -> +0x110
// (items at +0x10, count at +0x18). False when there is no list or the list is
// empty; otherwise true when `value` is one of the items.
bool leaf::Owner_List_Contains_Pointer(void* self, void* value) {
    PtrList* list = static_cast<PtrListOwner*>(self)->Object_28->List_110;
    if (list == nullptr || list->Items_10 == nullptr) {
        return false;
    }
    for (std::int32_t i = 0; i < list->Count_18; ++i) {
        if (list->Items_10[i] == value) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140405500, leaf::Owner_List_Contains_Pointer);

namespace {
struct CinematicObject {
    std::uint8_t Pad0[0x154];
    std::int32_t Int_154;
    std::uint8_t Pad158[0x1bc - 0x158];
    std::uint8_t Byte_1bc;
    std::uint8_t Byte_1bd;
    std::uint8_t Pad1be[0x270 - 0x1be];
    std::int32_t Int_270;
    std::uint8_t Pad274[0x278 - 0x274];
    std::uint8_t Sub_278[0x2a0 - 0x278];
    void* Ptr_2a0;
    std::uint8_t Pad2a8[0x318 - 0x2a8];
    void* Ptr_318;
    std::int32_t Int_320;
    std::int32_t Int_324;
    std::int32_t Int_328;
    std::uint8_t Byte_32c;
};
static_assert(offsetof(CinematicObject, Int_154) == 0x154);
static_assert(offsetof(CinematicObject, Byte_1bc) == 0x1bc);
static_assert(offsetof(CinematicObject, Int_270) == 0x270);
static_assert(offsetof(CinematicObject, Sub_278) == 0x278);
static_assert(offsetof(CinematicObject, Ptr_2a0) == 0x2a0);
static_assert(offsetof(CinematicObject, Ptr_318) == 0x318);
static_assert(offsetof(CinematicObject, Int_320) == 0x320);
static_assert(offsetof(CinematicObject, Byte_32c) == 0x32c);
}  // namespace

// 0x14049b5c0. Debug string at 0x140875bb0 is "CinematicClass::End_Cinematic_Mode\n"
// (original name unknown otherwise). Ends cinematic mode: the sub-object at +0x278
// goes through 0x1401456b0, a non-null object at +0x2a0 is released through its
// vtable slot 1, and the state fields are reset.
void leaf::End_Cinematic_Mode(void* self) {
    auto* cinematic = static_cast<CinematicObject*>(self);
    leaf::Log_Masked_Stack_UT(std::int32_t{0x10}, "CinematicClass::End_Cinematic_Mode\n");
    leaf::Release_Reference_Vector_NM(static_cast<void*>(cinematic->Sub_278));
    if (cinematic->Ptr_2a0 != nullptr) {
        Call_Virtual_Slot<void>(cinematic->Ptr_2a0, 8);
        cinematic->Ptr_2a0 = nullptr;
    }
    cinematic->Int_154 = -1;
    cinematic->Int_320 = 0;
    cinematic->Int_324 = -1;
    cinematic->Int_328 = 0;
    cinematic->Byte_1bc = 0;
    leaf::Set_Tactical_Modal_Pause_XL(self, std::uint8_t{1});
    cinematic->Int_270 = 0;
    cinematic->Byte_1bd = 0;
    cinematic->Byte_32c = 0;
    if (cinematic->Ptr_318 != nullptr) {
        leaf::Update_Cinematic_Movement_Sounds(cinematic->Ptr_318, std::int32_t{0});
        cinematic->Ptr_318 = nullptr;
    }
}
REIMPL_REPLACE(0x14049b5c0, leaf::End_Cinematic_Mode);

// 0x1404bb420. Original name unknown. Null object: returns 0. Otherwise calls
// 0x1404bb4a0(self, object, self+0x150, value, index); on success calls
// 0x1404bdaa0(self). Returns the success flag as 0 or 1.
std::uint32_t leaf::Set_Sub_150_Object_Value(void* self, void* object, void* value,
                                             std::int32_t index) {
    if (object == nullptr) {
        return 0;
    }
    void* sub = static_cast<std::uint8_t*>(self) + 0x150;
    const bool done = static_cast<bool>(leaf::Remove_Contained_Unit_AAF(self, object, sub, value, index));
    if (done) {
        leaf::Update_Building_Level_PH(self);
    }
    return done ? 1u : 0u;
}
REIMPL_REPLACE(0x1404bb420, leaf::Set_Sub_150_Object_Value);

// 0x1404bb470. Original name unknown. Null object: returns false. Otherwise
// returns 0x1404bb4a0(self, object, self+0x168, value, index).
bool leaf::Set_Sub_168_Object_Value(void* self, void* object, void* value, std::int32_t index) {
    if (object == nullptr) {
        return false;
    }
    void* sub = static_cast<std::uint8_t*>(self) + 0x168;
    return static_cast<bool>(leaf::Remove_Contained_Unit_AAF(self, object, sub, value, index));
}
REIMPL_REPLACE(0x1404bb470, leaf::Set_Sub_168_Object_Value);

namespace leaf {

// Entry point for other groups (0x1404914e0 is registered above).
float Range_Fraction_Of_Global_Clamped(void* self) {
    return ::Range_Fraction_Of_Global_Clamped(self);
}

}  // namespace leaf

namespace leaf {

// Entry point for other groups (0x1404c4ec0 is registered above).
void Resolve_Name_Unless_None(void* self) {
    return ::Resolve_Name_Unless_None(self);
}

}  // namespace leaf

float leaf::Set_Clamped_Scalar_0_To_Limit(void* self,float value) { return ::Set_Clamped_Scalar_0_To_Limit(self,value); }
namespace leaf { void Store_Record_0x48_To_0x5c(void* self, std::int32_t a, std::int32_t b, std::int32_t c, std::uint8_t d, std::int32_t e, std::int32_t f) { ::Store_Record_0x48_To_0x5c(self, a, b, c, d, e, f); } }  // 0x1405244e0
namespace leaf { bool Entry_Slot_Active_Entry(void* self, std::int32_t index) { return Entry_Slot_Active(self, index); } }  // 0x140494410
namespace leaf { std::uint32_t Capped_Value_92c_Or_Delegate_Entry(void* self, void* object) { return Capped_Value_92c_Or_Delegate(self, object); } }  // 0x140372400
namespace leaf { void* Indexed_Element_Or_Null_Entry(void* self, std::int32_t index) { return Indexed_Element_Or_Null(self, index); } }  // 0x14035e330

namespace leaf {void Notify_Child_If_Flag_38_Entry(void* self,std::int32_t player){::Notify_Child_If_Flag_38(self,player);}}
namespace leaf {void Clear_Line_Elements_S(void* self){::Clear_Element_Subobjects(self);}}

namespace leaf {bool Owner_Object_Index_Valid_S(void* self){return ::Owner_Object_Index_Valid(self);}}
