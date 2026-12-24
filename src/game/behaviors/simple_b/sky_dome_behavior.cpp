#include "game/render/model_access.hpp"
#include "game/behaviors/simple_b/sky_dome_behavior.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

namespace {
// Original writable pointer 0x140a442a0, initially pointing to "SUN".
const char* sky_dome_bone_name = "SUN";
}

SkyDomeBehaviorClass::SkyDomeBehaviorClass() {
    Unknown40 = 0;
    Unknown48 = 0;
    Unknown50 = -1;
    // Retain the three compiler-owned tables and their native deleting thunks.
}

SkyDomeBehaviorClass::~SkyDomeBehaviorClass() {
    // Empty in the original; the deleting form frees 0x58 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14061c900, SkyDomeBehaviorClass);

void* SkyDomeBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14061c9e0, SkyDomeBehaviorClass, Get_Behavior_Interface);

// 0x14061c9f0. Base update, then the owner's entry from 0x140264a30 is cached
// in Unknown40 unless it is unchanged. A cached entry whose type list (from the
// entry's virtual slot 4, linked at +8) contains 0x140a12370 also records
// itself in Unknown48 and its index (0x14012d2a0) in Unknown50, and returns
// early. Always returns 0; the base uses frame to schedule the next update.
std::uint32_t SkyDomeBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // Owner field at +0x2a0 (its type is not recovered yet).
    void* owner_part = *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x2a0);
    void* target = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(owner_part));
    if (reinterpret_cast<std::uintptr_t>(target) == Unknown40) return 0;
    Unknown50 = -1;
    if (target != nullptr) {
        auto** vtable = *reinterpret_cast<void***>(target);
        void* node = reinterpret_cast<void* (*)(void*)>(vtable[4])(target);
        void* marker = engine::graphics::Hierarchy_Type<void>();
        for (; node != nullptr; node = *reinterpret_cast<void**>(static_cast<std::uint8_t*>(node) + 8)) {
            if (node == marker) {
                Unknown48 = reinterpret_cast<std::uintptr_t>(target);
                Unknown50 = static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(target,
                                                       behaviors::Sky_Dome_Bone_Name()));
                Unknown40 = reinterpret_cast<std::uintptr_t>(target);
                return 0;
            }
        }
    }
    Unknown48 = 0;
    Unknown40 = reinterpret_cast<std::uintptr_t>(target);
    return 0;
}
REIMPL_METHOD(0x14061c9f0, SkyDomeBehaviorClass, Update);

const char* SkyDomeBehaviorClass::Get_Name() {
    return "SkyDomeBehaviorClass";
}
REIMPL_METHOD(0x14061c9d0, SkyDomeBehaviorClass, Get_Name);

void SkyDomeBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
}

void SkyDomeBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
}

namespace behaviors {
const char*& Sky_Dome_Bone_Name() {
    return sky_dome_bone_name;
}

BehaviorClass* Create_Sky_Dome_Behavior() {
    return new SkyDomeBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14061c960, behaviors::Create_Sky_Dome_Behavior);
