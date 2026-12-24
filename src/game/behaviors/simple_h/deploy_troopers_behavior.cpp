#include "game/behaviors/simple_h/deploy_troopers_behavior.hpp"

#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/gameobject/behavior_data.hpp"

#include <cstdint>
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"

namespace {
// The owner's deactivate step, shared by the constructor and Count_Up (the
// same code in both). Owner->+0x1f0 is the ability record; the unit ability
// 0x26 must exist, and the owner's signal listener is reattached when the
// unit is not in the deploying state.
void Deactivate_Deploy_Troopers(GameObjectClass* owner, void* listener) {
    if (owner == nullptr) return;
    void* ability = static_cast<void*>(leaf::Scan_Records_From_Index_Entry(owner, std::int32_t{0x26}));
    leaf::Lock_Current_Orders_ZH(owner, std::int32_t{0});
    if (ability == nullptr) {
        leaf::Log_Warn_Message_Popup("Object is trying to deactivate DEPLOY_TROOPERS behavior but does not have DEPLOY_TROOPERS unit ability!");  // "...does not have DEPLOY_TROOPERS unit ability!"
        return;
    }
    if (!static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(owner, std::int32_t{0x26}, true))) {
        auto* owner_bytes = reinterpret_cast<std::uint8_t*>(owner);
        // owner + 0x38, or null when there is no owner (the original's cmove).
        void* target = owner != nullptr ? owner_bytes + 0x38 : nullptr;
        // The signal generator (0x140058570 returns it); the connect call takes
        // the generator, the target, the listener and the signal id 0x28.
        void* generator = statics::Signal_Generator();
        leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(generator, target, listener, std::int32_t{0x28});
    }
}
}  // namespace

DeployTroopersBehaviorClass::DeployTroopersBehaviorClass() {
    BehaviorClass::Count_Up();
    // The listener is the SignalListenerClass subobject at +0x18.
    Deactivate_Deploy_Troopers(Owner, reinterpret_cast<std::uint8_t*>(this) + 0x18);
}

DeployTroopersBehaviorClass::~DeployTroopersBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14058f480, DeployTroopersBehaviorClass);

void* DeployTroopersBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14058f830, DeployTroopersBehaviorClass, Get_Behavior_Interface);

std::uint32_t DeployTroopersBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet (large); forwards to the original 0x140591a90. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Deployment_AAL(this, object, frame));
}

void DeployTroopersBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-jumps to the data creator 0x140390650 with the object when non-null.
    if (object != nullptr) gameobject::Create_Deploy_Troopers_Data(object);
}
REIMPL_METHOD(0x14058f4e0, DeployTroopersBehaviorClass, Initialize_Object);

const char* DeployTroopersBehaviorClass::Get_Name() {
    return "DeployTroopersBehaviorClass";
}
REIMPL_METHOD(0x14058f820, DeployTroopersBehaviorClass, Get_Name);

void DeployTroopersBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Same body as shared_slots.cpp Shared_Attach_Count_Up (0x14058f870).
    BehaviorClass::Attach_To_Object(object);
    BehaviorClass::Count_Up();
}

void DeployTroopersBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // Only the signal from the object itself is handled; the handler at
    // 0x14058f890 (also called by the Update at 0x140591a90) is not recovered.
    if (owner == reinterpret_cast<GameObjectClass*>(sender)) {
        // Tail jump: rcx, rdx and r8 are passed through unchanged.
        leaf::Clear_Deployment_AAF(this, owner);
    }
}
REIMPL_METHOD(0x14058f5f0, DeployTroopersBehaviorClass, On_Signal_40);

