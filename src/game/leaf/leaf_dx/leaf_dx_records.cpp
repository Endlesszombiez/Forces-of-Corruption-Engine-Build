#include "game/leaf/leaf_dx/name_value_dx.hpp"
#include "game/render/ref_count.hpp"
#include "game/modes/perception_grid.hpp"
// Leaf group dx: small original routines over pointer lists, int32 lists, a
// byte table, a rectangle test and string-like objects. Original names are
// unknown; the names describe behavior. Release_Records_Clear is called from
// recovered code through reimpl::call, so it is exported as leaf:: (see
// leaf_api_dx.hpp).

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_dx/leaf_api_dx.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"

namespace leaf {
namespace {

// 0x50-byte record of the vector passed to Release_Records_Clear. The object at
// +0x40 is a class this group does not know; its virtual slot 1 is called.
struct ReleaseRecord {
    std::uint8_t Unknown00[0x40];
    void* Object40;
    std::uint8_t Unknown48[0x8];
};
static_assert(sizeof(ReleaseRecord) == 0x50);
static_assert(offsetof(ReleaseRecord, Object40) == 0x40);

struct ReleaseRecordVector {
    ReleaseRecord* Begin;
    ReleaseRecord* End;
};
static_assert(offsetof(ReleaseRecordVector, End) == 0x8);

// Calls virtual slot 1 (vtable +0x8) with obj as this. Its result is not used
// by the original.
void Call_Virtual_Slot1(void* obj) {
    void** vtable = *static_cast<void***>(obj);
    reinterpret_cast<void (*)(void*)>(vtable[1])(obj);
}

}  // namespace

// 0x140355340. Original name unknown. Calls virtual slot 1 of every record's
// object (skipping null objects) in order, then sets end = begin. The end
// pointer is read once before the loop; begin is re-read afterwards.
void* Release_Records_Clear(void* vector) {
    auto* vec = static_cast<ReleaseRecordVector*>(vector);
    ReleaseRecord* last = vec->End;
    if (vec->Begin != last) {
        for (ReleaseRecord* record = vec->Begin; record != last; record += 1) {
            if (record->Object40 != nullptr) {
                engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(record->Object40));
                record->Object40=nullptr;
            }
        }
    }
    vec->End = vec->Begin;
    return vec->Begin;
}

}  // namespace leaf

