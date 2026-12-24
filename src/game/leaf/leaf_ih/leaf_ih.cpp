#include "game/lua/script/space_ambush_status.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/free_store_movement_status.hpp"
#include "game/lua/script/produce_force_status.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/lua/script/space_reinforcement_status.hpp"
#include "game/modes/manager.hpp"
// Leaf group ih: small original routines with no direct callers (callback round,
// see CALLBACK_ROUND.txt). Eight of them are the object factories of the
// BlockingStatus subclasses, reached through the global hash map that
// static_families.cpp fills; five are evaluator callbacks stored in the
// perceptual-evaluator tables built by 0x1406d4460, 0x1406e2170 and 0x140731490.
// Routines whose callee contracts could not be confirmed are listed in REPORT.txt.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"

namespace {

// Allocates a subclass object with the game allocator and runs the
// BlockingStatus base constructor on it. Returns null when the allocation
// fails (the caller then takes the failure path below).
void* Allocate_Block_Status(std::uintptr_t size) {
    void* object = reimpl::call<void*>(0x140769c58, size);
    if (object != nullptr) {
        static_cast<void*>(leaf::Construct_Blocking_Status(object));
    }
    return object;
}

// Failure path of the factories: the original executes `mov [rax+0x20], edi`
// with rax = 0 (the allocation result) and returns 0.
void* Block_Status_Allocation_Failed(std::int32_t id) {
    *reinterpret_cast<volatile std::int32_t*>(std::uintptr_t{0x20}) = id;
    return nullptr;
}

// ---- 0x1406aea90 ------------------------------------------------------------
// Factory of UnitAnimationBlockStatus (RTTI). 0x38-byte object; the dword at +0x30
// is -1 and the int at +0x20 is the argument.
struct UnitAnimationBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::int32_t Minus_One_30;
    std::uint8_t Pad_34[0x04];
};
static_assert(sizeof(UnitAnimationBlockStatus_Hv) == 0x38);
static_assert(offsetof(UnitAnimationBlockStatus_Hv, Id_20) == 0x20);
static_assert(offsetof(UnitAnimationBlockStatus_Hv, Minus_One_30) == 0x30);

void* Make_UnitAnimationBlockStatus(std::int32_t id) {
    auto* object = static_cast<UnitAnimationBlockStatus_Hv*>(Allocate_Block_Status(0x38));
    if (object == nullptr) {
        return Block_Status_Allocation_Failed(id);
    }
    object->Minus_One_30 = -1;
    reimpl::use_original_vtable(object, 0x14089a628);
    object->Id_20 = id;
    return object;
}
REIMPL_REPLACE(0x1406aea90, Make_UnitAnimationBlockStatus);

// ---- 0x1406afd90 ------------------------------------------------------------
// Factory of GenericSignalBlockStatus (RTTI). 0x48-byte object with a second
// vtable at +0x30; the qword at +0x38 and the byte at +0x40 are zero.
struct GenericSignalBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::uintptr_t Vtable_30;
    std::uint64_t Zero_38;
    std::uint8_t Zero_40;
    std::uint8_t Pad_41[0x07];
};
static_assert(sizeof(GenericSignalBlockStatus_Hv) == 0x48);
static_assert(offsetof(GenericSignalBlockStatus_Hv, Id_20) == 0x20);
static_assert(offsetof(GenericSignalBlockStatus_Hv, Vtable_30) == 0x30);
static_assert(offsetof(GenericSignalBlockStatus_Hv, Zero_38) == 0x38);
static_assert(offsetof(GenericSignalBlockStatus_Hv, Zero_40) == 0x40);

void* Make_GenericSignalBlockStatus(std::int32_t id) {
    auto* object = static_cast<GenericSignalBlockStatus_Hv*>(Allocate_Block_Status(0x48));
    if (object == nullptr) {
        return Block_Status_Allocation_Failed(id);
    }
    object->Zero_38 = 0;
    object->Zero_40 = 0;
    reimpl::use_original_vtable(&object->Vtable_30, 0x14089a788);
    reimpl::use_original_vtable(object, 0x14089a6d8);
    object->Id_20 = id;
    return object;
}
REIMPL_REPLACE(0x1406afd90, Make_GenericSignalBlockStatus);

