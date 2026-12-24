#include "game/foundation/named_reference_registry.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstring>
#include <new>
#include <string>
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"

namespace {
// Original track/key names unknown. Position and Euler rotation keys live
// in distinct DynamicVectorClass instances.
struct SplineKey {
    float Value[3];
    float Tangent[3];
    std::uint8_t Unknown18[0x38 - 0x18];
    float TangentScale;
    std::uint8_t Unknown3c[0x54 - 0x3c];
};
static_assert(sizeof(SplineKey) == 0x54);
static_assert(offsetof(SplineKey, Tangent) == 0xc);
static_assert(offsetof(SplineKey, TangentScale) == 0x38);
struct SplineTrack {
    DynamicVectorClass<SplineKey> Positions;
    DynamicVectorClass<SplineKey> Rotations;
};
static_assert(offsetof(SplineTrack, Rotations) == 0x18);

void Recompute_Tangents(DynamicVectorClass<SplineKey>& keys) {
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(keys.ActiveCount) - 1u);
    if (last <= 0) return;
    auto& first = keys.Vector[0];
    const float first_scale = first.TangentScale;
    first.Tangent[2] = (keys.Vector[1].Value[2] - first.Value[2]) * first_scale;
    first.Tangent[1] = (keys.Vector[1].Value[1] - first.Value[1]) * first_scale;
    first.Tangent[0] = (keys.Vector[1].Value[0] - first.Value[0]) * first_scale;
    auto& end = keys.Vector[last];
    const float end_scale = end.TangentScale;
    end.Tangent[2] = (end.Value[2] - keys.Vector[last - 1].Value[2]) * end_scale;
    end.Tangent[1] = (end.Value[1] - keys.Vector[last - 1].Value[1]) * end_scale;
    end.Tangent[0] = (end.Value[0] - keys.Vector[last - 1].Value[0]) * end_scale;
    // The original unrolls four interior keys at a time. Neighboring
    // tangents are never inputs, so a sequential loop is equivalent.
    for (std::int64_t i = 1; i < last; ++i) {
        auto& key = keys.Vector[i];
        const float scale = key.TangentScale;
        key.Tangent[0] = (keys.Vector[i + 1].Value[0] - keys.Vector[i - 1].Value[0]) * scale;
        key.Tangent[1] = (keys.Vector[i + 1].Value[1] - keys.Vector[i - 1].Value[1]) * scale;
        key.Tangent[2] = (keys.Vector[i + 1].Value[2] - keys.Vector[i - 1].Value[2]) * scale;
    }
}

// Registry RTTI identifies these reference classes. They have no vptr:
// a native std::string is followed by the resolved event pointer.
struct NamedEventReference {
    std::string Name;
    void* Event;
};
static_assert(sizeof(NamedEventReference) == 0x28);
static_assert(offsetof(NamedEventReference, Event) == 0x20);

struct EffectLightState { void* VTable; std::int32_t State; };
struct EffectTarget {
    std::uint8_t Unknown00[0x1a8];
    EffectLightState* Light;
};
struct EffectSound { std::uint8_t Unknown00[0x2a]; std::uint8_t Global; };
struct EffectConfiguration {
    std::uint8_t Unknown00[0xb0];
    std::int32_t Enabled;
    std::int32_t LightChunk1[3];
    std::uint32_t LightChunk2[3];
    float Intensity;
    std::int32_t LightMode;
    std::uint8_t Unknownd4[0x100 - 0xd4];
    void* FirstVisual;
    std::uint8_t FirstVisualOptions[0x20];
    void* SecondVisual;
    std::uint8_t SecondVisualOptions[0x18];
    EffectSound* FirstSound;
    std::uint8_t Unknown150[8];
    EffectSound* SecondSound;
};
static_assert(offsetof(EffectTarget, Light) == 0x1a8);
static_assert(offsetof(EffectLightState, State) == 8);
static_assert(offsetof(EffectSound, Global) == 0x2a);
static_assert(offsetof(EffectConfiguration, Enabled) == 0xb0);
static_assert(offsetof(EffectConfiguration, LightChunk1) == 0xb4);
static_assert(offsetof(EffectConfiguration, LightChunk2) == 0xc0);
static_assert(offsetof(EffectConfiguration, Intensity) == 0xcc);
static_assert(offsetof(EffectConfiguration, LightMode) == 0xd0);
static_assert(offsetof(EffectConfiguration, FirstVisual) == 0x100);
static_assert(offsetof(EffectConfiguration, FirstVisualOptions) == 0x108);
static_assert(offsetof(EffectConfiguration, SecondVisual) == 0x128);
static_assert(offsetof(EffectConfiguration, SecondVisualOptions) == 0x130);
static_assert(offsetof(EffectConfiguration, FirstSound) == 0x148);
static_assert(offsetof(EffectConfiguration, SecondSound) == 0x158);

