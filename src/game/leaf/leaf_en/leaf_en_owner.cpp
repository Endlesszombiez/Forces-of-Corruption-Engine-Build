#include "leaf_api_en.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group en: owner, child and state routines. Original names are unknown;
// the names describe what each routine does. Each routine reaches its data
// through the link at +0x28 of its first argument (the owner): the owner holds
// a child record at +0x110, a state record at +0x148 and an object at +0x298.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"

namespace leaf_en {
namespace {

struct ChildRecord;
struct StateRecord;

// The owner, reached through LinkedObject::Owner28.
struct Owner {
    std::uint8_t Unknown00[0x78];
    std::uint8_t Sub78[0x8];  // sub-object at +0x78 (size unknown; only its address is used)
    std::uint8_t Unknown80[0x110 - 0x80];
    ChildRecord* Child110;
    std::uint8_t Unknown118[0x148 - 0x118];
    StateRecord* State148;
    std::uint8_t Unknown150[0x298 - 0x150];
    void* Object298;  // passed to collision::Collision_Type_Speed
};
static_assert(offsetof(Owner, Sub78) == 0x78);
static_assert(offsetof(Owner, Child110) == 0x110);
static_assert(offsetof(Owner, State148) == 0x148);
static_assert(offsetof(Owner, Object298) == 0x298);

// The first argument of the routines below: its +0x28 pointer is the owner.
struct LinkedObject {
    std::uint8_t Unknown00[0x28];
    Owner* Owner28;
};
static_assert(offsetof(LinkedObject, Owner28) == 0x28);

// Child record at owner+0x110: a pointer, a float and two 3-float points.
struct ChildRecord {
    std::uint8_t Unknown00[0x30];
    void* Ptr30;
    std::uint8_t Unknown38[0x40 - 0x38];
    float Float40;
    std::uint8_t Unknown44[0xa4 - 0x44];
    float FirstX;   // +0xa4
    float FirstY;   // +0xa8
    float FirstZ;   // +0xac
    float SecondX;  // +0xb0
    float SecondY;  // +0xb4
    float SecondZ;  // +0xb8
};
static_assert(offsetof(ChildRecord, Ptr30) == 0x30);
static_assert(offsetof(ChildRecord, Float40) == 0x40);
static_assert(offsetof(ChildRecord, FirstX) == 0xa4);
static_assert(offsetof(ChildRecord, SecondZ) == 0xb8);

// State record at owner+0x148.
struct StateRecord {
    std::uint8_t Unknown00[0x20];
    std::int32_t Kind20;  // 3 selects the speed-ratio branch
    float Threshold24;
    std::uint8_t Unknown28[0x2c - 0x28];
    float Value2c;
    std::uint8_t Unknown30[0x4c - 0x30];
    std::int32_t TargetId4c;
};
static_assert(offsetof(StateRecord, Kind20) == 0x20);
static_assert(offsetof(StateRecord, Threshold24) == 0x24);
static_assert(offsetof(StateRecord, Value2c) == 0x2c);
static_assert(offsetof(StateRecord, TargetId4c) == 0x4c);

// Object that carries an id at +0x50 (and a second one at +0x58).
struct IdObject {
    std::uint8_t Unknown00[0x50];
    std::int32_t Id50;
    std::uint8_t Unknown54[0x58 - 0x54];
    std::int32_t Id58;
};
static_assert(offsetof(IdObject, Id50) == 0x50);
static_assert(offsetof(IdObject, Id58) == 0x58);

// Output record of Set_Reference_Ids: two ids, a 3-dword vector and a flag.
struct ReferenceOut {
    std::uint8_t Unknown00[0x48];
    std::int32_t Id48;
    std::int32_t Id4c;
    std::int32_t Id50;
    std::int32_t Vec54[3];
    bool Flag60;
};
static_assert(offsetof(ReferenceOut, Id48) == 0x48);
static_assert(offsetof(ReferenceOut, Id4c) == 0x4c);
static_assert(offsetof(ReferenceOut, Id50) == 0x50);
static_assert(offsetof(ReferenceOut, Vec54) == 0x54);
static_assert(offsetof(ReferenceOut, Flag60) == 0x60);

Owner* Owner_Of(void* self) {
    return static_cast<LinkedObject*>(self)->Owner28;
}

// Original name unknown. Returns the float at +0x40 of the owner's child
// record, or 0.0 when the owner has no child record (its +0x110 is null).
float Get_Child_Float40(void* self) {
    const ChildRecord* child = Owner_Of(self)->Child110;
    if (child == nullptr) {
        return 0.0f;
    }
    return child->Float40;
}

// Original name unknown. Returns the pointer at +0x30 of the owner's child
// record, or null when the owner has no child record.
void* Get_Child_Ptr30(void* self) {
    const ChildRecord* child = Owner_Of(self)->Child110;
    if (child == nullptr) {
        return nullptr;
    }
    return child->Ptr30;
}

// Original name unknown. False when the owner has no child record. Otherwise
// the distance between the child's two points is compared with the global
// float at 0x140b16db8: true when it is strictly greater. The distance is
// sqrtf((dx*dx + dy*dy) + dz*dz) through the CRT sqrtf.
bool Child_Pair_Distance_Above_Limit(void* self) {
    const ChildRecord* child = Owner_Of(self)->Child110;
    if (child == nullptr) {
        return false;
    }
    const float dx = child->FirstX - child->SecondX;
    const float dy = child->FirstY - child->SecondY;
    const float dz = child->FirstZ - child->SecondZ;
    const float squared = (dx * dx + dy * dy) + dz * dz;
    const float distance = foundation::Square_Root(squared);
    const float limit = *engine::config::Game_Constants_Field<float,0x15b8>();
    return distance > limit;
}

// Original name unknown. Writes the reference ids of an object pair.
//   out->Id48 = a->Id50.
//   If b is non-null: out->Id4c = b->Id50 and the flag is cleared.
//   Otherwise out->Id4c = 0x3fffff; when vec is non-null the three dwords of
//   vec are copied to out->Vec54 and the flag is set.
//   out->Id50 = fallback, or a->Id58 when fallback is -1.
// Returns at once when a is null, or when both b and vec are null.
void Set_Reference_Ids(void* out_void, const void* a_void, const void* b_void,
                       const std::int32_t* vec, std::int32_t fallback) {
    const auto* a = static_cast<const IdObject*>(a_void);
    const auto* b = static_cast<const IdObject*>(b_void);
    if (a == nullptr) {
        return;
    }
    if (b == nullptr && vec == nullptr) {
        return;
    }
    auto* out = static_cast<ReferenceOut*>(out_void);
    out->Id48 = a->Id50;
    if (b != nullptr) {
        out->Id4c = b->Id50;
        out->Flag60 = false;
    } else {
        out->Id4c = 0x3fffff;
        if (vec != nullptr) {
            out->Vec54[0] = vec[0];
            out->Vec54[1] = vec[1];
            out->Vec54[2] = vec[2];
            out->Flag60 = true;
        }
    }
    out->Id50 = (fallback == -1) ? a->Id58 : fallback;
}

// Original name unknown. Stores the target id of the state record: the
// object's +0x50 id, or 0x3fffff when the object is null.
void Set_State_Target_Id(void* self, const void* object_void) {
    const auto* object = static_cast<const IdObject*>(object_void);
    StateRecord* state = Owner_Of(self)->State148;
    state->TargetId4c = (object != nullptr) ? object->Id50 : 0x3fffff;
}

// Original name unknown. Zeroes the zero-direction result of
// Direction_To_Euler_BV from the owner's sub-object at +0x78 and passes it to
// Set_Object_Position_Pair for the owner. The original zeroes the first qword
// of the result after the direction call and before the position call, so the
// position's x and y are 0.0 whatever the direction call produced. Returns true.
bool Reset_Owner_Position(void* self) {
    Owner* owner = Owner_Of(self);
    const float zero[3] = {0.0f, 0.0f, 0.0f};
    float position[3] = {0.0f, 0.0f, 0.0f};
    leaf::Direction_To_Euler_BV(position, &owner->Sub78, zero);
    position[0] = 0.0f;
    position[1] = 0.0f;
    leaf::Set_Object_Position_Pair(owner, position);
    return true;
}

// Original name unknown. Returns 0.0 unless the state's Kind20 is 3. For
// Kind20 == 3 it returns Value2c / Collision_Type_Speed(object, owner) /
// (float)(int32 global at 0x140b0a340). The state's Value2c is read before
// the speed call, as the original does.
float Get_Owner_Speed_Ratio(void* self) {
    Owner* owner = Owner_Of(self);
    StateRecord* state = owner->State148;
    if (state->Kind20 != 3) {
        return 0.0f;
    }
    const float value = state->Value2c;
    const float speed = collision::Collision_Type_Speed(owner->Object298, owner);
    const float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return value / speed / scale;
}

// Original name unknown. When flag == 1 and the speed (Collision_Type_Speed of
// the owner) is above the state's Threshold24 (read before the call), returns
// false. Otherwise returns whether the state's Kind20 is 3.
bool Owner_Speed_State_Check(void* self, std::uint8_t flag) {
    Owner* owner = Owner_Of(self);
    StateRecord* state = owner->State148;
    if (flag == 1) {
        const float threshold = state->Threshold24;
        const float speed = collision::Collision_Type_Speed(owner->Object298, owner);
        if (speed > threshold) {
            return false;
        }
    }
    return state->Kind20 == 3;
}

}  // namespace
bool Selection_Pair_Distance_Above_Limit(void* self) {
    return Child_Pair_Distance_Above_Limit(self);
}
}  // namespace leaf_en

REIMPL_REPLACE(0x1404051e0, leaf_en::Get_Child_Float40);
REIMPL_REPLACE(0x140405210, leaf_en::Get_Child_Ptr30);
REIMPL_REPLACE(0x140405480, leaf_en::Child_Pair_Distance_Above_Limit);
REIMPL_REPLACE(0x14040a650, leaf_en::Set_Reference_Ids);
REIMPL_REPLACE(0x14042a040, leaf_en::Get_Owner_Speed_Ratio);
REIMPL_REPLACE(0x14042a6d0, leaf_en::Owner_Speed_State_Check);
REIMPL_REPLACE(0x14042b400, leaf_en::Set_State_Target_Id);
REIMPL_REPLACE(0x14042b490, leaf_en::Reset_Owner_Position);
