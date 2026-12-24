#include "game/audio/sfx_manager.hpp"
#include "game/behaviors/simple_f/self_destruct_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"

SelfDestructBehaviorClass::SelfDestructBehaviorClass() {
    // Retain compiler-owned primary/refcount/listener tables.
}

SelfDestructBehaviorClass::~SelfDestructBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140630690, SelfDestructBehaviorClass);

std::uint32_t SelfDestructBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // Owner->Get_Interface(0x46), then a helper test (0x14042f7a0) on that interface.
    void* interface46 = reinterpret_cast<IRootClass*>(Owner)->Get_Interface(0x46);
    if (interface46 != nullptr &&
        static_cast<bool>(leaf::Slot_Flag_Clear_Or_Value_Ordered(interface46, std::int32_t{0x27}))) {
        Count_Up();
        // Two calls into unrecovered helpers with a zeroed 12-byte out-struct.
        struct {
            std::uint64_t value;
            std::uint32_t extra;
        } out{};
        leaf::Spawn_Ability_Object_ZI(object, std::int32_t{0x27}, true, reinterpret_cast<const float*>(&out),
                           std::int32_t{0x3fffff});
        auto* bytes = reinterpret_cast<std::uint8_t*>(object);
        leaf::Kill_Object_ZI(object, std::int32_t{1}, object, object,
                           std::int32_t{-1}, *reinterpret_cast<std::int32_t*>(bytes + 0x58));
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140630c20, SelfDestructBehaviorClass, Update);

void* SelfDestructBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140630c10, SelfDestructBehaviorClass, Get_Behavior_Interface);

const char* SelfDestructBehaviorClass::Get_Name() {
    return "SelfDestructBehaviorClass";
}
REIMPL_METHOD(0x140630c00, SelfDestructBehaviorClass, Get_Name);

void SelfDestructBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    Count_Up();
}

void SelfDestructBehaviorClass::Count_Down() {
    // Existing native owner for 0x140630950; its active path has further dependencies.
    leaf::Activate_Self_Destruct_AAH(this);
}

void SelfDestructBehaviorClass::Count_Up() {
    // Owner-driven self destruct step. Early returns skip the final
    // BehaviorClass::Count_Up exactly as the original does (its ret paths
    // jump over the call at 0x1404c30b0). The owner's +0x28 is re-read after
    // each call, as the original does.
    if (Owner != nullptr && static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(Owner, std::int32_t{0x27}, true))) {
        leaf::Lock_Current_Orders_ZH(Owner, std::int32_t{0});
        auto* record = static_cast<std::uint8_t*>(leaf::Scan_Records_From_Index_Entry(Owner, std::int32_t{0x27}));
        if (record == nullptr) return;
        void* interface_object = Get_Interface(0x46);
        if (interface_object == nullptr) return;
        gameobject::Set_Light_Effect_State(Owner, 1);
        gameobject::Set_Light_Effect_Chunk1(
            Owner, reinterpret_cast<const std::int32_t*>(
                       *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(Owner) + 0x1a8) + 0xc));
        const float fraction = static_cast<float>(leaf::Ability_Recharge_Fraction_Remaining(interface_object, std::int32_t{0x27}));
        const float amount =
            (1.0f - fraction) * *reinterpret_cast<float*>(record + 0x28);
        gameobject::Set_Light_Effect_Float_24(Owner, amount);
        leaf::Ensure_Holder_And_Set_Ratio_Entry(Owner);
        auto* component = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(Owner) + 0x298);
        leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(),
                           *reinterpret_cast<void**>(component + 0x1300), Owner,
                           1.0f);
    }
    BehaviorClass::Count_Up();
}
REIMPL_METHOD(0x140630840, SelfDestructBehaviorClass, Count_Up);

namespace behaviors {
BehaviorClass* Create_SelfDestruct_Behavior() {
    auto* behavior = new SelfDestructBehaviorClass();
    // The original then reads the owner (+0x28), which the base constructor has
    // just set to null, so its owner branch never runs and is not reproduced.
    // The remaining step is BehaviorClass::Count_Up (0x1404c30b0).
    behavior->BehaviorClass::Count_Up();
    return behavior;
}
}  // namespace behaviors
REIMPL_REPLACE(0x1406306f0, behaviors::Create_SelfDestruct_Behavior);
