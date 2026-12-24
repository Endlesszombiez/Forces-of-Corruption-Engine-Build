#include "game/leaf/leaf_dh/leaf_api_dh.hpp"
#include "game/datapack/dp_c/tactical_build_objects_data_pack.hpp"
#include "game/modes/manager.hpp"
// Leaf group dh: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_as/leaf_api_as.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"

namespace game {
// 0x140215a30 (crc32.cpp), CRC-32 over a byte range.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_dh {
namespace {

// Id written by several routines to mean "no slot".
constexpr std::int32_t kInvalidSlotId = 0x3fffff;

// 0x18 is the slot id, 0x50 the id a source object carries.
struct SlotRef {
    std::uint8_t Unknown00[0x18];
    std::int32_t Id18;
};
static_assert(offsetof(SlotRef, Id18) == 0x18);

struct SlotSource {
    std::uint8_t Unknown00[0x50];
    std::int32_t Id50;
};
static_assert(offsetof(SlotSource, Id50) == 0x50);

// std::string-shaped name at +0x480 (16-byte inline buffer, size, capacity),
// with a checksum dword at +0x4a0.
struct NameOwner {
    std::uint8_t Unknown00[0x480];
    std::uint8_t NameInline[0x10];
    std::uint64_t NameSize;
    std::uint64_t NameCapacity;
    std::uint32_t Checksum;
};
static_assert(offsetof(NameOwner, NameInline) == 0x480);
static_assert(offsetof(NameOwner, NameSize) == 0x490);
static_assert(offsetof(NameOwner, NameCapacity) == 0x498);
static_assert(offsetof(NameOwner, Checksum) == 0x4a0);

// Object created by 0x140540650. Its base constructor is 0x1407d8d80.
struct BinkMovieBlockStatus {
    std::uint8_t Unknown00[0x20];
    std::int32_t Field20;
    std::uint8_t Unknown24[0xc];
};
static_assert(sizeof(BinkMovieBlockStatus) == 0x30);
static_assert(offsetof(BinkMovieBlockStatus, Field20) == 0x20);

// Subobject at +0x298 of a unit. Byte at +0x46 is a flag, qword at +0x520 is a value.
struct Subsystem {
    std::uint8_t Unknown00[0x46];
    std::uint8_t Flag46;
    std::uint8_t Unknown47[0x4d9];
    std::uint64_t Field520;
};
static_assert(offsetof(Subsystem, Flag46) == 0x46);
static_assert(offsetof(Subsystem, Field520) == 0x520);

// Subobject at +0xf0 of a unit.
struct Block {
    std::uint8_t Unknown00[0xf8];
    float F8;
    std::uint8_t Unknown0fc[0x35];
    std::uint8_t Flag131;
    std::uint8_t Unknown132[0x2e];
    std::uint64_t Field160;
};
static_assert(offsetof(Block, F8) == 0xf8);
static_assert(offsetof(Block, Flag131) == 0x131);
static_assert(offsetof(Block, Field160) == 0x160);

// Unit object, the owner of Block and Subsystem pointers.
struct Unit {
    std::uint8_t Unknown00[0xf0];
    Block* BlockF0;
    std::uint8_t Unknown0f8[0x18];
    void* Ptr110;
    std::uint8_t Unknown118[0x180];
    void* Ptr298;
    std::uint8_t Unknown2a0[0x9a];
    std::uint8_t Flag33a;
    std::uint8_t Unknown33b[0xd];
    std::uint8_t Flag348;
};
static_assert(offsetof(Unit, BlockF0) == 0xf0);
static_assert(offsetof(Unit, Ptr110) == 0x110);
static_assert(offsetof(Unit, Ptr298) == 0x298);
static_assert(offsetof(Unit, Flag33a) == 0x33a);
static_assert(offsetof(Unit, Flag348) == 0x348);

// Object whose +0x28 is a unit.
struct UnitHolder {
    std::uint8_t Unknown00[0x28];
    Unit* Unit28;
};
static_assert(offsetof(UnitHolder, Unit28) == 0x28);

// Claim state; index at +0xd4 is released to -1 on success.
struct Claimant {
    std::uint8_t Unknown00[0xd0];
    std::uint8_t Flag_d0;
    std::uint8_t Flag_d1;
    std::uint8_t Unknown_d2[2];
    std::int32_t Index_d4;
};
static_assert(offsetof(Claimant, Flag_d0) == 0xd0);
static_assert(offsetof(Claimant, Flag_d1) == 0xd1);
static_assert(offsetof(Claimant, Index_d4) == 0xd4);

struct ClaimPool {
    std::uint8_t Unknown00[0x10];
    std::int32_t Limit10;
};
static_assert(offsetof(ClaimPool, Limit10) == 0x10);

struct ClaimManager {
    std::uint8_t Unknown00[0x20];
    ClaimPool* Pool20;
};
static_assert(offsetof(ClaimManager, Pool20) == 0x20);

struct ClaimHolder {
    std::uint8_t Unknown00[0x18];
    ClaimManager* Manager18;
};
static_assert(offsetof(ClaimHolder, Manager18) == 0x18);

// Linked chain: the head (0x18 bytes) holds the first node and a pointer to a qword.
struct ChainNode {
    ChainNode* Next00;
    std::uint8_t Unknown08[0x10];
};
static_assert(sizeof(ChainNode) == 0x18);

struct ChainHead {
    ChainNode* First00;
    std::uint64_t* TailLink08;
    std::uint8_t Unknown10[0x8];
};
static_assert(sizeof(ChainHead) == 0x18);

struct ChainOwner {
    std::uint8_t Unknown00[0x18];
    ChainHead* Head18;
    std::uint8_t Unknown20[0x8];
};
static_assert(sizeof(ChainOwner) == 0x28);

// Object initialized by 0x1405612a0 (vtable 0x1408999c0, TacticalBuildObjectsDataPackClass).
struct TacticalBuildData {
    void* Vptr00;
    std::uint64_t Field08;
    std::uint64_t Field10;
    std::uint64_t Field18;
    std::int32_t Field20;
    std::int32_t Field24;
    std::int32_t Field28;
};
static_assert(offsetof(TacticalBuildData, Field20) == 0x20);
static_assert(offsetof(TacticalBuildData, Field24) == 0x24);
static_assert(offsetof(TacticalBuildData, Field28) == 0x28);

// Transform-like defaults written by 0x140563d00.
struct DefaultsRecord {
    std::uint8_t Unknown00[0x8];
    std::int32_t Field08;
    std::int32_t Field0c;
    std::int32_t Field10;
    std::int32_t Field14;
    std::int32_t Field18;
    float Field1c;
    float Field20;
    float Field24;
    std::uint8_t Unknown28[0xc];
    std::int32_t Field34;
};
static_assert(offsetof(DefaultsRecord, Field0c) == 0x0c);
static_assert(offsetof(DefaultsRecord, Field24) == 0x24);
static_assert(offsetof(DefaultsRecord, Field34) == 0x34);

// Position source for 0x140569fa0; the three floats at +0x38..+0x40.
struct PositionSource {
    std::uint8_t Unknown00[0x38];
    float X38;
    float Y3c;
    float Z40;
};
static_assert(offsetof(PositionSource, Z40) == 0x40);

}  // namespace

// 0x140215a30 is game::crc32_bytes, called here directly.

// 0x14053e180. Copies the id at source+0x50 into self+0x18, or stores the
// invalid id 0x3fffff when source is null.
void Assign_Slot_Id_From_Source(void* self, const void* source) {
    auto* slot = static_cast<SlotRef*>(self);
    if (source == nullptr) {
        slot->Id18 = kInvalidSlotId;
        return;
    }
    slot->Id18 = static_cast<const SlotSource*>(source)->Id50;
}

// 0x14053e2d0. Resets self+0x18 to the invalid id when source is null or its
// id matches self+0x18.
void Clear_Slot_Id_If_Source_Matches(void* self, const void* source) {
    auto* slot = static_cast<SlotRef*>(self);
    if (source == nullptr || slot->Id18 == static_cast<const SlotSource*>(source)->Id50) {
        slot->Id18 = kInvalidSlotId;
    }
}

// 0x1405400f0. When the checksum at +0x4a0 is zero and the name is not empty,
// stores the CRC-32 (seed 0) of the name bytes at +0x4a0. The length is the
// low 32 bits of the size.
// Returns the checksum in eax: the stored one, the new one, or 0 for an empty
// name (rax then holds the size); the caller at 0x140382e3f tests it.
std::uint32_t Update_Name_Checksum(void* self) {
    auto* owner = static_cast<NameOwner*>(self);
    if (owner->Checksum != 0) {
        return owner->Checksum;
    }
    if (owner->NameSize == 0) {
        return 0;
    }
    const void* data = owner->NameInline;
    if (owner->NameCapacity > 0xf) {
        data = *reinterpret_cast<const void* const*>(owner->NameInline);
    }
    owner->Checksum = game::crc32_bytes(data, static_cast<std::uint32_t>(owner->NameSize), 0);
    return owner->Checksum;
}

// 0x140540650. Allocates and constructs a BinkMovieBlockStatus with Field20 =
// value. The base constructor is 0x1407d8d80. When the allocation fails the
// original stores value to address 0x20 (a null-page write that faults); that
// is kept as it is.
void* Create_BinkMovieBlockStatus(std::int32_t value) {
    auto* object = static_cast<BinkMovieBlockStatus*>(
        reimpl::call<void*>(0x140769c58, std::size_t{0x30}));
    if (object == nullptr) {
        *reinterpret_cast<volatile std::int32_t*>(std::uintptr_t{0x20}) = value;
        return nullptr;
    }
    std::memset(object, 0, sizeof(BinkMovieBlockStatus));
    leaf::Construct_Blocking_Status(static_cast<void*>(object));
    reimpl::use_original_vtable(object, 0x140891b90);
    object->Field20 = value;
    return object;
}

// 0x140549460. Returns true when the unit has a block whose Flag131 is zero.
// The first argument is unused. A unit without a block returns false.
bool Sub_Object_Flag_131_Is_Clear(std::uintptr_t /*rcx, unused*/, const Unit* owner) {
    const Block* block = owner->BlockF0;
    if (block == nullptr) {
        return false;
    }
    return block->Flag131 == 0;
}

// 0x140549550. When the unit and its block are both non-null, calls
// 0x140549810(rcx, unit, 0.0f) and sets Flag131 of the block to 1. The first
// argument is passed through to 0x140549810 unchanged.
void Set_Sub_Object_Flag_131(void* rcx, Unit* owner) {
    if (owner == nullptr) {
        return;
    }
    Block* block = owner->BlockF0;
    if (block == nullptr) {
        return;
    }
    leaf::Set_Shield_Amount_ZH(rcx, owner, 0.0f);
    block->Flag131 = 1;
}

// 0x140557ba0. Original name unknown. Returns true and marks the claimant
// claimed (Flag_d0 = 1, Index_d4 = -1) when its index is not negative, the
// claimant is not in state 1, and the index is at most the pool limit reached
// through the global holder's manager. An already claimed object releases a
// non-negative index to -1 and returns false.
bool Claim_Index_From_Manager(void* self) {
    auto* claimant = static_cast<Claimant*>(self);
    if (claimant->Flag_d0 != 0) {
        if (claimant->Index_d4 >= 0) {
            claimant->Index_d4 = -1;
        }
        return false;
    }
    if (claimant->Flag_d1 == 1 || claimant->Index_d4 < 0) {
        return false;
    }
    ClaimHolder* holder = *engine::modes::Manager_Field<ClaimHolder*,0x38>();
    ClaimPool* pool = holder->Manager18->Pool20;
    if (pool == nullptr || claimant->Index_d4 > pool->Limit10) {
        return false;
    }
    claimant->Flag_d0 = 1;
    claimant->Index_d4 = -1;
    return true;
}

// 0x14056bfb0. Returns Block->F8 of the unit, or 0.0f when the unit or its
// block is null. The first argument is unused.
float Get_Unit_Block_Float_F8(std::uintptr_t /*rcx, unused*/, const Unit* unit) {
    if (unit == nullptr || unit->BlockF0 == nullptr) {
        return 0.0f;
    }
    return unit->BlockF0->F8;
}

// 0x14056c230. Original name unknown. Given a threshold, the remaining value
// is F = block->F8 of unit, x = F - threshold. Returns 0.0f when x is negative
// (or when the target is in a state that disables it). Otherwise it stores
// clamp = min(F, x) through 0x14056c1b0 and returns F - clamp. The fifth
// argument is the target unit; the third argument is unused.
float Get_Remaining_After_Clamp_F8(std::uintptr_t rcx, Unit* unit, std::uintptr_t /*r8, unused*/,
                                   float threshold, const Unit* target) {
    if (unit == nullptr || target == nullptr || target->Flag33a == 0xff) {
        return 0.0f;
    }
    const auto* subsystem = static_cast<const Subsystem*>(target->Ptr298);
    if (subsystem != nullptr && subsystem->Flag46 == 0) {
        return 0.0f;
    }
    Block* block = unit->BlockF0;
    if (block == nullptr) {
        return 0.0f;
    }
    const float fill = block->F8;
    const float x = fill - threshold;
    if (0.0f > x) {
        return 0.0f;
    }
    // minss semantics: dst < src ? dst : src.
    const float clamp = (fill < x) ? fill : x;
    const float remaining = fill - clamp;
    leaf::Clamp_And_Store_F8(rcx, static_cast<void*>(unit), clamp);
    return remaining;
}

// 0x140566ed0. Original name unknown. self+0x28 is a unit. Returns
// block->Field160 when non-zero. Otherwise it returns the +0x520 value of
// unit->Ptr298, or of the Ptr298 of the first node (leaf::Get_First_Node_Link
// of unit->Ptr110) when unit->Flag348 is not 0xff.
std::uint64_t Resolve_Unit_Chain_Value_520(void* self) {
    Unit* unit = static_cast<UnitHolder*>(self)->Unit28;
    const Block* block = unit->BlockF0;
    if (block == nullptr) {
        return 0;
    }
    if (block->Field160 != 0) {
        return block->Field160;
    }
    auto* subsystem = static_cast<Subsystem*>(unit->Ptr298);
    if (unit->Flag348 != 0xff) {
        if (unit->Ptr110 == nullptr) {
            return 0;
        }
        if (leaf::Get_First_Node_Link(unit->Ptr110) == nullptr) {
            return 0;
        }
        auto* node = static_cast<Unit*>(leaf::Get_First_Node_Link(unit->Ptr110));
        subsystem = static_cast<Subsystem*>(node->Ptr298);
    }
    return subsystem->Field520;
}

// 0x140569fa0. Original name unknown. Passes the three floats at source+0x38,
// +0x3c and +0x40 as a position to leaf::Set_Object_Position_Pair. The first
// argument is unused.
void Set_Object_Position_From_Source(std::uintptr_t /*rcx, unused*/, void* object, const void* source) {
    const auto* src = static_cast<const PositionSource*>(source);
    const float position[3] = {src->X38, src->Y3c, src->Z40};
    leaf::Set_Object_Position_Pair(object, position);
}

// 0x14055cfb0. Original name unknown. Frees the node chain of the object's
// head (nodes are 0x18 bytes), zeroes the qword that the head points to
// before, frees the head (0x18) and then the object itself (0x28). The first
// argument is unused.
void Free_Chain_And_Self_28(std::uintptr_t /*rcx, unused*/, void* object) {
    auto* owner = static_cast<ChainOwner*>(object);
    ChainHead* head = owner->Head18;
    *head->TailLink08 = 0;
    ChainNode* node = head->First00;
    while (node != nullptr) {
        ChainNode* next = node->Next00;
        reimpl::call<void>(0x140769c94, static_cast<void*>(node), std::size_t{0x18});
        node = next;
    }
    reimpl::call<void>(0x140769c94, static_cast<void*>(head), std::size_t{0x18});
    reimpl::call<void>(0x140769c94, object, std::size_t{0x28});
}

// 0x1405612a0. Sets the vtable (0x1408999c0, TacticalBuildObjectsDataPackClass),
// clears the qwords at +0x08, +0x10, +0x18 and the qword at +0x24, and sets
// the dword at +0x20 to -1.
void Init_Tactical_Build_Objects_Data(void* self) {
    gameobject::Reset_Tactical_Build_Data(self);
}

// 0x140563330. Original name unknown. Removes the value from the pointer
// vector at self+0x48 through 0x1400474a0 and returns its result.
bool Remove_Value_From_Vector_48(void* self, std::uintptr_t value) {
    std::uintptr_t local = value;
    return leaf::Remove_First_Vector_Pointer_BV(static_cast<void*>(static_cast<char*>(self) + 0x48),
                              static_cast<const void*>(&local));
}

// 0x140563d00. Original name unknown. Sets the defaults: Field0c = 0x3fffff
// (the invalid id), Field1c = Field20 = 1.0f, and zeroes the other fields.
void Reset_Defaults_With_Invalid_Id(void* self) {
    auto* record = static_cast<DefaultsRecord*>(self);
    record->Field08 = 0;
    record->Field0c = kInvalidSlotId;
    record->Field10 = 0;
    record->Field14 = 0;
    record->Field18 = 0;
    record->Field1c = 1.0f;
    record->Field20 = 1.0f;
    record->Field24 = 0.0f;
    record->Field34 = 0;
}

}  // namespace leaf_dh