// 0x14058f6a0. Activation. The owner's deploy record (+0x1f0) must exist, the
// owner must pass 0x14039a370 (else a message), have the DeployTroopers unit
// ability 0x26 (else a message), an ability spawned type with a squadron
// entry (+0x960 or +0x980; else a message), and neither 0x14039b000 nor
// 0x14039b950 (true) may hold. If the record's counter at +0x58 is below the
// ability's +0xa0, the record is reset (+0x08 = 1, +0x40 = 0, two vectors
// cleared by 0x14001f910) and the owner is connected to the generator from
// 0x140058570 with the target at owner+0x38 (null without an owner), this
// behavior's listener at +0x18 and signal 0x28 (through 0x140220e90), then the
// base Count_Down runs.
void DeployTroopersBehaviorClass::Count_Down() {
    GameObjectClass* owner = Owner;
    auto* owner_bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* data = *reinterpret_cast<std::uint8_t**>(owner_bytes + 0x1f0);
    if (data == nullptr) return;
    if (!static_cast<bool>(leaf::Byte_D1_Of_Ptr_298_Or_Zero(owner))) {
        leaf::Log_Warn_Message_Popup("Object is trying to activate DeployTroopers behavior but it does not deploy!");
        return;
    }
    void* ability = static_cast<void*>(leaf::Scan_Records_From_Index_Entry(owner, std::int32_t{0x26}));
    if (ability == nullptr) {
        leaf::Log_Warn_Message_Popup("Object is trying to activate DeployTroopers behavior but does not have DeployTroopers unit ability!");
        return;
    }
    auto* spawned = *reinterpret_cast<std::uint8_t**>(static_cast<std::uint8_t*>(ability) + 0x98);
    if (spawned == nullptr) {
        leaf::Log_Warn_Message_Popup("Object is trying to deploy troopers, but does not have a spawned_object_type specified in DeployTroopers unit ability!");
        return;
    }
    if (*reinterpret_cast<std::int32_t*>(spawned + 0x960) == 0 &&
        *reinterpret_cast<std::int32_t*>(spawned + 0x980) == 0) {
        leaf::Log_Warn_Message_Popup("Object is trying to deploy troopers, but the spawned_object_type specified in DeployTroopers unit ability is not a SQUADRON!");
        return;
    }
    if (static_cast<std::uint8_t>(statics::Forward_To_Member_Or_False<0xa8, 0x140556a70>(reinterpret_cast<std::uint8_t*>(owner), 0, 0, 0)) != 0 ||
        static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(owner, std::int32_t{0x26}, true))) {
        return;
    }
    void* ability_again = static_cast<void*>(leaf::Scan_Records_From_Index_Entry(owner, std::int32_t{0x26}));
    if (*reinterpret_cast<std::int32_t*>(data + 0x58) >=
        *reinterpret_cast<std::int32_t*>(static_cast<std::uint8_t*>(ability_again) + 0xa0)) {
        return;
    }
    leaf::Refresh_Object_Then_Forward(owner);
    leaf::Lock_Current_Orders_ZH(owner, true);
    *reinterpret_cast<std::int32_t*>(data + 0x08) = 1;
    *reinterpret_cast<std::int32_t*>(data + 0x40) = 0;
    foundation::free_dynamic_vector_storage(data + 0x10);
    foundation::free_dynamic_vector_storage(data + 0x28);
    std::uint8_t* target = owner != nullptr ? owner_bytes + 0x38 : nullptr;
    void* generator = statics::Signal_Generator();
    leaf::Attach_Signal_If_Present_QP(generator, target, reinterpret_cast<std::uint8_t*>(this) + 0x18,
                       std::int32_t{0x28});
    BehaviorClass::Count_Down();
}
REIMPL_METHOD(0x14058f6a0, DeployTroopersBehaviorClass, Count_Down);

void DeployTroopersBehaviorClass::Count_Up() {
    BehaviorClass::Count_Up();
    Deactivate_Deploy_Troopers(Owner, reinterpret_cast<std::uint8_t*>(this) + 0x18);
}
REIMPL_METHOD(0x14058f600, DeployTroopersBehaviorClass, Count_Up);

namespace behaviors {
BehaviorClass* Create_DeployTroopers_Behavior() {
    return new DeployTroopersBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14058f4f0, behaviors::Create_DeployTroopers_Behavior);
