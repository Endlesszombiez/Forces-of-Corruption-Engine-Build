#include "game/ai/the_ai.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/asset_manager_state.hpp"
// Original names unknown except CameraClass and the caller-proven player types.
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/static_templates.hpp"
#include "leaf_api_bt.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"

namespace game { std::uint32_t crc32_bytes(const void*, std::uint32_t, std::uint32_t) noexcept; }

namespace {
struct ProjectedBox {
    float Axes[4];
    float Center[2];
};
static_assert(offsetof(ProjectedBox, Center) == 0x10);

struct Matrix34 { float Row[3][4]; };
static_assert(sizeof(Matrix34) == 0x30);
struct CameraState {
    Matrix34 Transform;
    std::uint8_t Unknown30[0x14];
    std::int32_t ProjectionMode;
    float FieldOfView;
    float AspectRatio;
    std::uint8_t Unknown50[0x34];
    Matrix34 InverseTransform;
};
static_assert(offsetof(CameraState, ProjectionMode) == 0x44);
static_assert(offsetof(CameraState, FieldOfView) == 0x48);
static_assert(offsetof(CameraState, AspectRatio) == 0x4c);
static_assert(offsetof(CameraState, InverseTransform) == 0x84);
struct CameraOwner {
    void* Vtable;
    std::uint32_t ReferenceCount;
    std::uint8_t Unknown0c[0x34];
    CameraState* Camera;
};
static_assert(offsetof(CameraOwner, ReferenceCount) == 8);
static_assert(offsetof(CameraOwner, Camera) == 0x40);

struct PauseOwner {
    std::uint8_t Unknown00[0x28];
    float ResumeTime;
    std::int32_t PauseCount;
};
static_assert(offsetof(PauseOwner, ResumeTime) == 0x28);
static_assert(offsetof(PauseOwner, PauseCount) == 0x2c);
template<class R, class... A> R Virtual(void* object, std::size_t slot, A... args) {
    return reinterpret_cast<R(*)(void*, A...)>((*static_cast<void***>(object))[slot])(object, args...);
}

struct PlayerPartial {
    std::uint8_t Unknown00[0x4c];
    std::int32_t Index;
    std::uint8_t Unknown50[0x12];
    std::uint8_t Flag62;
    std::uint8_t Unknown63[0x11d];
    std::uint8_t Active;
};
static_assert(offsetof(PlayerPartial, Index) == 0x4c);
static_assert(offsetof(PlayerPartial, Flag62) == 0x62);
static_assert(offsetof(PlayerPartial, Active) == 0x180);
struct PlayerRegistry {
    std::uint8_t Unknown00[0x20];
    PlayerPartial** Players;
    std::int32_t Count;
};
static_assert(offsetof(PlayerRegistry, Players) == 0x20);
static_assert(offsetof(PlayerRegistry, Count) == 0x28);
struct PlayerRange { PlayerPartial** Begin; PlayerPartial** End; };
static_assert(offsetof(PlayerRange, End) == 8);

struct NamedType {
    std::uint8_t Unknown00[0xf8];
    std::string Name;
};
static_assert(offsetof(NamedType, Name) == 0xf8);
struct StoryObject {
    std::uint8_t Unknown00[0x298];
    NamedType* Type;
};
static_assert(offsetof(StoryObject, Type) == 0x298);
struct PositionedObject {
    std::uint8_t Unknown00[0x78];
    float Position[3];
};
static_assert(offsetof(PositionedObject, Position) == 0x78);

struct SoundDefinition {
    std::uint8_t Unknown00[0xc0];
    float DefaultFade;
};
static_assert(offsetof(SoundDefinition, DefaultFade) == 0xc0);
struct SoundType {
    std::uint8_t Unknown00[0x1400];
    SoundDefinition* Sound1400;
    std::uint8_t Unknown1408[8];
    SoundDefinition* Sound1410;
    std::uint8_t Unknown1418[8];
    SoundDefinition* Sound1420;
};
static_assert(offsetof(SoundType, Sound1400) == 0x1400);
static_assert(offsetof(SoundType, Sound1410) == 0x1410);
static_assert(offsetof(SoundType, Sound1420) == 0x1420);
struct SoundObject {
    std::uint8_t Unknown00[0x298];
    SoundType* Type;
    std::uint8_t Unknown2a0[0x115];
    std::uint8_t SoundFlag3b5;
    std::uint8_t SoundFlag3b6;
    std::uint8_t Unknown3b7[2];
    std::uint8_t SoundFlag3b9;
};
static_assert(offsetof(SoundObject, Type) == 0x298);
static_assert(offsetof(SoundObject, SoundFlag3b5) == 0x3b5);
static_assert(offsetof(SoundObject, SoundFlag3b6) == 0x3b6);
static_assert(offsetof(SoundObject, SoundFlag3b9) == 0x3b9);
}