// ---- 0x1406b0250 ------------------------------------------------------------
// Factory of ExploreAreaBlockStatus (RTTI). 0x58-byte object with a second vtable
// at +0x30; qwords +0x38, +0x40, +0x48 are zero, the word at +0x50 and the dword
// at +0x54 are zero.
struct ExploreAreaBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::uintptr_t Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint16_t Zero_50;
    std::uint32_t Zero_54;
};
static_assert(sizeof(ExploreAreaBlockStatus_Hv) == 0x58);
static_assert(offsetof(ExploreAreaBlockStatus_Hv, Vtable_30) == 0x30);
static_assert(offsetof(ExploreAreaBlockStatus_Hv, Zero_38) == 0x38);
static_assert(offsetof(ExploreAreaBlockStatus_Hv, Zero_50) == 0x50);
static_assert(offsetof(ExploreAreaBlockStatus_Hv, Zero_54) == 0x54);

void* Make_ExploreAreaBlockStatus(std::int32_t id) {
    return engine::lua::New_Explore_Status(id);
}
REIMPL_REPLACE(0x1406b0250, Make_ExploreAreaBlockStatus);

// ---- 0x1406c66a0 ------------------------------------------------------------
// Factory of ProduceForceBlockStatus (RTTI). 0x58-byte object with a second vtable
// at +0x30; qwords +0x38, +0x40, +0x48, +0x50 are zero.
struct ProduceForceBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::uintptr_t Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
};
static_assert(sizeof(ProduceForceBlockStatus_Hv) == 0x58);
static_assert(offsetof(ProduceForceBlockStatus_Hv, Vtable_30) == 0x30);
static_assert(offsetof(ProduceForceBlockStatus_Hv, Zero_50) == 0x50);

void* Make_ProduceForceBlockStatus(std::int32_t id) {
    auto* object = static_cast<ProduceForceBlockStatus_Hv*>(Allocate_Block_Status(0x58));
    if (object == nullptr) {
        return Block_Status_Allocation_Failed(id);
    }
    object->Zero_38 = 0;
    object->Zero_40 = 0;
    object->Zero_48 = 0;
    object->Zero_50 = 0;
    engine::lua::Install_Produce_Force_Status_Tables(object);
    object->Id_20 = id;
    return object;
}
REIMPL_REPLACE(0x1406c66a0, Make_ProduceForceBlockStatus);

// ---- 0x14071f900 ------------------------------------------------------------
// Factory of FreeStoreMovementBlockStatus (RTTI). 0x68-byte object with a second
// vtable at +0x30; qword +0x38 zero, word +0x40 zero, qwords +0x48, +0x50, +0x58
// zero, dword +0x60 zero.
struct FreeStoreMovementBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::uintptr_t Vtable_30;
    std::uint64_t Zero_38;
    std::uint16_t Zero_40;
    std::uint8_t Pad_42[0x06];
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
    std::uint32_t Zero_60;
    std::uint8_t Pad_64[0x04];
};
static_assert(sizeof(FreeStoreMovementBlockStatus_Hv) == 0x68);
static_assert(offsetof(FreeStoreMovementBlockStatus_Hv, Vtable_30) == 0x30);
static_assert(offsetof(FreeStoreMovementBlockStatus_Hv, Zero_38) == 0x38);
static_assert(offsetof(FreeStoreMovementBlockStatus_Hv, Zero_40) == 0x40);
static_assert(offsetof(FreeStoreMovementBlockStatus_Hv, Zero_48) == 0x48);
static_assert(offsetof(FreeStoreMovementBlockStatus_Hv, Zero_60) == 0x60);

void* Make_FreeStoreMovementBlockStatus(std::int32_t id) {
    auto* object = static_cast<FreeStoreMovementBlockStatus_Hv*>(reimpl::call<void*>(0x140769c58,std::uintptr_t{0x68}));
    if (object == nullptr) {
        return Block_Status_Allocation_Failed(id);
    }
    engine::lua::Construct_Free_Store_Movement_Status(object);
    object->Id_20 = id;
    return object;
}
REIMPL_REPLACE(0x14071f900, Make_FreeStoreMovementBlockStatus);

