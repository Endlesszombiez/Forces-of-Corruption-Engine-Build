#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/modes/path_fallback.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <new>
#include <string>
#include <immintrin.h>
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"

// Recovered global helper in leaf_b/misc_helpers.cpp.
float Wrap_Degrees_180(float angle);

namespace {
struct FactionReference {
    std::string Name;
    void* Faction;
};
static_assert(sizeof(FactionReference) == 0x28);
static_assert(offsetof(FactionReference, Faction) == 0x20);

// Original class and method names unknown. The map stores cell centers
// relative to its upper-left origin, with Y increasing down the grid.
struct ThreatGrid {
    std::uint8_t Unknown00[0xa0];
    float OriginX;
    float OriginY;
    std::uint8_t Unknowna8[8];
    std::int32_t Columns;
    std::int32_t Rows;
    float CellWidth;
    float CellHeight;
};
static_assert(offsetof(ThreatGrid, OriginX) == 0xa0);
static_assert(offsetof(ThreatGrid, OriginY) == 0xa4);
static_assert(offsetof(ThreatGrid, Columns) == 0xb0);
static_assert(offsetof(ThreatGrid, Rows) == 0xb4);
static_assert(offsetof(ThreatGrid, CellWidth) == 0xb8);
static_assert(offsetof(ThreatGrid, CellHeight) == 0xbc);

struct HolsterWeaponState {
    std::uint8_t Unknown00[0x40];
    std::int32_t Bone;
    std::int32_t StartFrame;
    std::int32_t EndFrame;
    std::int32_t LastActiveFrame;
    std::uint8_t Holstered;
};
static_assert(offsetof(HolsterWeaponState, Bone) == 0x40);
static_assert(offsetof(HolsterWeaponState, StartFrame) == 0x44);
static_assert(offsetof(HolsterWeaponState, EndFrame) == 0x48);
static_assert(offsetof(HolsterWeaponState, Holstered) == 0x50);
struct HolsterType {
    std::uint8_t Unknown00[0xe2];
    std::uint8_t StopSoundsWhenHolstered;
    std::uint8_t Unknowne3[0x22b8 - 0xe3];
    float DrawnTranslation[3];
    float HolsteredTranslation[3];
};
static_assert(offsetof(HolsterType, StopSoundsWhenHolstered) == 0xe2);
static_assert(offsetof(HolsterType, DrawnTranslation) == 0x22b8);
static_assert(offsetof(HolsterType, HolsteredTranslation) == 0x22c4);
struct HolsterLink {
    std::uint8_t Unknown00[0x2e8];
    std::int32_t State;
};
static_assert(offsetof(HolsterLink, State) == 0x2e8);
struct HolsterObject {
    std::uint8_t Unknown00[0x100];
    HolsterLink* Link;
    std::uint8_t Unknown108[0x298 - 0x108];
    HolsterType* Type;
    void* RenderLink;
};
static_assert(offsetof(HolsterObject, Link) == 0x100);
static_assert(offsetof(HolsterObject, Type) == 0x298);
static_assert(offsetof(HolsterObject, RenderLink) == 0x2a0);
struct FrameClock {
    std::uint8_t Unknown00[0x10];
    std::int32_t Frame;
};
static_assert(offsetof(FrameClock, Frame) == 0x10);

struct TerrainCell {
    std::uint8_t Unknown00[0x14];
    std::uint32_t RequiredPassability;
    std::uint32_t Unknown18;
};
static_assert(sizeof(TerrainCell) == 0x1c);
static_assert(offsetof(TerrainCell, RequiredPassability) == 0x14);
struct TerrainGrid {
    std::int32_t Columns;
    std::int32_t Rows;
    float CellWidth;
    float CellHeight;
    float OffsetX;
    float OffsetY;
    TerrainCell* Cells;
};
static_assert(offsetof(TerrainGrid, Columns) == 0);
static_assert(offsetof(TerrainGrid, Rows) == 4);
static_assert(offsetof(TerrainGrid, CellWidth) == 8);
static_assert(offsetof(TerrainGrid, CellHeight) == 0xc);
static_assert(offsetof(TerrainGrid, OffsetX) == 0x10);
static_assert(offsetof(TerrainGrid, OffsetY) == 0x14);
static_assert(offsetof(TerrainGrid, Cells) == 0x18);
struct PathPassability {
    std::uint8_t Unknown00[0x128];
    std::uint32_t PassabilityClass;
};
static_assert(offsetof(PathPassability, PassabilityClass) == 0x128);

struct WeaponAnglesType {
    std::uint8_t Unknown00[0xb3];
    std::uint8_t IgnoreAngleY;
    std::uint8_t Unknownb4[0x5a0 - 0xb4];
    float MaxAngleZ;
    float MaxAngleY;
    std::uint8_t Unknown5a8[0x5d0 - 0x5a8];
    float AlternateMaxAngleZ;
    float AlternateMaxAngleY;
    std::uint8_t Unknown5d8[0xc48 - 0x5d8];
    std::int32_t WeaponCount;
};
static_assert(offsetof(WeaponAnglesType, IgnoreAngleY) == 0xb3);
static_assert(offsetof(WeaponAnglesType, MaxAngleZ) == 0x5a0);
static_assert(offsetof(WeaponAnglesType, MaxAngleY) == 0x5a4);
static_assert(offsetof(WeaponAnglesType, AlternateMaxAngleZ) == 0x5d0);
static_assert(offsetof(WeaponAnglesType, AlternateMaxAngleY) == 0x5d4);
static_assert(offsetof(WeaponAnglesType, WeaponCount) == 0xc48);
struct WeaponBoneState {
    std::uint8_t Unknown00[0x40];
    std::int32_t FacingBone;
    std::uint8_t Unknown44[0x90 - 0x44];
    std::int32_t* MuzzleBones;
    std::uint8_t Unknown98[8];
    std::int8_t MuzzleCount;
    std::uint8_t Unknowna1[0xf0 - 0xa1];
    std::int32_t CurrentMuzzle;
};
static_assert(offsetof(WeaponBoneState, FacingBone) == 0x40);
static_assert(offsetof(WeaponBoneState, MuzzleBones) == 0x90);
static_assert(offsetof(WeaponBoneState, MuzzleCount) == 0xa0);
static_assert(offsetof(WeaponBoneState, CurrentMuzzle) == 0xf0);
struct WeaponFacingObject {
    std::uint8_t Unknown00[0x78];
    float Position[3];
    std::uint8_t Unknown84[0x94 - 0x84];
    float AngleY;
    float AngleZ;
    std::uint8_t Unknown9c[0xf0 - 0x9c];
    WeaponBoneState* Bones;
    std::uint8_t Unknownf8[0x298 - 0xf8];
    WeaponAnglesType* Type;
    void* RenderLink;
    std::uint8_t Unknown2a8[0x324 - 0x2a8];
    std::int32_t WeaponIndex;
};
static_assert(offsetof(WeaponFacingObject, Position) == 0x78);
static_assert(offsetof(WeaponFacingObject, AngleY) == 0x94);
static_assert(offsetof(WeaponFacingObject, AngleZ) == 0x98);
static_assert(offsetof(WeaponFacingObject, Bones) == 0xf0);
static_assert(offsetof(WeaponFacingObject, Type) == 0x298);
static_assert(offsetof(WeaponFacingObject, RenderLink) == 0x2a0);
static_assert(offsetof(WeaponFacingObject, WeaponIndex) == 0x324);
struct WeaponFacingBehavior {
    std::uint8_t Unknown00[0x28];
    WeaponFacingObject* Owner;
};
static_assert(offsetof(WeaponFacingBehavior, Owner) == 0x28);
struct WeaponTrajectory {
    std::uint8_t Unknown00[0x1fe8];
    std::int32_t Mode;
};
static_assert(offsetof(WeaponTrajectory, Mode) == 0x1fe8);

// Original names unknown. This 52-byte path record carries position,
// a second vector, and per-entry metadata initialized for a cut endpoint.
struct PathRecord {
    float Position[3];
    float Direction[3];
    std::uint32_t Metadata[5];
    std::uint32_t Mask;
    std::uint32_t Final;
};
static_assert(sizeof(PathRecord) == 0x34);
static_assert(offsetof(PathRecord, Direction) == 0xc);
static_assert(offsetof(PathRecord, Metadata) == 0x18);
static_assert(offsetof(PathRecord, Mask) == 0x2c);
static_assert(offsetof(PathRecord, Final) == 0x30);
struct PathRecords {
    PathRecord* Begin;
    PathRecord* End;
    PathRecord* Capacity;
};
static_assert(offsetof(PathRecords, End) == 8);
static_assert(offsetof(PathRecords, Capacity) == 0x10);
std::uint64_t Path_Count(const PathRecords& path) {
    return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(path.End) -
        reinterpret_cast<std::intptr_t>(path.Begin)) / static_cast<std::intptr_t>(sizeof(PathRecord)));
}
PathRecord* Path_Clamped(PathRecords& path, std::uint64_t index, std::uint64_t count) {
    if (index < count) return path.Begin + index;
    return count ? path.Begin + count - 1 : reinterpret_cast<PathRecord*>(&engine::modes::Empty_Path_Point);
}

