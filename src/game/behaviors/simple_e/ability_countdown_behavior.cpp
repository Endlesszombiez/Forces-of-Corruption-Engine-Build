#include "game/production/construction_record.hpp"
#include "game/behaviors/simple_e/ability_countdown_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"

#include <cstddef>
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

namespace {
// The owner's ability state (owner->+0x1e8). Only the fields the update
// touches are named; the offsets are the original's.
constexpr std::int32_t kCountdownCount = 0x4d;  // 77 entries

struct AbilityCountdownState {
    std::uint8_t Header[8];                   // +0x00: not used by the update
    std::int32_t Timer[kCountdownCount];      // +0x08: countdown per entry
    std::int32_t Maximum[kCountdownCount];    // +0x13c: rearm value per entry
    std::uint8_t Paused[kCountdownCount];     // +0x270: nonzero = counting up
    std::uint8_t Padding[3];                  // +0x2bd
    std::int32_t LastFrame;                   // +0x2c0
};

static_assert(offsetof(AbilityCountdownState, Timer) == 0x08);
static_assert(offsetof(AbilityCountdownState, Maximum) == 0x13c);
static_assert(offsetof(AbilityCountdownState, Paused) == 0x270);
static_assert(offsetof(AbilityCountdownState, LastFrame) == 0x2c0);

AbilityCountdownState* State_Of(GameObjectClass* object) {
    if (object == nullptr) return nullptr;
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    return *reinterpret_cast<AbilityCountdownState**>(bytes + 0x1e8);
}

// The owner's frame counter: owner->+0x2b8 -> +0x20 -> int at +0x10.
std::int32_t owner_frame(GameObjectClass* owner) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(owner);
    auto* level1 = *reinterpret_cast<std::uint8_t**>(bytes + 0x2b8);
    auto* level2 = *reinterpret_cast<std::uint8_t**>(level1 + 0x20);
    return *reinterpret_cast<std::int32_t*>(level2 + 0x10);
}

// Layout of the event the countdown sends when an entry reaches zero: a
// vtable (0x140866188, AbilitySignalDataClass) and the entry index.
struct AbilitySignalData {
    std::uintptr_t Vtable;
    std::int32_t Index;
};
static_assert(sizeof(AbilitySignalData)==0x10 && offsetof(AbilitySignalData,Index)==8);
}  // namespace

AbilityCountdownBehaviorClass::AbilityCountdownBehaviorClass() {
    // Retain the compiler-owned primary, reference and listener tables.
}

AbilityCountdownBehaviorClass::~AbilityCountdownBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x14042f2c0, AbilityCountdownBehaviorClass);

void* AbilityCountdownBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x14042f750, AbilityCountdownBehaviorClass, Get_Behavior_Interface);

std::uint32_t AbilityCountdownBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    auto* state = State_Of(object);
    if (state == nullptr) return kUpdateResult;

    // Elapsed frames since the last update, applied to every entry.
    const std::int32_t elapsed = frame - state->LastFrame;
    for (std::int32_t i = 0; i < kCountdownCount; ++i) {
        std::int32_t& timer = state->Timer[i];
        if (state->Paused[i] == 0) {
            // Counting down; an entry that hits zero fires its signal once
            // (only if the owner's check 0x14039b480 passes).
            if (timer > 0) {
                timer -= elapsed;
                if (timer < 1) timer = 0;
                if (timer == 0 &&
                    static_cast<bool>(leaf::Can_Perform_Object_Action_VN(Owner, i, true, true))) {
                    void* generator = statics::Signal_Generator();
                    // owner + 0x38, or null when there is no owner.
                    auto* sender = Owner != nullptr
                                       ? reinterpret_cast<std::uint8_t*>(Owner) + 0x38
                                       : nullptr;
                    // The synchronous signal borrows this native payload.
                    AbilitySignalData data;engine::production::Install_Ability_Signal_Table(&data);data.Index=i;
                    leaf::Dispatch_Optional_Signal_UB(generator, sender, 0x2c, reinterpret_cast<std::uintptr_t>(&data));
                }
            }
        } else {
            // Counting up toward the maximum; at the maximum, 0x14042f460 runs.
            const std::int32_t maximum = state->Maximum[i];
            if (timer < maximum) {
                const std::int32_t sum = timer + elapsed;
                timer = sum < maximum ? sum : maximum;
            }
            if (timer == maximum) leaf::Trigger_Ability_Command_AAE(this, i);
        }
    }
    state->LastFrame = frame;
    return kUpdateResult;
}
REIMPL_METHOD(0x14042f910, AbilityCountdownBehaviorClass, Update);

void AbilityCountdownBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Ability_Countdown_Data(object);
    if (auto* state = State_Of(object)) state->LastFrame = owner_frame(object);
}
REIMPL_METHOD(0x14042f600, AbilityCountdownBehaviorClass, Initialize_Object);

const char* AbilityCountdownBehaviorClass::Get_Name() {
    return "AbilityCountdownBehaviorClass";
}
REIMPL_METHOD(0x14042f690, AbilityCountdownBehaviorClass, Get_Name);

void AbilityCountdownBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    if (auto* state = State_Of(object)) state->LastFrame = owner_frame(object);
}
REIMPL_METHOD(0x14042f760, AbilityCountdownBehaviorClass, Attach_To_Object);

namespace behaviors {
BehaviorClass* Create_AbilityCountdown_Behavior() {
    return new AbilityCountdownBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x14042f640, behaviors::Create_AbilityCountdown_Behavior);
