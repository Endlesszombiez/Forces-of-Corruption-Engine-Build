#include "game/application/space_restore_trace.hpp"
#include "leaf_api_cf.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"

namespace {
// Original type/member names unknown. These views describe the queue record
// and optional ability supplied to its target-search routine.
struct TargetOwnerCF { std::uint8_t Unknown00[0x58]; std::int32_t Player; };
struct AbilityTypeCF { std::uint8_t Unknown00[0x4d]; std::uint8_t RequiresHealth; };
struct AbilityCF {
    std::uint8_t Unknown00[0x18];
    std::int32_t Index;
    std::uint32_t Unknown1C;
    AbilityTypeCF* Type;
    float Health;
};
struct QueuedTargetCF {
    std::uint8_t Unknown00[0x28];
    void* Target;
    AbilityCF* Ability;
    std::uint8_t Unknown38[0x50 - 0x38];
    std::int32_t Mode;
    std::uint8_t Unknown54[0x68 - 0x54];
};
struct TargetQueueCF {
    std::uint8_t Unknown00[0x10];
    std::vector<TargetOwnerCF*> Owners;
    std::uint8_t Unknown28[0xf8 - 0x28];
    std::vector<QueuedTargetCF> Targets;
};
static_assert(offsetof(TargetOwnerCF, Player) == 0x58);
static_assert(offsetof(AbilityTypeCF, RequiresHealth) == 0x4d);
static_assert(offsetof(AbilityCF, Index) == 0x18);
static_assert(offsetof(AbilityCF, Type) == 0x20);
static_assert(offsetof(AbilityCF, Health) == 0x28);
static_assert(sizeof(QueuedTargetCF) == 0x68);
static_assert(offsetof(QueuedTargetCF, Target) == 0x28);
static_assert(offsetof(QueuedTargetCF, Ability) == 0x30);
static_assert(offsetof(QueuedTargetCF, Mode) == 0x50);
static_assert(offsetof(TargetQueueCF, Owners) == 0x10);
static_assert(offsetof(TargetQueueCF, Targets) == 0xf8);

QueuedTargetCF* Queue_Entry_CF(TargetQueueCF* self, std::int32_t index) {
    return static_cast<std::uint64_t>(static_cast<std::uint32_t>(index)) < self->Targets.size()
        ? &self->Targets[static_cast<std::uint32_t>(index)]
        : reimpl::at<QueuedTargetCF>(0x140a28950);
}
bool Is_Eligible_CF(QueuedTargetCF* entry, TargetOwnerCF* owner) {
    return entry->Target && !static_cast<bool>(leaf::Has_Mask_Bits_SD(entry, std::int32_t{2})) &&
        static_cast<bool>(leaf::Relate_Related_Owner_Pair_Entry(entry->Target, owner->Player, std::uint8_t{0}));
}
}
namespace leaf {
void* Find_Queued_Target_CF(void* queue, std::int32_t* ability_index, std::int32_t start_index) {
    auto* self = static_cast<TargetQueueCF*>(queue);
    auto* sample = engine::application::space_trace::lookup;
    if (sample) {
        sample->queue = queue;
        sample->owners = static_cast<unsigned>(self->Owners.size());
    }
    if (static_cast<std::uint32_t>(self->Owners.size()) == 0) return nullptr;
    auto* owner = self->Owners[0];
    const auto count = static_cast<std::int32_t>(self->Targets.size());
    if (sample) {
        sample->entries = static_cast<unsigned>(count);
        if (count) sample->gate = "exhausted";
    }
    if (count != 0) {
        const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1U);
        if (start_index == -1) start_index = last;
        for (auto index = (std::min)(start_index, last); index >= 0; --index) {
            auto* entry = Queue_Entry_CF(self, index);
            if (Is_Eligible_CF(entry, owner)) {
                if (ability_index) {
                    auto* ability = entry->Ability;
                    const bool valid = ability && (!ability->Type || ability->Type->RequiresHealth != 1 || !(ability->Health <= 0.0f));
                    *ability_index = valid ? ability->Index : -1;
                    if (sample) {
                        sample->selected = index;
                        sample->gate = valid ? "valid" : ability ? "depleted" : "absent";
                    }
                }
                return entry->Target;
            }
        }
        for (auto index = last; index >= 0; --index) {
            auto* entry = Queue_Entry_CF(self, index);
            if (Is_Eligible_CF(entry, owner) && entry->Mode == 1) {
                if (sample) {
                    sample->selected = index;
                    sample->gate = "fallback";
                }
                return entry->Target;
            }
        }
    }
    // The fallback pass returns without updating ability_index. An empty
    // owner collection also leaves it alone; only an exhausted queue writes -1.
    if (ability_index) *ability_index = -1;
    return nullptr;
}
REIMPL_REPLACE(0x14041a2e0, Find_Queued_Target_CF);
}
