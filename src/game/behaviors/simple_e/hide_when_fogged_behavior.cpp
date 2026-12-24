#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/players/registry_access.hpp"
#include "game/behaviors/simple_e/hide_when_fogged_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"

HideWhenFoggedBehaviorClass::HideWhenFoggedBehaviorClass()
    : Field40(1.0f), Field44(1.0f), Field48(0), Field4C(0.25f),
      Field50(1.0f / 0.25f), Field54(0), Field55(1), Field56(0), Field58(nullptr) {
    // Retain compiler-owned 26/4/3 tables. Base +0x38 and padding +0x57
    // remain untouched; +0x58 holds an int32 timer pair, not owned storage.
    leaf::Store_Pair_With_Global_Base(&Field58, 0);
}

HideWhenFoggedBehaviorClass::~HideWhenFoggedBehaviorClass() {
    // Empty in the original; the deleting form frees 0x60 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14053d9a0, HideWhenFoggedBehaviorClass);

void* HideWhenFoggedBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14053dc20, HideWhenFoggedBehaviorClass, Get_Behavior_Interface);

// Reuse the native implementation; the registered target is the ZG owner.
std::uint32_t HideWhenFoggedBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Fogged_Behavior_ZG(this, object, frame));
}

const char* HideWhenFoggedBehaviorClass::Get_Name() {
    return "HideWhenFoggedBehaviorClass";
}
REIMPL_METHOD(0x14053dc10, HideWhenFoggedBehaviorClass, Get_Name);

void HideWhenFoggedBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // A null object returns before the base attach, as in the original.
    if (object == nullptr) return;
    BehaviorClass::Attach_To_Object(object);
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    // Stamp from 0x140294a70 (compared with object->+0x58) and the manager at
    // 0x140b15418 whose +0x2a0 hook is run for objects with comp->+0x89 set.
    const std::int32_t stamp = static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
    auto* manager = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    void* hook = *reinterpret_cast<void**>(manager + 0x2a0);
    auto* component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
    if (hook != nullptr && component[0x89] != 0) {
        leaf::Remove_Fogged_Model_UB(hook, object);
        // The original then calls 0x14001fa90 (a CFG check, `ret 0`); omitted.
    }
    if (*reinterpret_cast<std::int32_t*>(bytes + 0x58) != stamp) {
        const bool first = static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(object, std::int32_t{3}, true));
        bool visible = true;
        if (!first && static_cast<bool>(leaf::Check_Mode_Grid_Points_PC(manager, stamp, object, false)) &&
            engine::visibility::Fog_Of_War_Enabled() != 0 && *events::Scheduled_Field<std::uint8_t,0xbe>() == 0) {
            visible = false;
        }
        Field54 = visible ? 1 : 0;
        if (!visible) {
            Field40 = 0.0f;
            Field44 = 0.0f;  // qword store at +0x40 zeroes both
            Field48 = 0;
            if (void* owner_hook = *reinterpret_cast<void**>(bytes + 0x2a0)) {
                leaf::Set_Flag_Pair(owner_hook, true);
            }
            return;
        }
        Field44 = 1.0f;
        return;
    }
    Field40 = 1.0f;
    Field44 = 1.0f;  // qword store at +0x44 zeroes +0x48 as well
    Field48 = 0;
    Field54 = 1;
}
REIMPL_METHOD(0x14053dc30, HideWhenFoggedBehaviorClass, Attach_To_Object);

// Reuse the recovered two-argument native ZD tint implementation.
void HideWhenFoggedBehaviorClass::Unknown_Slot_11(GameObjectClass* object) {
    leaf::Update_Object_Tint_ZD(this, object);
}
