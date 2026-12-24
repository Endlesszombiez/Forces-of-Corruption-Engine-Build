#include "game/gameobject/animation_state.hpp"
#include "game/modes/manager.hpp"
#include "game/behaviors/spawn_squadron_callbacks.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include <algorithm>
#include <array>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_i/spawn_squadron_behavior.hpp"

#include "game/collision/collision_common.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/statics/singletons.hpp"

#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"

namespace {
// 0x140395660: state of the owner's +0x2a0 record (-1 without one).
std::int32_t owner_squadron_state(void* owner) {
    return static_cast<std::int32_t>(
        ::gameobject::Object_Animation_State_Bits(static_cast<std::uint8_t*>(owner)));
}
}  // namespace

namespace {
void Install_Spawn_Squadron_Primary(SpawnSquadronBehaviorClass* self) {
    static const std::array<void*,26> table = [self] {
        std::array<void*,26> result{};
        std::copy_n(*reinterpret_cast<void***>(self), result.size(), result.data());
        result[13] = reinterpret_cast<void*>(leaf::Update_Enabled_Production_AAE);
        result[18] = reinterpret_cast<void*>(leaf_dv::SpawnSquadronBehaviorClass_Copy_Lookup_Dword_To_Target);
        return result;
    }();
    *reinterpret_cast<void***>(self) = const_cast<void**>(table.data());
}
}

SpawnSquadronBehaviorClass::SpawnSquadronBehaviorClass() {
    // Compiler secondary tables include the specialized native signal override.
    Install_Spawn_Squadron_Primary(this);
}

void SpawnSquadronBehaviorClass::Receive_Signal(void* generator, std::int32_t signal, void* data) {
    if (signal == 10) {
        leaf::Receive_Timed_Ability_Signal_YO(static_cast<SignalListenerClass*>(this),
            generator, signal, reinterpret_cast<std::uintptr_t>(data));
    } else {
        BehaviorClass::Receive_Signal(generator, signal, data);
    }
}

SpawnSquadronBehaviorClass::~SpawnSquadronBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1405932f0, SpawnSquadronBehaviorClass);

void* SpawnSquadronBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140594450, SpawnSquadronBehaviorClass, Get_Behavior_Interface);

namespace {
// Calls the no-argument virtual slot `index` of `object`.
template <class R>
R call_virtual_no_args(void* object, std::size_t index) {
    auto** vtable = *reinterpret_cast<void***>(object);
    return reinterpret_cast<R (*)(void*)>(vtable[index])(object);
}
}  // namespace