// ---- 0x140723520 ------------------------------------------------------------
// Factory of SpaceReinforceBlockStatus (RTTI). 0x88-byte object with a second
// vtable at +0x30; qwords +0x38 through +0x60 are zero; dword -1 at +0x74; qword
// zero at +0x78; dword -1 at +0x80; byte 1 at +0x84.
struct SpaceReinforceBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::uintptr_t Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
    std::uint64_t Zero_60;
    std::uint8_t Pad_68[0x0c];
    std::int32_t Minus_One_74;
    std::uint64_t Zero_78;
    std::int32_t Minus_One_80;
    std::uint8_t Flag_84;
    std::uint8_t Pad_85[0x03];
};
static_assert(sizeof(SpaceReinforceBlockStatus_Hv) == 0x88);
static_assert(offsetof(SpaceReinforceBlockStatus_Hv, Vtable_30) == 0x30);
static_assert(offsetof(SpaceReinforceBlockStatus_Hv, Zero_60) == 0x60);
static_assert(offsetof(SpaceReinforceBlockStatus_Hv, Minus_One_74) == 0x74);
static_assert(offsetof(SpaceReinforceBlockStatus_Hv, Zero_78) == 0x78);
static_assert(offsetof(SpaceReinforceBlockStatus_Hv, Minus_One_80) == 0x80);
static_assert(offsetof(SpaceReinforceBlockStatus_Hv, Flag_84) == 0x84);

void* Make_SpaceReinforceBlockStatus(std::int32_t id) {
    return engine::lua::New_Space_Reinforcement_Status(static_cast<std::uint32_t>(id));
}
REIMPL_REPLACE(0x140723520, Make_SpaceReinforceBlockStatus);

// ---- 0x14073a0b0 ------------------------------------------------------------
// Factory of SpaceAmbushBlockStatus (RTTI). 0x70-byte object with a second vtable
// at +0x30; qword +0x38 zero, dword +0x40 zero, word +0x44 zero, qword +0x48 zero,
// dword -1 at +0x50, dword zero at +0x54, dword 0x5d5e0b6b at +0x58, qwords +0x60
// and +0x68 zero.
struct SpaceAmbushBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::uintptr_t Vtable_30;
    std::uint64_t Zero_38;
    std::uint32_t Zero_40;
    std::uint16_t Zero_44;
    std::uint8_t Pad_46[0x02];
    std::uint64_t Zero_48;
    std::int32_t Minus_One_50;
    std::uint32_t Zero_54;
    std::uint32_t Tag_58;
    std::uint8_t Pad_5c[0x04];
    std::uint64_t Zero_60;
    std::uint64_t Zero_68;
};
static_assert(sizeof(SpaceAmbushBlockStatus_Hv) == 0x70);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Vtable_30) == 0x30);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Zero_38) == 0x38);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Zero_40) == 0x40);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Zero_44) == 0x44);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Zero_48) == 0x48);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Minus_One_50) == 0x50);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Zero_54) == 0x54);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Tag_58) == 0x58);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Zero_60) == 0x60);
static_assert(offsetof(SpaceAmbushBlockStatus_Hv, Zero_68) == 0x68);

void* Make_SpaceAmbushBlockStatus(std::int32_t id) {return engine::lua::New_Space_Ambush_Status(id);}
REIMPL_REPLACE(0x14073a0b0, Make_SpaceAmbushBlockStatus);

// ---- 0x14073db20 ------------------------------------------------------------
// Factory of BombingBlockStatus (RTTI). 0x50-byte object with a second vtable at
// +0x30; qwords +0x38 and +0x40 are zero, dword +0x48 is zero.
struct BombingBlockStatus_Hv {
    std::uintptr_t Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Id_20;
    std::uint8_t Pad_24[0x0c];
    std::uintptr_t Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint32_t Zero_48;
    std::uint8_t Pad_4c[0x04];
};
static_assert(sizeof(BombingBlockStatus_Hv) == 0x50);
static_assert(offsetof(BombingBlockStatus_Hv, Vtable_30) == 0x30);
static_assert(offsetof(BombingBlockStatus_Hv, Zero_48) == 0x48);

void* Make_BombingBlockStatus(std::int32_t id) {
    auto* object = static_cast<BombingBlockStatus_Hv*>(Allocate_Block_Status(0x50));
    if (object == nullptr) {
        return Block_Status_Allocation_Failed(id);
    }
    object->Zero_38 = 0;
    object->Zero_40 = 0;
    object->Zero_48 = 0;
    reimpl::use_original_vtable(&object->Vtable_30, 0x1408c3928);
    reimpl::use_original_vtable(object, 0x1408c3878);
    object->Id_20 = id;
    return object;
}
REIMPL_REPLACE(0x14073db20, Make_BombingBlockStatus);

