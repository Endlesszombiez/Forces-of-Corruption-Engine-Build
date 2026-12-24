#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_f/beacon_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

BeaconBehaviorClass::BeaconBehaviorClass() {
    // Field first, then the vtables (as in the original constructor body).
    Field40 = -1;
}
REIMPL_CONSTRUCTOR(0x140647380, BeaconBehaviorClass);

BeaconBehaviorClass::~BeaconBehaviorClass() {
    // Empty in the original; the deleting form frees 0x48 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1406473e0, BeaconBehaviorClass);

void* BeaconBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140647450, BeaconBehaviorClass, Get_Behavior_Interface);

std::uint32_t BeaconBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // A negative Field40 is "not armed"; otherwise fire once the frame reaches it,
    // then disarm (the original's js / jl pair).
    if (Field40 >= 0 && frame >= Field40) {
        leaf::Destroy_Object_ZI(object, true);
        Field40 = -1;
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140647560, BeaconBehaviorClass, Update);

const char* BeaconBehaviorClass::Get_Name() {
    return "BeaconBehaviorClass";
}
REIMPL_METHOD(0x140647440, BeaconBehaviorClass, Get_Name);

namespace {
// Field40 = 0x14022f9c0(float(G) * comp->+0x17b8) + base, where G is the int at
// 0x140b0a340, comp = object->+0x298 and base is the int at +0x10 of the
// manager at 0x140b15418 (0 when there is none). Shared by slots 9 and 10.
void set_beacon_field40(BeaconBehaviorClass* self, GameObjectClass* object) {
    if (object == nullptr) return;
    std::int32_t base = 0;
    if (auto* manager = *engine::modes::Manager_Field<std::uint8_t*,0x38>()) {
        base = *reinterpret_cast<std::int32_t*>(manager + 0x10);
    }
    auto* component = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x298);
    const float factor = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) *
                         *reinterpret_cast<float*>(component + 0x17b8);
    const std::int32_t scaled = static_cast<std::int32_t>(leaf::Round_Float_To_Int(factor));
    self->Field40 = scaled + base;
}
}  // namespace

void BeaconBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    set_beacon_field40(this, object);
}
REIMPL_METHOD(0x140647460, BeaconBehaviorClass, Attach_To_Object);

void BeaconBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
    set_beacon_field40(this, object);
}
REIMPL_METHOD(0x1406474f0, BeaconBehaviorClass, Reattach_To_Object);

namespace behaviors {
BehaviorClass* Create_Beacon_Behavior() {
    return new BeaconBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2b90, behaviors::Create_Beacon_Behavior);