bool Play_Effect_Sound(EffectSound* sound, void* object) {
    if (!sound) return false;
    auto* manager = audio::Primary_Sound_Manager_Field<void,0x0>();
    if (sound->Global == 1)
        return static_cast<std::int32_t>(leaf::Play_SFX_XT(manager, sound, 0.0f,
                                         std::uint32_t{0}, std::int32_t{0})) != -1;
    return static_cast<std::int32_t>(leaf::Play_Object_SFX_XJ(manager, sound, object, 0.0f,
                                     std::uint8_t{0})) != -1;
}

struct ProjectileType {
    std::uint8_t Unknown00[0x4a];
    std::uint8_t TryLowerSpeeds;
    std::uint8_t Unknown4b[0x1e80 - 0x4b];
    float Gravity;
    float GravityScale;
    std::uint8_t Unknown1e88[0x1fe8 - 0x1e88];
    std::int32_t Trajectory;
};
static_assert(offsetof(ProjectileType, TryLowerSpeeds) == 0x4a);
static_assert(offsetof(ProjectileType, Gravity) == 0x1e80);
static_assert(offsetof(ProjectileType, GravityScale) == 0x1e84);
static_assert(offsetof(ProjectileType, Trajectory) == 0x1fe8);

struct MovementData {
    std::uint8_t Unknown00[0x15c];
    float TurnOffset;
};
struct MovingObject {
    std::uint8_t Unknown00[0x84];
    float Orientation[3];
    std::uint8_t Unknown90[0x18];
    MovementData* Movement;
};
struct MovementInterface {
    std::uint8_t Unknown00[0x28];
    MovingObject* Owner;
};
struct PathState {
    std::uint8_t Unknown00[0x18];
    std::uint8_t Entries[0x55];
    std::uint8_t HasDirection;
};
static_assert(offsetof(MovementData, TurnOffset) == 0x15c);
static_assert(offsetof(MovingObject, Orientation) == 0x84);
static_assert(offsetof(MovingObject, Movement) == 0xa8);
static_assert(offsetof(MovementInterface, Owner) == 0x28);
static_assert(offsetof(PathState, Entries) == 0x18);
static_assert(offsetof(PathState, HasDirection) == 0x6d);

float* Copy_Orientation(MovingObject* object, float* result) {
    result[0] = object->Orientation[0];
    result[1] = object->Orientation[1];
    result[2] = object->Orientation[2];
    return result;
}


}