namespace leaf_dx {
namespace {

// Byte table reached as self->+0x28 (owner) ->+0x108 (block).
struct ByteTableBlock {
    std::uint8_t Unknown00[0x50];
    std::uint8_t Subobject50[0x8];  // passed by address to 0x1404f5cb0
    std::uint8_t* Bytes58;
    std::int32_t Count60;
};
static_assert(offsetof(ByteTableBlock, Subobject50) == 0x50);
static_assert(offsetof(ByteTableBlock, Bytes58) == 0x58);
static_assert(offsetof(ByteTableBlock, Count60) == 0x60);

struct ByteTableOwner {
    std::uint8_t Unknown00[0x108];
    ByteTableBlock* Block108;
};
static_assert(offsetof(ByteTableOwner, Block108) == 0x108);

struct ByteTableSelf {
    std::uint8_t Unknown00[0x28];
    ByteTableOwner* Owner28;
};
static_assert(offsetof(ByteTableSelf, Owner28) == 0x28);

// Two pointer vectors: the first at +0x10/+0x18, the second at +0x28/+0x30.
struct PointerVector {
    void** Begin;
    void** End;
};
static_assert(sizeof(PointerVector) == 0x10);

struct PointerListHolder {
    std::uint8_t Unknown00[0x10];
    PointerVector Items10;
    std::uint8_t Unknown20[0x8];
    PointerVector Items28;
};
static_assert(offsetof(PointerListHolder, Items10) == 0x10);
static_assert(offsetof(PointerListHolder, Items28) == 0x28);

// Element count of the first vector: (end - begin) >> 3 (signed).
std::intptr_t Items10_Count(const PointerListHolder* self) {
    return (reinterpret_cast<std::intptr_t>(self->Items10.End) - reinterpret_cast<std::intptr_t>(self->Items10.Begin)) >> 3;
}

// Sub-object at +0x38 of the owner (passed by address) and the owner itself.
struct ChunkPairOwner {
    std::uint8_t Unknown00[0x38];
    std::uint8_t Sub38[0x8];
};
static_assert(offsetof(ChunkPairOwner, Sub38) == 0x38);

// Vector of int32 at +0x40 (begin, end, capacity end).
struct Int32Vector {
    std::int32_t* Begin;
    std::int32_t* End;
    std::int32_t* CapacityEnd;
};
static_assert(sizeof(Int32Vector) == 0x18);

struct Int32VectorOwner {
    std::uint8_t Unknown00[0x40];
    Int32Vector Items40;
};
static_assert(offsetof(Int32VectorOwner, Items40) == 0x40);

struct IntSource {
    std::uint8_t Unknown00[0x50];
    std::int32_t Value50;
};
static_assert(offsetof(IntSource, Value50) == 0x50);

// Two integer spans: begin at +0x40, end at +0x48.
struct SpanObject {
    std::uint8_t Unknown00[0x40];
    std::uintptr_t Begin40;
    std::uintptr_t End48;
};
static_assert(offsetof(SpanObject, End48) == 0x48);

// Object whose flags are tested by 0x1405051d0.
struct FlagObject {
    std::uint8_t Unknown00[0xcf];
    std::uint8_t Byte_cf;
    std::uint8_t Unknown_d0[0x3];
    std::uint8_t Byte_d3;
    std::uint8_t Unknown_d4[0x169c - 0xd4];
    std::int32_t Dword_169c;
};
static_assert(offsetof(FlagObject, Byte_cf) == 0xcf);
static_assert(offsetof(FlagObject, Byte_d3) == 0xd3);
static_assert(offsetof(FlagObject, Dword_169c) == 0x169c);

struct IntRect {
    std::int32_t X;
    std::int32_t Y;
    std::int32_t W;
    std::int32_t H;
};
static_assert(sizeof(IntRect) == 0x10);

struct IntPoint {
    std::int32_t X;
    std::int32_t Y;
};
static_assert(sizeof(IntPoint) == 0x8);

// String-like object with an int32 at +0x20 (copied string at +0).
struct StringWithDword20 {
    std::uint8_t Text00[0x20];
    std::int32_t Value20;
};
static_assert(offsetof(StringWithDword20, Value20) == 0x20);

struct IntAt10 {
    std::uint8_t Unknown00[0x10];
    std::int32_t Value10;
};
static_assert(offsetof(IntAt10, Value10) == 0x10);

// Empty std::string layout (buffer, size, capacity) with a dword at +0x20.
struct EmptyStringWithDword {
    std::uint64_t Data00;
    std::uint8_t Unknown08[0x8];
    std::uint64_t Size10;
    std::uint64_t Capacity18;
    std::int32_t Value20;
};
static_assert(offsetof(EmptyStringWithDword, Size10) == 0x10);
static_assert(offsetof(EmptyStringWithDword, Capacity18) == 0x18);
static_assert(offsetof(EmptyStringWithDword, Value20) == 0x20);

// Unit whose subsystem at +0x298 holds a uint32 at +0x1688 (also used
// directly by 0x14050e120, whose object is the subsystem).
struct SubsystemValue {
    std::uint8_t Unknown00[0x1688];
    std::uint32_t Value1688;
};
static_assert(offsetof(SubsystemValue, Value1688) == 0x1688);

struct UnitWithSubsystem {
    std::uint8_t Unknown00[0x298];
    SubsystemValue* Subsystem298;
};
static_assert(offsetof(UnitWithSubsystem, Subsystem298) == 0x298);

}  // namespace

// 0x1404f5950. Original name unknown. When self->owner->block is non-null:
// calls 0x1406537d0(global at 0x140b31900, owner) when that is non-null, calls
// 0x1404f4c60(self), calls 0x1404f5cb0(block+0x50, count, 1, 1) with count
// = (end - begin) >> 3 of the global vector at 0x140a16fd0, then zeroes the
// count bytes at block->+0x58 (block->+0x60 entries).
void Reset_Block_Byte_Table(void* self_ptr) {
    auto* self = static_cast<ByteTableSelf*>(self_ptr);
    ByteTableBlock* block = self->Owner28->Block108;
    if (block == nullptr) {
        return;
    }
    void* global = *engine::modes::Tactical_Perception_Grid_Field<void*>();
    if (global != nullptr) {
        // rdx still holds self->+0x28 (the owner) here; 0x1406537d0 reads it.
        leaf::Attach_Object_To_Perception_Grid_UJ(global, static_cast<void*>(self->Owner28), 0, 0);
    }
    leaf::Recompute_Directional_Firepower_XR(self_ptr);
    const std::intptr_t begin = *::players::Primary_Field<std::intptr_t>();
    const std::intptr_t end = *::players::Primary_Field<std::intptr_t, 0x8>();
    // r8d is set from r9b (both 1); the upper bits of r9 are not written by
    // the original, so only the low byte is defined here.
    leaf::Resize_Bool_Vector_PO(static_cast<void*>(block->Subobject50), static_cast<std::int32_t>((end - begin) >> 3),
                       std::uint32_t{1}, std::uint8_t{1});
    for (std::int32_t i = 0; i < block->Count60; ++i) {
        block->Bytes58[i] = 0;
    }
}

// 0x14041ce90 is Path_State_Is_Idle_CR (recovered in leaf_cr) and is called
// through reimpl::call. Original name unknown. Returns true when the first
// vector is empty. The second vector (+0x28/+0x30) gates the whole test: when
// its byte span has no whole 8-byte element (its end-begin is 0..7), the result
// is true without looking at the first vector. Otherwise every element of the
// first vector must satisfy the predicate, stopping at the first failure.
bool All_Items10_Satisfy_Predicate(void* self_ptr) {
    auto* self = static_cast<PointerListHolder*>(self_ptr);
    const std::uintptr_t guard_bytes =
        reinterpret_cast<std::uintptr_t>(self->Items28.End) - reinterpret_cast<std::uintptr_t>(self->Items28.Begin);
    if ((static_cast<std::uintptr_t>(guard_bytes) & ~std::uintptr_t{7}) == 0) {
        return true;
    }
    const auto count = [&]() {
        const auto bytes = reinterpret_cast<std::uintptr_t>(self->Items10.End) -
                           reinterpret_cast<std::uintptr_t>(self->Items10.Begin);
        return std::bit_cast<std::int64_t>(bytes) >> 3;
    };
    if (count() == 0) {
        return true;
    }
    std::uint32_t i = 0;
    do {
        if (!leaf::Path_State_Is_Idle_CR(self->Items10.Begin[i])) {
            return false;
        }
        ++i;
    } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(count()));
    return true;
}

