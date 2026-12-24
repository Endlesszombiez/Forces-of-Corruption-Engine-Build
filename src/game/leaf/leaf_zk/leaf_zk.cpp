#include "game/application/movement_probe.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/modes/movement_coordinator.hpp"
#include <algorithm>
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_di/leaf_api_di.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/render/model_link.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zk/leaf_api_zk.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/anim/animation_math.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pl/leaf_api_pl.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include <intrin.h>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace {
// Original names unknown. Path evaluator fields read by 0x140599380/0x14059a630.
struct Evaluator_ZK {
    std::uint8_t Pad00[0xb8];
    float Start[3];
    float Goal[3];
    void* Object;
    std::uint8_t PadD8[0x18];
    float Speed;
    std::uint8_t PadF4[4];
    float Radius;
    std::uint8_t PadFC[0xc];
    float ThreatThreshold;
    float ThreatWeight;
    std::uint8_t Pad110[0x18];
    std::uint32_t LayerMask;
    std::uint8_t PenalizeOther;
    std::uint8_t Pad12D[2];
    std::uint8_t RejectDistant;
    std::uint8_t Pad130[0x64];
    float SpeedScale;
    std::uint8_t Pad198[4];
    float Clearance;
    std::uint8_t Pad1A0[0x28];
    void* LayerQuery;
    std::uint8_t Pad1D0[0xc];
    float MoveScale;
    std::uint8_t Pad1E0[0xc];
    float Acceleration;
    std::uint8_t Pad1F0[4];
    float StopSpeed;
};
#define ZK_OFFSET(field, offset) static_assert(offsetof(Evaluator_ZK, field) == offset)
ZK_OFFSET(Start, 0xb8); ZK_OFFSET(Goal, 0xc4); ZK_OFFSET(Object, 0xd0);
ZK_OFFSET(Speed, 0xf0); ZK_OFFSET(Radius, 0xf8); ZK_OFFSET(ThreatThreshold, 0x108);
ZK_OFFSET(ThreatWeight, 0x10c); ZK_OFFSET(LayerMask, 0x128); ZK_OFFSET(PenalizeOther, 0x12c);
ZK_OFFSET(RejectDistant, 0x12f); ZK_OFFSET(SpeedScale, 0x194); ZK_OFFSET(Clearance, 0x19c);
ZK_OFFSET(LayerQuery, 0x1c8); ZK_OFFSET(MoveScale, 0x1dc); ZK_OFFSET(Acceleration, 0x1ec);
ZK_OFFSET(StopSpeed, 0x1f4);
#undef ZK_OFFSET
struct Segment_ZK {
    std::uint8_t Pad00[0x10];
    float StartX, StartY, EndX, EndY, StartTime, EndTime;
};
static_assert(offsetof(Segment_ZK, StartX) == 0x10);
static_assert(offsetof(Segment_ZK, StartY) == 0x14);
static_assert(offsetof(Segment_ZK, EndX) == 0x18);
static_assert(offsetof(Segment_ZK, EndY) == 0x1c);
static_assert(offsetof(Segment_ZK, StartTime) == 0x20);
static_assert(offsetof(Segment_ZK, EndTime) == 0x24);
struct Player_Object_ZK { std::uint8_t Pad00[0x58]; std::int32_t PlayerIndex; };
static_assert(offsetof(Player_Object_ZK, PlayerIndex) == 0x58);
float Root_ZK(float value) { return foundation::Square_Root(value); }
}
namespace leaf {
std::uint32_t Query_Braking_Segment_ZK(void* self, void* query, std::int32_t move, float speed) {
    auto* evaluator = static_cast<Evaluator_ZK*>(self);
    auto* segment = static_cast<Segment_ZK*>(query);
    // GameObjectClass slot 2, behavior interface 1. Signature from call site 0x14059a680: rcx, edx.
    using GetInterface = void* (*)(void*, std::int32_t);
    void* behavior = (*static_cast<GetInterface**>(evaluator->Object))[2](evaluator->Object, 1);
    if (behavior && (move == 4 || static_cast<std::uint32_t>(move - 15) < 2)) {
        // Locomotor interface slot 92; signature from call site 0x14059a6a3: rcx, float xmm0 result.
        using GetDeceleration = float (*)(void*);
        const float deceleration = (*static_cast<GetDeceleration**>(behavior))[92](behavior);
        const float stop = move == 4 ? Get_Space_Override_Float_MM(self) : evaluator->MoveScale * evaluator->SpeedScale;
        // COMISS/JAE falls through on unordered operands.
        if (!(stop + 0.001f >= speed)) {
            float x = segment->StartX - segment->EndX;
            float y = segment->StartY - segment->EndY;
            const float braking = (speed * speed - stop * stop) / (deceleration * 2.0f);
            const float length = Root_ZK(x * x + y * y);
            if (!(braking >= length)) {
                x = segment->EndX - segment->StartX;
                y = segment->EndY - segment->StartY;
                const double norm = static_cast<double>(Root_ZK(x * x + y * y));
                if (norm != 0.0) {
                    x = static_cast<float>(static_cast<double>(x) / norm);
                    y = static_cast<float>(static_cast<double>(y) / norm);
                }
                const float time = (length - braking) / speed + segment->StartTime;
                const float split_x = (length - braking) * x + segment->StartX;
                const float split_y = (length - braking) * y + segment->StartY;
                if (!(time >= segment->EndTime)) {
                    const float end_x = segment->EndX, end_y = segment->EndY, end_time = segment->EndTime;
                    segment->EndX = split_x; segment->EndY = split_y; segment->EndTime = time;
                    const auto result = Query_Object_Layers_ZD(self, query);
                    if (result != 0) return result;
                    segment->StartX = split_x; segment->StartY = split_y; segment->StartTime = time;
                    segment->EndX = end_x; segment->EndY = end_y; segment->EndTime = end_time;
                }
            }
        }
    }
    return Query_Object_Layers_ZD(self, query);
}
REIMPL_REPLACE(0x14059a630, leaf::Query_Braking_Segment_ZK);

bool Adjust_Path_Cost_ZK(void* self, float* cost, std::int32_t move, void* query, float speed) {
    auto* e = static_cast<Evaluator_ZK*>(self);
    auto* q = static_cast<Segment_ZK*>(query);
    float point[3] = {q->EndX, q->EndY, 0.0f};
    const float start_y = q->StartY, start_x = q->StartX;
    if (!Point_Inside_Mode_Bounds_NF(point, 0.0f)) {
        if (static_cast<std::uint32_t>(move - 25) < 8) return false;
        float clearance = *engine::config::Game_Constants_Field<float,0x1430>() * e->Radius;
        const float y = start_y - e->Start[1], x = start_x - e->Start[0];
        const float distance = Root_ZK(y * y + x * x);
        const float delta = e->Speed - e->StopSpeed;
        clearance = clearance + e->Clearance + 0.0f + (delta * delta) / (e->Acceleration * 2.0f) + 100.0f;
        if ((distance > clearance || move == 4 || static_cast<std::uint32_t>(move - 15) < 2) &&
            Point_Inside_Mode_Bounds_NF(e->Start, 0.0f) && Point_Inside_Mode_Bounds_NF(e->Goal, 0.0f)) return false;
        *cost = *engine::config::Game_Constants_Field<float,0x145c>() * *cost;
    }
    // Jump table bytes at 0x140599774 and RVA targets at 0x140599754 checked against image.
    switch (move) {
    case 1: *cost = *cost * 0.99f; break;
    case 2: case 3: case 13: case 14: {
        const float y = point[1] - e->Goal[1], x = point[0] - e->Goal[0], z = point[2] - e->Goal[2];
        const float ratio = Root_ZK(y * y + x * x + z * z) / 400.0f;
        // MAXSS takes its second operand on unordered/equal inputs.
        const float divisor = 1.0f > ratio ? 1.0f : ratio;
        *cost = (0.5f / divisor + 1.0f) * *cost;
        break;
    }
    case 4: *cost = *cost * 0.98f; break;
    case 7: case 18: *cost = *engine::config::Game_Constants_Field<float,0x143c>() * *cost; break;
    case 11: case 12: case 15: case 16: *cost = *engine::config::Game_Constants_Field<float,0x1454>() * *cost; break;
    case 17: case 21: case 22: *cost = e->MoveScale * *cost; break;
    case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: {
        void* grid = *engine::modes::Tactical_Perception_Grid_Field<void*>();
        if (grid && e->Object) {
            void* player = collision::Find_Owner_By_Index(
                ::players::Primary_Field<void>(), static_cast<Player_Object_ZK*>(e->Object)->PlayerIndex);
            const float threat = Sample_Threat_Grid_PH(grid, point, player);
            if (!(e->ThreatThreshold > threat)) {
                const float weighted = threat * e->ThreatWeight + 1.0f;
                *cost = (weighted > 1.0f ? weighted : 1.0f) * *cost;
            }
        }
        break;
    }
    default: break;
    }
    if (e->LayerQuery) {
        const auto layers = Query_Braking_Segment_ZK(self, query, move, speed);
        float multiplier;
        if (e->LayerMask & layers) {
            if (layers & 0xfffffffeU) {
                const float y = start_y - e->Start[1], x = start_x - e->Start[0], z = 0.0f - e->Start[2];
                const float clearance = *engine::config::Game_Constants_Field<float,0x1430>() * e->Radius;
                const float distance = Root_ZK(y * y + x * x + z * z);
                if ((distance > clearance + e->Clearance + 0.0f && e->RejectDistant) || move == 4 ||
                    static_cast<std::uint32_t>(move - 15) < 2) return false;
            }
            const float denominator = *engine::config::Game_Constants_Field<float,0x13f8>();
            auto* mode = *engine::modes::Manager_Field<game::GameModeClass*,0x38>();
            const auto kind = mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
            multiplier = *engine::config::Game_Constants_Offset<float>(kind == 2 ? 0x1418 : 0x1474) / denominator;
        } else {
            if (!e->PenalizeOther || !(layers & 0x1c)) return true;
            multiplier = *engine::config::Game_Constants_Field<float,0x1418>() / *engine::config::Game_Constants_Field<float,0x13f8>();
        }
        *cost = multiplier * *cost;
    }
    return true;
}
REIMPL_REPLACE(0x140599380, leaf::Adjust_Path_Cost_ZK);
}