namespace leaf {
bool Remove_String_Vector_Entry_CG(void* vector, std::int32_t index) {
    auto& strings = *static_cast<DynamicVectorClass<std::string>*>(vector);
    if (index < 0 || index >= strings.ActiveCount) return false;
    const auto remaining = strings.ActiveCount - index - 1;
    if (remaining) {
        if (strings.IsAllocated) {
            // Heap-backed vectors relocate complete string records. The
            // trailing duplicate remains outside ActiveCount.
            std::memmove(strings.Vector + index, strings.Vector + index + 1,
                         static_cast<std::size_t>(remaining) * sizeof(std::string));
        } else {
            for (std::int32_t i = index; i < strings.ActiveCount - 1; ++i)
                strings.Vector[i] = strings.Vector[i + 1];
        }
    }
    --strings.ActiveCount;
    return true;
}
REIMPL_REPLACE(0x140446780, Remove_String_Vector_Entry_CG);

void Recompute_Position_Tangents_CG(void* track) {
    Recompute_Tangents(static_cast<SplineTrack*>(track)->Positions);
}
REIMPL_REPLACE(0x140499ef0, Recompute_Position_Tangents_CG);
void Recompute_Rotation_Tangents_CG(void* track) {
    Recompute_Tangents(static_cast<SplineTrack*>(track)->Rotations);
}
REIMPL_REPLACE(0x14049a1d0, Recompute_Rotation_Tangents_CG);

void* Construct_Music_Event_Reference_CG(void* self) {
    return audio::Construct_Music_Reference(self);
}
REIMPL_REPLACE(0x1404c3b10, Construct_Music_Event_Reference_CG);
void* Construct_Speech_Event_Reference_CG(void* self) {
    return foundation::Construct_Named_Reference(self,foundation::Named_Reference_Kind::Speech);
}
REIMPL_REPLACE(0x1404c41c0, Construct_Speech_Event_Reference_CG);

std::uint8_t Apply_Effect_To_Two_Objects_CG(void* self, void* first, void* second) {
    auto* effect = static_cast<EffectConfiguration*>(self);
    std::uint8_t result = 0;
    if (first) {
        auto* light = effect->Enabled ? static_cast<EffectTarget*>(first)->Light : nullptr;
        if (effect->Enabled && (!light || !light->State)) {
            auto* object = static_cast<GameObjectClass*>(first);
            gameobject::Set_Light_Effect_State(object, effect->Enabled);
            gameobject::Set_Light_Effect_Chunk1(object, effect->LightChunk1);
            Copy_Vec3_To_Child_18(first, effect->LightChunk2);
            gameobject::Set_Light_Effect_Float_24(object, effect->Intensity);
            gameobject::Set_Light_Effect_Value_2C(object, effect->LightMode);
            leaf::Ensure_Holder_And_Set_Ratio_Entry(first);
            result = 1;
        }
        result |= static_cast<std::uint8_t>(leaf::Attach_Effect_At_Matching_Bone_AAJ(self, first,
                                            effect->FirstVisual, effect->FirstVisualOptions));
        result |= static_cast<std::uint8_t>(Play_Effect_Sound(effect->FirstSound, first));
    }
    if (second) {
        result |= static_cast<std::uint8_t>(Apply_Light_Configuration_CA(self, second));
        result |= static_cast<std::uint8_t>(leaf::Attach_Effect_At_Matching_Bone_AAJ(self, second,
                                            effect->SecondVisual, effect->SecondVisualOptions));
        result |= static_cast<std::uint8_t>(Play_Effect_Sound(effect->SecondSound, second));
    }
    return result;
}
REIMPL_REPLACE(0x14048e4d0, Apply_Effect_To_Two_Objects_CG);

bool Solve_Projectile_Launch_CG(void* self, const float* from, const float* to,
                                float* angle, float* speed) {
    auto* type = static_cast<ProjectileType*>(self);
    *angle = 0.0f;
    if (type->Trajectory != 3) return false;
    const float dx = from[0] - to[0];
    const float dy = from[1] - to[1];
    const float distance = foundation::Square_Root(dx * dx + dy * dy);
    const float height = to[2] - from[2];
    const float gravity = type->GravityScale * type->Gravity;
    float trial_speed = collision::Collision_Type_Speed(self, nullptr);
    const float gravity_squared = gravity * gravity;
    const float twice_gravity_height = (gravity * 2.0f) * height;
    const float gravity_height = gravity * height;
    const float height_squared = height * height;
    float last_speed = 0.0f, last_angle = 0.0f;
    bool success = false;
    do {
        success = false;
        *angle = 0.0f;
        // 0.0001f is the original .rdata constant at 140815de4.
        const float horizontal = distance == 0.0f ? 0.0001f : distance;
        const float horizontal_squared = horizontal * horizontal;
        const float velocity_squared = trial_speed * trial_speed;
        const float discriminant = (velocity_squared * velocity_squared - twice_gravity_height * velocity_squared)
                                   - gravity_squared * horizontal_squared;
        // COMISS/JB rejects unordered values as well as negatives.
        if (!(discriminant >= 0.0f)) break;
        const float denominator = (height_squared / horizontal_squared + 1.0f) * 2.0f;
        if (denominator == 0.0f) break;
        const float root = foundation::Square_Root(discriminant);
        const float horizontal_velocity_squared = ((velocity_squared - gravity_height) - root) / denominator;
        if (!(horizontal_velocity_squared >= 0.0f)) break;
        const float horizontal_velocity = foundation::Square_Root(horizontal_velocity_squared);
        last_angle = reimpl::call<float>(0x1407823c8, horizontal_velocity / trial_speed);
        *angle = last_angle;
        last_speed = trial_speed;
        trial_speed *= 0.8f;
        success = true;
    } while (type->TryLowerSpeeds);
    if (last_speed != 0.0f) {
        *angle = last_angle;
        *speed = last_speed;
        return true;
    }
    return success;
}
REIMPL_REPLACE(0x14054a6f0, Solve_Projectile_Launch_CG);

float* Path_Facing_Orientation_CG(void* self, float* result, void* path,
                                 std::uint32_t index, const void* position, std::uint8_t steering) {
    auto* movement = static_cast<MovementInterface*>(self);
    auto* object = movement->Owner;
    if (!path) return Copy_Orientation(object, result);
    // The owner can change during the path queries; fallback reloads it.
    auto* data = object->Movement;
    auto* state = static_cast<PathState*>(path);
    if (!steering) {
        if (!state->HasDirection) return Copy_Orientation(object, result);
        if (leaf_h::Cursor_At_Last_Or_Empty(static_cast<leaf_h::Entries52Owner*>(path))) {
            const auto* tail = static_cast<const float*>(Vector52_Last_Tail_Or_Global(state->Entries));
            float direction[3] = {tail[0], tail[1], tail[2]};
            if (direction[0] == 0.0f && direction[1] == 0.0f && direction[2] == 0.0f)
                return Copy_Orientation(movement->Owner, result);
            float origin[3]{};
            Direction_To_Euler_BV(result, origin, direction);
            return result;
        }
    }
    float direction[3]{};
    if (!Get_Path_Segment_Delta(path, index, direction)) {
        result[0] = result[1] = result[2] = 0.0f;
        return result;
    }
    direction[2] = 0.0f;
    Normalize_Vector3_Fast_BP(direction);
    if (!steering) {
        const float turn = data->TurnOffset;
        const float dx = direction[0], dy = direction[1];
        direction[1] = dy + turn * dx;
        direction[0] = dx + turn * -dy;
        direction[2] = direction[2] + turn * 0.0f;
    } else {
        float scratch[3];
        const auto* correction = static_cast<const float*>(leaf::Path_Lateral_Correction_MD(self, scratch, path, index, static_cast<const float*>(position)));
        direction[0] = direction[0] + correction[0];
        direction[1] = direction[1] + correction[1];
        direction[2] = direction[2] + correction[2];
    }
    if (direction[0] == 0.0f && direction[1] == 0.0f && direction[2] == 0.0f)
        return Copy_Orientation(movement->Owner, result);
    float origin[3]{};
    Direction_To_Euler_BV(result, origin, direction);
    return result;
}
REIMPL_REPLACE(0x1405ab840, Path_Facing_Orientation_CG);
}
