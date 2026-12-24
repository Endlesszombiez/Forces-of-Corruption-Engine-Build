#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/modes/retreat_coordinator.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/modes/manager.hpp"
// Leaf group az: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_az/leaf_api_az.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"

namespace {

// ---- layouts ----------------------------------------------------------------

// Object whose constructor writes sentinel 0x5d5e0b6b values into many fields.
struct MovementCoordinatorObject {
    void* Vtable_00;
    std::uint64_t Zero_08;
    std::uint64_t Zero_10;
    std::uint64_t Zero_18;
    std::uint64_t Zero_20;
    std::uint64_t Zero_28;
    std::uint64_t Zero_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint32_t Sentinel_58;
    std::uint32_t Sentinel_5c;
    std::uint64_t Sentinel_60;
    std::uint64_t Zero_68;
    std::uint64_t Zero_70;
    std::uint64_t Zero_78;
    std::uint64_t Zero_80;
    std::uint32_t Zero_88;
    std::uint32_t Value_8c;  // qword 0x3f at +0x8c, high dword at +0x90 is zero
    std::uint32_t Zero_90;
    std::uint32_t Sentinel_94;  // qword 0x5d5e0b6b at +0x94, high dword zero
    std::uint32_t Zero_98;
    std::uint32_t Zero_9c;
    std::uint32_t Flags_a0;  // 0x1000001
    std::uint8_t Pad_a4[4];
    std::uint32_t One_a8;
    std::uint32_t Param_ac;  // the int32 constructor argument (edx)
    std::uint32_t Zero_b0;
};
static_assert(offsetof(MovementCoordinatorObject, Vtable_00) == 0x00);
static_assert(offsetof(MovementCoordinatorObject, Sentinel_58) == 0x58);
static_assert(offsetof(MovementCoordinatorObject, Sentinel_94) == 0x94);
static_assert(offsetof(MovementCoordinatorObject, Flags_a0) == 0xa0);
static_assert(offsetof(MovementCoordinatorObject, Param_ac) == 0xac);
static_assert(offsetof(MovementCoordinatorObject, Zero_b0) == 0xb0);

// Vector of 8-byte entries with begin/end pointers at +0x10 and +0x18.
struct PointerEntryList {
    std::uint8_t Pad0[0x10];
    std::uint64_t* Begin_10;
    std::uint64_t* End_18;
};
static_assert(offsetof(PointerEntryList, Begin_10) == 0x10);
static_assert(offsetof(PointerEntryList, End_18) == 0x18);

// Grid of 72-byte cells with the cell data pointer at +0, width at +8 and
// height at +0xc.
struct GridV1 {
    void* Cells_00;
    std::int32_t Width_08;
    std::int32_t Height_0c;
};
static_assert(offsetof(GridV1, Width_08) == 0x08);
static_assert(offsetof(GridV1, Height_0c) == 0x0c);

// Same grid shape with the cell data at +0x38, width at +0x40 and height at
// +0x44.
struct GridV2 {
    std::uint8_t Pad0[0x38];
    void* Cells_38;
    std::int32_t Width_40;
    std::int32_t Height_44;
};
static_assert(offsetof(GridV2, Cells_38) == 0x38);
static_assert(offsetof(GridV2, Width_40) == 0x40);
static_assert(offsetof(GridV2, Height_44) == 0x44);

// Two-dimensional cell coordinate, x at +0 and y at +4.
struct CellCoord {
    std::int32_t X_0;
    std::int32_t Y_4;
};
static_assert(sizeof(CellCoord) == 8);

// Owner that refers to a location object. The location object is read from
// +0xa8, or from the object at +0x2b0 when that pointer is set.
struct LocatedOwner {
    std::uint8_t Pad0[0x18];
    std::uint8_t Sub_18[0x90];  // passed to Value_List_Contains as the owner
    void* Location_a8;
    std::uint8_t Pad_b0[0x200];
    LocatedOwner* Redirect_2b0;
};
static_assert(offsetof(LocatedOwner, Sub_18) == 0x18);
static_assert(offsetof(LocatedOwner, Location_a8) == 0xa8);
static_assert(offsetof(LocatedOwner, Redirect_2b0) == 0x2b0);

// Cell coordinates stored in the location object.
struct CellLocation {
    std::uint8_t Pad0[0x1c4];
    std::int32_t X_1c4;
    std::int32_t Y_1c8;
    std::int32_t X_1cc;
    std::int32_t Y_1d0;
};
static_assert(offsetof(CellLocation, X_1c4) == 0x1c4);
static_assert(offsetof(CellLocation, Y_1c8) == 0x1c8);
static_assert(offsetof(CellLocation, X_1cc) == 0x1cc);
static_assert(offsetof(CellLocation, Y_1d0) == 0x1d0);

// Stride of one grid cell, as used by the original index math.
constexpr std::int64_t kGridCellStride = 0x48;

// Object with a lazily computed qword at +0xd8, guarded by a byte at +0xe0.
struct LazyValueObject {
    std::uint8_t Pad0[0xd8];
    std::uint64_t Value_d8;
    std::uint8_t Initialized_e0;
};
static_assert(offsetof(LocatedOwner, Pad_b0) == 0xb0);
static_assert(offsetof(LazyValueObject, Value_d8) == 0xd8);
static_assert(offsetof(LazyValueObject, Initialized_e0) == 0xe0);

// Array whose first element pointer lives at +0x30.
struct ArrayOwner30 {
    std::uint8_t Pad0[0x30];
    std::uint64_t* Items_30;
};
static_assert(offsetof(ArrayOwner30, Items_30) == 0x30);

// Object with a pointer at +0x1d0 (guard) that owns the sub object at +0x1c8.
struct PredicateOwner1d0 {
    std::uint8_t Pad0[0x1d0];
    void* Ptr_1d0;
};
static_assert(offsetof(PredicateOwner1d0, Ptr_1d0) == 0x1d0);

// Object with a pointer at +0x258 (guard) that owns the sub object at +0x250.
struct PredicateOwner258 {
    std::uint8_t Pad0[0x258];
    void* Ptr_258;
};
static_assert(offsetof(PredicateOwner258, Ptr_258) == 0x258);

// Object with two dynamic vectors. The first vector is at +0x18 (vtable,
// data, count, capacity) and the second is at +0x30.
struct DualDynamicVectorOwner {
    std::uint8_t Flag_00;
    std::uint8_t Pad01[7];
    std::uint64_t Zero_08;
    std::uint32_t Zero_10;
    std::uint8_t Pad14[4];
    void* Vtable_18;  // DynamicVectorClass<PlayerPlanetaryBombardClass>
    void* Data_20;
    std::uint32_t Count_28;
    std::uint32_t Capacity_2c;  // bit 31 is a flag; capacity is the rest
    void* Vtable_30;  // DynamicVectorClass<PlanetaryBombardLightClass*>
    void* Data_38;
    std::uint32_t Count_40;
    std::uint32_t Capacity_44;
    std::uint64_t Zero_48;
    std::uint32_t Zero_50;
};
static_assert(offsetof(DualDynamicVectorOwner, Vtable_18) == 0x18);
static_assert(offsetof(DualDynamicVectorOwner, Data_20) == 0x20);
static_assert(offsetof(DualDynamicVectorOwner, Count_28) == 0x28);
static_assert(offsetof(DualDynamicVectorOwner, Capacity_2c) == 0x2c);
static_assert(offsetof(DualDynamicVectorOwner, Vtable_30) == 0x30);
static_assert(offsetof(DualDynamicVectorOwner, Data_38) == 0x38);
static_assert(offsetof(DualDynamicVectorOwner, Count_40) == 0x40);
static_assert(offsetof(DualDynamicVectorOwner, Zero_50) == 0x50);

// Object whose first two qwords are vtable slots of a multiple-inheritance
// retreat coordinator.
struct RetreatCoordinatorObject {
    void* Vtable_00;
    void* Vtable_08;
};
static_assert(offsetof(RetreatCoordinatorObject, Vtable_08) == 0x08);

// Object with a source pointer at +0x10 and a dword key copied at +0x18.
struct SourceHolder {
    std::uint8_t Pad0[0x10];
    void* Source_10;
    std::int32_t Key_18;
};
static_assert(offsetof(SourceHolder, Source_10) == 0x10);
static_assert(offsetof(SourceHolder, Key_18) == 0x18);

// The source object read by SourceHolder: the dword key at +0x18.
struct SourceRecord {
    std::uint8_t Pad0[0x18];
    std::int32_t Key_18;
};
static_assert(offsetof(SourceRecord, Key_18) == 0x18);

// Eleven 0x20-byte sub objects, destroyed one after another.
struct ElevenSubObjects {
    std::uint8_t Sub[11][0x20];
};
static_assert(sizeof(ElevenSubObjects) == 0x160);

// Entry of a table of 0x18-byte records: an object pointer, a key and a flag.
struct FlaggedEntry {
    void* Object_0;
    std::uint64_t Key_8;
    std::uint8_t Flag_10;
    std::uint8_t Pad11[7];
};
static_assert(sizeof(FlaggedEntry) == 0x18);

// Table of FlaggedEntry records between begin at +0x38 and end at +0x40.
struct FlaggedEntryTable {
    std::uint8_t Pad0[0x38];
    FlaggedEntry* Entries_38;
    FlaggedEntry* End_40;
};
static_assert(offsetof(FlaggedEntryTable, Entries_38) == 0x38);
static_assert(offsetof(FlaggedEntryTable, End_40) == 0x40);

// Object whose dword at +0x28 is cleared through a helper result.
struct Holder28 {
    std::uint8_t Pad0[0x28];
    std::uint32_t Zero_28;
};
static_assert(offsetof(Holder28, Zero_28) == 0x28);

}  // namespace

