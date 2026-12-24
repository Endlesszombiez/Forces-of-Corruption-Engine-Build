#pragma once
// Leaf routines in group leaf_af that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_af.cpp). Original names are unknown unless noted.
#include <cstdint>

namespace leaf {
// 0x140539710: clear a movement-preview record, retaining vector capacity.
void Reset_Id_Record(void* self);
// Existing4f33a0: append transport member,link owner,and attach signal28.
std::uint64_t Add_Transport_Member_AF(void* behavior,void* transport,void* member);
// Move one linked passenger. An emptied source can retire before this returns.
bool Transfer_Transport_Member_AF(void* sourceBehavior, void* source, void* targetBehavior, void* target, void* member);


// Data-pack constructor of FleetDataPackClass (vtable 0x140899870, with the
// DynamicVectorClass<GameObjectClass*> vtable 0x140800488 at +8). Returns `self`.
// Exact partial field stores; used only after typed construction begins.
void* Initialize_FleetDataPack_Fields(void* self);
void* Construct_FleetDataPack(void* self);  // 0x1405528e0

// Data-pack constructor of ProjectileDataPackClass (vtable 0x1408998f8).
// Returns `self`.
void* Construct_ProjectileDataPack(void* self);  // 0x14055b4d0

// Data-pack constructor of SpawnSquadronDataPackClass (vtable 0x140899950).
// Returns `self`.
void* Construct_SpawnSquadronDataPack(void* self);  // 0x14055c540

// Historical name retained for ABI callers: removes the first matching pointer
// from the owned event factory registry. Returns 1 if removed, otherwise 0.
// The first argument is unused; factory and event lifetimes are not released.
std::uint64_t Register_Factory_Pointer(void* unused, void* object);  // 0x140512be0

}  // namespace leaf

namespace leaf {
std::int32_t Cell_Index_From_Position_AF(void* self, const float* position, std::uint64_t extra, std::uint64_t r9); // 0x14050e780
}

namespace leaf {
// Exact native Save/Load dispatch for the original8998f8 projectile data table.
const void* Projectile_Data_Table() noexcept;
void Install_Projectile_Data_Table(void* object) noexcept;
}
