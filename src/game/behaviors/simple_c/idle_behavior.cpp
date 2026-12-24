#include "game/simulation/random_state.hpp"
#include "game/behaviors/simple_c/idle_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"

IdleBehaviorClass::IdleBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

IdleBehaviorClass::~IdleBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14062dce0, IdleBehaviorClass);

namespace {
// The owner's frame counter: owner->+0x2b8 -> +0x20 -> int at +0x10
// (as behavior_base.cpp's owner_frame).
std::int32_t owner_frame(GameObjectClass* owner) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    return *reinterpret_cast<std::int32_t*>(level2 + 0x10);
}
}  // namespace

void* IdleBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14062e030, IdleBehaviorClass, Get_Behavior_Interface);

std::uint32_t IdleBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Existing native 0x14062e570 owner retains its reaction-animation algorithm.
    return static_cast<std::uint32_t>(leaf::Update_Reaction_Animation_YL(this, object, frame));
}

void IdleBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Idle_Data(object);
    // Random delay in [0xd2, 0x1c2] from the global state, added to the
    // current frame and stored at +8 of the object at +0xd8.
    const std::int32_t delay =
        foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0xd2, 0x1c2);
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* timer = *reinterpret_cast<std::uint8_t**>(bytes + 0xd8);
    *reinterpret_cast<std::int32_t*>(timer + 8) = owner_frame(object) + delay;
}
REIMPL_METHOD(0x14062dd40, IdleBehaviorClass, Initialize_Object);

const char* IdleBehaviorClass::Get_Name() {
    return "IdleBehaviorClass";
}
REIMPL_METHOD(0x14062e020, IdleBehaviorClass, Get_Name);

void IdleBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Folded thunk (0x140401da0, a jmp to BehaviorClass::Attach_To_Object);
    // not registered.
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Idle_Behavior() {
    return new IdleBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14062dd90, behaviors::Create_Idle_Behavior);