REIMPL_REPLACE(0x14053e180, leaf_dh::Assign_Slot_Id_From_Source);
REIMPL_REPLACE(0x14053e2d0, leaf_dh::Clear_Slot_Id_If_Source_Matches);
REIMPL_REPLACE(0x1405400f0, leaf_dh::Update_Name_Checksum);
REIMPL_REPLACE(0x140540650, leaf_dh::Create_BinkMovieBlockStatus);
REIMPL_REPLACE(0x140549460, leaf_dh::Sub_Object_Flag_131_Is_Clear);
REIMPL_REPLACE(0x140549550, leaf_dh::Set_Sub_Object_Flag_131);
REIMPL_REPLACE(0x140557ba0, leaf_dh::Claim_Index_From_Manager);
REIMPL_REPLACE(0x14056bfb0, leaf_dh::Get_Unit_Block_Float_F8);
REIMPL_REPLACE(0x14056c230, leaf_dh::Get_Remaining_After_Clamp_F8);
REIMPL_REPLACE(0x140566ed0, leaf_dh::Resolve_Unit_Chain_Value_520);
REIMPL_REPLACE(0x140569fa0, leaf_dh::Set_Object_Position_From_Source);
REIMPL_REPLACE(0x14055cfb0, leaf_dh::Free_Chain_And_Self_28);
REIMPL_REPLACE(0x1405612a0, leaf_dh::Init_Tactical_Build_Objects_Data);
REIMPL_REPLACE(0x140563330, leaf_dh::Remove_Value_From_Vector_48);
REIMPL_REPLACE(0x140563d00, leaf_dh::Reset_Defaults_With_Invalid_Id);
namespace leaf { void* Create_BinkMovieBlockStatus_Entry(std::int32_t value) { return leaf_dh::Create_BinkMovieBlockStatus(value); } }  // 0x140540650

namespace leaf {float Absorb_Projectile_Energy_DH(void* behavior,void* object,std::uint32_t cause,float amount,const void* source){return leaf_dh::Get_Remaining_After_Clamp_F8(reinterpret_cast<std::uintptr_t>(behavior),static_cast<leaf_dh::Unit*>(object),cause,amount,static_cast<const leaf_dh::Unit*>(source));}}