namespace {

// ---- 0x1404f68e0 -------------------------------------------------------------
// Constructor of MovementCoordinatorClass (RTTI class name). The one int32
// argument is stored at +0xac. Constants 0x5d5e0b6b are the original's fill
// values for uninitialized fields and are kept.
void* Construct_Movement_Coordinator_Object(void* self, std::int32_t value) {
    auto* object = static_cast<MovementCoordinatorObject*>(self);
    object->Zero_08 = 0;
    object->Zero_10 = 0;
    object->Zero_18 = 0;
    object->Zero_20 = 0;
    object->Zero_28 = 0;
    object->Zero_30 = 0;
    object->Zero_38 = 0;
    object->Zero_40 = 0;
    object->Zero_48 = 0;
    object->Zero_50 = 0;
    object->Sentinel_58 = 0x5d5e0b6bu;
    object->Sentinel_5c = 0x5d5e0b6bu;
    object->Sentinel_60 = 0x5d5e0b6bu;
    object->Zero_68 = 0;
    object->Zero_70 = 0;
    object->Zero_78 = 0;
    object->Zero_80 = 0;
    object->Zero_88 = 0;
    object->Value_8c = 0x3fu;
    object->Zero_90 = 0;
    object->Sentinel_94 = 0x5d5e0b6bu;
    object->Zero_98 = 0;
    object->Zero_9c = 0;
    object->Flags_a0 = 0x1000001u;
    object->One_a8 = 1;
    object->Param_ac = static_cast<std::uint32_t>(value);
    object->Zero_b0 = 0;
    engine::modes::Install_Movement_Coordinator_Table(self,engine::modes::Coordinator_Kind::Base);
    return self;
}
REIMPL_REPLACE(0x1404f68e0, Construct_Movement_Coordinator_Object);

// ---- 0x1404f7260 -------------------------------------------------------------
// Original name unknown. Returns true as soon as 0x14041cf50(entry, key) is
// true for one of the 8-byte entries of the list at self (begin +0x10, end
// +0x18). The list is re-read on every step.
bool Any_Pointer_Entry_Accepts(void* self, std::uint64_t key) {
    auto* list = static_cast<PointerEntryList*>(self);
    if (((list->End_18 - list->Begin_10)) == 0) {
        return false;
    }
    std::uint32_t index = 0;
    do {
        std::uint64_t entry = list->Begin_10[index];
        if (leaf::Ptr_A8_Field_1f0_Equals(entry, reinterpret_cast<void*>(key))) {
            return true;
        }
        index += 1;
    } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(list->End_18 - list->Begin_10));
    return false;
}
REIMPL_REPLACE(0x1404f7260, Any_Pointer_Entry_Accepts);