namespace {
struct Point_ZK { float X, Y, Z; };
static_assert(sizeof(Point_ZK) == 12);
struct Path_Point_ZK {
    Point_ZK Position;
    Point_ZK Direction;
    float Speed;
    std::uint8_t Pad1C[0x14];
    float Time;
};
static_assert(offsetof(Path_Point_ZK, Position) == 0);
static_assert(offsetof(Path_Point_ZK, Direction) == 0xc);
static_assert(offsetof(Path_Point_ZK, Speed) == 0x18);
static_assert(offsetof(Path_Point_ZK, Time) == 0x30);
static_assert(sizeof(Path_Point_ZK) == 0x34);
struct Line_ZK { void* Primitive; void* Scene; void* Model; std::uint8_t Attached; std::uint8_t Padding[7]; };
static_assert(offsetof(Line_ZK, Primitive) == 0);
static_assert(offsetof(Line_ZK, Scene) == 8);
static_assert(offsetof(Line_ZK, Model) == 0x10);
static_assert(offsetof(Line_ZK, Attached) == 0x18);
static_assert(sizeof(Line_ZK) == 0x20);
struct Debug_Path_ZK {
    std::uint8_t Pad00[0x148];
    game_stl::Vector<Line_ZK*> Lines;
    game_stl::Vector<float> Times;
};
static_assert(offsetof(Debug_Path_ZK, Lines) == 0x148);
static_assert(offsetof(Debug_Path_ZK, Times) == 0x160);
struct Terrain_Mode_ZK { std::uint8_t Pad00[0x338]; void* Terrain; };
static_assert(offsetof(Terrain_Mode_ZK, Terrain) == 0x338);
template<class Fn> Fn Slot_ZK(void* object, std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
void Assign_Ref_ZK(void*& member, void* value) {
    if (member != value) {
        // signature from call sites 0x140599e86/e97, 0x140599f5e/f70,
        // 0x14059a1da/1ec, 0x14059a361/372, 0x14059a485/497: rcx only.
        if (member) Slot_ZK<void (*)(void*)>(member, 1)(member);
        member = value;
        if (value) Slot_ZK<void (*)(void*)>(value, 0)(value);
    }
}
Line_ZK* Allocate_Line_ZK() {
    auto* line = static_cast<Line_ZK*>(game_stl::Game_New(0x20));
    if (!line) return nullptr;
    line->Primitive = nullptr; line->Model = nullptr; line->Attached = 0; line->Scene = nullptr;
    void* memory = game_stl::Game_New(0x990);
    void* primitive = memory ? leaf::Construct_Line_Sub_NB(memory, 0) : nullptr;
    Assign_Ref_ZK(line->Primitive, primitive);
    return line;
}
void Attach_Debug_Line_ZK(Line_ZK* line, void* scene, const Point_ZK* start, const Point_ZK* end,
                          const char* texture, const float* color, float width) {
    void* old_scene = line->Scene;
    if (old_scene && old_scene != scene && line->Model) {
        // signature from call sites 0x140599ed7, 0x14059a15a (rule 14), 0x14059a400 (rule 14):
        // rcx = old scene, rdx = null-tested model loaded after the xmm1 temporary.
        Slot_ZK<void (*)(void*, void*)>(old_scene, 6)(old_scene, line->Model);
    }
    line->Scene = scene;
    if (leaf::Create_Line_SI(line->Primitive, &start->X, &end->X, texture, color, width, nullptr, 1) &&
        (!line->Attached || old_scene != line->Scene)) {
        line->Attached = 1;
        void* memory = game_stl::Game_New(0x150);
        void* model = memory ? leaf::ModelClass_Construct_RO(memory) : nullptr;
        Assign_Ref_ZK(line->Model, model);
        engine::graphics::Set_Model_Renderable(line->Model, nullptr);
        engine::graphics::Set_Model_Renderable(line->Model, line->Primitive);
        // signature from call sites 0x140599f94, 0x14059a210, 0x14059a4bb: rcx scene, rdx model.
        Slot_ZK<void (*)(void*, void*)>(line->Scene, 5)(line->Scene, line->Model);
    }
}
void Append_Debug_Line_ZK(Debug_Path_ZK* owner, Line_ZK* line) {
    if (owner->Lines.Last == owner->Lines.End) {
        leaf::Insert_Qword_Vector_TB(&owner->Lines, owner->Lines.Last, reinterpret_cast<const std::uint64_t*>(&line));
    } else *owner->Lines.Last++ = line;
}
void Append_Debug_Time_ZK(Debug_Path_ZK* owner, const float* time) {
    if (owner->Times.Last == owner->Times.End) {
        leaf::Insert_Dword_Reallocate_TA(&owner->Times, owner->Times.Last, reinterpret_cast<const std::uint32_t*>(time));
    } else *owner->Times.Last++ = *time;
}
const char* Debug_Texture_ZK() { return engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str(); }
}
namespace leaf {
void Draw_Debug_Path_ZK(void* self, void* path) {
    if (!*engine::config::Game_Constants_Field<std::uint8_t,0x1481>()) return;
    auto* owner = static_cast<Debug_Path_ZK*>(self);
    auto* points = static_cast<game_stl::Vector<Path_Point_ZK>*>(path);
    auto* mode = *engine::modes::Manager_Field<game::GameModeClass*,0x38>();
    // signature from call site 0x140599b9f: rcx mode, rdx untouched incoming path.
    void* scene = Slot_ZK<void* (*)(void*, void*)>(mode, 32)(mode, path);
    float color[4];
    engine::graphics::Color_Constructor<float* (*)(float*, std::int32_t, std::int32_t, std::int32_t, std::int32_t)>(color, 255, 0, 0, 255);
    std::uint32_t previous = 0;
    if (static_cast<std::uint32_t>(points->size()) > 1) {
        std::uint32_t current = 1;
        do {
            auto* a = reimpl::original<Path_Point_ZK* (*)(void*, std::uint32_t)>(0x14054fc40)(path, previous);
            auto* b = reimpl::original<Path_Point_ZK* (*)(void*, std::uint32_t)>(0x14054fc40)(path, current);
            Point_ZK start = a->Position, end = b->Position;
            const float end_time = b->Time, start_time = a->Time;
            mode = *engine::modes::Manager_Field<game::GameModeClass*,0x38>();
            if (mode->Get_Sub_Mode_Type() == game::SubGameModeType::Land) {
                auto* land = *engine::modes::Manager_Field<void*,0x38>();
                // Bounds buffer spans [rsp+0x90,rsp+0xd0); slot 65 returns the bounds pointer.
                // signature from call sites 0x140599d3c/0x140599dbd: rcx mode, rdx output.
                alignas(16) float bounds_storage[16];
                auto* bounds = Slot_ZK<float* (*)(void*, void*)>(land, 65)(land, bounds_storage);
                if (!(std::fabs(start.X - bounds[0]) > bounds[3]) && !(std::fabs(start.Y - bounds[1]) > bounds[4]))
                    start.Z = Terrain_Bilinear_Height_CE(static_cast<Terrain_Mode_ZK*>(land)->Terrain, start.X, start.Y) + 5.0f;
                bounds = Slot_ZK<float* (*)(void*, void*)>(land, 65)(land, bounds_storage);
                if (!(std::fabs(end.X - bounds[0]) > bounds[3]) && !(std::fabs(end.Y - bounds[1]) > bounds[4]))
                    end.Z = Terrain_Bilinear_Height_CE(static_cast<Terrain_Mode_ZK*>(land)->Terrain, end.X, end.Y) + 5.0f;
            }
            Line_ZK* line = Allocate_Line_ZK();
            Attach_Debug_Line_ZK(line, scene, &start, &end, Debug_Texture_ZK(), color, 2.0f);
            Append_Debug_Line_ZK(owner, line);
            if (!(start_time >= end_time)) {
                float side_y = end.Y - start.Y, side_x = end.X - start.X;
                const float dz = end.Z - start.Z;
                const float squared = side_y * side_y + side_x * side_x + dz * dz;
                if (squared > 0.0f) {
                    float inverse = std::bit_cast<float>(0x5f375a86 - (std::bit_cast<std::int32_t>(squared) >> 1));
                    const float half = squared * 0.5f;
                    inverse = inverse * (1.5f - (half * inverse) * inverse);
                    inverse = (1.5f - (half * inverse) * inverse) * inverse;
                    side_x = side_x * inverse; side_y = side_y * inverse;
                }
                side_y = -side_y;
                void* memory = game_stl::Game_New(0x20);
                line = memory ? static_cast<Line_ZK*>(Construct_Line_Holder_OY(memory, 0)) : nullptr;
                Point_ZK left = {end.X - side_y * 25.0f, end.Y - side_x * 25.0f, end.Z - 0.0f};
                Point_ZK right = {side_y * 25.0f + end.X, side_x * 25.0f + end.Y, end.Z + 0.0f};
                Attach_Debug_Line_ZK(line, scene, &right, &left, Debug_Texture_ZK(), color, 6.0f);
                Append_Debug_Line_ZK(owner, line);
                Append_Debug_Time_ZK(owner, &end_time);
                float time = start_time + *engine::config::Game_Constants_Field<float,0x1484>();
                if (end_time > time) {
                    side_x = side_x * 10.0f; side_y = side_y * 10.0f;
                    const float side_z = 0.0f * 10.0f;
                    do {
                        const float fraction = (time - start_time) / (end_time - start_time);
                        const float t = 0.0f > fraction ? 0.0f : (1.0f < fraction ? 1.0f : fraction);
                        const float z = (end.Z - start.Z) * t + start.Z;
                        const float y = (end.Y - start.Y) * t + start.Y;
                        const float x = t * (end.X - start.X) + start.X;
                        line = Allocate_Line_ZK();
                        left = {x - side_y, y - side_x, z - side_z};
                        right = {x + side_y, side_x + y, side_z + z};
                        Attach_Debug_Line_ZK(line, scene, &right, &left, Debug_Texture_ZK(), color, 6.0f);
                        Append_Debug_Line_ZK(owner, line);
                        Append_Debug_Time_ZK(owner, &time);
                        time = time + *engine::config::Game_Constants_Field<float,0x1484>();
                    } while (end_time > time);
                }
            }
            previous = current; ++current;
        } while (current < static_cast<std::uint32_t>(points->size()));
    }

}
REIMPL_REPLACE(0x140599b60, leaf::Draw_Debug_Path_ZK);
}

namespace {
// Search chain record copied by 0x140597dc0 before reversing the path.
struct Search_Point_ZK {
    Point_ZK Position;
    float Heading;
    std::int32_t Move;
    float Time;
    float Speed;
    std::uint8_t Pad1C[4];
    Search_Point_ZK* Previous;
};
static_assert(offsetof(Search_Point_ZK, Position) == 0);
static_assert(offsetof(Search_Point_ZK, Heading) == 0xc);
static_assert(offsetof(Search_Point_ZK, Move) == 0x10);
static_assert(offsetof(Search_Point_ZK, Time) == 0x14);
static_assert(offsetof(Search_Point_ZK, Speed) == 0x18);
static_assert(offsetof(Search_Point_ZK, Previous) == 0x20);
struct Search_Chain_ZK { Search_Point_ZK* First; };
static_assert(offsetof(Search_Chain_ZK, First) == 0);
struct Turn_Parameters_ZK {
    std::uint8_t Pad00[0x184]; float TimeStep;
    std::uint8_t Pad188[0x10]; float AngleStep;
    std::uint8_t Pad19C[0x10]; float TurnX; float TurnY;
};
static_assert(offsetof(Turn_Parameters_ZK, TimeStep) == 0x184);
static_assert(offsetof(Turn_Parameters_ZK, AngleStep) == 0x198);
static_assert(offsetof(Turn_Parameters_ZK, TurnX) == 0x1ac);
static_assert(offsetof(Turn_Parameters_ZK, TurnY) == 0x1b0);
float Sin_ZK(float value) {
    if ((std::bit_cast<std::uint32_t>(value) & 0x7f800000U) <= 0x1d000000U) return value;
    return foundation::Sine(value);
}
float Cos_ZK(float value) {
    if ((std::bit_cast<std::uint32_t>(value) & 0x7f800000U) <= 0x1d000000U) return 1.0f;
    return foundation::Cosine(value);
}
void Append_Point_ZK(game_stl::Vector<Point_ZK>& vector, const Point_ZK* value) {
    if (vector.Last == vector.End) leaf::Insert_Triple_Vector_TB(&vector, vector.Last, value);
    else *vector.Last++ = *value;
}
void Append_Float_ZK(game_stl::Vector<float>& vector, const float* value) {
    if (vector.Last == vector.End) leaf::Insert_Dword_Reallocate_TA(&vector, vector.Last, reinterpret_cast<const std::uint32_t*>(value));
    else *vector.Last++ = *value;
}
void Append_Move_ZK(game_stl::Vector<std::int32_t>& vector, const std::int32_t* value) {
    if (vector.Last == vector.End) leaf::Insert_Dword_SW(&vector, vector.Last, value);
    else *vector.Last++ = *value;
}
void Append_Key_ZK(game_stl::Vector<Path_Point_ZK>* path, const Point_ZK* position) {
    Point_ZK zero = {0.0f, 0.0f, 0.0f};
    leaf_h::Record52 storage;
    auto* value = leaf_h::Construct_Record52(&storage, reinterpret_cast<const std::uint32_t*>(position), reinterpret_cast<const std::uint32_t*>(&zero));
    if (path->Last == path->End) leaf::Insert_Record52_SZ(path, path->Last, value);
    else {
        leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(path->Last), reinterpret_cast<const leaf_h::ToolTipInfo*>(value));
        ++path->Last;
    }
}
Path_Point_ZK* Last_Key_ZK(void* path, std::int32_t delta) {
    auto* keys = static_cast<game_stl::Vector<Path_Point_ZK>*>(path);
    const auto index = static_cast<std::uint32_t>(static_cast<std::int32_t>(keys->size()) + delta);
    return reinterpret_cast<Path_Point_ZK*>(reinterpret_cast<LocomotorSubObject*>(path)->Key_Or_Default(index));
}
}
namespace leaf {
std::uint32_t Reconstruct_Path_ZK(void* self, void* chain, void* output) {
    auto* e = static_cast<Evaluator_ZK*>(self);
    auto* turn = static_cast<Turn_Parameters_ZK*>(self);
    auto* keys = static_cast<game_stl::Vector<Path_Point_ZK>*>(output);
    const float speed = e->Speed * e->MoveScale;
    game_stl::Vector<Point_ZK> positions{};
    game_stl::Vector<std::int32_t> moves{};
    game_stl::Vector<float> speeds{}, headings{}, times{};
    for (auto* node = static_cast<Search_Chain_ZK*>(chain)->First; node; node = node->Previous) {
        Append_Point_ZK(positions, &node->Position);
        Append_Move_ZK(moves, &node->Move);
        Append_Float_ZK(headings, &node->Heading);
        Append_Float_ZK(times, &node->Time);
        Append_Float_ZK(speeds, &node->Speed);
    }
    std::uint32_t result = 0;
    if (positions.size() != 0) {
        if (positions.First != positions.Last) {
            auto* first = positions.First;
            auto* last = positions.Last;
            do {
                --last;
                if (first == last) break;
                const Point_ZK temporary = *first;
                *first++ = *last; *last = temporary;
            } while (first != last);
        }
        std::reverse(moves.First, moves.Last);
        std::reverse(speeds.First, speeds.Last);
        std::reverse(headings.First, headings.Last);
        std::reverse(times.First, times.Last);
        if (positions.size() >= 2) {
            for (std::uint32_t index = 0; index < positions.size(); ++index) {
                const float radians = headings.First[index] * 0.017453292f;
                const float sine = Sin_ZK(radians), cosine = Cos_ZK(radians);
                const std::int32_t move = moves.First[index];
                if (move == 17 || move == 21 || move == 22) {
                    const std::uint32_t previous = index - 1;
                    Point_ZK position = positions.First[previous];
                    float heading = headings.First[previous];
                    float time = times.First[previous];
                    const std::int32_t previous_move = moves.First[previous];
                    float sweep[2];
                    // Each tangent output occupies a 12-byte local in the original frame.
                    Point_ZK tangent;
                    const bool found = move == 17 ? Tangent_To_Destination_OF(self, &position.X, heading, previous_move == 15, &tangent.X, sweep) :
                        Tangent_From_Point_OF(self, &position.X, heading, e->Goal, move == 21, &tangent.X, sweep);
                    if (found) {
                        float remaining = (360.0f / 6.2831855f) * sweep[0];
                        heading = heading * 0.017453292f;
                        float current_sine = Sin_ZK(heading), current_cosine = Cos_ZK(heading);
                        if (turn->AngleStep * 2.0f < remaining) {
                            do {
                                const float x = turn->TurnX, y = turn->TurnY;
                                const bool positive = move == 17 ? previous_move == 15 : move == 21;
                                float dz, dx, dy, angle;
                                if (positive) {
                                    dz = x * 0.0f + y * 0.0f;
                                    dx = y * -current_sine + x * current_cosine;
                                    dy = x * current_sine + y * current_cosine;
                                    angle = turn->AngleStep;
                                } else {
                                    dz = x * 0.0f - y * 0.0f;
                                    dx = x * current_cosine - -current_sine * y;
                                    dy = x * current_sine - current_cosine * y;
                                    angle = -turn->AngleStep;
                                }
                                angle = angle * 0.017453292f;
                                position.Z = position.Z + dz;
                                position.X = position.X + dx;
                                position.Y = position.Y + dy;
                                const float c = Cos_ZK(angle);
                                const float a = Sin_ZK(angle);
                                time = time + turn->TimeStep;
                                const float first = current_cosine * a;
                                current_cosine = current_cosine * c - current_sine * a;
                                current_sine = first + current_sine * c;
                                Append_Key_ZK(keys, &position);
                                auto* key = Last_Key_ZK(output, -1);
                                key->Speed = speed; key->Time = time;
                                key->Direction = {current_cosine, current_sine, 0.0f};
                                remaining = remaining - turn->AngleStep;
                            } while (turn->AngleStep * 2.0f < remaining);
                        }
                    }
                }
                Append_Key_ZK(keys, positions.First + index);
                auto* key = Last_Key_ZK(output, -1);
                const bool stopped = move == 8 || move == 9 || move == 23 || move == 24;
                const bool turning = move == 17 || move == 21 || move == 22;
                key->Speed = turning ? speed : speeds.First[index];
                key->Time = times.First[index];
                key->Direction = {cosine, sine, 0.0f};
                if (stopped) Last_Key_ZK(output, -2)->Speed = 0.0f;
            }
            const auto count = static_cast<std::uint32_t>(keys->size());
            if (count > 1) {
                const auto last = count - 1;
                const float old_speed = reinterpret_cast<LocomotorSubObject*>(output)->Key_Speed(last);
                auto* mode = *engine::modes::Manager_Field<game::GameModeClass*,0x38>();
                float final_speed;
                if (mode->Get_Sub_Mode_Type() == game::SubGameModeType::Space) {
                    final_speed = *engine::config::Game_Constants_Field<std::uint8_t,0x1551>() ? *engine::config::Game_Constants_Field<float,0x1554>() : 0.0f;
                } else final_speed = e->Speed;
                if (old_speed != final_speed && e->Object) {
                    // GameObjectClass slot 2, behavior 1, and locomotor slot 92; signature from
                    // call sites 0x140598bc2 (rcx,edx), 0x140598bd4 (rcx; float result).
                    void* behavior = Slot_ZK<void* (*)(void*, std::int32_t)>(e->Object, 2)(e->Object, 1);
                    if (behavior) {
                        const float deceleration = Slot_ZK<float (*)(void*)>(behavior, 92)(behavior);
                        const auto* a = static_cast<Point_ZK*>(Get_Entry_Clamped(output, count - 2));
                        const auto* b = static_cast<Point_ZK*>(Get_Entry_Clamped(output, last));
                        const float y = b->Y - a->Y, x = b->X - a->X, z = b->Z - a->Z;
                        const float distance = Root_ZK(y * y + x * x + z * z);
                        const float discriminant = old_speed * old_speed - deceleration * 2.0f * distance;
                        if (discriminant > 0.0f) {
                            const float root = Root_ZK(discriminant);
                            final_speed = old_speed <= root ? old_speed : root;
                        }
                        reinterpret_cast<LocomotorSubObject*>(output)->Set_Key_Speed(last,final_speed);
                        const float extra = (old_speed - final_speed) / deceleration -
                            (std::fabs(old_speed * old_speed - final_speed * final_speed) / (deceleration * 2.0f)) / old_speed;
                        const float delay = extra >= 0.0f ? extra : 0.0f;
                        const float time = reinterpret_cast<LocomotorSubObject*>(output)->Key_Time(last);
                        reinterpret_cast<LocomotorSubObject*>(output)->Set_Key_Time(last,time+delay);
                    }
                }
            }
            Insert_Speed_Transition_Keys_OL(self, output);
            Draw_Debug_Path_ZK(self, output);
            result = 1;
        }
    }
    if (times.First) game_stl::Deallocate_Bytes(times.First, times.capacity() * 4);
    if (headings.First) game_stl::Deallocate_Bytes(headings.First, headings.capacity() * 4);
    if (speeds.First) game_stl::Deallocate_Bytes(speeds.First, speeds.capacity() * 4);
    if (moves.First) game_stl::Deallocate_Bytes(moves.First, moves.capacity() * 4);
    if (positions.First) game_stl::Deallocate_Bytes(positions.First, positions.capacity() * 12);
    return result;
}
REIMPL_REPLACE(0x140597dc0, leaf::Reconstruct_Path_ZK);
}

