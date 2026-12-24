#include <algorithm>
#include <array>
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/behaviors/simple_i/projectile_behavior.hpp"

#include "game/collision/collision_common.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aco/leaf_api_aco.hpp"

namespace {

std::uint8_t spline_rendering_enabled = 0; // Shipped zero-filled writable b318f0.

// The recovered slot 15 consumes RDX; preserve that ABI without changing
// the still-unknown base declaration used by unrelated behaviors.
std::uintptr_t Cleanup_Projectile_Object(void* self,void* object) {
    return leaf::ProjectileBehaviorClass_Remove_Render_Object_PE(self,object);
}
void Install_Projectile_Primary(ProjectileBehaviorClass* self) {
    static const std::array<void*,26> table=[self] {
        std::array<void*,26> result{};
        std::copy_n(*reinterpret_cast<void***>(self),result.size(),result.data());
        result[15]=reinterpret_cast<void*>(Cleanup_Projectile_Object);
        return result;
    }();
    *reinterpret_cast<void***>(self)=const_cast<void**>(table.data());
}

// The owner's projectile record at +0xe8. Its type is not recovered yet.
std::uint8_t* owner_record(GameObjectClass* owner) {
    return *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0xe8);
}

// The owner's pointer at +0x298 (not dereferenced by the callers here).
void* owner_pointer_298(GameObjectClass* owner) {
    return *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(owner) + 0x298);
}

}  // namespace

ProjectileBehaviorClass::ProjectileBehaviorClass() {
    Install_Projectile_Primary(this);
}

ProjectileBehaviorClass::~ProjectileBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1404c68f0, ProjectileBehaviorClass);

void* ProjectileBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404cb060, ProjectileBehaviorClass, Get_Behavior_Interface);

std::uint32_t ProjectileBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Existing native ACO implementation retains base scheduling and owner data.
    return static_cast<std::uint32_t>(leaf::ProjectileBehavior_Update_ACO(this, object, frame));
}

void ProjectileBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Projectile_Data(object);
    // The record's +0x70 takes the int at owner+0x298 -> +0x444.
    if (std::uint8_t* record = owner_record(object)) {
        auto* sub = static_cast<std::uint8_t*>(owner_pointer_298(object));
        *reinterpret_cast<std::int32_t*>(record + 0x70) =
            *reinterpret_cast<std::int32_t*>(sub + 0x444);
    }
}
REIMPL_METHOD(0x1404ca680, ProjectileBehaviorClass, Initialize_Object);

const char* ProjectileBehaviorClass::Get_Name() {
    return "ProjectileBehaviorClass";
}
REIMPL_METHOD(0x1404cb050, ProjectileBehaviorClass, Get_Name);

void ProjectileBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    if (std::uint8_t* record = owner_record(object)) {
        // Called with the object's +0x298 pointer and a zero second argument.
        const float value = collision::Collision_Type_Speed(owner_pointer_298(object),
                                                           nullptr);
        *reinterpret_cast<float*>(record + 0x90) = value;
    }
}
REIMPL_METHOD(0x1404cb6b0, ProjectileBehaviorClass, Attach_To_Object);

void ProjectileBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // The original does not check the record for null; neither does this.
    std::uint8_t* record = owner_record(owner);
    if (*reinterpret_cast<void**>(record + 0x18) == sender) {
        *reinterpret_cast<void**>(record + 0x18) = nullptr;
        *reinterpret_cast<std::int32_t*>(record + 0x20) = -1;
    }
    if (*reinterpret_cast<void**>(record + 0x8) == sender) {
        *reinterpret_cast<void**>(record + 0x8) = nullptr;
        *reinterpret_cast<std::int32_t*>(record + 0x10) = -1;
    }
}
REIMPL_METHOD(0x1404ca900, ProjectileBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_Projectile_Behavior() {
    return new ProjectileBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404ca8b0, behaviors::Create_Projectile_Behavior);

void ProjectileBehaviorClass::Unknown_Slot_11(GameObjectClass* object) {
    leaf::Resolve_Saved_Links_XK(this,object);
}

namespace projectiles {
std::uint8_t& Spline_Rendering_Enabled_Flag() noexcept { return spline_rendering_enabled; }
}