// ---- 0x1404f9cf0 -------------------------------------------------------------
// Original name unknown. Grid lookup: returns the address of the 72-byte cell
// at (x, y) of a grid whose data is at +0, width at +8 and height at +0xc, or
// null when either coordinate is out of range.
void* Grid72_Cell_At_Coords(void* self, const CellCoord* coord) {
    auto* grid = static_cast<GridV1*>(self);
    if (coord->X_0 < 0 || coord->X_0 >= grid->Width_08) {
        return nullptr;
    }
    if (coord->Y_4 < 0 || coord->Y_4 >= grid->Height_0c) {
        return nullptr;
    }
    std::int32_t linear = coord->Y_4 * grid->Width_08 + coord->X_0;
    std::int64_t index = static_cast<std::int64_t>(linear);
    return static_cast<std::uint8_t*>(grid->Cells_00) + index * kGridCellStride;
}
REIMPL_REPLACE(0x1404f9cf0, Grid72_Cell_At_Coords);

// ---- 0x1404fb060 -------------------------------------------------------------
// Original name unknown. Takes the owner (or the object at its +0x2b0 when set)
// location, reads the cell coordinates at +0x1c4/+0x1c8 and tests the owner
// against the cell list at that position of the grid (v1 layout).
bool Owner_Cell_Contains_Value_1c4(void* self, void* owner_ptr) {
    if (owner_ptr == nullptr) {
        return false;
    }
    auto* owner = static_cast<LocatedOwner*>(owner_ptr);
    LocatedOwner* source = owner;
    if (owner->Redirect_2b0 != nullptr) {
        source = owner->Redirect_2b0;
    }
    auto* location = static_cast<CellLocation*>(source->Location_a8);
    if (location == nullptr) {
        return false;
    }
    auto* grid = static_cast<GridV1*>(self);
    if (location->X_1c4 < 0 || location->X_1c4 >= grid->Width_08) {
        return false;
    }
    if (location->Y_1c8 < 0 || location->Y_1c8 >= grid->Height_0c) {
        return false;
    }
    std::int32_t linear = location->Y_1c8 * grid->Width_08 + location->X_1c4;
    std::int64_t index = static_cast<std::int64_t>(linear);
    void* cell = static_cast<std::uint8_t*>(grid->Cells_00) + index * kGridCellStride;
    return leaf::Value_List_Contains(cell, owner->Sub_18);
}
REIMPL_REPLACE(0x1404fb060, Owner_Cell_Contains_Value_1c4);