// ---- Slot probes ------------------------------------------------------------
// Owner layouts shared by 0x1406d4350 and 0x1406d43d0. The evaluator's +0x98 is
// a source record whose dword at +0x4c is the slot index; its +0xa0 is a holder
// whose pointer at +0x28 is looked up by 0x1405f55e0 (Find_Child_By_Id on the
// global at 0x140b153e0, keyed by the object's dword at +0x34). The found object
// carries its two slot pointers at +0x38 and +0x40.
struct Slot_Source_Hv {
    std::uint8_t Pad_0[0x4c];
    std::int32_t Index_4c;
};
static_assert(offsetof(Slot_Source_Hv, Index_4c) == 0x4c);

struct Slot_Holder_Hv {
    std::uint8_t Pad_0[0x28];
    void* Object_28;
};
static_assert(offsetof(Slot_Holder_Hv, Object_28) == 0x28);

struct Slot_Query_Hv {
    std::uint8_t Pad_0[0x98];
    Slot_Source_Hv* Source_98;
    Slot_Holder_Hv* Holder_a0;
};
static_assert(offsetof(Slot_Query_Hv, Source_98) == 0x98);
static_assert(offsetof(Slot_Query_Hv, Holder_a0) == 0xa0);

struct Slot_Found_Hv {
    std::uint8_t Pad_0[0x38];
    void* Slot_38;
    void* Slot_40;
};
static_assert(offsetof(Slot_Found_Hv, Slot_38) == 0x38);
static_assert(offsetof(Slot_Found_Hv, Slot_40) == 0x40);

// ---- 0x1406d4350 ------------------------------------------------------------
// Original name unknown. Perceptual-evaluator callback (stored as dword 0x406d4350
// in the table built by 0x1406d4460). Returns false when the source record is
// missing. Otherwise the found object's slot at +0x38 is tested with
// leaf::Entry_Slot_Active_Entry (0x140494410) at the source index: out becomes 1.0
// when it is active and 0.0 when it is not, or when the slot is null; returns true.
// rdx is not read.
bool Slot_Active_Probe_Out(void* self, std::uintptr_t unused_rdx, double* out) {
    (void)unused_rdx;
    auto* query = static_cast<Slot_Query_Hv*>(self);
    if (query->Source_98 == nullptr) {
        return false;
    }
    auto* found = static_cast<Slot_Found_Hv*>(static_cast<void*>(leaf::Find_Global_Child_SF(query->Holder_a0->Object_28)));
    if (found->Slot_38 != nullptr && leaf::Entry_Slot_Active_Entry(found->Slot_38, query->Source_98->Index_4c)) {
        *out = 1.0;
        return true;
    }
    *out = 0.0;
    return true;
}
REIMPL_REPLACE(0x1406d4350, Slot_Active_Probe_Out);

// ---- 0x1406d43d0 ------------------------------------------------------------
// Original name unknown. Same shape as 0x1406d4350 but tests the found object's
// slot at +0x40 with leaf::Flag_Table_Entry_Permits_Entry (0x140528970) at the
// source index. Perceptual-evaluator callback stored as dword 0x406d43d0.
bool Slot_Permits_Probe_Out(void* self, std::uintptr_t unused_rdx, double* out) {
    (void)unused_rdx;
    auto* query = static_cast<Slot_Query_Hv*>(self);
    if (query->Source_98 == nullptr) {
        return false;
    }
    auto* found = static_cast<Slot_Found_Hv*>(static_cast<void*>(leaf::Find_Global_Child_SF(query->Holder_a0->Object_28)));
    if (found->Slot_40 != nullptr &&
        leaf::Flag_Table_Entry_Permits_Entry(found->Slot_40, query->Source_98->Index_4c)) {
        *out = 1.0;
        return true;
    }
    *out = 0.0;
    return true;
}
REIMPL_REPLACE(0x1406d43d0, Slot_Permits_Probe_Out);

// ---- 0x1406e2090 ------------------------------------------------------------
// Original name unknown. Global-object evaluator (stored as dword 0x406e2090 in the
// table built by 0x1406e2170). The first two arguments are overwritten or unused.
// With no global object at 0x140b15418 it returns false. Otherwise out becomes
// 1.0 when leaf::Byte_30_Of_Ptr_1F0_Or_Zero(object) is nonzero and 0.0 when not;
// returns true. The 1.0 is the float constant at 0x1407ffaf8 widened to double.
bool Global_Byte_30_Probe_Out(std::uintptr_t unused_rcx, std::uintptr_t unused_rdx, double* out) {
    (void)unused_rcx;
    (void)unused_rdx;
    void* global = *engine::modes::Manager_Field<void*,0x38>();
    if (global == nullptr) {
        return false;
    }
    if (static_cast<bool>(leaf::Byte_30_Of_Ptr_1F0_Or_Zero(global))) {
        *out = 1.0;
        return true;
    }
    *out = 0.0;
    return true;
}
REIMPL_REPLACE(0x1406e2090, Global_Byte_30_Probe_Out);

