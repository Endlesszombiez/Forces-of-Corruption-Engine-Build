#include "game/simulation/random_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/behaviors/simple_i/weapon_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"

#include "game/foundation/random_hash.hpp"
#include "game/foundation/root_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"

namespace {

// Byte-offset access to the owner and its weapon record (owner+0xf0), whose
// types are not recovered yet.
template <class T>
T& field_at(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

// Random state shared by the behavior scheduling (0x140a13e24).

// Float constant (an int32 converted with cvtdq2ps) at 0x140b0a340.
constexpr std::uintptr_t kAttachScaleConstant = 0x140b0a340;

}  // namespace

WeaponBehaviorClass::WeaponBehaviorClass() {
    // Compiler-owned primary,reference and listener tables preserve native lifetime.
}

WeaponBehaviorClass::~WeaponBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140549e20, WeaponBehaviorClass);

void* WeaponBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14054c180, WeaponBehaviorClass, Get_Behavior_Interface);

std::uint32_t WeaponBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet: forwarded, not registered.
    return static_cast<std::uint32_t>(leaf::Update_Firing_Behavior_AAC(this, object, frame));
}

// 0x14054ab00. Does nothing for a null object. Otherwise it fetches the
// owner's weapon record, records this behavior in it when the slot is empty,
// and fills two interface slots (9 and 11) of the object when they are empty.
void WeaponBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Tactical_Combatant_Data(reinterpret_cast<GameObjectClass*>(object));
    void* record = field_at<void*>(object, 0xf0);
    leaf::Compute_Production_Values_RP(object, record);
    if (field_at<void*>(record, 0x80) == nullptr) field_at<void*>(record, 0x80) = this;
    auto* root = reinterpret_cast<IRootClass*>(object);
    if (field_at<void*>(record, 0x78) == nullptr) field_at<void*>(record, 0x78) = root->Get_Interface(9);
    if (field_at<void*>(record, 0x88) == nullptr) field_at<void*>(record, 0x88) = root->Get_Interface(0xb);
}
REIMPL_METHOD(0x14054ab00, WeaponBehaviorClass, Initialize_Object);

const char* WeaponBehaviorClass::Get_Name() {
    return "WeaponBehaviorClass";
}
REIMPL_METHOD(0x14054c170, WeaponBehaviorClass, Get_Name);

// 0x14054c210. Base attach, then the record's scale and random schedule value
// are set from the owner's sub-objects, then 0x14054cb00 runs.
void WeaponBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    void* level = field_at<void*>(object, 0x298);
    void* record = field_at<void*>(object, 0xf0);
    float scale = static_cast<float>(leaf::Float_4E8_Per_Count_158(level, nullptr));
    void* sub = static_cast<void*>(leaf::Entry_Value_At_Or_Null(level, field_at<std::int32_t>(object, 0x324)));
    if (static_cast<bool>(leaf::Front_Entry_Is_Type_3C(level)) && sub != nullptr) {
        scale = static_cast<float>(leaf::Float_4E8_Per_Count_158(sub, nullptr));
        field_at<std::int32_t>(record, 0x28) = field_at<std::int32_t>(sub, 0x4f0);
    } else {
        field_at<std::int32_t>(record, 0x28) = field_at<std::int32_t>(level, 0x4f0);
    }
    const auto max_value = static_cast<std::int64_t>(
        static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * scale);
    field_at<std::int32_t>(record, 0x24) = foundation::random_integer(
        engine::simulation::Random_State_Field<>(), 0, static_cast<std::int32_t>(max_value));
    leaf::Initialize_Muzzle_Resources_WH(this);
}
REIMPL_METHOD(0x14054c210, WeaponBehaviorClass, Attach_To_Object);

void WeaponBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
    // The record is read after the base call, as in the original.
    void* record = field_at<void*>(object, 0xf0);
    field_at<void*>(record, 0x80) = this;
    leaf::Initialize_Muzzle_Resources_WH(this);
}
REIMPL_METHOD(0x14054ceb0, WeaponBehaviorClass, Reattach_To_Object);

// 0x14054abf0. When the record's stored sender matches, either calls virtual
// slot 27 of the record's secondary object with true (tail jump in the
// original), or clears the record's sender state when that object is null.
void WeaponBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    void* record = field_at<void*>(owner, 0xf0);
    if (record == nullptr || field_at<void*>(record, 0x08) != sender) return;
    void* target = field_at<void*>(record, 0x78);
    if (target != nullptr) {
        auto** vtable = *reinterpret_cast<void***>(target);
        reinterpret_cast<void (*)(void*, bool)>(vtable[27])(target, true);
        return;
    }
    field_at<void*>(record, 0x08) = nullptr;
    field_at<void*>(record, 0x10) = nullptr;
    field_at<std::uint8_t>(record, 0xf5) = 0;
    field_at<std::int32_t>(record, 0x18) = 0;
}
REIMPL_METHOD(0x14054abf0, WeaponBehaviorClass, On_Signal_40);

// 0x14054ac30. Base Count_Up, then, when the owner's record points back at
// this behavior, clears the pending flags of each tracked entry and marks the
// entries as updated. The index is a signed char in the original (movsx), so
// entries past 127 wrap in the secondary table lookup.
void WeaponBehaviorClass::Count_Up() {
    BehaviorClass::Count_Up();
    void* record = field_at<void*>(Owner, 0xf0);
    if (record == nullptr || field_at<void*>(record, 0x80) != this) return;
    for (std::int32_t i = 0; i < field_at<std::int32_t>(record, 0xd0); ++i) {
        auto* pending = field_at<std::int32_t*>(record, 0xc8);
        if (pending[i] <= 0) continue;
        pending[i] = 0;
        const std::int32_t id = field_at<std::int32_t*>(record, 0xa8)[static_cast<std::int8_t>(i)];
        void* world = game::Get_Hierarchy_Model(field_at<void*>(Owner, 0x2a0));
        void* entry = static_cast<void*>(leaf::Pair16_Value_At(world, id));
        field_at<std::uint8_t>(entry, 0x30) |= 1;
        if (field_at<std::int8_t>(record, 0xe8) > i) {
            const std::int32_t second = field_at<std::int32_t*>(record, 0xd8)[static_cast<std::int8_t>(i)];
            void* second_entry = static_cast<void*>(leaf::Pair16_Value_At(world, second));
            field_at<std::uint8_t>(second_entry, 0x30) |= 1;
        }
    }
}
REIMPL_METHOD(0x14054ac30, WeaponBehaviorClass, Count_Up);

namespace behaviors {
BehaviorClass* Create_Weapon_Behavior() {
    return new WeaponBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14054aba0, behaviors::Create_Weapon_Behavior);
