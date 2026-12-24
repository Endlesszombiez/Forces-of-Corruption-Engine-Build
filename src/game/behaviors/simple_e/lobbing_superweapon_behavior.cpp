#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_e/lobbing_superweapon_behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"

LobbingSuperweaponBehaviorClass::LobbingSuperweaponBehaviorClass() = default;

LobbingSuperweaponBehaviorClass::~LobbingSuperweaponBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1404ea390, LobbingSuperweaponBehaviorClass);

void* LobbingSuperweaponBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404ea590, LobbingSuperweaponBehaviorClass, Get_Behavior_Interface);

// Not recovered: forwards to the original 0x1404ea6f0; not registered.
std::uint32_t LobbingSuperweaponBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    return static_cast<std::uint32_t>(leaf::Update_Special_Weapon_AAH(this, object, frame));
}

const char* LobbingSuperweaponBehaviorClass::Get_Name() {
    return "LobbingSuperweaponBehaviorClass";
}
REIMPL_METHOD(0x1404ea580, LobbingSuperweaponBehaviorClass, Get_Name);

void LobbingSuperweaponBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0x158);
    if (record == nullptr) return;
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* table = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    *reinterpret_cast<std::int32_t*>(record + 0x8) = 0;
    // Time = (int)(0x140373630(comp, 0) * (float)G) + table->+0x10. The 64-bit
    // truncating convert of the original is kept (its low dword is stored).
    auto* component = *reinterpret_cast<void**>(bytes + 0x298);
    const float factor = static_cast<float>(leaf::Float_4E8_Per_Count_158(component, nullptr));
    const float product = factor * static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    *reinterpret_cast<std::int32_t*>(record + 0xc) =
        static_cast<std::int32_t>(static_cast<std::int64_t>(product)) +
        *reinterpret_cast<std::int32_t*>(table + 0x10);
    // Byte at +0x378 other than 0xff: asks the game object (not this behavior)
    // through its vtable slot 2 (Get_Interface) for interface 0x46 and, when it
    // exists, calls 0x14042fb70 on it with 0x2f. The object's type is not
    // declared yet, so the slot is read at run time.
    if (bytes[0x378] != 0xff) {
        auto* vtable = *reinterpret_cast<void***>(bytes);
        auto get_interface = reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2]);
        if (void* interface_object = get_interface(object, 0x46)) {
            leaf::Arm_Modified_Recharge_VV(interface_object, std::int32_t{0x2f});
        }
    }
    leaf::Register_Stacked_Object_ZJ(table, object);
    auto* extra = *reinterpret_cast<std::uint8_t**>(bytes + 0xf0);
    if (extra == nullptr) return;
    *reinterpret_cast<std::int32_t*>(extra + 0x54) = 0;
    *reinterpret_cast<std::uint64_t*>(extra + 0x58) = 0x42340000u;  // 45.0f, upper dword zero
}
REIMPL_METHOD(0x1404ea5a0, LobbingSuperweaponBehaviorClass, Attach_To_Object);

void LobbingSuperweaponBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
    // Passes object->+0x2b8->+0x20 (a pointer value, not a dereference) and the
    // object to 0x14035c520 (tail call in the original; not recovered).
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    void* table = *reinterpret_cast<void**>(level1 + 0x20);
    leaf::Register_Stacked_Object_ZJ(table, object);
}
REIMPL_METHOD(0x1404ea6c0, LobbingSuperweaponBehaviorClass, Reattach_To_Object);

namespace behaviors {
BehaviorClass* Create_LobbingSuperweapon_Behavior() {
    return new LobbingSuperweaponBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404ea520, behaviors::Create_LobbingSuperweapon_Behavior);