// ---- 0x1404fb0e0 -------------------------------------------------------------
// Original name unknown. Same as Owner_Cell_Contains_Value_1c4 but for the v2
// grid layout (data +0x38, width +0x40, height +0x44) and the coordinates at
// +0x1cc/+0x1d0 of the location object.
bool Owner_Cell_Contains_Value_1cc(void* self, void* owner_ptr) {
    if (owner_ptr == nullptr) {
        return false;
    }
    auto* owner = static_cast<LocatedOwner*>(owner_ptr);
    LocatedOwner* source = owner;
    if (owner->Redirect_2b0 != nullptr) {
        source = owner->Redirect_2b0;
    }
    auto* location = static_cast<CellLocation*>(source->Location_a8);
    if (location == nullptr) {
        return false;
    }
    auto* grid = static_cast<GridV2*>(self);
    if (location->X_1cc < 0 || location->X_1cc >= grid->Width_40) {
        return false;
    }
    if (location->Y_1d0 < 0 || location->Y_1d0 >= grid->Height_44) {
        return false;
    }
    std::int32_t linear = location->Y_1d0 * grid->Width_40 + location->X_1cc;
    std::int64_t index = static_cast<std::int64_t>(linear);
    void* cell = static_cast<std::uint8_t*>(grid->Cells_38) + index * kGridCellStride;
    return leaf::Value_List_Contains(cell, owner->Sub_18);
}
REIMPL_REPLACE(0x1404fb0e0, Owner_Cell_Contains_Value_1cc);

