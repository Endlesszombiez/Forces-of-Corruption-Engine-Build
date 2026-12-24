#include "game/config/game_constants.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/behaviors/simple_h/shield_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"

ShieldBehaviorClass::ShieldBehaviorClass() {
    // Retain compiler-owned primary, reference and listener tables.
}

ShieldBehaviorClass::~ShieldBehaviorClass() {
    // Empty in the original; the deleting form frees 0x48 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140549130, ShieldBehaviorClass);

void* ShieldBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140549500, ShieldBehaviorClass, Get_Behavior_Interface);

std::int32_t ShieldBehaviorClass::Get_Update_Period() {
    // Scale is collision::Object_Behavior_Factor(owner, 3) (0x140398010), or the
    // constant at 0x1407ffaf8 (1.0) without an owner. The float operations
    // keep the original's order: (float)k0 * (scale * k1) + k2, truncated.
    float scale = 1.0f;
    if (Owner != nullptr) {
        scale = collision::Object_Behavior_Factor(Owner, std::uint32_t{3});
    }
    const float base = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const float product = base * (scale * *engine::config::Game_Constants_Field<float,0x354>());
    return static_cast<std::int32_t>(product + 0.5f);
}
REIMPL_METHOD(0x1405494b0, ShieldBehaviorClass, Get_Update_Period);

std::uint32_t ShieldBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Delegate to the recovered native 0x1405495e0 implementation.
    return static_cast<std::uint32_t>(leaf::Update_Ion_Storm_ZZ(this, object, frame));
}

void ShieldBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    // Native 0x140390fc0 creates the tactical data on the object first.
    gameobject::Create_Tactical_Combatant_Data(reinterpret_cast<GameObjectClass*>(object));
    // The record at object+0xf0 and the object's +0x298 data are both needed.
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xf0);
    if (record == nullptr) return;
    void* owner_data = *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(object) + 0x298);
    if (owner_data == nullptr) return;
    // 0x1403725f0 returns a float (xmm0), which is passed on as the third
    // argument of 0x140549810 (xmm2).
    const float factor = static_cast<float>(leaf::Modified_Player_Value_RH(owner_data, nullptr));
    leaf::Set_Shield_Amount_ZH(this, object, factor);
    // The record's byte at +0x131 is cleared after that call.
    record[0x131] = 0;
}
REIMPL_METHOD(0x140549190, ShieldBehaviorClass, Initialize_Object);

const char* ShieldBehaviorClass::Get_Name() {
    return "ShieldBehaviorClass";
}
REIMPL_METHOD(0x140549480, ShieldBehaviorClass, Get_Name);

namespace behaviors {
// 0x140549cd0: the tail shared by the shield's Attach and Reattach. The first
// argument (rcx) is not used by the original. When the object's shield record
// (+0xf0) has a positive float at +0xfc and neither 0x140380ad0 nor 0x140380b70
// (not recovered) reports it, the flag is 2, else 0. That flag is stored in
// the entry of the object's +0x2a0 link (id at +0xa8) in the world from
// 0x1402648b0; nothing happens without the link, a valid id, or an entry.
void Refresh_Shield_Record(void* unused, GameObjectClass* object) {
    (void)unused;
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xf0);
    if (record == nullptr) return;
    bool active = *reinterpret_cast<float*>(record + 0xfc) > 0.0f;
    if (active && (static_cast<bool>(leaf::Ratio_108_Below_Limit(record)) || static_cast<bool>(leaf::Ratio_100_Below_Limit(record)))) {
        active = false;
    }
    auto* link = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x2a0);
    if (link == nullptr) return;
    const std::int32_t id = *reinterpret_cast<std::int32_t*>(link + 0xa8);
    if (id == -1) return;
    void* world = game::Get_Hierarchy_Model( link);
    if (world == nullptr) return;
    auto* entry = static_cast<std::uint8_t*>(leaf::Pair16_Value_At(world, id));
    if (entry == nullptr) return;
    *reinterpret_cast<std::uint32_t*>(entry + 0xc0) = active ? 2u : 0u;
}
REIMPL_REPLACE(0x140549cd0, behaviors::Refresh_Shield_Record);
}  // namespace behaviors

void ShieldBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    Field40 = 0;
    behaviors::Refresh_Shield_Record(this, object);
}
REIMPL_METHOD(0x140549510, ShieldBehaviorClass, Attach_To_Object);

void ShieldBehaviorClass::Reattach_To_Object(GameObjectClass* object) {
    BehaviorClass::Reattach_To_Object(object);
    behaviors::Refresh_Shield_Record(this, object);
}
REIMPL_METHOD(0x1405495b0, ShieldBehaviorClass, Reattach_To_Object);

namespace behaviors {
BehaviorClass* Create_Shield_Behavior() {
    return new ShieldBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140549200, behaviors::Create_Shield_Behavior);