namespace {
struct Path_Request_ZK {
    Point_ZK Start, Goal;
    void* Object;
    Point_ZK StartRotation;
    Point_ZK GoalRotation;
    float Speed, TurnRate, Radius;
    std::uint32_t Limit;
    float Width, Length, ThreatThreshold, ThreatWeight, HeuristicScale, HeuristicDelay, DistanceFactor, Extra64;
    std::uint8_t Turning, Flying, GroundHeight, AllowStrafe, Flag6C;
    std::uint8_t Pad6D[3];
    std::uint32_t LayerMask;
    std::uint8_t PenalizeOther, RequireStop, AllowSpecial, RejectDistant;
};
static_assert(sizeof(Path_Request_ZK) == 0x78);
#define ZK_REQ(field, off) static_assert(offsetof(Path_Request_ZK, field) == off)
ZK_REQ(Start,0); ZK_REQ(Goal,0xc); ZK_REQ(Object,0x18); ZK_REQ(StartRotation,0x20); ZK_REQ(GoalRotation,0x2c);
ZK_REQ(Speed,0x38); ZK_REQ(TurnRate,0x3c); ZK_REQ(Radius,0x40); ZK_REQ(Limit,0x44);
ZK_REQ(Width,0x48); ZK_REQ(Length,0x4c); ZK_REQ(ThreatThreshold,0x50); ZK_REQ(ThreatWeight,0x54);
ZK_REQ(HeuristicScale,0x58); ZK_REQ(HeuristicDelay,0x5c); ZK_REQ(DistanceFactor,0x60); ZK_REQ(Extra64,0x64);
ZK_REQ(Turning,0x68); ZK_REQ(Flying,0x69); ZK_REQ(GroundHeight,0x6a); ZK_REQ(AllowStrafe,0x6b);
ZK_REQ(Flag6C,0x6c); ZK_REQ(LayerMask,0x70); ZK_REQ(PenalizeOther,0x74); ZK_REQ(RequireStop,0x75);
ZK_REQ(AllowSpecial,0x76); ZK_REQ(RejectDistant,0x77);
#undef ZK_REQ
using Cell_ZK=engine::pathfinding::Space_Search_Cell;
struct Thread_Epoch_ZK { std::uint8_t Pad00[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(Thread_Epoch_ZK,Epoch)==0xd4);
static_assert(sizeof(Cell_ZK)==12);
struct Visited_ZK {
    Cell_ZK Cell; std::uint8_t Pad0C[0x10]; float Cost;
    std::uint8_t Closed; std::uint8_t Pad21[7]; Visited_ZK* Next;
};
static_assert(offsetof(Visited_ZK,Cell)==0); static_assert(offsetof(Visited_ZK,Cost)==0x1c);
static_assert(offsetof(Visited_ZK,Closed)==0x20); static_assert(offsetof(Visited_ZK,Next)==0x28);
struct Bucket_ZK { std::uint32_t Epoch; std::uint8_t Pad04[4]; Visited_ZK* Head; };
static_assert(sizeof(Bucket_ZK)==16); static_assert(offsetof(Bucket_ZK,Epoch)==0); static_assert(offsetof(Bucket_ZK,Head)==8);
struct Queue_Node_ZK { Search_Point_ZK* Point; float Cost, Estimate; std::uint32_t Depth; std::uint8_t Pad14[4]; };
static_assert(sizeof(Queue_Node_ZK)==0x18);
static_assert(offsetof(Queue_Node_ZK,Point)==0); static_assert(offsetof(Queue_Node_ZK,Cost)==8);
static_assert(offsetof(Queue_Node_ZK,Estimate)==0xc); static_assert(offsetof(Queue_Node_ZK,Depth)==0x10);
struct Cache_ZK {
    Bucket_ZK* Buckets; std::uint8_t Pad08[0x28];
    foundation::Words3_Hash Hash; std::uint32_t Epoch, Used, BucketCount;
};
static_assert(offsetof(Cache_ZK,Buckets)==0); static_assert(offsetof(Cache_ZK,Hash)==0x30);
static_assert(offsetof(Cache_ZK,Epoch)==0x38); static_assert(offsetof(Cache_ZK,Used)==0x3c); static_assert(offsetof(Cache_ZK,BucketCount)==0x40);
struct Search_Evaluator_ZK {
    std::uint8_t Pad00[8]; game_stl::Vector<Queue_Node_ZK> Nodes; std::uint32_t NodeCount;
    std::uint8_t Pad24[4]; game_stl::Vector<Queue_Node_ZK*> Heap; std::uint32_t HeapCount;
    std::uint8_t Pad44[4]; game_stl::Vector<Search_Point_ZK> Points; std::uint32_t PointCount;
    std::uint8_t Pad64[4]; Cache_ZK Cache;
    std::uint32_t ExtraCount; std::uint8_t PadB4[4]; Path_Request_ZK Request;
    std::uint8_t Pad130[0x48]; std::uint32_t Epoch; std::uint8_t Initialized;
    std::uint8_t Pad17D[0x17]; float SpeedScale;
    std::uint8_t Pad198[8]; float TurnRadius;
    std::uint8_t Pad1A4[0x10]; float MinimumX, MinimumY;
    std::uint8_t Pad1BC[0x24]; Cell_ZK GoalCell;
};
#define ZK_SEARCH(field,off) static_assert(offsetof(Search_Evaluator_ZK,field)==off)
ZK_SEARCH(Nodes,8); ZK_SEARCH(NodeCount,0x20); ZK_SEARCH(Heap,0x28); ZK_SEARCH(HeapCount,0x40);
ZK_SEARCH(Points,0x48); ZK_SEARCH(PointCount,0x60); ZK_SEARCH(Cache,0x68); ZK_SEARCH(ExtraCount,0xb0);
ZK_SEARCH(Request,0xb8); ZK_SEARCH(Epoch,0x178); ZK_SEARCH(Initialized,0x17c);
ZK_SEARCH(SpeedScale,0x194); ZK_SEARCH(TurnRadius,0x1a0); ZK_SEARCH(MinimumX,0x1b4); ZK_SEARCH(MinimumY,0x1b8); ZK_SEARCH(GoalCell,0x1e0);
#undef ZK_SEARCH
struct Search_Object_ZK {
    std::uint8_t Pad00[0x80]; float Height; std::uint8_t Pad84[0x24]; void* Type;
    std::uint8_t PadB0[0x1e8]; void* BehaviorType;
};
static_assert(offsetof(Search_Object_ZK,Height)==0x80); static_assert(offsetof(Search_Object_ZK,Type)==0xa8); static_assert(offsetof(Search_Object_ZK,BehaviorType)==0x298);
struct Behavior_Type_ZK { std::uint8_t Pad00[0x16dc]; std::int32_t Kind; };
static_assert(offsetof(Behavior_Type_ZK,Kind)==0x16dc);
struct Object_Type_Speed_ZK { std::uint8_t Pad00[0xec]; float Speed; };
static_assert(offsetof(Object_Type_Speed_ZK,Speed)==0xec);
struct Path_Output_ZK { std::uint8_t Pad00[0x40]; float Speed; };
static_assert(offsetof(Path_Output_ZK,Speed)==0x40);
struct Query_ZK {
    float Width,Length,DirectionX,DirectionY,StartX,StartY,EndX,EndY,StartTime,EndTime,Extra28,Extra2C;
};
static_assert(sizeof(Query_ZK)==0x30);
static_assert(offsetof(Query_ZK,StartX)==0x10); static_assert(offsetof(Query_ZK,EndX)==0x18);
static_assert(offsetof(Query_ZK,Extra28)==0x28); static_assert(offsetof(Query_ZK,Extra2C)==0x2c);
float Wrap_ZK(float angle) { return ::Wrap_Degrees_180(angle); }
float Arc_Cos_ZK(float value) { return foundation::Arc_Cosine(value); }
Cell_ZK Cell_For_ZK(const Point_ZK& point,float heading) {
    return engine::pathfinding::Quantize_Space_Search_Cell(&point.X,heading);
}
bool Same_Cell_ZK(const Cell_ZK& a,const Cell_ZK& b) { return a.X==b.X && a.Y==b.Y && a.Heading==b.Heading; }
bool Revisit_Move_ZK(std::int32_t move) {
    switch(move) { case 1:case 5:case 6:case 7:case 8:case 9:case 11:case 12:case 15:case 16:case 18:case 19:case 20:case 21:case 22:return true; default:return false; }
}
Visited_ZK* Find_Cell_ZK(Search_Evaluator_ZK* e,const Cell_ZK* cell) {
    // Hash target 0x14059d110 is installed by constructor 0x14059686a/871;
    // it reads only rcx (three cell dwords) and returns eax. Call sites 0x14059b1a0/310.
    const auto hash = e->Cache.Hash(cell);
    auto* bucket = e->Cache.Buckets + hash % e->Cache.BucketCount;
    if (bucket->Epoch == e->Cache.Epoch) {
        for (auto* node=bucket->Head;node;node=node->Next) if (Same_Cell_ZK(node->Cell,*cell)) return node;
    }
    return nullptr;
}
float Length_ZK(Point_ZK point) { return Root_ZK(point.Y*point.Y+point.X*point.X+point.Z*point.Z); }
void Normalize_ZK(Point_ZK& point) { leaf::Normalize_Vector3_Fast_BP(&point); }
float Turning_Heuristic_ZK(Search_Evaluator_ZK* e,const Point_ZK& position,float heading,bool positive,float scale) {
    Point_ZK direction={e->Request.Goal.X-position.X,e->Request.Goal.Y-position.Y,0.0f};
    Normalize_ZK(direction);
    float angle=Length_ZK(direction);
    Point_ZK tangent=position;
    if (angle==0.0f) angle=Wrap_ZK(heading-e->Request.GoalRotation.Z)*0.017453292f;
    else {
        float destination_direction[2];
        leaf::Degrees_To_Cos_Sin_LB_Entry(&e->Request.GoalRotation,&destination_direction[0]);
        const float negative_sine=-destination_direction[1];
        const float radians=heading*0.017453292f;
        const float heading_sine=Sin_ZK(radians);
        Point_ZK normalized_heading={Cos_ZK(radians),heading_sine,0.0f};
        Normalize_ZK(normalized_heading);
        Point_ZK center;
        if (positive) center={e->Request.Goal.X+e->TurnRadius*negative_sine,e->Request.Goal.Y+e->TurnRadius*destination_direction[0],e->Request.Goal.Z+e->TurnRadius*0.0f};
        else center={e->Request.Goal.X-negative_sine*e->TurnRadius,e->Request.Goal.Y-destination_direction[0]*e->TurnRadius,e->Request.Goal.Z-e->TurnRadius*0.0f};
        Point_ZK offset={position.X-center.X,position.Y-center.Y,position.Z-center.Z};
        const float distance=Length_ZK(offset);
        const float radius=e->TurnRadius;
        const float maximum=radius<=distance?distance:radius;
        const float length=Root_ZK(maximum*maximum-radius*radius);
        const float rotation=Arc_Cos_ZK(length/maximum);
        Point_ZK toward={center.X-position.X,center.Y-position.Y,center.Z-position.Z};
        Normalize_ZK(toward);
        reimpl::original<void (*)(void*,float)>(0x1402bab90)(&toward,positive?-rotation:rotation);
        tangent={length*toward.X+position.X,length*toward.Y+position.Y,length*toward.Z+position.Z};
        Point_ZK a={tangent.X-center.X,tangent.Y-center.Y,tangent.Z-center.Z}; Normalize_ZK(a);
        Point_ZK b={e->Request.Goal.X-center.X,e->Request.Goal.Y-center.Y,e->Request.Goal.Z-center.Z}; Normalize_ZK(b);
        angle=Arc_Cos_ZK(b.Y*a.Y+b.X*a.X+b.Z*a.Z);
        const float cross=b.Y*a.X-b.X*a.Y;
        if ((positive?cross*-1.0f:cross)>0.0f) angle=6.2831855f-angle;
    }
    const float penalty=angle<=3.1415927f?1.0f:*engine::config::Game_Constants_Field<float,0x1450>();
    Point_ZK delta={position.X-tangent.X,position.Y-tangent.Y,position.Z-tangent.Z};
    return angle*e->TurnRadius*penalty+Length_ZK(delta)*scale;
}
}
namespace leaf {
void* Space_Path_Search_Query_ZK() {
    // The original b39420 backing is zero-initialized; its atexit target7f5530
    // is RET0. Use native once initialization and preserve all0x48 bytes.
    static_assert(sizeof(leaf_h::SentinelRecord)==0x48);
    static leaf_h::SentinelRecord query=[] {
        leaf_h::SentinelRecord record{};
        leaf_h::Init_Sentinel_Record(&record);
        return record;
    }();
    return &query;
}
static bool Search_Path_Impl_ZK(void* self,void* request,void* output,std::uint32_t* progress,
                                engine::application::Space_Stop_Trial* aligned) {
    auto* e=static_cast<Search_Evaluator_ZK*>(self);
    const float inverse_scale=1.0f/e->Request.HeuristicScale; // read before the request is copied
    e->Request=*static_cast<Path_Request_ZK*>(request);
    auto* object=static_cast<Search_Object_ZK*>(e->Request.Object);
    std::int32_t first_move,last_move;
    if (e->Request.Flying && (!object || static_cast<Behavior_Type_ZK*>(object->BehaviorType)->Kind!=0)) e->Request.Flying=0;
    if (e->Request.Flying) { e->Request.Turning=0; first_move=25;last_move=32; }
    else if(e->Request.Turning) {first_move=10;last_move=24;}
    else {first_move=0;last_move=e->Request.AllowSpecial?9:7;}
    auto* query=static_cast<Query_ZK*>(Space_Path_Search_Query_ZK());
    query->Width=e->Request.Radius; query->Length=e->Request.Radius;
    if(object && object->BehaviorType) Get_Type_Dimensions_YX(object->BehaviorType,&query->Width,&query->Length);
    query->Extra28=e->Request.Width;query->Extra2C=e->Request.Length;
    if(!e->Initialized) Initialize_Cache_Buffers_TW(self);
    ++e->Epoch;
    if(e->Epoch==0) {Resize_Cache_Tables_SW(&e->Cache,25000,50000);e->Epoch=1;}
    ++e->Cache.Epoch;e->NodeCount=0;e->HeapCount=0;e->ExtraCount=0;e->Cache.Used=0;e->PointCount=0;
    reinterpret_cast<LocomotorSubObject*>(output)->Reset();
    static_cast<Path_Output_ZK*>(output)->Speed=e->Request.Speed;
    Prepare_Projectile_Turn_ZF(self);
    const Cell_ZK start_cell=Cell_For_ZK(e->Request.Start,e->Request.StartRotation.Z);
    e->GoalCell=Cell_For_ZK(e->Request.Goal,e->Request.GoalRotation.Z);
    if(!e->Request.Flying && !e->Request.GroundHeight) {Create_Two_Point_Path_TR(self,output);return 1;}
    if(!e->Request.Flying) {e->Request.Start.Z=object->Height;e->Request.Goal.Z=object->Height;}
    if(start_cell.X==e->GoalCell.X && start_cell.Y==e->GoalCell.Y) {
        if(!e->Request.Turning || start_cell.Heading==e->GoalCell.Heading ||
            static_cast<float>(foundation::Absolute(static_cast<double>(Wrap_ZK(
                static_cast<float>(start_cell.Heading)/ engine::pathfinding::Space_Search_Grid().Scale[2]-static_cast<float>(e->GoalCell.Heading)/ engine::pathfinding::Space_Search_Grid().Scale[2]))))<*engine::config::Game_Constants_Field<float,0x142c>()) {
            Create_Two_Point_Path_TR(self,output);return 1;
        }
    }
    Clear_Effect_Resources_US(self);
    const float radius=object?*engine::config::Game_Constants_Field<float,0x1430>()*e->Request.Radius:0.0f;
    auto* type=object?static_cast<Object_Type_Speed_ZK*>(object->Type):nullptr;
    Search_Point_ZK* initial=nullptr;
    if(e->PointCount<e->Points.size()) initial=e->Points.First+e->PointCount++;
    Queue_Node_ZK* root=e->Nodes.First+e->NodeCount++;
    initial->Position=e->Request.Start; initial->Move=-1;
    const float start_time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    initial->Heading=Wrap_ZK(e->Request.StartRotation.Z);initial->Time=start_time;initial->Previous=nullptr;initial->Speed=type?type->Speed:0.0f;
    if(aligned) {aligned->InitialSpeed=initial->Speed;aligned->CruiseSpeed=e->Request.Speed;}
    root->Point=initial;root->Cost=0.0f;root->Depth=1;
    engine::pathfinding::Push_Search_Queue_Node(&e->Nodes,root);
    Add_Pathfinder_Record_NL(self,&start_cell,0.0f);
    *progress=0;
    while(*progress<e->Request.Limit && e->HeapCount!=0) {
        Queue_Node_ZK* current=e->Heap.First[1];
        e->Heap.First[1]=e->Heap.First[e->HeapCount];--e->HeapCount;
        std::uint32_t index=1;
        for(;;) {
            std::uint32_t chosen=index;
            const std::uint32_t left=index*2,right=index*2+1;
            if(left<=e->HeapCount && e->Heap.First[left]->Estimate<e->Heap.First[index]->Estimate) chosen=left;
            if(right<=e->HeapCount && e->Heap.First[right]->Estimate<e->Heap.First[chosen]->Estimate) chosen=right;
            if(chosen==index) break;
            auto* temporary=e->Heap.First[index]; e->Heap.First[index]=e->Heap.First[chosen];e->Heap.First[chosen]=temporary;index=chosen;
        }
        if(!current || !current->Point) return 0;
        Search_Point_ZK* source=current->Point;
        const Cell_ZK current_cell=Cell_For_ZK(source->Position,source->Heading);
        if(current_cell.X==e->GoalCell.X && current_cell.Y==e->GoalCell.Y) {
            if(!e->Request.Turning) {
                if(!e->Request.RequireStop || source->Move==4) {
                    if(aligned && source->Previous) aligned->Predecessor=source->Previous->Move;
                    return Reconstruct_Path_ZK(self,current,output);
                }
            } else if(current_cell.Heading==e->GoalCell.Heading ||
                static_cast<float>(foundation::Absolute(static_cast<double>(Wrap_ZK(
                    static_cast<float>(current_cell.Heading)/ engine::pathfinding::Space_Search_Grid().Scale[2]-static_cast<float>(e->GoalCell.Heading)/ engine::pathfinding::Space_Search_Grid().Scale[2]))))<*engine::config::Game_Constants_Field<float,0x142c>()) return Reconstruct_Path_ZK(self,current,output);
        }
        auto* current_global=(&engine::pathfinding::Space_Search_Grid().Current);*current_global=current_cell;
        if(auto* found=Find_Cell_ZK(e,current_global)) found->Closed=1;
        for(std::int32_t move=first_move;move<=last_move;++move) {
            Point_ZK position; float heading, time, speed=0.0f;
            const bool straight_stop=aligned && move==4 && source->Move!=1;
            if(straight_stop) {
                if(!Compute_Aligned_Stop_OH(self,current,&position.X,&heading,&time,&speed)) continue;
                ++aligned->Candidates;
            } else if(!Compute_Movement_Step_OH(self,static_cast<std::uint32_t>(move),current,&position.X,&heading,&time,&speed)) continue;
            const Cell_ZK cell=Cell_For_ZK(position,heading);
            auto* cell_global=(&engine::pathfinding::Space_Search_Grid().Candidate);*cell_global=cell;
            Visited_ZK* found=Find_Cell_ZK(e,cell_global);
            if(found && found->Closed && !Revisit_Move_ZK(move)) continue;
            e->MinimumX=position.X-radius;e->MinimumY=position.Y-radius;
            float cost=time-source->Time;
            // A split braking query may leave its start at the split point.
            // Each sibling must sweep from the original search node.
            query->StartX=source->Position.X;query->StartY=source->Position.Y;query->StartTime=source->Time;
            query->EndX=position.X;query->EndY=position.Y;query->EndTime=time;
            if(query->StartX==position.X && query->StartY==position.Y) {
                const float radians=heading*0.017453292f;
                const float sine=Sin_ZK(radians);query->DirectionX=Cos_ZK(radians);query->DirectionY=sine;
            } else {
                query->DirectionX=position.X-query->StartX;query->DirectionY=position.Y-query->StartY;
                const float length=Root_ZK(query->DirectionX*query->DirectionX+query->DirectionY*query->DirectionY);
                if(length!=0.0f) {query->DirectionX=query->DirectionX/length;query->DirectionY=query->DirectionY/length;}
            }
            if(!Adjust_Path_Cost_ZK(self,&cost,move,query,source->Speed)) continue;
            if(straight_stop) ++aligned->Cleared;
            const float total=cost+current->Cost;
            const bool cache= e->Request.Turning || !e->Request.RequireStop || cell.X!=e->GoalCell.X || cell.Y!=e->GoalCell.Y;
            if(found) {
                if(found->Cost<=total && !Revisit_Move_ZK(move)) continue;
                if(cache) found->Cost=total;
            }
            float heuristic=*engine::config::Game_Constants_Field<float,0x1454>();
            if(!e->Request.Turning) heuristic=Length_ZK({position.X-e->Request.Goal.X,position.Y-e->Request.Goal.Y,position.Z-e->Request.Goal.Z});
            else if(move==11||move==15) heuristic=Turning_Heuristic_ZK(e,position,heading,true,heuristic);
            else if(move==12||move==16) heuristic=Turning_Heuristic_ZK(e,position,heading,false,heuristic);
            else heuristic=heuristic*Length_ZK({position.X-e->Request.Goal.X,position.Y-e->Request.Goal.Y,position.Z-e->Request.Goal.Z});
            Search_Point_ZK* point=nullptr;
            if(e->PointCount<e->Points.size()) point=e->Points.First+e->PointCount++;
            Queue_Node_ZK* node=e->Nodes.First+e->NodeCount++;
            if(!node || !point) return 0;
            const float elapsed=(time-start_time)*e->SpeedScale;
            float maximum; std::memcpy(&maximum,progress+1,4);
            if(elapsed>maximum) std::memcpy(progress+1,&elapsed,4);
            const float weight=e->Request.HeuristicDelay<=elapsed?1.0f:inverse_scale;
            point->Position=position;point->Speed=speed;point->Heading=heading;point->Time=time;point->Move=move;point->Previous=source;
            node->Cost=total;node->Point=point;node->Estimate=weight*(heuristic/e->SpeedScale)+total;node->Depth=current->Depth+1;
            if(e->HeapCount<e->Heap.size()-1) {
                std::uint32_t slot=++e->HeapCount;
                while(slot>1) {
                    Queue_Node_ZK* parent=e->Heap.First[slot>>1];
                    if(parent->Estimate<=node->Estimate) break;
                    e->Heap.First[slot]=parent;slot>>=1;
                }
                e->Heap.First[slot]=node;
                if(straight_stop) ++aligned->Queued;
            }
            if(!found && cache) Add_Pathfinder_Record_NL(self,cell_global,total);
            ++*progress;
        }
        if(last_move==9) last_move=7; else if(last_move==24) last_move=22;
        if(e->HeapCount==0) return 0;
    }
    return 0;
}
bool Search_Path_ZK(void* self,void* request,void* output,std::uint32_t* progress) {
    return Search_Path_Impl_ZK(self,request,output,progress,nullptr);
}
REIMPL_REPLACE(0x14059a900, leaf::Search_Path_ZK);
}

namespace {
struct Path_State_ZK {
    game_stl::Vector<Path_Point_ZK> Keys; game_stl::Vector<std::uint32_t> Words;
    std::uint32_t Mode, Value34; float Scalar; std::uint32_t Value3C; float Speed; std::uint8_t Direct; std::uint8_t Pad45[3];
};
static_assert(sizeof(Path_State_ZK)==0x48);static_assert(offsetof(Path_State_ZK,Keys)==0);
static_assert(offsetof(Path_State_ZK,Direct)==0x44);
struct Command_ZK {
    Point_ZK Position; std::uint8_t Pad0C[0x18]; std::int32_t Kind; void* Target; void* Context;
    std::uint32_t Data38,Data3C,Data40; float Heading; std::uint32_t Flags,Layer,Data50; float Cost;
    std::uint32_t Data58; std::uint8_t ForcedHeading,KeepSpeed,Flag5E,Flag5F,Flag60,Flag61,Flag62,Flag63;
    std::uint32_t Padding64;
};
static_assert(sizeof(Command_ZK)==0x68);
#define ZK_COMMAND(field,off) static_assert(offsetof(Command_ZK,field)==off)
ZK_COMMAND(Position,0); ZK_COMMAND(Kind,0x24); ZK_COMMAND(Target,0x28);ZK_COMMAND(Heading,0x44);
ZK_COMMAND(Flags,0x48);ZK_COMMAND(Layer,0x4c);ZK_COMMAND(Cost,0x54);ZK_COMMAND(ForcedHeading,0x5c);ZK_COMMAND(KeepSpeed,0x5d);
#undef ZK_COMMAND
struct Coordinator_Object_ZK {
    void* Vtable; std::uint8_t Pad08[0x30]; std::uint8_t SignalObject[0x40]; Point_ZK Position;
    std::uint8_t Pad84[8]; float Heading;
    std::uint8_t Pad90[0x18]; Object_Type_Speed_ZK* Type;
    std::uint8_t PadB0[0x1e8]; void* BehaviorType;
    std::uint8_t Pad2A0[0xa8]; std::uint8_t Owner;
};
#define ZK_OBJECT(field,off) static_assert(offsetof(Coordinator_Object_ZK,field)==off)
ZK_OBJECT(SignalObject,0x38);ZK_OBJECT(Position,0x78);ZK_OBJECT(Heading,0x8c);ZK_OBJECT(Type,0xa8);ZK_OBJECT(BehaviorType,0x298);ZK_OBJECT(Owner,0x348);
#undef ZK_OBJECT
struct Coordinator_ZK {
    game_stl::Vector<Coordinator_Object_ZK*> Objects; std::uint8_t Pad18[0x40]; Path_State_ZK Path;
    std::uint8_t PadA0[0x48]; game_stl::Vector<Command_ZK> Commands;
    std::uint8_t Pad100[0xc0]; std::uint32_t State; std::uint32_t Layer;
    std::uint8_t Pad1C8[0x38]; Point_ZK Goal; float Speed;
    std::uint8_t Pad210[8]; std::int32_t Kind; std::uint8_t Pad21C[0x38]; float ExtraRadius;
};
#define ZK_COORD(field,off) static_assert(offsetof(Coordinator_ZK,field)==off)
ZK_COORD(Objects,0);ZK_COORD(Path,0x58);ZK_COORD(State,0x1c0);ZK_COORD(Commands,0xe8);ZK_COORD(Layer,0x1c4);
ZK_COORD(Goal,0x200);ZK_COORD(Speed,0x20c);ZK_COORD(Kind,0x218);ZK_COORD(ExtraRadius,0x254);
#undef ZK_COORD
struct Clearance_Request_ZK {
    Point_ZK Start,Goal; void* Object; std::uint32_t Layer,Extra24;
    float Radius,Extra2C,Scale,Extra34,Inflate; std::uint16_t Flags;
    std::uint8_t Flag3E,Flag3F,Flag40,Flag41; std::uint8_t Pad42[6];
};
static_assert(sizeof(Clearance_Request_ZK)==0x48);
#define ZK_CLEAR(field,off) static_assert(offsetof(Clearance_Request_ZK,field)==off)
ZK_CLEAR(Start,0);ZK_CLEAR(Goal,0xc);ZK_CLEAR(Object,0x18);ZK_CLEAR(Layer,0x20);ZK_CLEAR(Extra24,0x24);
ZK_CLEAR(Radius,0x28);ZK_CLEAR(Extra2C,0x2c);ZK_CLEAR(Scale,0x30);ZK_CLEAR(Extra34,0x34);ZK_CLEAR(Inflate,0x38);
ZK_CLEAR(Flags,0x3c);ZK_CLEAR(Flag3E,0x3e);ZK_CLEAR(Flag3F,0x3f);ZK_CLEAR(Flag40,0x40);ZK_CLEAR(Flag41,0x41);
#undef ZK_CLEAR
struct Ring_Search_ZK {
    std::uint8_t Pad00[0x20]; std::uint32_t Kind; Point_ZK Position;
    std::uint8_t Pad30[0x2d]; std::uint8_t Flag5D,Flag5E,Flag5F;
    std::uint8_t Pad60[0x48]; std::uint32_t Layer;
};
static_assert(offsetof(Ring_Search_ZK,Kind)==0x20);static_assert(offsetof(Ring_Search_ZK,Position)==0x24);
static_assert(offsetof(Ring_Search_ZK,Flag5D)==0x5d);static_assert(offsetof(Ring_Search_ZK,Flag5E)==0x5e);
static_assert(offsetof(Ring_Search_ZK,Flag5F)==0x5f);static_assert(offsetof(Ring_Search_ZK,Layer)==0xa8);
static_assert(sizeof(Ring_Search_ZK)==0xac);
Command_ZK* Last_Command_ZK(void* self) {return static_cast<Command_ZK*>(foundation::Last_Formation_Order(self));}
void* Search_Instance_ZK() {return engine::pathfinding::Get_Space_Pathfinder();}
void* Clearance_Instance_ZK() {return reimpl::original<void* (*)()>(0x1403b7cb0)();}
bool Ray_Clearance_ZK(const Point_ZK& start,const Point_ZK& end,std::uint32_t layer,float* distance) {
    return reimpl::original<bool (*)(void*,const Point_ZK*,const Point_ZK*,std::uint32_t,float*)>(0x1405a4c10)(Clearance_Instance_ZK(),&start,&end,layer,distance);
}
void Set_Key_Direction_ZK(void* path,std::int32_t index,const Point_ZK& direction) {
    reinterpret_cast<LocomotorSubObject*>(path)->Set_Key_Direction(static_cast<std::uint32_t>(index),&direction.X);
}
void Clear_Path_ZK(void* path) {reinterpret_cast<LocomotorSubObject*>(path)->Reset();}
void Construct_Path_ZK(Path_State_ZK& path) {leaf_h::Init_Default_Record(reinterpret_cast<leaf_h::DefaultRecord*>(&path));}
void Destroy_Path_ZK(Path_State_ZK& path) {reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();}
float Distance_XYZ_ZK(Point_ZK a,Point_ZK b) {const float x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;return Root_ZK(x*x+y*y+z*z);}
float Distance_XY_ZK(float x,float y) {return Root_ZK(x*x+y*y);}
float Normalize_Length_ZK(Point_ZK& point) {return normalize_constraint_vector(&point.X);}
Point_ZK Difference_ZK(const Point_ZK& a,const Point_ZK& b) {return {a.X-b.X,a.Y-b.Y,a.Z-b.Z};}
Point_ZK Facing_ZK(float degrees) {const float radians=degrees*0.017453292f;const float sine=Sin_ZK(radians);return {Cos_ZK(radians),sine,0.0f};}
void Add_Offset_Path_ZK(Coordinator_ZK* self,Coordinator_Object_ZK* object,const Command_ZK& command,Clearance_Request_ZK& request,const Point_ZK& destination,float cosine) {
    auto* path=&self->Path;
    const auto count=static_cast<std::uint32_t>(path->Keys.size());
    if(count<=1) return;
    const float radius=std::bit_cast<float>(command.Data40);
    if(!(radius>0.0f)) return;
    auto* a=static_cast<Point_ZK*>(leaf::Get_Entry_Clamped(path,count-2));
    auto* b=static_cast<Point_ZK*>(leaf::Get_Entry_Clamped(path,count-1));
    Point_ZK direction=Difference_ZK(*b,*a); Normalize_Length_ZK(direction);
    if(Length_ZK(direction)==0.0f) return;
    const float angle=std::bit_cast<float>(command.Data3C);
    if((std::bit_cast<std::uint32_t>(angle)&0x7f800000U)>0x1d000000U) cosine=Cos_ZK(angle);
    const float sine=Sin_ZK(angle);
    const float x=cosine*-direction.X-sine*-direction.Y;
    const float y=cosine*-direction.Y+sine*-direction.X;
    Point_ZK end={x*radius+destination.X,y*radius+destination.Y,-direction.Z*radius+destination.Z};
    float distance=0.0f; Ray_Clearance_ZK(destination,end,self->Layer,&distance);
    request.Goal={x*distance+destination.X,y*distance+destination.Y,-direction.Z*distance+destination.Z};
    Path_State_ZK alternate;Construct_Path_ZK(alternate);
    if(leaf::Refine_Path_Clearance_YO(Clearance_Instance_ZK(),&request,&alternate)) {
        auto* first=static_cast<Point_ZK*>(leaf::Get_Entry_Clamped(path,0));
        auto* second=static_cast<Point_ZK*>(leaf::Get_Entry_Clamped(path,1));
        Point_ZK original_direction=Difference_ZK(*second,*first);Normalize_Length_ZK(original_direction);
        first=static_cast<Point_ZK*>(leaf::Get_Entry_Clamped(&alternate,0));
        second=static_cast<Point_ZK*>(leaf::Get_Entry_Clamped(&alternate,1));
        Point_ZK alternate_direction=Difference_ZK(*second,*first);Normalize_Length_ZK(alternate_direction);
        if(alternate_direction.Y*original_direction.Y+alternate_direction.X*original_direction.X+alternate_direction.Z*original_direction.Z>0.0f) {
            Append_Key_ZK(&alternate.Keys,&destination);leaf::Assign_Path_Records_UB(path,&alternate);
        }
    }
    Destroy_Path_ZK(alternate);
    (void)object;
}
void Notify_No_Path_ZK(Coordinator_ZK* self,std::uint32_t index) {
    if(self->Commands.size()==1 && static_cast<std::int32_t>(self->Objects.size())!=0) {
        do {
            if(index<self->Objects.size()) {
                auto* object=self->Objects.First[index];
                if(object) leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object->SignalObject,10,0);
            }
            ++index;
        } while(index<static_cast<std::uint32_t>(self->Objects.size()));
    }
}
}
namespace leaf {
bool Build_Coordinator_Path_ZK(void* object_self,void* reference,const float* position,std::uint32_t orders) {
    if(!reference) return false;
    auto* self=static_cast<Coordinator_ZK*>(object_self);
    auto* object=static_cast<Coordinator_Object_ZK*>(reference);
    auto* path=&self->Path;
    const Point_ZK target={position[0],position[1],position[2]};
    if(self->Kind==1) {
        Command_ZK command=*Last_Command_ZK(self);
        Point_ZK destination;
        Clamp_Forecast_Target_XB(&command,&destination.X,object);
        float radius=0.0f;
        float offset_cosine=1.0f;
        for(std::uint32_t index=0;index<static_cast<std::uint32_t>(self->Objects.size());++index) {
            Coordinator_Object_ZK* item=index<self->Objects.size()?self->Objects.First[index]:nullptr;
            // GameObjectClass slot 2 (behavior id); locomotor slot 70. Signatures from
            // 0x1404182b1 (rcx,edx), 0x1404182c3 (rcx; al result).
            void* locomotor=Slot_ZK<void* (*)(void*,std::int32_t)>(item,2)(item,1);
            float size;
            if(item->Owner==0xff || Slot_ZK<bool (*)(void*)>(locomotor,70)(locomotor)) {
                Point_ZK first,second;
                reimpl::original<void (*)(void*,Point_ZK*,Point_ZK*)>(0x140396850)(item,&first,&second);
                const float spacing=::tiny::Get_Float_Field<0x16d4>(item->BehaviorType);
                size=(first.X*2.0f)/20.0f+spacing;
                const float other=(second.X*2.0f)/20.0f+spacing;
                size=size>other?size:other;
            } else {
                void* bounds=Slot_ZK<void* (*)(void*,std::int32_t)>(item,2)(item,22);
                size=(Path_Bounding_Radius_KY(bounds)*2.0f)/20.0f;
            }
            radius=size>radius?size:radius;
        }
        self->Goal=destination;radius=radius*20.0f*0.5f;
        if(Has_Mask_Bits_SD(&command,0x20)) {
            if(!Region_Cell_Is_Passable_CM(&engine::modes::Collision_Grid(),&destination.X,static_cast<std::int32_t>(self->Layer),0)) {
                Ring_Search_ZK search;
                Construct_Spatial_State_KL(&search,object);search.Layer=self->Layer;search.Position=destination;
                search.Kind=1;search.Flag5D=1;search.Flag5E=1;search.Flag5F=0;
                const bool found=Find_Ring_Position_NR(Get_Singleton_Token_TY(),&search,&destination.X);
                Destroy_Path_Storage_UP(&search);
                if(!found) return false;
            }
            Clear_Path_ZK(path);
            reimpl::original<void (*)(void*,const float*)>(0x14040ed70)(path,position);
            Append_Key_ZK(&path->Keys,&destination);
            if(command.ForcedHeading) Set_Key_Direction_ZK(path,1,Facing_ZK(command.Heading));
            path->Direct=1;return true;
        }
        Select_Target_Position_WW(self,&destination.X);
        if(!reimpl::original<bool (*)(void*,const float*,const float*,std::uint32_t,std::uint8_t)>(0x14050ee10)(&engine::modes::Collision_Grid(),&object->Position.X,&destination.X,self->Layer,0)) {
            Point_ZK unused;Clamp_Position_To_Mode_PT(&command,&unused.X,object);
            Point_ZK nearby={0.0f,0.0f,0.0f};
            if(!Find_Nearby_Region_Point_UX(&engine::modes::Collision_Grid(),&destination.X,&object->Position.X,0,static_cast<std::int32_t>(self->Layer),30,&nearby.X)) return false;
            destination=nearby;
        }
        bool direct=false;
        if(reimpl::original<bool (*)(void*,const float*,const float*,std::uint32_t,std::uint8_t)>(0x14050ee10)(&engine::modes::Collision_Grid(),position,&destination.X,self->Layer,0)) {
            float distance=0.0f;
            if(Ray_Clearance_ZK(object->Position,target,self->Layer,&distance)) direct=true;
            else {
                Clearance_Request_ZK test;
                test.Start=object->Position;test.Goal=target;test.Layer=self->Layer;test.Extra24=0;
                test.Extra2C=0.0f;test.Scale=1.0f;test.Extra34=1.5f;test.Inflate=0.0f;
                test.Flag3E=0;test.Flag3F=0;test.Flag40=0;test.Flag41=0;test.Flags=1;test.Object=object;test.Radius=radius;
                Path_State_ZK alternate;Construct_Path_ZK(alternate);
                if(Refine_Path_Clearance_YO(Clearance_Instance_ZK(),&test,&alternate)) {
                    const Point_ZK delta=Difference_ZK(target,object->Position);
                    const float length=Length_ZK(delta);
                    const float path_length=Compute_Path_Length_BU(&alternate);
                    if(length*1.9f>=path_length) direct=true;
                }
                Destroy_Path_ZK(alternate);
            }
        }
        Clearance_Request_ZK request;
        request.Layer=self->Layer;request.Goal=destination;request.Extra24=0;request.Flags=1;request.Flag3F=1;request.Flag41=1;
        request.Inflate=orders<2?0.0f:self->ExtraRadius*2.0f;
        request.Extra2C=0.0f;request.Scale=1.0f;request.Extra34=1.5f;request.Flag3E=0;request.Flag40=0;
        const float command_cost=command.Cost;
        if(command_cost!=1e18f) {request.Extra2C=command_cost;request.Scale=1.0f/(command_cost>1.0f?command_cost:1.0f);request.Flag40=1;}
        request.Start=direct?target:object->Position;request.Object=object;request.Radius=radius;
        if(orders==0) {Append_Key_ZK(&path->Keys,&request.Start);Append_Key_ZK(&path->Keys,&request.Goal);return true;}
        if(Refine_Path_Clearance_YO(Clearance_Instance_ZK(),&request,path)) {
            if(command.ForcedHeading && static_cast<std::int32_t>(path->Keys.size())!=0) {
                const Point_ZK facing=Facing_ZK(command.Heading);offset_cosine=facing.X;
                Set_Key_Direction_ZK(path,static_cast<std::int32_t>(path->Keys.size())-1,facing);
            }
            Add_Offset_Path_ZK(self,object,command,request,destination,offset_cosine);
            return true;
        }
        return false;
    }
    if(self->Kind!=2 || orders<=1) return false;
    Command_ZK* command=Last_Command_ZK(self);
    Point_ZK destination;Clamp_Forecast_Target_XB(command,&destination.X,object);Refresh_Object_Positions_MP(self);
    if(command->Flags&0x10) {
        if(Build_Single_Object_Path_ZC(self)) return true;
        self->State=3;return false;
    }
    Path_Request_ZK request;
    leaf_di::Initialize_Path_Request(&request);
    request.Limit=*engine::config::Game_Constants_Field<std::uint32_t,0x13f4>();request.LayerMask=command->Layer;
    if(static_cast<std::uint32_t>(self->Commands.size())>1) Select_Target_Position_WW(self,&destination.X);
    auto* mode=*engine::modes::Manager_Field<game::GameModeClass*,0x38>();
    const auto mode_kind=mode?static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode_kind==1) {
        if(command->Kind==3 && command->Target) {
            auto* other=static_cast<Coordinator_Object_ZK*>(command->Target);
            const float spacing=Scaled_Child_Value_KY_Entry(other->BehaviorType);
            Point_ZK direction=Difference_ZK(other->Position,object->Position);Normalize_Length_ZK(direction);
            destination.Z=destination.Z+direction.Z*spacing;destination.X=destination.X+direction.X*spacing;destination.Y=destination.Y+direction.Y*spacing;
        }
        request.AllowStrafe=0;
    } else {
        Point_ZK out;
        auto* point=Find_Ring_Position_PL(Search_Instance_ZK(),&out.X,object,&destination.X,0,0.0f,command->Layer,0,nullptr);
        destination={point[0],point[1],point[2]};
    }
    if(static_cast<Behavior_Type_ZK*>(object->BehaviorType)->Kind!=0) destination.Z=object->Position.Z;
    Capture_Object_Motion_PN(&request,object,reinterpret_cast<const std::uint32_t*>(&destination),reinterpret_cast<const std::uint32_t*>(&request.GoalRotation));
    // GameObjectClass slot 2; locomotor slot 73. Signature from call sites
    // 0x1404177d3 (rcx,edx), 0x1404177ef (rcx,rdx output,r8 point).
    void* locomotor=Slot_ZK<void* (*)(void*,std::int32_t)>(object,2)(object,1);
    if(!locomotor) return false;
    Point_ZK temporary;
    auto* orientation=Slot_ZK<Point_ZK* (*)(void*,Point_ZK*,const Point_ZK*)>(locomotor,73)(locomotor,&temporary,&destination);
    request.StartRotation=*orientation;
    auto* goal=Clamp_Position_To_Mode_PT(command,&temporary.X,object);self->Goal={goal[0],goal[1],goal[2]};
    void* bounds=Slot_ZK<void* (*)(void*,std::int32_t)>(object,2)(object,22);
    if(bounds) {request.Radius=Path_Bounding_Radius_KY(bounds)/20.0f;request.TurnRate=engine::modes::Minimum_Formation_Member_Turn_Rate(bounds);}
    if(command->ForcedHeading) {request.GoalRotation={0.0f,0.0f,command->Heading};request.Turning=1;}
    if(!command->KeepSpeed) request.Speed=self->Speed;
    const Point_ZK start_delta=Difference_ZK(request.Start,request.Goal);
    if(!(Length_ZK(start_delta)>=40.0f)) {Notify_No_Path_ZK(self,0);self->State=3;return false;}
    const float original_speed=request.Speed;
    for(;;) {
        const float old_speed=request.Speed;
        float new_speed=old_speed;
        const float turn_rate=Scaled_Field_38C_By_Mode(object->BehaviorType);
        float turn_radius=old_speed/(0.017453292f*turn_rate);
        void* movement=Slot_ZK<void* (*)(void*,std::int32_t)>(object,2)(object,1);
        if(!bounds && !command->ForcedHeading) {
            const float angle=object->Heading*0.017453292f;
            float sine=-Sin_ZK(angle),cosine=Cos_ZK(angle);
            const float squared=sine*sine+cosine*cosine;
            if(squared>0.0f) {
                float inverse=std::bit_cast<float>(0x5f375a86-(std::bit_cast<std::int32_t>(squared)>>1));
                inverse=inverse*(1.5f-((squared*0.5f)*inverse)*inverse);
                inverse=inverse*(1.5f-((squared*0.5f)*inverse)*inverse);
                sine=sine*inverse;cosine=inverse*cosine;
            }
            float x=object->Position.X,y=object->Position.Y;
            if(object->Type && movement && object->Type->Speed<old_speed) {
                // signature from call sites 0x140417b98/0x140417e8f: rcx; float xmm0.
                const float acceleration=Slot_ZK<float (*)(void*)>(movement,91)(movement);
                if(acceleration>0.0f) {
                    const float delta=object->Type->Speed*object->Type->Speed-old_speed*old_speed;
                    const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(delta)));
                    const float distance=absolute/(acceleration*2.0f);
                    const float heading=0.017453292f*object->Heading;
                    const float a=Sin_ZK(heading),b=Cos_ZK(heading);
                    x=x+distance*b;y=y+distance*a;
                }
            }
            const float one=Distance_XY_ZK(destination.X-(x+sine*turn_radius),destination.Y-(y+cosine*turn_radius));
            const float two=Distance_XY_ZK(destination.X-(x-sine*turn_radius),destination.Y-(y-cosine*turn_radius));
            const float heading=0.017453292f*object->Heading;
            float a=Sin_ZK(heading),b=Cos_ZK(heading);
            const float norm=Root_ZK(b*b+a*a);
            if(norm>0.0f) {a=(1.0f/norm)*a;b=(1.0f/norm)*b;}
            const float distance=Distance_XY_ZK(destination.X-x,destination.Y-y);
            if(turn_radius>one || turn_radius>two ||
               (-0.001>static_cast<double>(b*(destination.X-x)+a*(destination.Y-y)) && turn_radius*2.0f>distance)) {
                const float ratio=(distance*0.9f)/(turn_radius*2.0f);
                const float multiplier=0.1f>ratio?0.1f:ratio;
                const float scaled=multiplier*old_speed;
                new_speed=old_speed<scaled?old_speed:scaled;
                const float minimum=original_speed*0.1f;
                new_speed=new_speed>minimum?new_speed:minimum;
            }
        }
        if(movement) {
            const float acceleration=Slot_ZK<float (*)(void*)>(movement,91)(movement);
            if(acceleration>0.0f) {
                if(command->ForcedHeading) turn_radius=turn_radius*3.0f;
                const float distance=Distance_XY_ZK(object->Position.X-destination.X,object->Position.Y-destination.Y);
                float speed=old_speed;
                if(distance<(old_speed*old_speed)/acceleration+turn_radius) {
                    do {
                        speed=speed*0.9f;
                        if(speed<old_speed*0.1f) break;
                        turn_radius=speed/(0.017453292f*turn_rate);
                        if(command->ForcedHeading) turn_radius=turn_radius*3.0f;
                    } while(distance<turn_radius+(speed*speed)/acceleration);
                }
                new_speed=new_speed<speed?new_speed:speed;
            }
        }
        const float difference=static_cast<float>(foundation::Absolute(static_cast<double>(new_speed-old_speed)));
        if(difference>0.001f) {request.Speed=new_speed;continue;}
        if(command->Cost!=1e18f) {request.PenalizeOther=1;request.ThreatThreshold=command->Cost;request.ThreatWeight=1.0f/(command->Cost>1.0f?command->Cost:1.0f);}
        const float distance=Distance_XYZ_ZK(request.Goal,request.Start);
        std::uint32_t progress[2]={0,0};
        for(std::uint32_t attempt=0;;++attempt) {
            if(attempt>=*engine::config::Game_Constants_Field<std::uint32_t,0x1410>()) return false;
            // Before relaxing the stop for a fixed space destination, try shorter
            // straight segments. Prepare_Projectile_Turn_ZF scales the XY cells
            // with these segments. Keep the turn radius and collision layers.
            bool found=Search_Path_ZK(Search_Instance_ZK(),&request,path,progress);
            if(!found && attempt==0 && request.RequireStop && mode_kind==static_cast<int>(game::SubGameModeType::Space) &&
               command->Kind==1 && !command->Target && !request.Flying) {
                auto fine=request;
                fine.DistanceFactor*=0.5f;
                fine.Limit/=2;
                std::uint32_t trial[2]={};
                engine::application::Space_Stop_Trial stops{};
                const bool aligned=!command->ForcedHeading && !fine.Turning;
                found=Search_Path_Impl_ZK(Search_Instance_ZK(),&fine,path,trial,aligned?&stops:nullptr);
                engine::application::Observe_Space_Stop(object,&fine.Start.X,fine.StartRotation.Z,&fine.Goal.X,
                    trial[0],fine.Limit,aligned,found,stops);
            }
            if(found) {
                if(path->Keys.size()) engine::application::Observe_Space_Path(object,&request.Goal.X,
                    &path->Keys.Last[-1].Position.X,static_cast<unsigned>(path->Keys.size()),attempt,
                    static_cast<Search_Evaluator_ZK*>(Search_Instance_ZK())->Request.DistanceFactor);
                return true;
            }
            if(attempt!=0) {
                request.Extra64=request.Extra64+*engine::config::Game_Constants_Field<float,0x140c>();
                request.DistanceFactor=request.DistanceFactor+*engine::config::Game_Constants_Field<float,0x1408>();
                request.Limit=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(static_cast<float>(request.Limit)* *engine::config::Game_Constants_Field<float,0x1404>())));
                request.Turning=0;
                if(attempt>1) {
                    float maximum;std::memcpy(&maximum,progress+1,4);
                    const float increment=distance* *engine::config::Game_Constants_Field<float,0x1400>();
                    request.HeuristicDelay=increment+request.HeuristicDelay<=maximum?maximum:request.HeuristicDelay+increment;
                    request.HeuristicScale=request.HeuristicScale* *engine::config::Game_Constants_Field<float,0x13f8>();
                    if(attempt>2) {if(command->Layer==0x3f)request.Flag6C=1;request.LayerMask=3;if(attempt>3)request.Speed=request.Speed*0.5f;}
                }
            }
            request.AllowStrafe=0;request.RequireStop=0;
        }
    }
}
REIMPL_REPLACE(0x140417520, leaf::Build_Coordinator_Path_ZK);
}