float leaf::Projected_Overlap_Ratio_BT(const void* first, const void* second, const float* direction) {
    const float a = leaf::Abs_Weighted_Pair_Sum(first, direction);
    const float b = leaf::Abs_Weighted_Pair_Sum(second, direction);
    const float extent = b + a;
    if (extent == 0.0f) return 0.0f;
    const auto* box1 = static_cast<const ProjectedBox*>(first);
    const auto* box2 = static_cast<const ProjectedBox*>(second);
    const float distance = (box2->Center[1] - box1->Center[1]) * direction[1] +
                           (box2->Center[0] - box1->Center[0]) * direction[0];
    if (distance > extent || -extent > distance) return 0.0f;
    const float absolute = static_cast<float>(foundation::Absolute(static_cast<double>(distance / extent)));
    return 1.0f - absolute;
}
REIMPL_REPLACE(0x14020d830, leaf::Projected_Overlap_Ratio_BT);




void leaf::Translate_Camera_Local_BT(void* self, const float* offset) {
    auto* camera = static_cast<CameraOwner*>(self)->Camera;
    const float x = offset[0], y = offset[1], z = offset[2];
    auto& m = camera->Transform.Row;
    // Preserve the original additions' grouping (and therefore float rounding).
    const float tx = (m[0][0] * x + m[0][1] * y) + (z * m[0][2] + m[0][3]);
    const float ty = (y * m[1][1] + x * m[1][0]) + (z * m[1][2] + m[1][3]);
    const float tz = (x * m[2][0] + y * m[2][1]) + (z * m[2][2] + m[2][3]);
    m[0][3] = tx; m[1][3] = ty; m[2][3] = tz;
    leaf::Invert_Affine_Matrix_RC(camera, &camera->InverseTransform);
    leaf::Update_Camera_Frusta_QP(camera);
}
REIMPL_REPLACE(0x140261c90, leaf::Translate_Camera_Local_BT);

std::int32_t leaf::Decrement_Pause_Count_BT(void* self, std::uint8_t reset) {
    auto* owner = static_cast<PauseOwner*>(self);
    if (owner->PauseCount > 0) {
        --owner->PauseCount;
        if (owner->PauseCount == 0) {
            owner->ResumeTime = static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) /
                                static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
            void* singleton = engine::ai::Get_The_AI();
            leaf::Set_Indexed_Byte_RW(singleton, std::int32_t{1}, std::int32_t{0});
            if (reset == 1) leaf::Queue_Player_Playback_US(self, std::int32_t{0});
            if (void* child = leaf::Find_Child_By_Id(self, 0)) Virtual<void>(child, 8);
            *engine::tutorial::Field<std::uint8_t>(0x1f5) = 0;
        }
    }
    if (owner->PauseCount <= 0) owner->PauseCount = 0;
    return owner->PauseCount;
}
REIMPL_REPLACE(0x14028c720, leaf::Decrement_Pause_Count_BT);

void leaf::Collect_Players_With_Flag_BT(void* self, std::int32_t index, void* output) {
    auto* registry = static_cast<PlayerRegistry*>(self);
    auto* vector = static_cast<DynamicVectorClass<PlayerPartial*>*>(output);
    vector->ActiveCount = 0;
    if (index < 0 || index >= registry->Count || !registry->Players[index]) return;
    for (std::int32_t i = 0; i < registry->Count; ++i) {
        auto* player = registry->Players[i];
        if (!player || player->Index == index ||
            !leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(player), index)) continue;
        const std::int32_t capacity = vector->VectorMax;
        if (vector->ActiveCount >= capacity) {
            const std::int32_t step = capacity / 10 < 10 ? 10 : capacity / 10;
            const auto next = static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(step);
            leaf::Resize_Pointer_Vector_BV(vector, next, std::uint8_t{0}, std::uint8_t{1});
        }
        vector->Vector[vector->ActiveCount] = player;
        ++vector->ActiveCount;
    }
}
REIMPL_REPLACE(0x140294910, leaf::Collect_Players_With_Flag_BT);

