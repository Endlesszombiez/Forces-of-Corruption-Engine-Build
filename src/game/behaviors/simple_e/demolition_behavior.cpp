#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_e/demolition_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"

DemolitionBehaviorClass::DemolitionBehaviorClass() = default;

DemolitionBehaviorClass::~DemolitionBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14063fdf0, DemolitionBehaviorClass);

void* DemolitionBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140640050, DemolitionBehaviorClass, Get_Behavior_Interface);

// 0x1406403f0. Writes record type 2 and the rate (float)(uint32)G1 / (float)(int32)G2
// (G1 = uint32 global at 0x140b0a320, G2 = int32 global at 0x140b0a340; the divisor is
// a runtime value, so it is read at call time). Then calls the 10-argument helper
// 0x1403a92f0(object, 0x2e, 0xffff, false, 0.1f, 1.0f, 0, 0, false, false) and
// 0x14063f060 with (object, 0, 0) and (object, 1, 1). The original always returns true.
bool DemolitionBehaviorClass::Start_Type_2_Phase(GameObjectClass* object, std::uint8_t* record) {
    *reinterpret_cast<std::int32_t*>(record + 0x8) = 2;
    const float rate = static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) /
                       static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    *reinterpret_cast<float*>(record + 0xc) = rate;
    static_cast<bool>(leaf::Change_Object_Animation_YF(object, std::int32_t{0x2e}, std::int32_t{0xffff}, false,
                       0.1f, 1.0f, std::int32_t{0}, std::int32_t{0}, false, false));
    leaf::Count_Selected_Behaviors_PU(object, std::uint8_t{0}, std::uint8_t{0});
    leaf::Count_Selected_Behaviors_PU(object, std::uint8_t{1}, std::uint8_t{1});
    return true;
}
REIMPL_METHOD(0x1406403f0, DemolitionBehaviorClass, Start_Type_2_Phase);

std::uint32_t DemolitionBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0x188);
    if (record == nullptr) return 0x80650001u;  // the only non-standard return
    const std::int32_t type = *reinterpret_cast<std::int32_t*>(record + 0x8);
    if (type == 1) {
        auto* target = *reinterpret_cast<std::uint8_t**>(record + 0x18);
        if (target != nullptr) {
            alignas(16) std::uint8_t buffer[16];
            leaf::Direction_To_Euler_BV(buffer, bytes + 0x78, target + 0x78);
            // Get_Interface(1) on the object (vtable slot 2), then its slot 0x2f0
            // with the buffer. The object type is not declared yet.
            auto* vtable = *reinterpret_cast<void***>(bytes);
            auto get_interface = reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2]);
            if (void* interface_object = get_interface(object, 1)) {
                auto* inner_vtable = *reinterpret_cast<void***>(interface_object);
                auto apply = reinterpret_cast<void (*)(void*, void*)>(inner_vtable[0x2f0 / sizeof(void*)]);
                apply(interface_object, buffer);
            }
            if (static_cast<std::uint8_t>(leaf::Heading_Difference_Within(bytes + 0x84, buffer, 0.1f)) != 1) {
                return kUpdateResult;
            }
        }
        Start_Type_2_Phase(object, record);
    } else if (type == 2) {
        leaf::Update_Spawn_Animation_AAA(this, object, record);
    } else if (type == 3) {
        // 0x140220ed0 on the manager (0x140058570) with object+0x38 and 0x29; then
        // 0x140220eb0 on the manager with the target's +0x38, this+0x18 and 0x28
        // (each pointer is null when its base is null, as in the original); then
        // 0x1405528b0 on the record.
        void* manager = statics::Signal_Generator();
        leaf::Dispatch_Optional_Signal_UB(manager, bytes + 0x38, std::int32_t{0x29}, 0);  // r9 = 0
        auto* target = *reinterpret_cast<std::uint8_t**>(record + 0x18);
        void* arg_c = this != nullptr ? reinterpret_cast<std::uint8_t*>(this) + 0x18 : nullptr;
        void* arg_b = target != nullptr ? target + 0x38 : nullptr;
        void* manager2 = statics::Signal_Generator();
        leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager2, arg_b, arg_c, std::int32_t{0x28});
        leaf::Init_Record_3c_Defaults(record);
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140640060, DemolitionBehaviorClass, Update);

void DemolitionBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object != nullptr) gameobject::Create_Demolition_Data(object);
}
REIMPL_METHOD(0x14063ff70, DemolitionBehaviorClass, Initialize_Object);

const char* DemolitionBehaviorClass::Get_Name() {
    return "DemolitionBehaviorClass";
}
REIMPL_METHOD(0x140640040, DemolitionBehaviorClass, Get_Name);

void DemolitionBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // Clears the owner's record at +0x188 entries that refer to `sender`: +0x18
    // (after the manager at 0x140058570 gets a 0x29 call on owner+0x38) and +0x20.
    if (owner == nullptr) return;
    auto* bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* record = *reinterpret_cast<std::uint8_t**>(bytes + 0x188);
    if (record == nullptr) return;
    if (sender == *reinterpret_cast<void**>(record + 0x18)) {
        void* manager = statics::Signal_Generator();
        leaf::Dispatch_Optional_Signal_UB(manager, bytes + 0x38, std::int32_t{0x29}, 0);  // r9 = 0
        *reinterpret_cast<void**>(record + 0x18) = nullptr;
    }
    if (sender == *reinterpret_cast<void**>(record + 0x20)) {
        *reinterpret_cast<void**>(record + 0x20) = nullptr;
    }
}
REIMPL_METHOD(0x14063ffd0, DemolitionBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_Demolition_Behavior() {
    return new DemolitionBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14063ff80, behaviors::Create_Demolition_Behavior);