// ---- 0x140508ec0 -------------------------------------------------------------
// Original name unknown. Calls 0x140509120(self) the first time (while the
// byte at +0xe0 is clear) and returns the qword at +0xd8.
std::uint64_t Get_Value_D8_Ensure_Init(void* self) {
    auto* object = static_cast<LazyValueObject*>(self);
    if (object->Initialized_e0 == 0) {
        leaf::Initialize_Path_Object_List_RR(self);
    }
    return object->Value_d8;
}
REIMPL_REPLACE(0x140508ec0, Get_Value_D8_Ensure_Init);

// ---- 0x14050e7d0 -------------------------------------------------------------
// Original name unknown. Calls 0x14050fcd0(self, index) first. Returns the
// qword at the start of the array at +0x30 when index is 0, otherwise 0.
std::uint64_t Get_First_Entry_If_Index_Zero(void* self, std::int32_t index) {
    leaf::Rebuild_Collision_Grid_UB(self);  // rdx is not read
    if (index == 0) {
        auto* owner = static_cast<ArrayOwner30*>(self);
        return owner->Items_30[0];
    }
    return 0;
}
REIMPL_REPLACE(0x14050e7d0, Get_First_Entry_If_Index_Zero);

// ---- 0x140527550 -------------------------------------------------------------
// Original name unknown. When the pointer at +0x1d0 is null, returns true only
// if 0x14028afb0(global 0x140b153e0) is false. Otherwise applies the
// BitwiseAnd<bool> functor to the sub object at +0x1c8.
bool Check_Ptr_1d0_Else_Predicate_1c8(void* self) {
    auto* owner = static_cast<PredicateOwner1d0*>(self);
    if (owner->Ptr_1d0 == nullptr) {
        return static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) == 0;
    }
    return engine::calculation::And_Values(static_cast<std::uint8_t*>(self)+0x1c8)!=0;
}
REIMPL_REPLACE(0x140527550, Check_Ptr_1d0_Else_Predicate_1c8);

// ---- 0x1405275a0 -------------------------------------------------------------
// Original name unknown. Same as Check_Ptr_1d0_Else_Predicate_1c8 with the
// guard pointer at +0x258 and the functor applied to the sub object at +0x250.
bool Check_Ptr_258_Else_Predicate_250(void* self) {
    auto* owner = static_cast<PredicateOwner258*>(self);
    if (owner->Ptr_258 == nullptr) {
        return static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) == 0;
    }
    return engine::calculation::And_Values(static_cast<std::uint8_t*>(self)+0x250)!=0;
}
REIMPL_REPLACE(0x1405275a0, Check_Ptr_258_Else_Predicate_250);