int Truncate_Cell(float value) {
    // CVTTSS2SI returns INT_MIN for NaN and out-of-range inputs.
    return _mm_cvttss_si32(_mm_set_ss(value));
}
}

namespace leaf {
void* Construct_Faction_Reference_CJ(void* self) {
    return foundation::Construct_Named_Reference(self,foundation::Named_Reference_Kind::Faction);
}
REIMPL_REPLACE(0x1404c3830, Construct_Faction_Reference_CJ);

float* Find_Least_Threat_Cell_CJ(void* self, float* result, const float* rectangle,
                                std::uint64_t category_mask, void* player) {
    auto* grid = static_cast<ThreatGrid*>(self);
    int first_x = Truncate_Cell((rectangle[0] - grid->OriginX) / grid->CellWidth);
    if (first_x <= 0) first_x = 0;
    int last_x = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Columns) - 1u);
    const int end_x = Truncate_Cell(((rectangle[0] - grid->OriginX) + rectangle[2]) / grid->CellWidth);
    if (end_x < last_x) last_x = end_x;
    int last_y = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Rows) - 1u);
    int first_y = Truncate_Cell((grid->OriginY - (rectangle[3] + rectangle[1])) / grid->CellHeight);
    const int end_y = Truncate_Cell((grid->OriginY - rectangle[1]) / grid->CellHeight);
    if (end_y < last_y) last_y = end_y;
    if (first_y <= 0) first_y = 0;
    // 0x140800804 holds 1e18f. Equal scores retain the first cell.
    float best = 1.0e18f;
    int best_x = -1;
    int best_y = -1;
    for (int y = first_y; y <= last_y; ++y) {
        for (int x = first_x; x <= last_x; ++x) {
            const float score = static_cast<float>(leaf::Score_Grid_Threats_RR(self, x, y,
                category_mask, player, std::uint8_t{0}, 0.0f,
                static_cast<void*>(nullptr), static_cast<void*>(nullptr)));
            if (best > score) {
                best = score;
                best_x = x;
                best_y = y;
            }
        }
    }
    if (best_x != -1 && best_y != -1) {
        const float origin_y = grid->OriginY;
        result[2] = 0.0f;
        const float y = (static_cast<float>(best_y) + 0.5f) * grid->CellHeight;
        const float x = (static_cast<float>(best_x) + 0.5f) * grid->CellWidth;
        result[1] = origin_y - y;
        result[0] = x + grid->OriginX;
    } else {
        result[0] = 1.0e18f;
        result[1] = 1.0e18f;
        result[2] = 1.0e18f;
    }
    return result;
}
REIMPL_REPLACE(0x140655070, Find_Least_Threat_Cell_CJ);