// 0x1404f7e30. Original name unknown. Calls 0x140422040 with each pointer of
// the first vector (+0x10/+0x18), in order. Does nothing when it is empty.
void Call_0x140422040_On_Each_Items10(void* self_ptr) {
    auto* self = static_cast<PointerListHolder*>(self_ptr);
    if (Items10_Count(self) == 0) {
        return;
    }
    std::uint32_t i = 0;
    do {
        leaf::Reset_State_If_Last_Item_Unready(self->Items10.Begin[i]);
        ++i;
    } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(Items10_Count(self)));
}

// 0x1404fad30. Original name unknown. Calls six helpers in order and ANDs the
// results. The original does not short-circuit, so every call is made.
// Calls 0x14021fe20 and 0x14021feb0 (ChunkWriterClass Begin/End_Chunk) on the
// source, and 0x1404fa9e0 on the owner's sub-object at +0x38 and on the owner.
bool Check_Owner_And_Source_All(void* owner_ptr, void* source) {
    auto* owner = static_cast<ChunkPairOwner*>(owner_ptr);
    const bool first = static_cast<ChunkWriterClass*>(source)->Begin_Chunk(0);
    const bool second = static_cast<bool>(leaf::Save_Grid_OF(static_cast<void*>(owner->Sub38), source));
    const bool third = static_cast<ChunkWriterClass*>(source)->End_Chunk();
    const bool fourth = static_cast<ChunkWriterClass*>(source)->Begin_Chunk(1);
    const bool fifth = static_cast<bool>(leaf::Save_Grid_OF(owner_ptr, source));
    const bool sixth = static_cast<ChunkWriterClass*>(source)->End_Chunk();
    return first && second && third && fourth && fifth && sixth;
}

// 0x140511fd0. Original name unknown. Appends source->+0x50 (an int32, read
// before anything else) to the int32 vector at self->+0x40. Growth goes
// through 0x140045480(vector, end, &value).
void Append_Source_Value_50(void* owner_ptr, void* source_ptr) {
    auto* owner = static_cast<Int32VectorOwner*>(owner_ptr);
    const std::int32_t value = static_cast<IntSource*>(source_ptr)->Value50;
    Int32Vector* vector = &owner->Items40;
    if (vector->End != vector->CapacityEnd) {
        *vector->End = value;
        vector->End += 1;
        return;
    }
    std::int32_t local = value;
    leaf::Insert_Dword_Reallocate_TA(static_cast<void*>(vector), static_cast<void*>(vector->End), reinterpret_cast<const std::uint32_t *>(&local));
}