std::int32_t leaf::Count_Active_Players_BT(void* self) {
    auto* range = static_cast<PlayerRange*>(self);
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(range->End - range->Begin); ++i) {
        auto* player = range->Begin[i];
        if (player && (player->Flag62 != 0 || static_cast<bool>(tiny::Qword_Field_Nonzero<0x360>(player))) && player->Active != 0) ++count;
    }
    return count;
}
REIMPL_REPLACE(0x140294af0, leaf::Count_Active_Players_BT);

void* leaf::Assign_Dword_Vector_BT(void* self, const void* source) {
    auto* destination = static_cast<DynamicVectorClass<std::uint32_t>*>(self);
    const auto* other = static_cast<const DynamicVectorClass<std::uint32_t>*>(source);
    if (self != source) {
        foundation::free_dynamic_vector_storage(destination);
        destination->VectorMax = other->VectorMax;
        destination->IsAllocated = other->IsAllocated;
        const auto capacity = destination->VectorMax;
        if (capacity != 0) {
            foundation::set_dword_vector_capacity(destination, static_cast<std::uint32_t>(capacity), 0, 1);
            for (std::int32_t i = 0; i < other->ActiveCount; ++i) destination->Vector[i] = other->Vector[i];
            destination->ActiveCount = other->ActiveCount;
        }
    }
    return self;
}
REIMPL_REPLACE(0x14029b2c0, leaf::Assign_Dword_Vector_BT);

void leaf::Rotate_Matrix_Y_BT(void* self, float radians) {
    auto* matrix = static_cast<Matrix34*>(self);
    std::uint32_t bits;
    std::memcpy(&bits, &radians, sizeof(bits));
    const bool use_trig = (bits & 0x7f800000u) > 0x1d000000u;
    const float sine = use_trig ? foundation::Sine(radians) : radians;
    const float cosine = use_trig ? foundation::Cosine(radians) : 1.0f;
    for (auto& row : matrix->Row) {
        const float x = row[0], z = row[2];
        row[2] = z * cosine + x * sine;
        row[0] = x * cosine - z * sine;
    }
}
REIMPL_REPLACE(0x1402cf9e0, leaf::Rotate_Matrix_Y_BT);

void leaf::Story_Hero_Landed_BT(void* self, void* planet, void* hero) {
    if (!planet || !hero) return;
    auto* planet_object = static_cast<StoryObject*>(planet);
    leaf::Log_Format_JL("STORY - LANDED ON %s\015\012", planet_object->Type->Name.c_str());
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{2}, reinterpret_cast<void *>(std::int32_t{0}), planet, nullptr);
    auto* hero_type = static_cast<StoryObject*>(hero)->Type;
    leaf::Log_Format_JL("STORY - HERO %s DEPLOYED ON %s\015\012", hero_type->Name.c_str(), planet_object->Type->Name.c_str());
    leaf::Dispatch_Or_Queue_Story_Event_TY(self, std::int32_t{12}, reinterpret_cast<void *>(std::int32_t{0}), &hero_type->Name, planet);
}
REIMPL_REPLACE(0x1403284c0, leaf::Story_Hero_Landed_BT);

void leaf::Register_Named_Object_Effect_BT(void* self, const std::string* name, void* object) {
    if (!object) return;
    std::string normalized(*name);
    if (normalized.size() < 1024) {
        char buffer[1024];
        std::strcpy(buffer, normalized.c_str());
        foundation::Uppercase(buffer); // Original CRT _strupr (same locale).
        normalized.assign(buffer, std::strlen(buffer));
    }
    const auto hash = game::crc32_bytes(normalized.c_str(), static_cast<std::uint32_t>(std::strlen(normalized.c_str())), 0);
    auto* positioned = static_cast<PositionedObject*>(object);
    leaf::Spawn_Panel_Model_YW(self, hash, positioned->Position, object);
}
REIMPL_REPLACE(0x140355ca0, leaf::Register_Named_Object_Effect_BT);

void leaf::Stop_Object_State_Sounds_BT(void* self, float fade) {
    auto* object = static_cast<SoundObject*>(self);
    auto* type = object->Type;
    if (auto* sound = type->Sound1410) {
        leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, self, fade >= 0.0f ? fade : sound->DefaultFade);
        type = object->Type;
    }
    object->SoundFlag3b5 = 0;
    if (auto* sound = type->Sound1400) {
        leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, self, fade >= 0.0f ? fade : sound->DefaultFade);
        type = object->Type;
    }
    object->SoundFlag3b6 = 0;
    if (auto* sound = type->Sound1420)
        leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, self, fade >= 0.0f ? fade : sound->DefaultFade);
    object->SoundFlag3b9 = 1;
}
REIMPL_REPLACE(0x140392410, leaf::Stop_Object_State_Sounds_BT);