void Update_Holster_Weapon_Transform_CJ(void* self, void* object) {
    auto* state = static_cast<HolsterWeaponState*>(self);
    auto* owner = static_cast<HolsterObject*>(object);
    if (state->Bone < 0 || !owner ||
        (state->StartFrame == 0 && state->EndFrame == 0)) return;
    if (owner->Link && owner->Link->State != 0x3fffff) return;
    if (!owner->RenderLink) return;
    void* render = game::Get_Hierarchy_Model( owner->RenderLink);
    if (!render) return;
    auto* clock = *engine::modes::Manager_Field<FrameClock*,0x38>();
    const int frame = clock ? clock->Frame : 0;
    const auto elapsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(frame) -
        static_cast<std::uint32_t>(state->StartFrame));
    const auto duration = static_cast<std::int32_t>(static_cast<std::uint32_t>(state->EndFrame) -
        static_cast<std::uint32_t>(state->StartFrame));
    const float fraction = static_cast<float>(elapsed) / static_cast<float>(duration);
    // MINSS selects its second operand on unordered inputs, retaining NaN.
    const float t = fraction < 0.0f ? 0.0f :
        _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_set_ss(fraction)));
    const auto* type = owner->Type;
    float x, y, z;
    if (state->Holstered == 1) {
        x = type->HolsteredTranslation[0] +
            (type->DrawnTranslation[0] - type->HolsteredTranslation[0]) * t;
        y = (type->DrawnTranslation[1] - type->HolsteredTranslation[1]) * t +
            type->HolsteredTranslation[1];
        z = (type->DrawnTranslation[2] - type->HolsteredTranslation[2]) * t +
            type->HolsteredTranslation[2];
    } else {
        x = (type->HolsteredTranslation[0] - type->DrawnTranslation[0]) * t +
            type->DrawnTranslation[0];
        y = (type->HolsteredTranslation[1] - type->DrawnTranslation[1]) * t +
            type->DrawnTranslation[1];
        z = (type->HolsteredTranslation[2] - type->DrawnTranslation[2]) * t +
            type->DrawnTranslation[2];
    }
    // Keep the identity-matrix products: infinity times zero is observable.
    float matrix[12] = {
        1.0f, 0.0f, 0.0f, ((y * 0.0f + x) + z * 0.0f) + 0.0f,
        0.0f, 1.0f, 0.0f, ((x * 0.0f + y) + z * 0.0f) + 0.0f,
        0.0f, 0.0f, 1.0f, ((x * 0.0f + y * 0.0f) + z) + 0.0f
    };
    Set_Bit1_Of_Byte_At(render, state->Bone, 1);
    Store_Record_And_Set_Flag20(render, state->Bone, matrix);
    if (frame >= state->EndFrame) {
        state->StartFrame = 0;
        state->EndFrame = 0;
        if (state->Holstered == 1 && owner->Type->StopSoundsWhenHolstered == 1)
            gameobject::Clear_Unknown3B9(static_cast<GameObjectClass*>(object));
    }
}
REIMPL_REPLACE(0x140635950, Update_Holster_Weapon_Transform_CJ);

