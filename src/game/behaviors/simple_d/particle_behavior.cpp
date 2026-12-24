#include "game/foundation/memory.hpp"
#include <new>
#include "game/behaviors/simple_d/particle_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

ParticleBehaviorClass::ParticleBehaviorClass() : Skip_Updates(0) {
    // Keep compiler-owned primary/reference/listener tables.
}

ParticleBehaviorClass::~ParticleBehaviorClass() {
    // Empty in the original; the deleting form frees 0x48 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140635bd0, ParticleBehaviorClass);

void* ParticleBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140635ca0, ParticleBehaviorClass, Get_Behavior_Interface);

std::uint32_t ParticleBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    if (Skip_Updates == 0) {
        BehaviorClass::Update(object, frame);
        leaf::Destroy_Object_ZI(object, true);
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140635d00, ParticleBehaviorClass, Update);

const char* ParticleBehaviorClass::Get_Name() {
    return "ParticleBehaviorClass";
}
REIMPL_METHOD(0x140635c90, ParticleBehaviorClass, Get_Name);

void ParticleBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    if (Skip_Updates != 0) return;
    BehaviorClass::Attach_To_Object(object);
    if (Skip_Updates != 0) return;
    // The first update is scheduled at the owner's frame plus the int at
    // owner->+0x298 +0x5e8 (owner frame read as in behavior_base.cpp).
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    const std::uint32_t frame = *reinterpret_cast<std::uint32_t*>(level2 + 0x10);
    auto* owner_bytes = *reinterpret_cast<std::uint8_t**>(bytes + 0x298);
    const std::uint32_t offset = *reinterpret_cast<std::uint32_t*>(owner_bytes + 0x5e8);
    NextUpdateFrame = static_cast<std::int32_t>(frame + offset);
}
REIMPL_METHOD(0x140635cb0, ParticleBehaviorClass, Attach_To_Object);

void ParticleBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_Particle_Behavior() {
    void* memory=foundation::Allocate(sizeof(ParticleBehaviorClass));
    try{return ::new(memory)ParticleBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x140635c30, behaviors::Create_Particle_Behavior);
