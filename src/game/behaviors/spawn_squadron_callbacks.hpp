#pragma once
#include <cstdint>
namespace leaf_dv {
// 0x1405944b0: object in RDX, ignored R8, signed lookup index in R9D.
void SpawnSquadronBehaviorClass_Copy_Lookup_Dword_To_Target(void* self, void* object,
    std::uintptr_t unused, std::int32_t index);
}