// Original name unknown. Short unclear segments use the cell walker;
// longer ones split recursively at their midpoint. The first half must
// succeed before the second is attempted.
bool Check_Subdivided_Path_Segment_CJ(void* self, const float* start,
    std::int32_t start_region, const float* end, std::int32_t end_region,
    float distance, float* clear_distance) {
    if (distance == 0.0f) {
        *clear_distance = 0.0f;
        return true;
    }
    const auto* grid = reinterpret_cast<TerrainGrid*>(&engine::modes::Terrain_Grid());
    const int x = Truncate_Cell((grid->OffsetX + start[0]) / grid->CellWidth);
    const int y = Truncate_Cell((grid->OffsetY + start[1]) / grid->CellHeight);
    if (x < 0 || x >= grid->Columns || y < 0 || y >= grid->Rows) {
        *clear_distance = 0.0f;
        return false;
    }
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(y) *
        static_cast<std::uint32_t>(grid->Columns) + static_cast<std::uint32_t>(x));
    const auto cell_address = reinterpret_cast<std::uintptr_t>(grid->Cells) +
        static_cast<std::uintptr_t>(static_cast<std::int64_t>(index)) * sizeof(TerrainCell);
    const auto* cell = reinterpret_cast<const TerrainCell*>(cell_address);
    if (!cell) {
        *clear_distance = 0.0f;
        return false;
    }
    void* manager = foundation::Get_Movement_Class_Manager();
    const auto mask = static_cast<std::uint32_t>(leaf::Find_I32_Value_By_Key_JL(manager,
        static_cast<PathPassability*>(self)->PassabilityClass));
    const auto required = cell->RequiredPassability;
    if ((required & mask) == required && start_region == end_region) {
        *clear_distance = distance;
        return true;
    }
    // .rdata 0x1408007d4 * 0x1408007e8 is 2.0f * 20.0f.
    if (distance < 40.0f)
        return static_cast<bool>(leaf::Check_Grid_Path_PI(self, start, end, -1.0f, clear_distance));
    const float half_distance = distance * 0.5f;
    float midpoint[3];
    midpoint[2] = (start[2] + end[2]) * 0.5f;
    midpoint[0] = (start[0] + end[0]) * 0.5f;
    midpoint[1] = (end[1] + start[1]) * 0.5f;
    // 0x14050e6c0, reached through AF, overwrites r9 before reading it.
    const auto middle_region = Cell_Index_From_Position_AF(
        &engine::modes::Collision_Grid(), midpoint, 0, 0);
    float partial_distance = distance;
    if (!Check_Subdivided_Path_Segment_CJ(self, start, start_region, midpoint,
            middle_region, half_distance, &partial_distance)) {
        *clear_distance = partial_distance;
        return false;
    }
    const bool clear = Check_Subdivided_Path_Segment_CJ(self, midpoint, middle_region,
        end, end_region, half_distance, &partial_distance);
    *clear_distance = partial_distance + half_distance;
    return clear;
}
REIMPL_REPLACE(0x1405a5810, Check_Subdivided_Path_Segment_CJ);

