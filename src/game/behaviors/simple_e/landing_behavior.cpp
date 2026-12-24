#include "game/modes/manager.hpp"
#include "game/behaviors/simple_e/landing_behavior.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"

LandingBehaviorClass::LandingBehaviorClass() = default;

LandingBehaviorClass::~LandingBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140630ee0, LandingBehaviorClass);

void* LandingBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140630fd0, LandingBehaviorClass, Get_Behavior_Interface);

std::uint32_t LandingBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // A positive Counter (+0x3c) ends the update before the base update runs.
    if (static_cast<bool>(leaf::Has_Positive_Count_SB(this))) return kUpdateResult;
    BehaviorClass::Update(object, frame);
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);

    // The state comes from the manager at 0x140b15418 (virtual slot 0xe0), or from the
    // global int at 0x140b153fc when there is no manager. Only state 1 continues.
    std::uint8_t* manager = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    std::int32_t state;
    if (manager != nullptr) {
        auto* vtable = *reinterpret_cast<void***>(manager);
        auto state_of = reinterpret_cast<std::int32_t (*)(void*)>(vtable[0xe0 / sizeof(void*)]);
        state = state_of(manager);
    } else {
        state = *engine::modes::Manager_Field<std::int32_t,0x1c>();
    }
    manager = *engine::modes::Manager_Field<std::uint8_t*,0x38>();  // re-read after the call, as the original does
    if (state != 1 || manager == nullptr) {
        Count_Up();
        return 0x80650001u;  // the only non-standard return
    }
    // Manager+0x338 is the object the landing checks run against (0x140135140).
    auto* sub = *reinterpret_cast<std::uint8_t**>(manager + 0x338);
    if (sub == nullptr) {
        Count_Up();
        return 0x80650001u;
    }

    const std::int32_t mode = gameobject::Get_Unknown2A0_Int_Or_Minus_One(object);
    if (mode == 0x5f) {
        // Position the object from its own x/y/z (+0x78, +0x7c, +0x80). The helper 0x140135140
        // gives a height t; when z is above t, z is pulled down to t (or to z - 3.9).
        const float x = *reinterpret_cast<float*>(bytes + 0x78);
        const float y = *reinterpret_cast<float*>(bytes + 0x7c);
        const float z = *reinterpret_cast<float*>(bytes + 0x80);
        float position[3] = {x, y, z};
        const float t = static_cast<float>(leaf::Terrain_Bilinear_Height_CE(sub, x, y));
        if (z > t) {
            const float drop = *reimpl::at<float>(0x140a44320);  // 3.9f
            if (t <= z - drop) {
                position[2] = z - drop;
                leaf::Set_Position_Refresh(object, position, false);
                return kUpdateResult;
            }
            position[2] = z - (z - t);
            leaf::Set_Position_Refresh(object, position, false);
        }
        // The 10-argument helper 0x1403a92f0 (id 0x60, 0.1f and 1.0f as its 5th and 6th
        // arguments). A true result ends the update; false falls through to Count_Up.
        const float fifth = 0.1f;  // 0.1f
        const float sixth = 1.0f;  // 1.0f
        if (static_cast<bool>(leaf::Change_Object_Animation_YF(object, std::int32_t{0x60}, std::int32_t{0xffff}, false,
                               fifth, sixth, std::int32_t{0}, std::int32_t{0}, false, false))) {
            return kUpdateResult;
        }
        Count_Up();
        return kUpdateResult;
    }
    if (mode == 0x60) {
        if (!static_cast<bool>(leaf::Is_Animation_At_End_ST(object))) return kUpdateResult;
        leaf::Ensure_Movement_Coordinator_UQ(object);
    }
    Count_Up();
    return kUpdateResult;
}
REIMPL_METHOD(0x140630fe0, LandingBehaviorClass, Update);

const char* LandingBehaviorClass::Get_Name() {
    return "LandingBehaviorClass";
}
REIMPL_METHOD(0x140630fc0, LandingBehaviorClass, Get_Name);

void LandingBehaviorClass::Count_Down() {
    BehaviorClass::Count_Down();
}
REIMPL_METHOD(0x140630fb0, LandingBehaviorClass, Count_Down);

void LandingBehaviorClass::Count_Up() {
    BehaviorClass::Count_Up();
}
REIMPL_METHOD(0x140630fa0, LandingBehaviorClass, Count_Up);

namespace behaviors {
BehaviorClass* Create_Landing_Behavior() {
    auto* behavior = new LandingBehaviorClass();
    // The original calls Count_Up through BehaviorClass after the vtables are set.
    behavior->BehaviorClass::Count_Up();
    return behavior;
}
}  // namespace behaviors
REIMPL_REPLACE(0x140630f40, behaviors::Create_Landing_Behavior);