// ---- 0x140527f30 -------------------------------------------------------------
// The per-player records and light pointers are both trivial elements.
// Keep their distinct one-slot tables and the allocation bit on cleanup.
template<unsigned Offset>
struct Land_Vector {
    using Delete=void*(*)(void*,std::uint32_t);
    static void Destroy(void* self){
        auto* v=static_cast<foundation::AnyDynamicVector*>(self);
        v->VTable=Table;
        foundation::Free_Dynamic_Vector_Storage(v,nullptr);
    }
    static void* Delete_Vector(void* self,std::uint32_t flags){
        Destroy(self);
        if(flags&1)foundation::Deallocate_Sized(self,sizeof(foundation::AnyDynamicVector));
        return self;
    }
    static inline Delete Table[1]={Delete_Vector};
};
REIMPL_REPLACE(0x140528020, Land_Vector<0x18>::Destroy);
REIMPL_REPLACE(0x140528100, Land_Vector<0x18>::Delete_Vector);
REIMPL_REPLACE(0x140527fb0, Land_Vector<0x30>::Destroy);
REIMPL_REPLACE(0x1405280c0, Land_Vector<0x30>::Delete_Vector);

void* Construct_Dual_DynamicVector_Owner(void* self) {
    auto* object = static_cast<DualDynamicVectorOwner*>(self);
    object->Vtable_18 = Land_Vector<0x18>::Table;
    object->Data_20 = nullptr;
    object->Count_28 = 0;
    object->Capacity_2c = 0;
    object->Vtable_30 = Land_Vector<0x30>::Table;
    object->Data_38 = nullptr;
    object->Count_40 = 0;
    object->Capacity_44 = 0;
    object->Zero_08 = 0;
    object->Flag_00 = 0;
    object->Zero_10 = 0;
    object->Zero_48 = 0;
    object->Zero_50 = 0;
    return self;
}
REIMPL_REPLACE(0x140527f30, Construct_Dual_DynamicVector_Owner);

// ---- 0x140530770 ------------------------------------------------------------
// Original name unknown. Calls 0x14052ef90(self, text); when that returns an
// object, calls 0x140455db0(object, 0, false) (the original tail-jumps there).
std::uint64_t Lookup_Then_Call_Zero_Args(void* self, const char* text) {
    void* found = reinterpret_cast<void*>(leaf::Find_Upper_Name_Entry(self, text));
    if (found != nullptr) {
        // Tail call to a void routine (recovered in round 127): its leftover
        // rax is not a defined result; return 0 like the null path.
        leaf::Trigger_Story_Event_AAN(found, nullptr, std::uint8_t{0});
        return 0;
    }
    return 0;  // rax is the null lookup result
}
REIMPL_REPLACE(0x140530770, Lookup_Then_Call_Zero_Args);

// ---- 0x140532b50 ------------------------------------------------------------
// Original name unknown. Stores the source pointer at +0x10 and copies its key
// (the dword at +0x18 of the source) into +0x18. A null source gives key 0.
void Set_Source_And_Copy_Key_18(void* self, void* source) {
    auto* holder = static_cast<SourceHolder*>(self);
    holder->Source_10 = source;
    if (source != nullptr) {
        holder->Key_18 = static_cast<SourceRecord*>(source)->Key_18;
        return;
    }
    holder->Key_18 = 0;
}
REIMPL_REPLACE(0x140532b50, Set_Source_And_Copy_Key_18);

// ---- 0x140532b70 ------------------------------------------------------------
// Constructor of SpaceRetreatCoordinatorClass: runs the base constructor
// 0x14033f930 and then sets the primary and secondary vtables.
void* Construct_Space_Retreat_Coordinator(void* self) {
    return engine::modes::Construct_Retreat(self,engine::modes::Retreat_Kind::Space);
}
REIMPL_REPLACE(0x140532b70, Construct_Space_Retreat_Coordinator);

// ---- 0x140534bd0 ------------------------------------------------------------
// Constructor of LandRetreatCoordinatorClass: base constructor 0x14033f930,
// then the two vtables 0x1408912b0 and 0x140891338.
void* Construct_Land_Retreat_Coordinator(void* self) {
    return engine::modes::Construct_Retreat(self,engine::modes::Retreat_Kind::Land);
}
REIMPL_REPLACE(0x140534bd0, Construct_Land_Retreat_Coordinator);