// 0x140594880. The base Update runs first. The object's list at +0x118 (0x18-byte
// entries) drives a state machine stored at list+0x50: 0 = idle (try to start),
// 1 = waiting, 2 = running, 3 = finishing, 4 = stopped. `Owner` is the object
// the checks and orders use; `object` is only read for its +0x298 data.
// Returns 0x650000, or 0x80650001 without a list.
std::uint32_t SpawnSquadronBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* list = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x118);
    if (list == nullptr) {
        return 0x80650001;
    }
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(Owner);
    auto* registry = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    // The registry's int at +0x10 (its low 32 bits), 0 without a registry.
    auto registry_int = [&]() -> std::int32_t {
        return registry != nullptr ? *reinterpret_cast<std::int32_t*>(registry + 0x10) : 0;
    };
    // The publish step: the owner's float scaled by the registry-independent
    // constant, plus the registry's int, truncated.
    auto store_timer = [&]() {
        const std::int32_t value = registry_int();
        auto* owner_298 = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x298);
        const float scaled = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) *
                             *reinterpret_cast<float*>(owner_298 + 0xa98);
        *reinterpret_cast<std::int32_t*>(list + 0x64) =
            static_cast<std::int32_t>(scaled + static_cast<float>(value));
    };

    const std::int64_t begin = *reinterpret_cast<std::int64_t*>(list + 0x8);
    const std::int64_t end = *reinterpret_cast<std::int64_t*>(list + 0x10);
    if ((end - begin) / 0x18 == 0) {
        leaf::Collect_Production_Info_TY(this, list);
        if (*reinterpret_cast<std::int8_t*>(
                *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298) + 0xa0) != 0) {
            leaf::Update_Production_Spawns_ZY(this, object);
        }
    }

    const std::int32_t state = *reinterpret_cast<std::int32_t*>(list + 0x50);
    if (state == 0) {
        if (static_cast<bool>(leaf::Has_Available_Production_WL(this, list, registry_int()))) {
            std::int32_t mode = *engine::modes::Manager_Field<std::int32_t,0x1c>();
            if (registry != nullptr) {
                mode = call_virtual_no_args<std::int32_t>(registry, 28);
            }
            if (mode == 2) {
                if (static_cast<bool>(leaf::Has_Unit_Ability_VO(Owner, std::int32_t{0x4b}))) {
                    void* entry = collision::Find_Owner_By_Index(
                        collision::Owner_Manager(), *reinterpret_cast<std::int32_t*>(owner_bytes + 0x58));
                    const std::int8_t entry_state =
                        static_cast<std::int8_t>(tiny::Qword_Field_Nonzero<0x360>(entry));
                    if (entry_state != 1 || *(static_cast<std::uint8_t*>(entry) + 0x62) != 0) {
                        *reinterpret_cast<std::int32_t*>(list + 0x50) = 4;
                        return 0x650000;
                    }
                }
                static_cast<bool>(leaf::Select_And_Spawn_Type_ZL(this, list));
                store_timer();
                return 0x650000;
            }
            if (static_cast<bool>(leaf::Change_Object_Animation_YF(Owner, std::int32_t{0x44}, std::int32_t{0xffff},
                                   false, 0.0f, 1.0f, std::int32_t{0}, std::int32_t{0}, false,
                                   false))) {
                *reinterpret_cast<std::int32_t*>(list + 0x50) = 1;
                return 0x650000;
            }
            if (static_cast<bool>(leaf::Select_And_Spawn_Type_ZL(this, list))) {
                *reinterpret_cast<std::int32_t*>(list + 0x50) = 2;
            }
        }
    } else if (state == 1) {
        if (owner_squadron_state(Owner) == 2 &&
            static_cast<bool>(leaf::Select_And_Spawn_Type_ZL(this, list))) {
            static_cast<bool>(leaf::Change_Object_Animation_YF(Owner, std::int32_t{0x45}, std::int32_t{0xffff}, true,
                               0.0f, 1.0f, std::int32_t{0}, std::int32_t{0}, false, false));
            *reinterpret_cast<std::int32_t*>(list + 0x50) = 2;
            return 0x650000;
        }
    } else if (state != 2) {
        if (state == 3) {
            if (owner_squadron_state(Owner) == 2) {
                *reinterpret_cast<std::int32_t*>(list + 0x50) = 0;
                store_timer();
                return 0x650000;
            }
        } else if (state != 4) {
            return 0x80650001;
        }
    }
    return 0x650000;
}

REIMPL_METHOD(0x140594880, SpawnSquadronBehaviorClass, Update);

void SpawnSquadronBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Spawn_Squadron_Data(object);
}
REIMPL_METHOD(0x140593700, SpawnSquadronBehaviorClass, Initialize_Object);

const char* SpawnSquadronBehaviorClass::Get_Name() {
    return "SpawnSquadronBehaviorClass";
}
REIMPL_METHOD(0x140594440, SpawnSquadronBehaviorClass, Get_Name);

void SpawnSquadronBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    // The object's list at +0x118 holds 0x18-byte entries between +8 (begin)
    // and +0x10 (end). Any entries are dropped by resetting end to begin.
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* list = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x118);
    const std::int64_t begin = *reinterpret_cast<std::int64_t*>(list + 0x8);
    const std::int64_t end = *reinterpret_cast<std::int64_t*>(list + 0x10);
    if ((end - begin) / 0x18 != 0) {
        *reinterpret_cast<std::int64_t*>(list + 0x10) = begin;
    }
}
REIMPL_METHOD(0x140594460, SpawnSquadronBehaviorClass, Attach_To_Object);

