#include "game/foundation/byte_calculation.hpp"
#include "game/ui/tooltip.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_e/energy_pool_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"

EnergyPoolBehaviorClass::EnergyPoolBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

EnergyPoolBehaviorClass::~EnergyPoolBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14056bd10, EnergyPoolBehaviorClass);

void* EnergyPoolBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14056c020, EnergyPoolBehaviorClass, Get_Behavior_Interface);

std::int32_t EnergyPoolBehaviorClass::Get_Update_Period() {
    // Same formula as ShieldBehaviorClass::Get_Update_Period: the scale is the
    // owner's Object_Behavior_Factor(owner, 5), or 1.0 (0x1407ffaf8) without
    // an owner. Float order is kept: (float)k0 * (scale * k1) + k2, truncated.
    float scale = 1.0f;
    if (Owner != nullptr) {
        scale = collision::Object_Behavior_Factor(Owner, std::uint32_t{5});
    }
    const float base = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const float product = base * (scale * *engine::config::Game_Constants_Field<float,0x358>());
    return static_cast<std::int32_t>(product + 0.5f);
}
REIMPL_METHOD(0x14056bfd0, EnergyPoolBehaviorClass, Get_Update_Period);

namespace {
// Stores the energy value in the owner's record (+0xf0, value at +0xf8), then sets bit 0 of
// the owner's +0x3a0 when its +0x50 id equals the global at 0x140a286f0. Without a record
// nothing is stored and the flag is not touched.
void Store_Energy_Value(GameObjectClass* object, float value) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0xf0);
    if (record == nullptr) return;
    *reinterpret_cast<float*>(record + 0xf8) = value;
    if (*reinterpret_cast<std::int32_t*>(bytes + 0x50) == *engine::ui::Tooltip_Field<std::int32_t>()) {
        bytes[0x3a0] |= 1;
    }
}
}  // namespace

std::uint32_t EnergyPoolBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    leaf::Refresh_Int34_From_Slot5(this);  // refreshes UpdateDelay (+0x34) from Get_Update_Period
    BehaviorClass::Update(object, frame);
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    // The component at object+0x298 is dereferenced without a null check, as in the original.
    auto* component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
    if (component[0x8b] != 0) {
        // Owner lookup: virtual slot 0x220 of the manager at 0x140b15418, keyed by object+0x58.
        auto* manager = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
        auto* manager_vtable = *reinterpret_cast<void***>(manager);
        auto find = reinterpret_cast<void* (*)(void*, std::int32_t)>(manager_vtable[0x220 / sizeof(void*)]);
        void* found = find(manager, *reinterpret_cast<std::int32_t*>(bytes + 0x58));
        if (found == nullptr) return 0x80650001u;  // the only non-standard return
        if (!engine::calculation::Player_Eligibility(found)) {
            // Value from 0x140372320 (0 without a component), clamped to at most 0 (minss with 0.0f).
            auto* current_component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
            const float raw = current_component == nullptr
                                  ? 0.0f
                                  : static_cast<float>(leaf::Get_Modified_Other_Speed_RJ(current_component, object));
            Store_Energy_Value(object, raw < 0.0f ? raw : 0.0f);
            return kUpdateResult;
        }
    }
    // Regeneration toward the limit from 0x140372320: projected = component+0xddc * factor(4) + current.
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0xf0);
    if (component == nullptr || record == nullptr) return kUpdateResult;
    if (record[0x130] != 0) return kUpdateResult;
    const float current = *reinterpret_cast<float*>(record + 0xf8);
    const float rate = *reinterpret_cast<float*>(component + 0xddc);
    const float projected = rate * collision::Object_Behavior_Factor(object, 4) + current;
    auto* limit_component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
    const float limit = limit_component == nullptr
                            ? 0.0f
                            : static_cast<float>(leaf::Get_Modified_Other_Speed_RJ(limit_component, object));
    // A negative projection stores 0; otherwise the smaller of the limit and the projection
    // (minss operand order kept).
    float result = 0.0f;
    if (!(0.0f > projected)) result = limit < projected ? limit : projected;
    Store_Energy_Value(object, result);
    return kUpdateResult;
}
REIMPL_METHOD(0x14056c030, EnergyPoolBehaviorClass, Update);

void EnergyPoolBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    // 0x140390fc0 runs first; the owner's +0xf0 record and +0x298 component are
    // read after it.
    gameobject::Create_Tactical_Combatant_Data(reinterpret_cast<GameObjectClass*>(object));
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0xf0);
    const float value = static_cast<float>(leaf::Get_Modified_Other_Speed_RJ(*reinterpret_cast<void**>(bytes + 0x298),
                                            nullptr));
    *reinterpret_cast<float*>(record + 0xf8) = value;
    record[0x130] = 0;
    // Sets bit 0 of the owner's +0x3a0 when its int at +0x50 equals the global
    // at 0x140a286f0.
    if (*reinterpret_cast<std::int32_t*>(bytes + 0x50) == *engine::ui::Tooltip_Field<std::int32_t>()) {
        bytes[0x3a0] |= 1;
    }
}
REIMPL_METHOD(0x14056bd70, EnergyPoolBehaviorClass, Initialize_Object);

const char* EnergyPoolBehaviorClass::Get_Name() {
    return "EnergyPoolBehaviorClass";
}
REIMPL_METHOD(0x14056bfa0, EnergyPoolBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_EnergyPool_Behavior() {
    return new EnergyPoolBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14056bdd0, behaviors::Create_EnergyPool_Behavior);