// ---- 0x1405369e0 ------------------------------------------------------------
// Original name unknown. Calls 0x140497bd0 on eleven 0x20-byte sub objects,
// first at +0 and then at +0x20 through +0x140 (the last one is a tail jump).
void Destroy_Eleven_Sub_Objects(void* self) {
    auto* object = static_cast<ElevenSubObjects*>(self);
    for (auto& sub : object->Sub) {
        leaf::Remove_Expired_Key_Records_KS(static_cast<void*>(sub));
    }
}
REIMPL_REPLACE(0x1405369e0, Destroy_Eleven_Sub_Objects);

// ---- 0x14053bee0 ------------------------------------------------------------
// Original name unknown. When the index is inside the table and the entry at
// that index has a non-null object equal to key, stores value at +0x10 of it.
void Set_Entry_Flag_If_Key_Matches(void* self, std::int32_t index, std::uint64_t key, std::uint8_t value) {
    auto* table = static_cast<FlaggedEntryTable*>(self);
    std::int32_t count = static_cast<std::int32_t>(table->End_40 - table->Entries_38);
    if (index >= count) {
        return;
    }
    FlaggedEntry* entry = table->Entries_38 + static_cast<std::int64_t>(index);
    if (entry->Object_0 == nullptr || entry->Key_8 != key) {
        return;
    }
    entry->Flag_10 = value;
}
REIMPL_REPLACE(0x14053bee0, Set_Entry_Flag_If_Key_Matches);

}  // namespace

namespace leaf {

// ---- 0x140612d60 ------------------------------------------------------------
// Original name unknown. The original passes its entry rcx and rdx through to
// 0x140612bd0(self, key), which returns a holder object; clears its dword at
// +0x28.
// Returns the helper's result (rax is left holding it).
void* Clear_Dword_28_Of_Helper_Result(void* self, void* key) {
    auto* holder = static_cast<Holder28*>(static_cast<void*>(leaf::Find_Entry_For_Object_KM(self, key)));
    holder->Zero_28 = 0;
    return holder;
}
REIMPL_REPLACE(0x140612d60, leaf::Clear_Dword_28_Of_Helper_Result);

}  // namespace leaf

namespace leaf { void Set_Entry_Flag_If_Key_Matches(void* self,std::int32_t index,std::uint64_t key,std::uint8_t value) { ::Set_Entry_Flag_If_Key_Matches(self,index,key,value); } }

namespace leaf { std::uint64_t Lookup_Then_Call_Zero_Args(void* self, const char* text) { return ::Lookup_Then_Call_Zero_Args(self, text); } }  // 0x140530770

namespace leaf { void Prune_Eleven_Lists_LA_Entry(void* self) { Destroy_Eleven_Sub_Objects(self); } } // 0x1405369e0

void* engine::modes::Construct_Base_Movement_Coordinator(void* p,std::int32_t id){return Construct_Movement_Coordinator_Object(p,id);}

namespace leaf {
bool Owner_Cell_Contains_Value_1c4_Entry(void* self,void* owner) { return ::Owner_Cell_Contains_Value_1c4(self,owner); }
bool Owner_Cell_Contains_Value_1cc_Entry(void* self,void* owner) { return ::Owner_Cell_Contains_Value_1cc(self,owner); }
}

namespace leaf {
bool Any_Pointer_Entry_Accepts_Entry(void* self,std::uint64_t key) { return ::Any_Pointer_Entry_Accepts(self,key); }
}

void* engine::modes::fighter_cells::Cell_At(void* grid,const std::int32_t* coordinates){return Grid72_Cell_At_Coords(grid,reinterpret_cast<const CellCoord*>(coordinates));}
