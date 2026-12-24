#include "game/foundation/movement_classes.hpp"
// Leaf group dx: routines that look an id up through 0x14050c550 and the owner
// list at 0x140a16fd0, and routines that drive a unit's subsystem. Original
// names are unknown; the names describe behavior.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"

namespace leaf_dx {
namespace {

// Owner whose +0xb8 pointer leads to a sub-object with an int32 at +0x2f4.
struct LookupOwner {
    std::uint8_t Unknown00[0xb8];
    struct LookupSub* Sub_b8;
};
static_assert(offsetof(LookupOwner, Sub_b8) == 0xb8);

struct LookupSub {
    std::uint8_t Unknown00[0x2f4];
    std::int32_t Int_2f4;
};
static_assert(offsetof(LookupSub, Int_2f4) == 0x2f4);

// Entry returned by collision::Find_Owner_By_Index; +0x68 holds a pointer.
struct LookupEntry {
    std::uint8_t Unknown00[0x68];
    struct LookupInner* Inner_68;
};
static_assert(offsetof(LookupEntry, Inner_68) == 0x68);

struct LookupInner {
    std::uint8_t Unknown00[0x10b];
    std::uint8_t Byte_10b;
};
static_assert(offsetof(LookupInner, Byte_10b) == 0x10b);

// Shared tail of the two routines below. The id is the value after 0x14050c550
// (it may be changed through the pointer). True when self is non-null, its
// sub-object's int at +0x2f4 is not -1, and the owner-list entry for id has a
// non-null +0x68 pointer whose byte at +0x10b is 1.
bool Lookup_Chain_Passes(void* self_ptr, std::uint32_t id) {
    auto* owner = static_cast<LookupOwner*>(self_ptr);
    if (owner == nullptr) {
        return false;
    }
    LookupSub* sub = owner->Sub_b8;
    if (sub == nullptr || sub->Int_2f4 == -1) {
        return false;
    }
    void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), static_cast<std::int32_t>(id));
    if (entry == nullptr) {
        return false;
    }
    LookupInner* inner = static_cast<LookupEntry*>(entry)->Inner_68;
    if (inner == nullptr) {
        return false;
    }
    return inner->Byte_10b == 1;
}

// Subsystem and object used by the 0x14050e0c0 and 0x14050e120 routines.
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

// 0x14050b2d0. Original name unknown. Calls 0x14050c550(self, &id) and returns
// bit 15 of its result. The id is passed by address, as the original does.
bool Lookup_Flag_Bit15(void* self, std::uint32_t id) {
    std::uint32_t local = id;
    const std::uint32_t flags = static_cast<std::uint32_t>(leaf::Get_Player_Visibility_NT(self, &local));
    return ((flags >> 15) & 1u) != 0;
}

// 0x14050b370. Original name unknown. Calls 0x14050c550(self, &id). Returns
// true when the owner-list chain passes (see Lookup_Chain_Passes), otherwise
// returns bit 13 of the 0x14050c550 result.
bool Lookup_Chain_Or_Bit13(void* self, std::uint32_t id) {
    std::uint32_t local = id;
    const std::uint32_t flags = static_cast<std::uint32_t>(leaf::Get_Player_Visibility_NT(self, &local));
    if (Lookup_Chain_Passes(self, local)) {
        return true;
    }
    return ((flags >> 13) & 1u) != 0;
}

// 0x14050c270. Original name unknown. Same chain as Lookup_Chain_Or_Bit13. It
// returns true when the chain passes, or when bit 10 or bit 11 of the
// 0x14050c550 result is set.
bool Lookup_Chain_Or_Bits_10_11(void* self, std::uint32_t id) {
    std::uint32_t local = id;
    const std::uint32_t flags = static_cast<std::uint32_t>(leaf::Get_Player_Visibility_NT(self, &local));
    if (Lookup_Chain_Passes(self, local)) {
        return true;
    }
    if (((flags >> 10) & 1u) != 0) {
        return true;
    }
    return ((flags >> 11) & 1u) != 0;
}

// 0x14050e0c0. Original name unknown. Calls 0x14050fcd0 with all four argument
// registers forwarded (r8 is passed through as the original leaves it). Returns
// false when object is null. Otherwise, when flag is 0, calls
// 0x140477b70(0x14004fde0(), object->subsystem->+0x1688), then calls
// 0x140397830(object) and returns true.
bool Unit_Subsystem_Flag_Call_0c0(void* self, void* object, std::uintptr_t r8, std::uint32_t flag) {
    leaf::Rebuild_Collision_Grid_UB(self);  // rdx/r8/r9 are not read
    if (object == nullptr) {
        return false;
    }
    if (flag == 0) {
        auto* unit = static_cast<UnitWithSubsystem*>(object);
        void* singleton = foundation::Get_Movement_Class_Manager();
        static_cast<std::uint32_t>(leaf::Find_I32_Value_By_Key_JL(singleton, unit->Subsystem298->Value1688));
    }
    leaf::Object_Extent_In_Tiles_OU(object);
    return true;
}

// 0x14050e120. Original name unknown. Same as Unit_Subsystem_Flag_Call_0c0, but
// the object itself is the subsystem: when flag is 0 it calls
// 0x140477b70(0x14004fde0(), object->+0x1688), then calls 0x140373b50(object)
// and returns true.
bool Subsystem_Flag_Call_120(void* self, void* object, std::uintptr_t r8, std::uint32_t flag) {
    leaf::Rebuild_Collision_Grid_UB(self);  // rdx/r8/r9 are not read
    if (object == nullptr) {
        return false;
    }
    if (flag == 0) {
        void* singleton = foundation::Get_Movement_Class_Manager();
        static_cast<std::uint32_t>(leaf::Find_I32_Value_By_Key_JL(singleton, static_cast<SubsystemValue*>(object)->Value1688));
    }
    static_cast<void>(static_cast<float>(leaf::Get_Type_Footprint_YZ(object)));
    return true;
}

}  // namespace leaf_dx

REIMPL_REPLACE(0x14050b2d0, leaf_dx::Lookup_Flag_Bit15);
REIMPL_REPLACE(0x14050b370, leaf_dx::Lookup_Chain_Or_Bit13);
REIMPL_REPLACE(0x14050c270, leaf_dx::Lookup_Chain_Or_Bits_10_11);
REIMPL_REPLACE(0x14050e0c0, leaf_dx::Unit_Subsystem_Flag_Call_0c0);
REIMPL_REPLACE(0x14050e120, leaf_dx::Subsystem_Flag_Call_120);