// Original name unknown. A ballistic trajectory replaces the pitch from
// the facing bone with the recovered projectile solver's launch angle.
bool Target_In_Weapon_Angles_CJ(void* self, const float* target) {
    auto* behavior = static_cast<WeaponFacingBehavior*>(self);
    auto* owner = behavior->Owner;
    auto* bones = owner->Bones;
    if (!bones) return false;
    const int facing_bone = bones->FacingBone;
    if (facing_bone == -1) return false;
    auto* type = owner->Type;
    if (!type) return false;
    float origin[3] = {owner->Position[0], owner->Position[1], owner->Position[2]};
    void* render = game::Get_Hierarchy_Model( owner->RenderLink);
    float transform[12];
    if (static_cast<bool>(leaf::alHModel_Copy_Matrix_NF(render, facing_bone, transform))) {
        origin[0] = transform[3];
        origin[2] = transform[11];
        origin[1] = transform[7];
    }
    float angles[3];
    Direction_To_Euler_BV(angles, origin, target);
    owner = behavior->Owner;
    float difference_z = angles[2] - owner->AngleZ;
    float difference_y = angles[1] - owner->AngleY;
    if (type->WeaponCount > 0) {
        auto* projectile = static_cast<WeaponTrajectory*>(Entry_Value_At_Or_Null(type, owner->WeaponIndex));
        if (projectile && projectile->Mode == 3) {
            owner = behavior->Owner;
            const int muzzle = bones->CurrentMuzzle;
            float launch_angle = 0.0f;
            float launch_speed = 0.0f;
            float from[3] = {owner->Position[0], owner->Position[1], owner->Position[2]};
            if (muzzle >= 0 && muzzle < bones->MuzzleCount) {
                const int bone = bones->MuzzleBones[static_cast<std::int8_t>(muzzle)];
                if (bone >= 0) {
                    render = game::Get_Hierarchy_Model( owner->RenderLink);
                    // The original consumes the matrix even on failure;
                    // that helper writes identity on its false path.
                    static_cast<bool>(leaf::alHModel_Copy_Matrix_NF(render, bone, transform));
                    from[0] = transform[3];
                    from[2] = transform[11];
                    from[1] = transform[7];
                }
            }
            if (!Solve_Projectile_Launch_CG(projectile, from, target, &launch_angle, &launch_speed))
                return false;
            // Float evaluation of 360 / (pi * 2) in the original.
            const float degrees = launch_angle * 57.295776f;
            difference_y = std::bit_cast<float>(std::bit_cast<std::uint32_t>(degrees) ^ 0x80000000u);
        }
    }
    difference_z = Wrap_Degrees_180(difference_z);
    float limit = type->MaxAngleZ;
    if (static_cast<bool>(leaf::GameObject_Can_Move_OT(behavior->Owner))) limit = type->AlternateMaxAngleZ;
    float magnitude = static_cast<float>(foundation::Absolute(static_cast<double>(difference_z)));
    // JA rejects only ordered greater; unordered comparisons are accepted.
    if (magnitude > limit) return false;
    if (type->IgnoreAngleY == 0) {
        limit = type->MaxAngleY;
        if (static_cast<bool>(leaf::GameObject_Can_Move_OT(behavior->Owner))) limit = type->AlternateMaxAngleY;
        magnitude = static_cast<float>(foundation::Absolute(static_cast<double>(difference_y)));
        if (magnitude > limit) return false;
    }
    return true;
}
REIMPL_REPLACE(0x140631a00, Target_In_Weapon_Angles_CJ);

