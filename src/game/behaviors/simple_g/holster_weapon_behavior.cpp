#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/behaviors/simple_g/holster_weapon_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_d/go_d.hpp"

#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"

HolsterWeaponBehaviorClass::HolsterWeaponBehaviorClass() {
    // Factory order: +0x40 = -1, then +0x44..+0x50 zeroed.
    Unknown40 = -1;
    Unknown44 = 0;
    Unknown48 = 0;
    Unknown4C = 0;
    Unknown50 = false;
}

HolsterWeaponBehaviorClass::~HolsterWeaponBehaviorClass() {
    // Empty in the original; the deleting form frees 0x58 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1406350b0, HolsterWeaponBehaviorClass);

void* HolsterWeaponBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1406355b0, HolsterWeaponBehaviorClass, Get_Behavior_Interface);

const char* HolsterWeaponBehaviorClass::Get_Name() {
    return "HolsterWeaponBehaviorClass";
}
REIMPL_METHOD(0x1406355a0, HolsterWeaponBehaviorClass, Get_Name);

// 0x1406355c0. Base attach. With the object's link at +0x2a0 and its world
// (0x1402648b0), +0x40 becomes the id 0x14012d2a0 finds for the name at data
// +0x2298 (std::string; data is the object's +0x298 record), or -1 when that
// id is negative. When +0x40 is not negative and the link has a world, the
// world registers the id (0x14012d430) and gets a 3x4 transform with
// translation (x1, x2, x3) taken from the data floats at +0x22c4..+0x22cc, via
// 0x14012d480 (not recovered). Then 0x140392410 runs with 0.0f and the flag at
// +0x50 is cleared. The translation sums keep the original's operation order
// (the x * 0.0f terms are kept, as they can differ for infinities or NaN).
void HolsterWeaponBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    BehaviorClass::Attach_To_Object(object);
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    void* link = *reinterpret_cast<void**>(object_bytes + 0x2a0);
    if (link != nullptr) {
        void* world = game::Get_Hierarchy_Model( link);
        if (world != nullptr) {
            auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
            const char* name = reinterpret_cast<std::string*>(data + 0x2298)->c_str();
            Unknown40 = static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(world, name));
            if (Unknown40 < 0) Unknown40 = -1;
        }
    }
    link = *reinterpret_cast<void**>(object_bytes + 0x2a0);
    if (Unknown40 >= 0 && link != nullptr) {
        void* world = game::Get_Hierarchy_Model( link);
        if (world != nullptr) {
            auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
            const float a = *reinterpret_cast<float*>(data + 0x22c8);
            const float b = *reinterpret_cast<float*>(data + 0x22c4);
            const float c = *reinterpret_cast<float*>(data + 0x22cc);
            const float zero = 0.0f;
            const float x1 = (((a * zero) + b) + (c * zero)) + zero;
            const float x2 = (((b * zero) + a) + (c * zero)) + zero;
            const float x3 = (((a * zero) + (b * zero)) + c) + zero;
            float matrix[12] = {1.0f, 0.0f, 0.0f, x1, 0.0f, 1.0f, 0.0f, x2, 0.0f, 0.0f, 1.0f, x3};
            leaf::Set_Bit1_Of_Byte_At(world, Unknown40, true);
            leaf::Store_Record_And_Set_Flag20(world, Unknown40, matrix);
            leaf::Stop_Object_State_Sounds_BT(object, 0.0f);
            Unknown50 = false;
        }
    }
}
REIMPL_METHOD(0x1406355c0, HolsterWeaponBehaviorClass, Attach_To_Object);

// 0x140635750. Runs the base update and 0x140635950 (not recovered) first. Only
// frames divisible by 15 go on; the update returns 0 (not kUpdateResult) on
// every path. The state flag (a bool stored at +0x50) is computed from the
// owner's checks (0x1403956a0 and 0x140397a40 with a null pointer, the link at
// +0x100 with its +0x2cc count, a kind test, and the owner's +0x3b4 byte) or
// set to true when those checks fail (and +0x4c takes the frame). A change of
// that state goes through 0x14027c9a0 (not recovered, a float input) and
// 0x1402d5320 (not recovered). A null DAT_140b15418 global reads as 0 here,
// which the original does not guarantee (it reuses the previous register).
std::uint32_t HolsterWeaponBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    leaf::Update_Holster_Weapon_Transform_CJ(this, object);
    const auto frame_bits = static_cast<std::uint32_t>(frame);
    if (frame_bits % 15u != 0u) return 0;

    auto* global = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    const std::int32_t player_word =
        global == nullptr ? 0 : *reinterpret_cast<std::int32_t*>(global + 0x10);
    bool state = false;
    if (object != nullptr) {
        auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
        auto* link = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x100);
        const std::int32_t kind = gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object));
        void* lookup = static_cast<void*>(leaf::Find_Attached_Target_BQ(object, nullptr));
        // The original compares the link's count with the low word of
        // `lookup`, which is zero on this path.
        if (lookup == nullptr && (link == nullptr || *reinterpret_cast<std::int32_t*>(link + 0x2cc) <= 0) &&
            kind != 5 && kind != 0x68 && *(object_bytes + 0x3b4) != 1) {
            if (!Unknown50) {
                state = false;
            } else {
                auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
                const float rate = *reinterpret_cast<float*>(data + 0x22d4);
                const std::int32_t roll =
                    static_cast<std::int32_t>(leaf::Round_Scaled_Count_SG(engine::simulation::Synchronizer_Field<void,0x0>(), rate));
                state = frame_bits < static_cast<std::uint32_t>(roll) + static_cast<std::uint32_t>(Unknown4C);
            }
        } else {
            Unknown4C = frame;
            state = true;
        }
    }

    if (state != Unknown50 && Unknown40 >= 0) {
        if (!state) {
            if (object != nullptr) {
                auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
                auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
                Unknown44 = player_word;
                const float rate = *reinterpret_cast<float*>(data + 0x22d0);
                Unknown48 = static_cast<std::int32_t>(
                    static_cast<std::uint32_t>(static_cast<std::int32_t>(leaf::Round_Scaled_Count_SG(engine::simulation::Synchronizer_Field<void,0x0>(), rate))) +
                    static_cast<std::uint32_t>(Unknown44));
                leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), *reinterpret_cast<void**>(data + 0x1500),
                                   object, 0.0f, false);
                Unknown50 = false;
                if (*(data + 0xe2) == 1) {
                    leaf::Stop_Object_State_Sounds_BT(object, -1.0f);
                }
            }
        } else if (object != nullptr) {
            auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
            auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
            Unknown44 = player_word;
            const float rate = *reinterpret_cast<float*>(data + 0x22d0);
            Unknown48 = static_cast<std::int32_t>(
                    static_cast<std::uint32_t>(static_cast<std::int32_t>(leaf::Round_Scaled_Count_SG(engine::simulation::Synchronizer_Field<void,0x0>(), rate))) +
                    static_cast<std::uint32_t>(Unknown44));
            leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), *reinterpret_cast<void**>(data + 0x14f0),
                               object, 0.0f, false);
            Unknown50 = true;
        }
    }
    return 0;
}
REIMPL_METHOD(0x140635750, HolsterWeaponBehaviorClass, Update);

namespace behaviors {
BehaviorClass* Create_HolsterWeapon_Behavior() {
    return new HolsterWeaponBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140635110, behaviors::Create_HolsterWeapon_Behavior);