void SpawnSquadronBehaviorClass::Drop_Sender(GameObjectClass* owner, void* sender) {
    // 0x140593760. `owner` holds the list record at +0x118; the record's +0x58
    // is the squadron that the sender belongs to. The record's entries are
    // 0x18 bytes: object pointer at +0, counters at +0x8 and +0xc.
    auto* this_bytes = reinterpret_cast<std::uint8_t*>(this);
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* record = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x118);

    if (*reinterpret_cast<void**>(record + 0x58) == sender) {
        // Signal 10 from the generator for the sender, with this behavior's
        // listener at +0x18. The owner's squadron slot is cleared, and
        // 0x1403a92f0 runs on this behavior's owner.
        std::uint8_t* target =
            sender != nullptr ? static_cast<std::uint8_t*>(sender) + 0x38 : nullptr;
        void* generator = statics::Signal_Generator();
        leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(generator, target, this_bytes + 0x18, std::int32_t{10});
        *reinterpret_cast<void**>(record + 0x58) = nullptr;
        const bool ok = static_cast<bool>(leaf::Change_Object_Animation_YF(Owner, std::int32_t{0x46},
                                           std::int32_t{0xffff}, false, 0.0f, 1.0f,
                                           std::int32_t{0}, std::int32_t{0}, false, false));
        if (!ok) {
            *reinterpret_cast<std::int32_t*>(record + 0x50) = 0;
            // The global registry (0x140b15418) contributes its int at +0x10
            // (0 without one) to the value at +0x64, which is the owner's
            // scaled float (+0x298, then +0xa98) times the int at 0x140b0a340.
            // The sum is formed as a float and truncated.
            std::uint8_t* registry = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
            const std::int32_t registry_value =
                registry != nullptr ? *reinterpret_cast<std::int32_t*>(registry + 0x10) : 0;
            auto* owner_plus_298 = *reinterpret_cast<std::uint8_t**>(
                reinterpret_cast<std::uint8_t*>(Owner) + 0x298);
            const float scaled =
                static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) *
                *reinterpret_cast<float*>(owner_plus_298 + 0xa98);
            *reinterpret_cast<std::int32_t*>(record + 0x64) =
                static_cast<std::int32_t>(scaled + static_cast<float>(registry_value));
        } else {
            *reinterpret_cast<std::int32_t*>(record + 0x50) = 3;
        }
    }

    // Scan the 0x18-byte entries at record+0x8 (end at +0x10) for the sender's
    // object (0x140396380 maps the sender to it). A match loses one from the
    // entry's counter at +0x8. `keep` stays set only while every entry scanned
    // has +0x8 >= +0xc.
    bool keep = true;
    const auto entry_count = [&]() -> std::int64_t {
        const std::int64_t begin = *reinterpret_cast<std::int64_t*>(record + 0x8);
        const std::int64_t end = *reinterpret_cast<std::int64_t*>(record + 0x10);
        return (end - begin) / 0x18;
    };
    if (entry_count() != 0) {
        std::int64_t i = 0;
        do {
            auto* begin = *reinterpret_cast<std::uint8_t**>(record + 0x8);
            std::uint8_t* entry = begin + i * 0x18;
            const bool entry_keeps = *reinterpret_cast<std::int32_t*>(entry + 0x8) >=
                                     *reinterpret_cast<std::int32_t*>(entry + 0xc);
            keep = entry_keeps && keep;
            void* found = static_cast<void*>(leaf::Query_Slot2_Then_Forward(sender));
            if (found == *reinterpret_cast<void**>(entry)) {
                auto* begin_now = *reinterpret_cast<std::uint8_t**>(record + 0x8);
                --*reinterpret_cast<std::int32_t*>(begin_now + i * 0x18 + 0x8);
                break;
            }
            ++i;
        } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(entry_count()));
    }

    if (keep && *reinterpret_cast<std::int32_t*>(record + 0x50) == 0) {
        // Recomputed value at +0x64: the same product as above, converted to
        // 64 bits and truncated, plus the registry's int at +0x10.
        std::uint8_t* registry = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
        const std::int32_t registry_value =
            registry != nullptr ? *reinterpret_cast<std::int32_t*>(registry + 0x10) : 0;
        auto* owner_plus_298 = *reinterpret_cast<std::uint8_t**>(
            reinterpret_cast<std::uint8_t*>(owner) + 0x298);
        const float scaled = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) *
                             *reinterpret_cast<float*>(owner_plus_298 + 0xa98);
        const auto truncated = static_cast<std::int32_t>(static_cast<std::int64_t>(scaled));
        *reinterpret_cast<std::int32_t*>(record + 0x64) = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(truncated) + static_cast<std::uint32_t>(registry_value));
    }
}
REIMPL_METHOD(0x140593760, SpawnSquadronBehaviorClass, Drop_Sender);

void SpawnSquadronBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    Drop_Sender(owner, sender);
}

namespace behaviors {
BehaviorClass* Create_SpawnSquadron_Behavior() {
    return new SpawnSquadronBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140593710, behaviors::Create_SpawnSquadron_Behavior);
