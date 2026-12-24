#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_e/dynamic_transform_behavior.hpp"

#include <cstring>
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"

DynamicTransformBehaviorClass::DynamicTransformBehaviorClass() = default;

DynamicTransformBehaviorClass::~DynamicTransformBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140637f70, DynamicTransformBehaviorClass);

void* DynamicTransformBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140638040, DynamicTransformBehaviorClass, Get_Behavior_Interface);

// Forwards to 0x140638100 (leaf_xm), which does not read the frame; not registered.
std::uint32_t DynamicTransformBehaviorClass::Update(GameObjectClass* object, std::int32_t) {
    return static_cast<std::uint32_t>(leaf::Update_Scale_Animation_XM(this, object));
}

void DynamicTransformBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Dynamic_Transform_Data(object);
}
REIMPL_METHOD(0x140637fd0, DynamicTransformBehaviorClass, Initialize_Object);

const char* DynamicTransformBehaviorClass::Get_Name() {
    return "DynamicTransformBehaviorClass";
}
REIMPL_METHOD(0x140638030, DynamicTransformBehaviorClass, Get_Name);

void DynamicTransformBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    if (object == nullptr) return;
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0x240);
    auto* component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
    if (record == nullptr || component == nullptr) return;
    // Copies the owner component's transform parameters into the record at
    // object->+0x240: a flag, a scaled int, two 16-byte blocks, two floats and
    // two ints. Then the object is passed to 0x1403ac530 with false.
    record[0x58] = 1;
    const float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    *reinterpret_cast<std::int32_t*>(record + 0x54) =
        static_cast<std::int32_t>(scale * *reinterpret_cast<float*>(component + 0x2400));
    std::memcpy(record + 0x8, component + 0x2410, 16);
    std::memcpy(record + 0x18, component + 0x2420, 16);
    const float period = *reinterpret_cast<float*>(component + 0x240c);
    *reinterpret_cast<float*>(record + 0x38) = period;
    *reinterpret_cast<float*>(record + 0x3c) = 1.0f / period;
    *reinterpret_cast<std::int32_t*>(record + 0x40) = *reinterpret_cast<std::int32_t*>(component + 0x2404);
    *reinterpret_cast<std::int32_t*>(record + 0x44) = *reinterpret_cast<std::int32_t*>(component + 0x2408);
    leaf::Update_Object_Transform_XK(object, false);
}
REIMPL_METHOD(0x140638050, DynamicTransformBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_DynamicTransform_Behavior() {
    return new DynamicTransformBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140637fe0, behaviors::Create_DynamicTransform_Behavior);
