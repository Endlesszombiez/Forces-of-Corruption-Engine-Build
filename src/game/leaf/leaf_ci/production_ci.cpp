#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include <cstddef>
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"

namespace {
// Original names unknown. Planet production has two adjacent DynamicVectors.
struct ProductionEntryCI {
    void* Unknown;
    leaf_c::BitTableOwner* Type;
};
static_assert(offsetof(ProductionEntryCI, Type) == 8);
struct PlanetProductionCI {
    std::uint8_t Pad0[8];
    DynamicVectorClass<ProductionEntryCI*> Lists[2];
};
static_assert(offsetof(PlanetProductionCI, Lists) == 8);
struct ProductionObjectCI {
    std::uint8_t Pad0[0xd0];
    PlanetProductionCI* Production;
};
static_assert(offsetof(ProductionObjectCI, Production) == 0xd0);
struct BuildingTypeCI {
    std::uint8_t Pad0[0x8a0];
    std::int32_t Level;
};
static_assert(offsetof(BuildingTypeCI, Level) == 0x8a0);
struct BuildingRegistryCI {
    std::uint8_t Pad0[0x28];
    DynamicVectorClass<BuildingTypeCI*> Types;
};
static_assert(offsetof(BuildingRegistryCI, Types) == 0x28);
}
namespace leaf {
bool Production_Lists_Have_Type_Flag_CI(void*, void* object, std::int32_t flag) {
    auto* production = static_cast<ProductionObjectCI*>(object)->Production;
    for (auto& list : production->Lists) {
        // Count is captured once for each list; callbacks may change its storage.
        const std::int32_t count = list.ActiveCount;
        for (std::int32_t i = 0; i < count; ++i) {
            if (leaf_c::Bit_Test_Table(list.Vector[i]->Type, flag, -1)) return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x140401db0, Production_Lists_Have_Type_Flag_CI);

void* Find_Building_Type_CI(void* registry, std::int32_t level, void* faction, std::int32_t flag) {
    auto& types = static_cast<BuildingRegistryCI*>(registry)->Types;
    for (std::int32_t i = 0; i < types.ActiveCount; ++i) {
        auto* type = types.Vector[i];
        if (type->Level == level && static_cast<bool>(leaf::List_Contains_Pointer(type, faction)) &&
            leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(types.Vector[i]), flag, -1)) {
            // Original reloads the vector and element after both callbacks.
            return types.Vector[i];
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140407b60, Find_Building_Type_CI);
}
