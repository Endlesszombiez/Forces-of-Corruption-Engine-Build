#pragma once
#include <cstdint>
namespace leaf {
void* Partition_Particles_OC(void* output, void** first, void** last, std::uint8_t comparator); // 0x1401753c0
bool Load_Record_Owner_OC(void* self, void* reader); // 0x140528bf0
std::uintptr_t Set_Render_Mode_OC(void* unused, std::uint32_t kind, std::int32_t alternate, std::int32_t cull); // 0x140182ac0
void Resolve_Type_References_OC(void* self); // 0x140330450
std::uint32_t Load_Micro_Owner_OC(void* self, void* reader); // 0x1404b92e0
bool FleetBehaviorClass_Check_Proximity_OC(void* self, void* player); // 0x140433090
}
