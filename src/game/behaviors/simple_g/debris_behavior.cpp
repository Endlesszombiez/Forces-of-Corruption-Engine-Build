#include "game/simulation/random_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_g/debris_behavior.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"

DebrisBehaviorClass::DebrisBehaviorClass() = default;

DebrisBehaviorClass::~DebrisBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14062aba0, DebrisBehaviorClass);

void* DebrisBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14062ac90, DebrisBehaviorClass, Get_Behavior_Interface);

void DebrisBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-calls 0x1403905b0 only for a non-null object.
    if (object != nullptr) {
        gameobject::Create_Debris_Data(object);
    }
}
REIMPL_METHOD(0x14062ac00, DebrisBehaviorClass, Initialize_Object);

const char* DebrisBehaviorClass::Get_Name() {
    return "DebrisBehaviorClass";
}
REIMPL_METHOD(0x14062ac80, DebrisBehaviorClass, Get_Name);

void DebrisBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    // Clears the pointer at +0x10 of the owner's +0x130 object when it is
    // `sender`. No null check on the +0x130 object, as in the original.
    auto* target = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(owner) + 0x130);
    if (*reinterpret_cast<void**>(target + 0x10) == sender) {
        *reinterpret_cast<void**>(target + 0x10) = nullptr;
    }
}
REIMPL_METHOD(0x14062ac60, DebrisBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_Debris_Behavior() {
    return new DebrisBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14062ac10, behaviors::Create_Debris_Behavior);

namespace {
// The owner's frame counter: owner->+0x2b8 -> +0x20 -> int at +0x10.
std::int32_t owner_frame(GameObjectClass* owner) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    return *reinterpret_cast<std::int32_t*>(level2 + 0x10);
}
}  // namespace

// 0x14062aca0. Base attach, then the object's record at +0x130: +0x08 gets a
// random first frame (0 when the roll is below 1) scaled by the global at
// 0x140b0a340 and offset by the owner's frame. Unless object+0x3a0 has bit
// 0x40, the record's +0x10 gets the result of 0x14038d190 (leaf::Query_Object_And_Fill) on
// the data's +0x1ba0 entry, when that entry exists.
void DebrisBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x130);
    auto* data = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0x298);
    const std::int32_t roll = foundation::random_integer(
        engine::simulation::Random_State_Field<std::uint32_t>(), *reinterpret_cast<std::int32_t*>(data + 0x1b90),
        *reinterpret_cast<std::int32_t*>(data + 0x1b94));
    const std::int32_t first_frame =
        roll < 1 ? 0 : roll * *engine::simulation::Synchronizer_Field<std::int32_t,0x20>() + owner_frame(object);
    *reinterpret_cast<std::int32_t*>(record + 0x08) = first_frame;
    const auto flags = *(reinterpret_cast<std::uint8_t*>(object) + 0x3a0);
    if ((flags & 0x40) == 0) {
        void* extra = *reinterpret_cast<void**>(data + 0x1ba0);
        if (extra != nullptr) {
            *reinterpret_cast<void**>(record + 0x10) =
                static_cast<void*>(leaf::Query_Object_And_Fill(object, extra, 0));
        }
    }
}
REIMPL_METHOD(0x14062aca0, DebrisBehaviorClass, Attach_To_Object);

// 0x14062ad30. The base update, then the object's position (+0x78..+0x80, plus
// the data's offsets +0x1b78..+0x1b80) goes to 0x1403a8f90 (not recovered) and
// the second position (+0x84..+0x8c, plus +0x1b84..+0x1b8c) to 0x1403a8710.
// When the data's +0x1b94 is positive and the record at +0x130 has a non-zero
// frame at +0x08 that is not after `frame`, the record's pending object at
// +0x10 is released (0x140391310) and 0x1403a9e30 (not recovered) runs with a
// 1e6f float. The update always returns kUpdateResult.
std::uint32_t DebrisBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    auto* data = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x298);
    auto float_at = [](std::uint8_t* base, std::ptrdiff_t offset) {
        return *reinterpret_cast<float*>(base + offset);
    };
    float first[3] = {
        float_at(object_bytes, 0x78) + float_at(data, 0x1b78),
        float_at(object_bytes, 0x7c) + float_at(data, 0x1b7c),
        float_at(object_bytes, 0x80) + float_at(data, 0x1b80),
    };
    leaf::Set_Position_Refresh(object, first, false);
    float second[3] = {
        float_at(object_bytes, 0x84) + float_at(data, 0x1b84),
        float_at(object_bytes, 0x88) + float_at(data, 0x1b88),
        float_at(object_bytes, 0x8c) + float_at(data, 0x1b8c),
    };
    leaf::Set_Object_Position_Pair(object, second);

    if (*reinterpret_cast<std::int32_t*>(data + 0x1b94) > 0) {
        auto* record = *reinterpret_cast<std::uint8_t**>(object_bytes + 0x130);
        auto* first_frame = reinterpret_cast<std::uint32_t*>(record + 0x08);
        if (*first_frame != 0 && *first_frame <= static_cast<std::uint32_t>(frame)) {
            void* pending = *reinterpret_cast<void**>(record + 0x10);
            if (pending != nullptr) {
                leaf::Destroy_Object_ZI(pending, true);
                *reinterpret_cast<void**>(record + 0x10) = nullptr;
            }
            leaf::Take_Damage_ZT(object, std::uint32_t{1}, 1000000.0f, nullptr,
                               nullptr, nullptr, nullptr, false, false, std::uint32_t{0xffffffff}, std::int32_t{0}, nullptr,
                               false, nullptr);
        }
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x14062ad30, DebrisBehaviorClass, Update);