// ---- 0x140731390 ------------------------------------------------------------
// Original name unknown. Capacity evaluator (stored as dword 0x40731390 in the
// table built by 0x140731490). Returns false when the unit at +0x98 is null.
// Otherwise out = Remaining_Capacity_BW(unit) as a signed int; when the unit's
// limit object at +0x210 is set, out = that value minus the int at its +0x34.
// Returns true. rdx is not read.
struct Capacity_Query_Hv {
    std::uint8_t Pad_0[0x98];
    void* Unit_98;
};
static_assert(offsetof(Capacity_Query_Hv, Unit_98) == 0x98);

struct Capacity_Unit_Hv {
    std::uint8_t Pad_0[0x210];
    void* Limit_210;
};
static_assert(offsetof(Capacity_Unit_Hv, Limit_210) == 0x210);

struct Capacity_Limit_Hv {
    std::uint8_t Pad_0[0x34];
    std::int32_t Value_34;
};
static_assert(offsetof(Capacity_Limit_Hv, Value_34) == 0x34);

bool Remaining_Capacity_Delta_Out(void* self, std::uintptr_t unused_rdx, double* out) {
    (void)unused_rdx;
    auto* query = static_cast<Capacity_Query_Hv*>(self);
    if (query->Unit_98 == nullptr) {
        return false;
    }
    // The original converts the unsigned return with cvtdq2pd, so it is read as a signed int.
    const auto remaining = static_cast<std::int32_t>(leaf::Remaining_Capacity_BW(query->Unit_98));
    *out = static_cast<double>(remaining);
    auto* unit = static_cast<Capacity_Unit_Hv*>(query->Unit_98);
    if (unit->Limit_210 != nullptr) {
        auto* limit = static_cast<Capacity_Limit_Hv*>(unit->Limit_210);
        *out = static_cast<double>(remaining) - static_cast<double>(limit->Value_34);
    }
    return true;
}
REIMPL_REPLACE(0x140731390, Remaining_Capacity_Delta_Out);

// ---- 0x140731400 ------------------------------------------------------------
// Original name unknown. Membership evaluator (stored as dword 0x40731400 in the
// table built by 0x140731490). Returns false when the unit at +0x98 is null.
// When the unit's byte at +0x36f is not 0xff, it tests whether the list at +0x298
// contains leaf::First_Element_With_Flag_108(0x140a172d0) (List_Contains_Pointer,
// 0x1403751a0). out is 1.0 when it does and 0.0 otherwise; returns true.
struct Membership_Unit_Hv {
    std::uint8_t Pad_0[0x298];
    void* List_298;
    std::uint8_t Pad_2a0[0xcf];
    std::uint8_t Flag_36f;
};
static_assert(offsetof(Membership_Unit_Hv, List_298) == 0x298);
static_assert(offsetof(Membership_Unit_Hv, Flag_36f) == 0x36f);

bool Unit_List_Membership_Out(void* self, std::uintptr_t unused_rdx, double* out) {
    (void)unused_rdx;
    auto* query = static_cast<Capacity_Query_Hv*>(self);
    if (query->Unit_98 == nullptr) {
        return false;
    }
    auto* unit = static_cast<Membership_Unit_Hv*>(query->Unit_98);
    if (unit->Flag_36f != 0xff) {
        void* first = leaf::First_Element_With_Flag_108((&engine::factions::Primary()));
        if (static_cast<bool>(leaf::List_Contains_Pointer(unit->List_298, first))) {
            *out = 1.0;
            return true;
        }
    }
    *out = 0.0;
    return true;
}
REIMPL_REPLACE(0x140731400, Unit_List_Membership_Out);

}  // namespace
namespace leaf {bool Tactical_Object_Membership_IH(void* p,void* in,double* out){return ::Unit_List_Membership_Out(p,reinterpret_cast<std::uintptr_t>(in),out);}bool Tactical_Object_Capacity_IH(void* p,void* in,double* out){return ::Remaining_Capacity_Delta_Out(p,reinterpret_cast<std::uintptr_t>(in),out);}}
namespace leaf { bool Game_Mode_Probe_IH(void* p,void* in,double* out) { return ::Global_Byte_30_Probe_Out(reinterpret_cast<std::uintptr_t>(p),reinterpret_cast<std::uintptr_t>(in),out); } }