// 0x140512160. Original name unknown. Bool: (end - begin) at +0x48/+0x40
// contains no whole 4-byte element, i.e. (end - begin) & ~3 == 0.
bool Int32_Span_Has_No_Whole_Element(void* self_ptr) {
    auto* self = static_cast<SpanObject*>(self_ptr);
    return ((self->End48 - self->Begin40) & ~std::uintptr_t{3}) == 0;
}

// 0x140513750. Original name unknown. Copy-constructs a string at self from
// source through 0x14001e680 (r8 is passed through untouched), then stores the
// int32 that r8 points to at self+0x20. Returns self.
void* Copy_String_Store_Dword_20(void* self, void* source, const std::int32_t* value) {
    leaf::Copy_String_Construct(self, source);
    static_cast<StringWithDword20*>(self)->Value20 = *value;
    return self;
}

// 0x140513780. Original name unknown. Calls 0x1404c3d60(self, source, value)
// (the r8 pointer is passed through untouched), then stores the int32 at
// value into self+0x10. Returns self.
void* Call_1404c3d60_Store_Dword_10(void* self, void* source, std::int32_t* value) {
    static_cast<void*>(leaf::Copy_Registered_String_QE(self, source));
    static_cast<IntAt10*>(self)->Value10 = *value;
    return self;
}

// 0x1405137b0. Original name unknown. Initializes an empty std::string-like
// object (data word 0, size 0, capacity 15) and a dword at +0x20 set to 0.
// Returns self.
void* Init_Empty_String_Dword_Zero(void* self) {
    auto* object = static_cast<EmptyStringWithDword*>(self);
    object->Data00 = 0;
    object->Size10 = 0;
    object->Capacity18 = 0xf;
    object->Value20 = 0;
    return self;
}

// 0x1405051d0. Original name unknown. Returns 0 when the object is null, its
// byte at +0xd3 is set, or its int32 at +0x169c is -1. Otherwise returns 1 when
// mode is 0, and the byte at +0xcf when mode is non-zero.
std::uint32_t Check_Flag_Object_Or_Byte_CF(void* self_ptr, std::uint8_t mode) {
    auto* self = static_cast<FlagObject*>(self_ptr);
    if (self == nullptr || self->Byte_d3 != 0 || self->Dword_169c == -1) {
        return 0;
    }
    if (mode == 0) {
        return 1;
    }
    return self->Byte_cf;
}

// 0x14050e5e0. Original name unknown. True when point lies inside the rectangle
// (x, y, w, h): x in [X, X + W) and y in [Y, Y + H). Sums are 32-bit wrapping.
bool Point_Inside_Int_Rect(const IntRect* rect, const IntPoint* point) {
    if (point->X < rect->X) {
        return false;
    }
    const auto right =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(rect->X) + static_cast<std::uint32_t>(rect->W));
    if (point->X >= right) {
        return false;
    }
    if (point->Y < rect->Y) {
        return false;
    }
    const auto bottom =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(rect->Y) + static_cast<std::uint32_t>(rect->H));
    return point->Y < bottom;
}

}  // namespace leaf_dx

REIMPL_REPLACE(0x1404f5950, leaf_dx::Reset_Block_Byte_Table);
REIMPL_REPLACE(0x1404f71e0, leaf_dx::All_Items10_Satisfy_Predicate);
REIMPL_REPLACE(0x1404f7e30, leaf_dx::Call_0x140422040_On_Each_Items10);
REIMPL_REPLACE(0x1404fad30, leaf_dx::Check_Owner_And_Source_All);
REIMPL_REPLACE(0x140511fd0, leaf_dx::Append_Source_Value_50);
REIMPL_REPLACE(0x140512160, leaf_dx::Int32_Span_Has_No_Whole_Element);
REIMPL_REPLACE(0x140513750, leaf_dx::Copy_String_Store_Dword_20);
REIMPL_REPLACE(0x140513780, leaf_dx::Call_1404c3d60_Store_Dword_10);
REIMPL_REPLACE(0x1405137b0, leaf_dx::Init_Empty_String_Dword_Zero);
REIMPL_REPLACE(0x1405051d0, leaf_dx::Check_Flag_Object_Or_Byte_CF);
REIMPL_REPLACE(0x14050e5e0, leaf_dx::Point_Inside_Int_Rect);
REIMPL_REPLACE(0x140355340, leaf::Release_Records_Clear);

namespace leaf_dx {void* Construct_String_Int_Record(void* p){return Init_Empty_String_Dword_Zero(p);}}
