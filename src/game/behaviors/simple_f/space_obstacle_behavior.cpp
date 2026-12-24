#include "game/modes/manager.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include <algorithm>
#include <array>
#include "game/behaviors/simple_f/space_obstacle_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"

namespace {
void Install_Space_Obstacle_Primary(SpaceObstacleBehaviorClass* self) {
    // Preserve compiler-owned methods and secondary deleting tables. The two
    // original callbacks consume RDX unlike their base placeholder declarations.
    static const std::array<void*,26> table = [self] {
        std::array<void*,26> result{};
        std::copy_n(*reinterpret_cast<void***>(self), result.size(), result.data());
        result[13] = reinterpret_cast<void*>(leaf_gg::Attach_To_Object_Without_Base_Attach);
        result[15] = reinterpret_cast<void*>(leaf::SpaceObstacleBehaviorClass_Apply_Mask_MF);
        return result;
    }();
    *reinterpret_cast<void***>(self) = const_cast<void**>(table.data());
}
}

SpaceObstacleBehaviorClass::SpaceObstacleBehaviorClass() {
    Install_Space_Obstacle_Primary(this);
}

SpaceObstacleBehaviorClass::~SpaceObstacleBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140632560, SpaceObstacleBehaviorClass);

void* SpaceObstacleBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140632660, SpaceObstacleBehaviorClass, Get_Behavior_Interface);

const char* SpaceObstacleBehaviorClass::Get_Name() {
    return "SpaceObstacleBehaviorClass";
}
REIMPL_METHOD(0x140632650, SpaceObstacleBehaviorClass, Get_Name);

void SpaceObstacleBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    // Global object at 0x140b15418 (type not declared yet): its virtual slot
    // 0x238 (slot 71) returns a record; when that is non-null it is passed to
    // 0x14053acf0 with the object and `true`. Slot read at run time, as the
    // original does.
    auto* manager = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    auto* vtable = *reinterpret_cast<void***>(manager);
    auto slot = reinterpret_cast<void* (*)(void*)>(vtable[0x238 / sizeof(void*)]);
    void* record = slot(manager);
    if (record != nullptr) {
        leaf::Update_Object_Movement_Mask_US(record, object, true);
    }
}
REIMPL_METHOD(0x140632670, SpaceObstacleBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_SpaceObstacle_Behavior() {
    return new SpaceObstacleBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406325c0, behaviors::Create_SpaceObstacle_Behavior);