void Trim_Path_To_Distance_CJ(void* self, float distance) {
    auto* path = static_cast<PathRecords*>(self);
    const auto original_count = static_cast<std::uint32_t>(Path_Count(*path));
    if (original_count < 2) return;
    float travelled = 0.0f;
    std::uint32_t next_index = 0;
    do {
        const auto index = next_index;
        const auto count = Path_Count(*path);
        auto* start = Path_Clamped(*path, index, count);
        ++next_index;
        auto* end = Path_Clamped(*path, next_index, count);
        // The out-of-range direction comes from a different global address
        // than the fallback record's +0xc field, as in the original.
        const float* direction = next_index < count ? end->Direction :
            engine::modes::Empty_Path_Direction;
        const float dx = start->Position[0] - end->Position[0];
        const float dy = start->Position[1] - end->Position[1];
        const float dz = start->Position[2] - end->Position[2];
        const float length = foundation::Square_Root((dx * dx + dy * dy) + dz * dz);
        if (length != 0.0f) {
            if (length + travelled > distance) {
                // Original calls Copy_Records52(oldEnd, oldEnd, newEnd),
                // an empty copy whose sole effect is returning newEnd.
                path->End = path->Begin + static_cast<std::uint64_t>(index) + 1;
                if (!(distance > travelled)) return;
                const float fraction = (distance - travelled) / length;
                const float t = fraction < 0.0f ? 0.0f :
                    _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_set_ss(fraction)));
                PathRecord endpoint{};
                endpoint.Position[2] = (end->Position[2] - start->Position[2]) * t + start->Position[2];
                endpoint.Position[1] = (end->Position[1] - start->Position[1]) * t + start->Position[1];
                endpoint.Position[0] = (end->Position[0] - start->Position[0]) * t + start->Position[0];
                endpoint.Direction[1] = direction[1];
                endpoint.Direction[0] = direction[0];
                endpoint.Direction[2] = direction[2];
                endpoint.Mask = 0x3fffff;
                if (path->End != path->Capacity) {
                    *path->End = endpoint;
                    ++path->End;
                } else {
                    static_cast<void*>(leaf::Insert_Record52_SZ(self, path->End, &endpoint));
                }
                return;
            }
            travelled += length;
        }
    } while (next_index < original_count - 1u);
}
REIMPL_REPLACE(0x14054e780, Trim_Path_To_Distance_CJ);
}
