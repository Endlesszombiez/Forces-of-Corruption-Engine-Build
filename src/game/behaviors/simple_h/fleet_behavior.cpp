#include "game/behaviors/simple_h/fleet_behavior.hpp"

#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"

#include <array>
#include <cstring>

FleetBehaviorClass::FleetBehaviorClass() {
    // Keep the compiler RTTI prefix and the 23 matching primary slots. These
    // three recovered slots take arguments absent from the shared base ABI.
    // Reference/listener tables (including deleting thunks) remain compiler-owned.
    const std::uintptr_t* compiler_table;
    std::memcpy(&compiler_table, this, sizeof(compiler_table));
    static const auto primary = [compiler_table] {
        std::array<std::uintptr_t, 27> table;
        std::memcpy(table.data(), compiler_table - 1, sizeof(table));
        table[1 + 15] = reinterpret_cast<std::uintptr_t>(&leaf::FleetBehaviorClass_Clear_RB);
        table[1 + 16] = reinterpret_cast<std::uintptr_t>(&leaf::Remove_Fleet_Target_AAI);
        table[1 + 20] = reinterpret_cast<std::uintptr_t>(&leaf::FleetBehaviorClass_Check_Proximity_OC);
        return table;
    }();
    const auto* table = primary.data() + 1;
    std::memcpy(this, &table, sizeof(table));
}

FleetBehaviorClass::~FleetBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140430940, FleetBehaviorClass);

void* FleetBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140432c70, FleetBehaviorClass, Get_Behavior_Interface);

std::uint32_t FleetBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Existing native tether-model provider (0x1404352f0); not registered here.
    return static_cast<std::uint32_t>(leaf::Update_Tether_Model_WT(this, object, frame));
}

void FleetBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-jumps to the data creator 0x140390790 with the object when non-null.
    if (object != nullptr) gameobject::Create_Fleet_Data(object);
}
REIMPL_METHOD(0x140431800, FleetBehaviorClass, Initialize_Object);

const char* FleetBehaviorClass::Get_Name() {
    return "FleetBehaviorClass";
}
REIMPL_METHOD(0x140432700, FleetBehaviorClass, Get_Name);

void FleetBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Same body as shared_slots.cpp Shared_Attach (0x140401da0).
    BehaviorClass::Attach_To_Object(object);
}

namespace behaviors {
BehaviorClass* Create_Fleet_Behavior() {
    return new FleetBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140431810, behaviors::Create_Fleet_Behavior);
