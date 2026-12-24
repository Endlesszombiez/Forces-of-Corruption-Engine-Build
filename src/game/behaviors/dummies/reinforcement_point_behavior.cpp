#include "game/render/shadow_materials.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/behaviors/dummies/reinforcement_point_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"

ReinforcementPointBehaviorClass::ReinforcementPointBehaviorClass() = default;

void* ReinforcementPointBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1404c2b40, ReinforcementPointBehaviorClass, Get_Behavior_Interface);

namespace {
// Byte-offset access to the owner and its sub-objects, whose types are not
// recovered yet.
template <class T>
T& reinforcement_field(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

// Global owner-id source (0x140a16fd0, read by 0x140294a70) and the
// registry pointer at 0x140b15418.
}  // namespace

// 0x14053d860. Works on the behavior's Owner; the object argument is not read
// by the original. The owner's +0x1a8 link (its +8 field, or 0 without a link)
// decides the branch, and `ok` is 0x14039a230 on the owner for the current
// player, plus either 0x1402f9c30 on the global at 0x140b27f60 or a match of
// the manager's sub-object id against the player. With no link and `ok`, the
// reinforcement state is set up (3.0f and a 0x140427410 lookup). With a link
// and not `ok`, the owner is reset. Always returns kUpdateResult. The base
// Update is not called, as in the original.
std::uint32_t ReinforcementPointBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    (void)object;
    (void)frame;
    void* owner = Owner;
    std::uint8_t* link = reinforcement_field<std::uint8_t*>(owner, 0x1a8);
    const std::int32_t link_id = link != nullptr ? reinforcement_field<std::int32_t>(link, 0x8) : 0;
    const std::int32_t player = static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
    bool ok = false;
    if (static_cast<char>(leaf::Relate_Flag_Owner_Pair_Entry(owner, player, std::int32_t{0})) != 0) {
        if (static_cast<char>(leaf::Factory_0x218_Not_Flagged()) != 0) {
            ok = true;
        } else {
            const std::int32_t current = static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
            void* manager_part = reinforcement_field<void*>(*engine::modes::Manager_Field<void*,0x38>(), 0x30);
            ok = reinforcement_field<std::int32_t>(manager_part, 0x1c) == current;
        }
    }
    if (link_id == 0) {
        if (ok) {
            gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(owner), 5);
            constexpr std::int32_t color[]{0x40000000,0x40000000,0x40000000}; // RGB 2.0f
            gameobject::Set_Light_Effect_Chunk1(reinterpret_cast<GameObjectClass*>(owner),color);
            gameobject::Set_Light_Effect_Float_24(reinterpret_cast<GameObjectClass*>(owner), 3.0f);
            leaf::Ensure_Holder_And_Set_Ratio_Entry(owner);
            void* level = reinforcement_field<void*>(owner, 0x298);
            const std::uint32_t id = static_cast<std::uint32_t>(leaf::Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),
                static_cast<std::uint8_t*>(level) + 0x1e00));
            leaf::Create_Object_Shadow_Blob_UR(owner, id, reinforcement_field<float>(level, 0x1e20));
        }
    } else if (!ok) {
        gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(owner), 0);
        leaf::GameObject_Remove_Mode_Reference_OT(owner);
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x14053d860, ReinforcementPointBehaviorClass, Update);

const char* ReinforcementPointBehaviorClass::Get_Name() {
    return "ReinforcementPointBehaviorClass";
}
REIMPL_METHOD(0x1404c2b60, ReinforcementPointBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Reinforcement_Point_Behavior() {
    return new ReinforcementPointBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1404c2ae0, behaviors::Create_Reinforcement_Point_Behavior);
