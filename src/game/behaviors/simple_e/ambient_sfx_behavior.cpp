#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/behaviors/simple_e/ambient_sfx_behavior.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"

AmbientSFXBehaviorClass::AmbientSFXBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

AmbientSFXBehaviorClass::~AmbientSFXBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14062a920, AmbientSFXBehaviorClass);

void* AmbientSFXBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14062a9f0, AmbientSFXBehaviorClass, Get_Behavior_Interface);

std::uint32_t AmbientSFXBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    const auto frame_u = static_cast<std::uint32_t>(frame);

    // Leave early when the object at +0x2b0 is a different, flagged object
    // whose record at +0x110 yields the object itself (0x1404ec820).
    if (bytes[0x348] == 0xff) {
        auto* other = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b0);
        if (other != nullptr && other[0x348] != 0xff) {
            auto* other_record = *reinterpret_cast<void**>(other + 0x110);
            if (other_record != nullptr) {
                void* found = static_cast<void*>(leaf::Get_First_Node_Link(other_record));
                if (found != nullptr && found != static_cast<void*>(object)) return kUpdateResult;
            }
        }
    }

    // Record at +0x128: the next time is not due before its +0x8 value.
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0x128);
    if (frame_u < *reinterpret_cast<std::uint32_t*>(record + 0x8)) return kUpdateResult;

    // Decide whether to run the extra step. A byte of 0xff at +0x333 means
    // "unset": then the step runs unless +0x389 is also unset. Otherwise the
    // object's vtable slot 2 (Get_Interface) is asked for 1, and that object's
    // slot 0x110 must return 1. Object types are not declared yet, so the slots
    // are read at run time.
    bool run = false;
    if (bytes[0x333] == 0xff) {
        run = bytes[0x389] != 0xff;
    } else {
        auto* vtable = *reinterpret_cast<void***>(bytes);
        auto get_interface = reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2]);
        if (void* interface_object = get_interface(object, 1)) {
            auto* inner_vtable = *reinterpret_cast<void***>(interface_object);
            auto flag = reinterpret_cast<std::uint8_t (*)(void*)>(inner_vtable[0x110 / sizeof(void*)]);
            run = flag(interface_object) == 1;
        }
    }
    if (run) {
        auto* component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
        void* value = *reinterpret_cast<void**>(component + 0x1520);
        if (value != nullptr) {
            leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), value, object, 0.0f, false);
        }
    }

    // Next time: random offset as in Attach_To_Object, plus the frame.
    auto* component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
    const auto scale = static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const auto low = static_cast<std::int32_t>(
        scale * static_cast<std::uint32_t>(*reinterpret_cast<std::int32_t*>(component + 0x1530)));
    const auto high = static_cast<std::int32_t>(
        scale * static_cast<std::uint32_t>(*reinterpret_cast<std::int32_t*>(component + 0x1534)));
    const std::int32_t offset =
        foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(), low, high);
    *reinterpret_cast<std::uint32_t*>(record + 0x8) = static_cast<std::uint32_t>(offset) + frame_u;
    return kUpdateResult;
}
REIMPL_METHOD(0x14062aa70, AmbientSFXBehaviorClass, Update);

void AmbientSFXBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Ambient_SFX_Data(object);
}
REIMPL_METHOD(0x14062a980, AmbientSFXBehaviorClass, Initialize_Object);

const char* AmbientSFXBehaviorClass::Get_Name() {
    return "AmbientSFXBehaviorClass";
}
REIMPL_METHOD(0x14062a9e0, AmbientSFXBehaviorClass, Get_Name);

void AmbientSFXBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    // Schedules the next sound: a random offset in [G * comp->+0x1530,
    // G * comp->+0x1534] (G = int at 0x140b0a340, comp = object->+0x298) from
    // the RNG state at 0x140a13e20, plus the owner's frame value. The record
    // at object->+0x128 gets the result at +0x8.
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0x128);
    auto* component = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
    // Products are 32-bit wrapping multiplies, as imul does.
    const auto scale = static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const auto low = static_cast<std::int32_t>(
        scale * static_cast<std::uint32_t>(*reinterpret_cast<std::int32_t*>(component + 0x1530)));
    const auto high = static_cast<std::int32_t>(
        scale * static_cast<std::uint32_t>(*reinterpret_cast<std::int32_t*>(component + 0x1534)));
    const std::int32_t offset =
        foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(), low, high);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    *reinterpret_cast<std::int32_t*>(record + 0x8) =
        offset + *reinterpret_cast<std::int32_t*>(level2 + 0x10);
}
REIMPL_METHOD(0x14062aa00, AmbientSFXBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_AmbientSFX_Behavior() {
    return new AmbientSFXBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14062a990, behaviors::Create_AmbientSFX_Behavior);
