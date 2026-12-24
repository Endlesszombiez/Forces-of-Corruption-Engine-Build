#include "game/ai/perception_lifetime.hpp"
#include "game/ai/planning_system.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
namespace {
using MapNodeCW=foundation::HashMapNode<std::uint64_t,std::uint64_t>;
struct PlanningSystemCW {
    void* Vtable;std::uint8_t Gap08[0x18];std::uint8_t Active;std::uint8_t Gap21[0x17];
    void* CurrentPlan;std::uint8_t State;std::uint8_t Gap41[7];float MaximumLoad;std::uint8_t Gap4C[4];
    MapNodeCW* Head;std::uint64_t Count;MapNodeCW** BucketsBegin;MapNodeCW** BucketsEnd;MapNodeCW** BucketsCapacity;
    std::uint64_t Mask,BucketCount;
};
static_assert(sizeof(MapNodeCW)==0x20);
static_assert(offsetof(PlanningSystemCW,Active)==0x20 && offsetof(PlanningSystemCW,CurrentPlan)==0x38 && offsetof(PlanningSystemCW,State)==0x40);
static_assert(offsetof(PlanningSystemCW,MaximumLoad)==0x48 && offsetof(PlanningSystemCW,Head)==0x50 && offsetof(PlanningSystemCW,BucketsBegin)==0x60 && sizeof(PlanningSystemCW)==0x88);
}
namespace leaf {
// Constructor identities come from the original RTTI.
void* Construct_AI_Planning_System_CW(void* object,void* context) {
    return engine::ai::Construct_Planning_System(object,context);
}
REIMPL_REPLACE(0x1406bac00,Construct_AI_Planning_System_CW);
void* Construct_Land_Perception_System_CW(void* object,void* context) {
    return engine::ai::Construct_Land_Perception(object,context);
}
REIMPL_REPLACE(0x1406b8980,Construct_Land_Perception_System_CW);
}
