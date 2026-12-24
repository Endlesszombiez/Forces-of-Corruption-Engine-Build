#include "game/lua/script/debugger_state.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/fill_rect.hpp"
// Recovered leaf_kx routines. Descriptive names are used where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cmath>
#include <cstdio>
#include <map>
#include <string>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "game/lua/lua_bm/leaf_api_lua_bm.hpp"

namespace collision { void* Find_Object_By_Id(void* registry, std::uint32_t id); }

namespace {
struct Vec3 { float X, Y, Z; };
static_assert(sizeof(Vec3) == 12);
static_assert(offsetof(Vec3, X) == 0);
static_assert(offsetof(Vec3, Y) == 4);
static_assert(offsetof(Vec3, Z) == 8);
// Triangle input: three vertex pointers at +0,+8,+0x10 in the geometry callers.
struct Triangle { const Vec3* A; const Vec3* B; const Vec3* C; };
static_assert(offsetof(Triangle, A) == 0);
static_assert(offsetof(Triangle, B) == 8);
static_assert(offsetof(Triangle, C) == 0x10);
// ModelAnimsListClass (RTTI 0x1408596f0): two arrays of 119 pointer triples.
struct AnimTriple { void* First; void* Last; void* End; };
static_assert(sizeof(AnimTriple) == 0x18);
static_assert(offsetof(AnimTriple, First) == 0);
static_assert(offsetof(AnimTriple, Last) == 8);
static_assert(offsetof(AnimTriple, End) == 0x10);
struct ModelAnimsList {
    void* Vtable;
    std::uint32_t References;
    std::uint8_t Unknown0c[4];
    AnimTriple FirstAnimations[119];
    AnimTriple SecondAnimations[119];
};
static_assert(offsetof(ModelAnimsList, Vtable) == 0);
static_assert(offsetof(ModelAnimsList, References) == 8);
static_assert(offsetof(ModelAnimsList, FirstAnimations) == 0x10);
static_assert(offsetof(ModelAnimsList, SecondAnimations) == 0xb38);
// DrawRectClass (RTTI 0x140859a78, secondary 0x140859b38).
struct DrawRect {
    void* Vtable;
    float Color[4];
    std::uint8_t Base18[0x28];
    void* SecondaryVtable;
    std::uint32_t Flags;
    std::uint8_t Unknown4c[4];
    void* Edges[4];
    float Thickness;
};
static_assert(offsetof(DrawRect, Vtable) == 0);
static_assert(offsetof(DrawRect, Color) == 8);
static_assert(offsetof(DrawRect, SecondaryVtable) == 0x40);
static_assert(offsetof(DrawRect, Flags) == 0x48);
static_assert(offsetof(DrawRect, Edges) == 0x50);
static_assert(offsetof(DrawRect, Thickness) == 0x70);
// Eight 24-byte line vertices produced by 0x14026b700.
struct LineVertex { float X, Y, Z; std::uint32_t Color; float U, V; };
static_assert(sizeof(LineVertex) == 0x18);
static_assert(offsetof(LineVertex, X) == 0);
static_assert(offsetof(LineVertex, Y) == 4);
static_assert(offsetof(LineVertex, Z) == 8);
static_assert(offsetof(LineVertex, Color) == 0xc);
static_assert(offsetof(LineVertex, U) == 0x10);
static_assert(offsetof(LineVertex, V) == 0x14);
struct QuadPoint { float X, Y, Z; };
static_assert(sizeof(QuadPoint) == 12);
static_assert(offsetof(QuadPoint, X) == 0);
static_assert(offsetof(QuadPoint, Y) == 4);
struct QuadOwner {
    std::uint8_t Unknown00[0x60];
    float Left, Top, Right, Bottom;
    std::uint8_t Unknown70[0x408];
    QuadPoint Corners[4];
    std::uint8_t Unknown4a8[0x18];
    std::uint8_t Flip;
};
static_assert(offsetof(QuadOwner, Left) == 0x60);
static_assert(offsetof(QuadOwner, Top) == 0x64);
static_assert(offsetof(QuadOwner, Right) == 0x68);
static_assert(offsetof(QuadOwner, Bottom) == 0x6c);
static_assert(offsetof(QuadOwner, Corners) == 0x478);
static_assert(offsetof(QuadOwner, Flip) == 0x4c0);
// Model animation entry stride and jitter fields read by 0x140277570.
struct AnimEntry { std::uint8_t Unknown00[0x138]; float Jitter; std::uint8_t Unknown13c[0x5c]; };
static_assert(sizeof(AnimEntry) == 0x198);
static_assert(offsetof(AnimEntry, Jitter) == 0x138);
struct JitterOwner {
    std::uint8_t Unknown00[0x90]; AnimEntry* Animations;
    std::uint8_t Unknown98[8]; std::int32_t AnimationIndex;
    std::uint8_t Unknowna4[0x94]; std::int32_t WaitFrames; std::int32_t ActiveFrames;
};
static_assert(offsetof(JitterOwner, Animations) == 0x90);
static_assert(offsetof(JitterOwner, AnimationIndex) == 0xa0);
static_assert(offsetof(JitterOwner, WaitFrames) == 0x138);
static_assert(offsetof(JitterOwner, ActiveFrames) == 0x13c);
struct JitterTarget {
    std::uint8_t Unknown00[0x10]; Vec3 Position;
    std::uint8_t Unknown1c[0x78]; float Coefficients[27];
};
static_assert(offsetof(JitterTarget, Position) == 0x10);
static_assert(offsetof(JitterTarget, Coefficients) == 0x94);
std::uint32_t Random_Step() {
    auto* state = foundation::Free_Random_State_Field<std::uint32_t>();
    *state = *state * (std::uint32_t{1103515245}) + (std::uint32_t{3039});
    return (*state >> 10) & 0x7fff;
}
// Nested Lua-state lists used by 0x140243420.
struct LuaState {
    std::uint8_t Unknown00[0x58]; void* State;
    std::uint8_t Unknown60[0xc5]; std::uint8_t ChecksumEnabled;
    std::uint8_t Unknown126[2]; std::uint32_t Checksums;
};
static_assert(offsetof(LuaState, State) == 0x58);
static_assert(offsetof(LuaState, ChecksumEnabled) == 0x125);
static_assert(offsetof(LuaState, Checksums) == 0x128);
struct StateNode { StateNode* Next; StateNode* Prev; LuaState* Value; };
static_assert(offsetof(StateNode, Next) == 0);
static_assert(offsetof(StateNode, Value) == 0x10);
struct StateGroup {
    StateGroup* Next; StateGroup* Prev;
    std::uint8_t Unknown10[0x20]; StateNode* States; std::uint64_t Size;
};
static_assert(offsetof(StateGroup, Next) == 0);
static_assert(offsetof(StateGroup, States) == 0x30);
static_assert(offsetof(StateGroup, Size) == 0x38);
float Unsigned_To_Float(std::uint64_t value) {
    if (static_cast<std::int64_t>(value) >= 0) return static_cast<float>(static_cast<std::int64_t>(value));
    float half = static_cast<float>(static_cast<std::int64_t>((value >> 1) | (value & 1)));
    return half + half;
}
std::int32_t Sampling_Step(std::uint64_t size, std::uint8_t sample) {
    const std::int32_t rounded = sample ? _mm_cvttss_si32(_mm_set_ss(Unsigned_To_Float(size) / 3.0f + 0.5f)) : 1;
    return rounded > 1 ? rounded : 1; // constants 0x1408007d8, 0x1408007c0
}
// Hash table for pairs of qword keys: list at +8, bucket vector at +0x18.
struct PairNode { PairNode* Next; PairNode* Prev; std::uint64_t FirstKey, SecondKey; };
static_assert(offsetof(PairNode, Next) == 0);
static_assert(offsetof(PairNode, Prev) == 8);
static_assert(offsetof(PairNode, FirstKey) == 0x10);
static_assert(offsetof(PairNode, SecondKey) == 0x18);
struct PairBucket { PairNode* First; PairNode* Last; };
static_assert(sizeof(PairBucket) == 16);
static_assert(offsetof(PairBucket, First) == 0);
static_assert(offsetof(PairBucket, Last) == 8);
struct PairHash {
    std::uint8_t Unknown00[8]; PairNode* Head; std::uint64_t Size;
    game_stl::Vector<PairNode*> Buckets; std::uint64_t Mask, BucketCount;
};
static_assert(offsetof(PairHash, Head) == 8);
static_assert(offsetof(PairHash, Buckets) == 0x18);
static_assert(offsetof(PairHash, Mask) == 0x30);
static_assert(offsetof(PairHash, BucketCount) == 0x38);
bool Pair_Less(const PairNode* a, const PairNode* b) {
    return a->FirstKey < b->FirstKey || (a->FirstKey == b->FirstKey && a->SecondKey < b->SecondKey);
}
void Move_Before(PairNode* node, PairNode* next, PairNode* before) {
    PairNode* previous = node->Prev;
    previous->Next = next;
    PairNode* nextPrevious = next->Prev;
    nextPrevious->Next = before;
    PairNode* beforePrevious = before->Prev;
    beforePrevious->Next = node;
    before->Prev = nextPrevious;
    next->Prev = previous;
    node->Prev = beforePrevious;
}
}

namespace leaf {
void Add_SH_Coefficients_KX(float* destination, const float* source) {
    for (int i = 0; i < 27; ++i) destination[i] = source[i] + destination[i];
}
REIMPL_REPLACE(0x140236910, leaf::Add_SH_Coefficients_KX);

void Evaluate_SH_Color_KX(const float* coefficients, const float* direction, float* color) {
    // Constants at 0x140854f5c/64/74/60/68. All terms retain mulss/addss order.
    constexpr float c0 = 0.282095f, c1 = 0.488603f, c2 = 1.092548f;
    constexpr float c3 = 0.315392f, c4 = 0.546274f;
    float result[3];
    for (int channel = 0; channel < 3; ++channel) {
        const float* c = coefficients + channel;
        float sum;
        if (channel == 0) sum = c[0] * c0 + (c[3] * c1) * direction[1];
        else sum = (c[3] * c1) * direction[1] + c[0] * c0;
        sum = sum + (c[6] * c1) * direction[2];
        sum = sum + (c[9] * c1) * direction[0];
        sum = sum + ((c[12] * c2) * direction[1]) * direction[0];
        sum = sum + ((c[15] * c2) * direction[2]) * direction[1];
        const float zonal = (direction[2] * 3.0f) * direction[2] - 1.0f;
        sum = sum + (c[18] * c3) * zonal;
        // Channel zero uses the direction as the first multiply operand.
        float xz = channel == 0 ? direction[0] * (c[21] * c2) : (c[21] * c2) * direction[0];
        sum = sum + (channel == 0 ? direction[2] * xz : xz * direction[2]);
        float difference = direction[0] * direction[0] - direction[1] * direction[1];
        sum = sum + (channel == 0 ? difference * (c[24] * c4) : (c[24] * c4) * difference);
        result[channel] = sum;
    }
    color[2] = result[2]; color[1] = result[1]; color[0] = result[0];
}
REIMPL_REPLACE(0x140237090, leaf::Evaluate_SH_Color_KX);

bool Intersect_Triangle_Ray_KX(const void* self, const float* origin, const float* direction, float* output) {
    const auto* triangle = static_cast<const Triangle*>(self);
    const Vec3 a = *triangle->A;
    const Vec3 e1{triangle->B->X - a.X, triangle->B->Y - a.Y, triangle->B->Z - a.Z};
    const Vec3 e2{triangle->C->X - a.X, triangle->C->Y - a.Y, triangle->C->Z - a.Z};
    const Vec3 p{e2.Z * direction[1] - e2.Y * direction[2],
                 -(e2.Z * direction[0] - e2.X * direction[2]),
                 e2.Y * direction[0] - e2.X * direction[1]};
    const float determinant = (e1.X * p.X + e1.Y * p.Y) + e1.Z * p.Z;
    // The original rejects with JA; unordered comparisons continue through the test.
    if (0.0001f > std::fabs(determinant)) return false; // 0x140815de4
    const Vec3 t{origin[0] - a.X, origin[1] - a.Y, origin[2] - a.Z};
    const float u = (p.X * t.X + p.Y * t.Y) + p.Z * t.Z;
    if (0.0 > static_cast<double>(u) || u > determinant) return false;
    const Vec3 q{e1.Z * t.Y - e1.Y * t.Z, -(e1.Z * t.X - e1.X * t.Z), e1.Y * t.X - e1.X * t.Y};
    const float v = (q.Y * direction[1] + q.X * direction[0]) + q.Z * direction[2];
    if (0.0 > static_cast<double>(v) || v + u > determinant) return false;
    const float distance = (e2.X * q.X + e2.Y * q.Y) + e2.Z * q.Z;
    const float inverse = 1.0f / determinant;
    if (output) { output[0] = inverse * distance; output[1] = inverse * u; output[2] = inverse * v; }
    return true;
}
REIMPL_REPLACE(0x140237c60, leaf::Intersect_Triangle_Ray_KX);

bool Point_On_Triangle_Plane_KX(const void* self, const float* point) {
    const auto* triangle = static_cast<const Triangle*>(self);
    Vec3 third = *triangle->C, second = *triangle->B, first{point[0], point[1], point[2]};
    const double areaA = Triangle_Area_KX_Entry(&first, &second, &third);
    first = *triangle->C; second = *triangle->A; third = {point[0], point[1], point[2]};
    const double areaB = Triangle_Area_KX_Entry(&third, &second, &first);
    first = *triangle->B; second = *triangle->A; third = {point[0], point[1], point[2]};
    const double areaC = Triangle_Area_KX_Entry(&third, &second, &first);
    first = *triangle->C; second = *triangle->B; third = *triangle->A;
    const double inverse = 1.0 / Triangle_Area_KX_Entry(&third, &second, &first); // 0x140854f30
    const float b = static_cast<float>(inverse * areaB), c = static_cast<float>(inverse * areaC);
    const float a = static_cast<float>(inverse * areaA);
    const float y = point[1] - ((a * triangle->A->Y + b * triangle->B->Y) + c * triangle->C->Y);
    const float x = point[0] - ((a * triangle->A->X + b * triangle->B->X) + c * triangle->C->X);
    const float z = point[2] - ((a * triangle->A->Z + b * triangle->B->Z) + c * triangle->C->Z);
    const float distance = foundation::Square_Root((x * x + y * y) + z * z);
    return 0.01 > static_cast<double>(distance); // 0x140854f20
}
REIMPL_REPLACE(0x140238050, leaf::Point_On_Triangle_Plane_KX);

std::uint32_t Checksum_Sampled_Lua_States_KX(std::uint32_t checksum, std::uint8_t sample) {
    const auto* pool=engine::lua::Peek_Named_Script_Pool();
    const auto count = pool?pool->Size:0;
    if (count == 0) return checksum;
    const std::int32_t groupStep = Sampling_Step(count, sample);
    auto* head = *engine::lua::Named_Script_Pool_Field<StateGroup*,8>();
    std::uint32_t key = checksum & 0xffff;
    std::int32_t remainder = static_cast<std::int32_t>(key) % groupStep;
    std::int32_t index = 0, selected = 0;
    for (auto* group = head->Next; group != head; group = group->Next, ++index) {
        if (index != remainder + selected) continue;
        selected += groupStep;
        const auto step = Sampling_Step(group->Size, sample);
        std::int32_t innerRemainder = static_cast<std::int32_t>(key) % step;
        std::int32_t innerIndex = 0, innerSelected = 0;
        auto* state = group->States->Next;
        const bool hadStates = state != group->States;
        while (state != group->States) {
            if (innerIndex == innerSelected + innerRemainder) {
                innerSelected += step;
                auto* value = state->Value;
                if (value->ChecksumEnabled) {
                    checksum = static_cast<std::uint32_t>(leaf::security_hash_state(static_cast<lua50::lua_State*>(value->State), checksum));
                    ++value->Checksums;
                } else ++checksum;
                innerRemainder = static_cast<std::int32_t>(checksum & 0xffff) % step;
            }
            state = state->Next; ++innerIndex;
        }
        if (hadStates) head = *engine::lua::Named_Script_Pool_Field<StateGroup*,8>();
        key = checksum & 0xffff;
        remainder = static_cast<std::int32_t>(key) % groupStep;
    }
    return checksum;
}
REIMPL_REPLACE(0x140243420, leaf::Checksum_Sampled_Lua_States_KX);

void Rebuild_Pair_Hash_KX(void* self, std::uint64_t requested) {
    auto* table = static_cast<PairHash*>(self);
    if (requested > (std::uint64_t{1} << 59)) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800788));
        __assume(0);
    }
    unsigned long highest;
    _BitScanReverse64(&highest, (requested - 1) | 1);
    const auto buckets = std::uint64_t{1} << ((highest + 1) & 63);
    auto* head = table->Head;
    Assign_Qword_Storage_KO(&table->Buckets, buckets * 2, reinterpret_cast<std::uint64_t>(head));
    table->Mask = buckets - 1; table->BucketCount = buckets;
    auto* node = table->Head->Next;
    while (node != head) {
        auto* next = node->Next;
        const auto hash = (node->FirstKey ^ 0xdeadbeefULL) + (node->SecondKey ^ 0xdeadbeefULL);
        auto* bucket = reinterpret_cast<PairBucket*>(table->Buckets.First) + (hash & table->Mask);
        if (bucket->First == head) { bucket->First = node; bucket->Last = node; }
        else if (!Pair_Less(node, bucket->Last)) {
            auto* before = bucket->Last->Next;
            if (before != node) Move_Before(node, next, before);
            bucket->Last = node;
        } else {
            auto* position = bucket->Last;
            while (bucket->First != position) {
                position = position->Prev;
                if (!Pair_Less(node, position)) break;
            }
            if (Pair_Less(node, position)) {
                Move_Before(node, next, position); bucket->First = node;
            } else Move_Before(node, next, position->Next);
        }
        node = next;
    }
}
REIMPL_REPLACE(0x140258d40, leaf::Rebuild_Pair_Hash_KX);



std::uint32_t Build_Quad_Outline_KX(void* self) {
    const auto* owner = static_cast<const QuadOwner*>(self);
    const float width = owner->Right - owner->Left, height = owner->Bottom - owner->Top;
    const float inverseWidth = 1.0f / width, inverseHeight = 1.0f / height;
    float x[4], y[4];
    x[0] = (owner->Corners[0].X - owner->Left) / width;
    y[0] = (owner->Corners[0].Y - owner->Top) / height;
    for (int i = 1; i < 4; ++i) {
        x[i] = (owner->Corners[i].X - owner->Left) * inverseWidth;
        y[i] = (owner->Corners[i].Y - owner->Top) * inverseHeight;
    }
    for (int i = 0; i < 4; ++i) {
        if (owner->Flip) { x[i] = 1.0f - x[i]; y[i] = 1.0f - y[i]; }
        // Corner three's doubling happens after allocation in the original.
        if (i != 3) { x[i] = (x[i] + x[i]) - 1.0f; y[i] = (y[i] + y[i]) - 1.0f; }
    }
    std::int32_t slot = -1;
    void* storage;
    Take_Record_Slot_KK_Entry(8, &storage, &slot);
    auto* vertices = static_cast<LineVertex*>(storage);
    x[3] = (x[3] + x[3]) - 1.0f; y[3] = (y[3] + y[3]) - 1.0f;
    const int indices[8] = {0, 1, 1, 3, 3, 2, 2, 0};
    const float u[8] = {0, 1, 1, 1, 1, 0, 0, 0};
    const float v[8] = {1, 1, 1, 0, 0, 0, 0, 1};
    for (int i = 0; i < 8; ++i) {
        vertices[i].X = x[indices[i]]; vertices[i].Y = y[indices[i]];
        vertices[i].Z = 0.0f; vertices[i].Color = 0xffffffff;
        vertices[i].U = u[i]; vertices[i].V = v[i];
    }
    return static_cast<std::uint32_t>(slot);
}
REIMPL_REPLACE(0x14026b700, leaf::Build_Quad_Outline_KX);

void* Construct_Draw_Rect_KX(void* self, float x, float y, float width, float height, float* color, std::uintptr_t unused, float thickness) {
    (void)unused;
    Construct_DrawPrimitive_Base_Entry(self);
    auto* rectangle = static_cast<DrawRect*>(self);
    engine::graphics::Bind_Draw_Rect(self);
    rectangle->Flags = 0;
    rectangle->Thickness = thickness;
    float copy[4];
    for (int edge = 0; edge < 4; ++edge) {
        void* allocation = game_stl::Game_New(0x50);
        void* result = nullptr;
        if (allocation) {
            const float t = rectangle->Thickness;
            float* copied = Copy_Float4(copy, color);
            if (edge == 0) result = FillRect_Construct_JK(allocation, x, y, width, rectangle->Thickness, copied);
            if (edge == 1) result = FillRect_Construct_JK(allocation, x, y, rectangle->Thickness, height, copied);
            if (edge == 2) result = FillRect_Construct_JK(allocation, t + x, (y + height) - t, width - t, t, copied);
            if (edge == 3) result = FillRect_Construct_JK(allocation, (x + width) - t, t + y, t, height - t, copied);
        }
        rectangle->Edges[edge] = result;
    }
    std::memcpy(rectangle->Color, color, sizeof rectangle->Color);
    tiny::Do_Nothing(); // Color destructor 0x1401f9440; extra FillRect argument is unused.
    return self;
}
REIMPL_REPLACE(0x14026c4e0, leaf::Construct_Draw_Rect_KX);

void Apply_Animation_Jitter_KX(void* self, void* target) {
    auto* owner = static_cast<JitterOwner*>(self);
    auto* output = static_cast<JitterTarget*>(target);
    const float amount = owner->Animations[owner->AnimationIndex].Jitter;
    // UCOMISS/JE also exits for NaN.
    if (amount == 0.0f || std::isnan(amount)) return;
    if (owner->ActiveFrames <= 0) {
        if (owner->WaitFrames > 0) { --owner->WaitFrames; return; }
        owner->WaitFrames = _mm_cvttss_si32(_mm_set_ss((static_cast<float>(Random_Step()) * 0.015259255f) * amount));
        owner->ActiveFrames = _mm_cvttss_si32(_mm_set_ss((static_cast<float>(Random_Step()) * 0.0009155553f) * amount));
        return; // constants 0x14085a070/6c
    }
    --owner->ActiveFrames;
    const auto multiplier = (std::uint32_t{1103515245});
    const auto increment = (std::uint32_t{3039});
    auto* randomState = foundation::Free_Random_State_Field<std::uint32_t>();
    std::uint32_t state = *randomState, samples[4];
    for (auto& sample : samples) { state = state * multiplier + increment; sample = (state >> 10) & 0x7fff; }
    *randomState = state; // The original publishes only the fourth step in this path.
    const float rz = static_cast<float>(samples[0]) * 3.051851e-05f;
    const float ry = static_cast<float>(samples[1]) * 3.051851e-05f;
    const float rx = static_cast<float>(samples[2]) * 3.051851e-05f;
    float direction[3] = {(rx + rx) - 1.0f, (ry + ry) - 1.0f, (rz + rz) - 1.0f};
    const float weight = (static_cast<float>(samples[3]) * 1.5259255e-05f) * amount;
    const float length = std::sqrt((direction[1] * direction[1] + direction[0] * direction[0]) + direction[2] * direction[2]);
    if (length > 0.0f) {
        const float inverse = 1.0f / length;
        for (float& component : direction) component *= inverse;
    }
    float color[3] = {1.0f, 1.0f, 1.0f};
    if (engine::graphics::Shader_Quality() != 0) Accumulate_SH_Irradiance_CH(output->Coefficients, direction, color, weight);
    else {
        output->Position.X = color[0] * weight + output->Position.X;
        output->Position.Y = color[1] * weight + output->Position.Y;
        output->Position.Z = color[2] * weight + output->Position.Z;
    }
}
REIMPL_REPLACE(0x140277570, leaf::Apply_Animation_Jitter_KX);
}

namespace {
// Lua debug subscription records: two strings at +8,+0x30, stride 0x50.
struct DebugSubscription {
    std::int32_t OwnerId, StateIndex;
    game_stl::String Name;
    std::int32_t EventId;
    std::uint8_t Unknown2c[4];
    game_stl::String Details;
};
static_assert(sizeof(DebugSubscription) == 0x50);
static_assert(offsetof(DebugSubscription, OwnerId) == 0);
static_assert(offsetof(DebugSubscription, StateIndex) == 4);
static_assert(offsetof(DebugSubscription, Name) == 8);
static_assert(offsetof(DebugSubscription, EventId) == 0x28);
static_assert(offsetof(DebugSubscription, Details) == 0x30);
struct LuaSlot { void* State; std::uint8_t Unknown08[0x38]; };
static_assert(sizeof(LuaSlot) == 0x40);
static_assert(offsetof(LuaSlot, State) == 0);
struct LuaDebugOwner {
    std::uint8_t Unknown00[0x40]; LuaSlot* First; LuaSlot* Last;
    std::uint8_t Unknown50[0xe0]; std::int32_t OwnerId; std::int32_t DebugMode;
};
static_assert(offsetof(LuaDebugOwner, First) == 0x40);
static_assert(offsetof(LuaDebugOwner, Last) == 0x48);
static_assert(offsetof(LuaDebugOwner, OwnerId) == 0x130);
static_assert(offsetof(LuaDebugOwner, DebugMode) == 0x134);
struct DebugOwnerNode { DebugOwnerNode* Next; DebugOwnerNode* Prev; void* Unknown10; LuaDebugOwner* Owner; };
static_assert(offsetof(DebugOwnerNode, Next) == 0);
static_assert(offsetof(DebugOwnerNode, Owner) == 0x18);
// Game object fields used in group membership and filtering; original names unknown.
struct ObjectIdentity { std::uint8_t Unknown[0x38]; };
struct MembershipMetadata {
    std::uint8_t Prefix[0x16]; std::uint8_t RedirectGroup; std::uint8_t Suffix[0x57]; std::uint8_t ObjectFlags;
};
static_assert(offsetof(MembershipMetadata, RedirectGroup) == 0x16);
static_assert(offsetof(MembershipMetadata, ObjectFlags) == 0x6e);
union MembershipFields { std::uint8_t Categories[119]; MembershipMetadata Metadata; };
struct Object {
    std::uint8_t Unknown00[0x18]; ObjectIdentity Identity;
    std::int32_t Id; std::uint8_t Unknown54[4]; std::int32_t OwnerId;
    std::uint8_t Unknown5c[0x254]; Object* Redirect;
    std::uint8_t Unknown2b8[0x79]; std::uint8_t Group;
    MembershipFields Membership;
};
static_assert(offsetof(Object, Identity) == 0x18);
static_assert(offsetof(Object, Id) == 0x50);
static_assert(offsetof(Object, OwnerId) == 0x58);
static_assert(offsetof(Object, Redirect) == 0x2b0);
static_assert(offsetof(Object, Group) == 0x331);
static_assert(offsetof(Object, Membership) == 0x332);
static_assert(offsetof(Object, Membership) + offsetof(MembershipMetadata, RedirectGroup) == 0x348);
static_assert(offsetof(Object, Membership) + offsetof(MembershipMetadata, ObjectFlags) == 0x3a0);
struct ObjectChainNode { ObjectChainNode* Next; ObjectChainNode* Prev; void* Unknown10; ObjectIdentity* Identity; };
static_assert(offsetof(ObjectChainNode, Prev) == 8);
static_assert(offsetof(ObjectChainNode, Identity) == 0x18);
struct ObjectChain { void* Unknown00; ObjectChainNode Head; std::uint8_t Unknown28[0x20]; };
static_assert(sizeof(ObjectChain) == 0x48);
static_assert(offsetof(ObjectChain, Head) == 8);
struct FilterOwner {
    std::uint8_t Unknown00[0x38]; ObjectChain Default;
    std::uint8_t Unknown80[0x48]; ObjectChain* Indexed;
    std::uint8_t Unknownd0[0x1d0]; ObjectChain Category2;
    std::uint8_t Unknown2e8[0x168]; DynamicVectorClass<void*> Results;
    DynamicVectorClass<std::int32_t> Pending;  // vector +0x470, count +0x478 (0x1402ad111)
    std::uint8_t Unknown480[0xe0]; ObjectChain Category3;
};
static_assert(offsetof(FilterOwner, Default) == 0x38);
static_assert(offsetof(FilterOwner, Indexed) == 0xc8);
static_assert(offsetof(FilterOwner, Category2) == 0x2a0);
static_assert(offsetof(FilterOwner, Results) == 0x450);
static_assert(offsetof(FilterOwner, Pending) == 0x468);
static_assert(offsetof(FilterOwner, Category3) == 0x560);
struct GroupOwner { std::uint8_t Unknown00[0x90]; DynamicVectorClass<std::int32_t> Groups[10]; };
static_assert(offsetof(GroupOwner, Groups) == 0x90);
void Append_Object(DynamicVectorClass<void*>* vector, void* object) {
    const auto capacity = vector->VectorMax;
    if (vector->ActiveCount >= capacity) {
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        leaf::Resize_Pointer_Vector_BV(vector, static_cast<std::uint32_t>(capacity + growth), 0, 1);
    }
    vector->Vector[vector->ActiveCount] = object;
    ++vector->ActiveCount;
}
// Serialized key record layout at +0x20 of list nodes. Constructor/copy/dtor own it.
struct KeyRecord { std::uint8_t Storage[0x20]; };
static_assert(sizeof(KeyRecord) == 0x20);
struct KeyListNode {
    KeyListNode* Next; KeyListNode* Prev;
    union { std::uint32_t Word; std::uint8_t Flag; } First;
    std::uint32_t Second, Third;
    std::uint8_t Unknown1c[4]; KeyRecord Key;
};
static_assert(sizeof(KeyListNode) == 0x40);
static_assert(offsetof(KeyListNode, Next) == 0);
static_assert(offsetof(KeyListNode, Prev) == 8);
static_assert(offsetof(KeyListNode, First) == 0x10);
static_assert(offsetof(KeyListNode, Second) == 0x14);
static_assert(offsetof(KeyListNode, Third) == 0x18);
static_assert(offsetof(KeyListNode, Key) == 0x20);
struct KeyList { KeyListNode* Head; std::uint64_t Size; };
static_assert(offsetof(KeyList, Head) == 0);
static_assert(offsetof(KeyList, Size) == 8);
// Timed records in the map value: 0x30-byte records passed to Save_Timed_Record_CO.
struct TimedRecord { std::uint8_t Storage[0x30]; };
static_assert(sizeof(TimedRecord) == 0x30);
struct TimedMapNode {
    TimedMapNode* Left; TimedMapNode* Parent; TimedMapNode* Right;
    std::uint8_t Color, IsNil; std::uint8_t Unknown1a[6];
    std::uint32_t Key; std::uint8_t Unknown24[4];
    TimedRecord* First; TimedRecord* Last;
};
static_assert(offsetof(TimedMapNode, Left) == 0);
static_assert(offsetof(TimedMapNode, Parent) == 8);
static_assert(offsetof(TimedMapNode, Right) == 0x10);
static_assert(offsetof(TimedMapNode, IsNil) == 0x19);
static_assert(offsetof(TimedMapNode, Key) == 0x20);
static_assert(offsetof(TimedMapNode, First) == 0x28);
static_assert(offsetof(TimedMapNode, Last) == 0x30);
struct TimedMap { TimedMapNode* Head; };
static_assert(offsetof(TimedMap, Head) == 0);
TimedMapNode* Next_Timed_Node(TimedMapNode* node) {
    if (node->Right->IsNil) {
        auto* parent = node->Parent;
        while (!parent->IsNil && node == parent->Right) { node = parent; parent = parent->Parent; }
        return parent;
    }
    node = node->Right;
    while (!node->Left->IsNil) node = node->Left;
    return node;
}
struct SavedRecord { std::uint8_t Data[0x28]; std::uint32_t Value; std::uint8_t Flag; std::uint8_t Unknown2d[3]; std::uint32_t Extra; };
static_assert(offsetof(SavedRecord, Data) == 0);
static_assert(offsetof(SavedRecord, Value) == 0x28);
static_assert(offsetof(SavedRecord, Flag) == 0x2c);
static_assert(offsetof(SavedRecord, Extra) == 0x30);
struct SavedOwner { std::uint8_t Unknown00[0x540]; DynamicVectorClass<SavedRecord*>* Records; };
static_assert(offsetof(SavedOwner, Records) == 0x540);
struct OwnerIndex { std::uint8_t Unknown00[0x4c]; std::int32_t Index; };
static_assert(offsetof(OwnerIndex, Index) == 0x4c);
std::int32_t Owner_Count() {
    return static_cast<std::int32_t>((static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>() - *::players::Primary_Field<std::uintptr_t>())) >> 3);
}
// Does every write even after failure; bool bitwise AND preserves the call order.
bool Write_Micro(ChunkWriterClass* writer, std::uint8_t id, const void* value, std::int32_t bytes) {
    bool success = writer->Begin_Micro_Chunk(id);
    success &= writer->Write(value, bytes, nullptr);
    success &= writer->End_Micro_Chunk();
    return success;
}
template<bool ByteFirst>
bool Load_Key_List(KeyList* list, ChunkReaderClass* reader) {
    if (!reader) return false;
    bool success = true;
    if (reader->Open_Chunk()) do {
        if (reader->Cur_Chunk_Id() == 0 && reader->Open_Chunk()) do {
            if (reader->Cur_Chunk_Id() == 1) {
                union FirstValue { std::uint32_t Word; std::uint8_t Flag; } first;
                if constexpr (ByteFirst) first.Flag = 0; else first.Word = 0;
                std::uint32_t second = 0, third = 0;
                KeyRecord key;
                leaf::Init_Key_Record_Mask_3fffff_Entry(&key);
                bool entrySuccess = true;
                if (reader->Open_Chunk()) do {
                    const auto id = reader->Cur_Chunk_Id();
                    if (id == 0 && reader->Open_Micro_Chunk()) do {
                        switch (reader->Cur_Micro_Chunk_Id()) {
                        case 0: reader->Read(&first, ByteFirst ? 1 : 4, nullptr); break;
                        case 1: reader->Read(&second, 4, nullptr); break;
                        case 2: reader->Read(&third, 4, nullptr); break;
                        default: break;
                        }
                        entrySuccess &= reader->Close_Micro_Chunk();
                    } while (reader->Open_Micro_Chunk());
                    else if (id == 1) entrySuccess &= static_cast<std::uint8_t>(leaf::Load_Object_Key_Record_CC(&key, reader)) != 0;
                    entrySuccess &= reader->Close_Chunk();
                } while (reader->Open_Chunk());
                if (entrySuccess) {
                    auto* head = list->Head;
                    if (list->Size == 0x3ffffffffffffffULL) {
                        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x1408182b0));
                        __assume(0);
                    }
                    auto* node = static_cast<KeyListNode*>(game_stl::Game_New(0x40));
                    if constexpr (ByteFirst) node->First.Flag = first.Flag; else node->First.Word = first.Word;
                    node->Second = second; node->Third = third;
                    leaf::Copy_Object_Key_Record_Entry(&node->Key, &key);
                    ++list->Size;
                    auto* previous = head->Prev;
                    node->Next = head; node->Prev = previous; head->Prev = node; previous->Next = node;
                } else success = false;
                leaf::Clear_Object_Key_Record(&key);
            }
            success &= reader->Close_Chunk();
        } while (reader->Open_Chunk());
        success &= reader->Close_Chunk();
    } while (reader->Open_Chunk());
    return success;
}
}
namespace leaf {
void Remove_Lua_Debug_Subscriptions_KX(void* self, std::int32_t stateIndex, const void* name, std::int32_t eventId) {
    auto* owner = static_cast<LuaDebugOwner*>(self);
    if (stateIndex != -1) {
        if (!owner || stateIndex < 0) return;
        const auto count = static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(owner->Last) - reinterpret_cast<std::intptr_t>(owner->First)) >> 6);
        if (stateIndex >= count || !owner->First[stateIndex].State) return;
    }
    const auto ownerId = owner ? owner->OwnerId : -1;
    auto* records = engine::lua::Debugger_Field<game_stl::Vector<DebugSubscription>,0x140b09e90>();
    bool wildcardRemaining = false;
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(records->Last - records->First); ++i) {
        auto* record = records->First + i;
        bool match = (record->OwnerId == ownerId || record->OwnerId == -1) &&
                     (stateIndex == -1 || record->StateIndex == -1 || stateIndex == record->StateIndex);
        if (match) {
            const auto* text = static_cast<const game_stl::String*>(name);
            const auto compare = foundation::Compare_Case_Insensitive(record->Name.c_str(), text->c_str());
            match = compare == 0 && records->First[i].EventId == eventId;
        }
        if (match) {
            auto* end = records->Last;
            for (auto* destination = records->First + i; destination + 1 != end; ++destination) {
                auto* source = destination + 1;
                destination->OwnerId = source->OwnerId; destination->StateIndex = source->StateIndex;
                Move_Assign_String_KX_Entry(&destination->Name, &source->Name);
                destination->EventId = source->EventId;
                Move_Assign_String_KX_Entry(&destination->Details, &source->Details);
            }
            Tidy_Two_Strings_KX_Entry(records, records->Last - 1);
            --records->Last; --i;
        } else if (records->First[i].OwnerId == -1) wildcardRemaining = true;
    }
    if (wildcardRemaining || !engine::lua::Script_Debug_Enabled()) return;
    auto* head = *engine::lua::Instance_Registry_Field<DebugOwnerNode*,0x8>();
    for (auto* node = head->Next; node != head; node = node->Next) {
        if (node->Owner->DebugMode == 2) {
            Disable_Lua_Debug_Hooks_CU(node->Owner);
            head = *engine::lua::Instance_Registry_Field<DebugOwnerNode*,0x8>();
        }
    }
    engine::lua::Script_Debug_Enabled() = 0;
}
REIMPL_REPLACE(0x140252d70, leaf::Remove_Lua_Debug_Subscriptions_KX);

void Move_Object_To_Group_KX(void* self, void* object, std::int32_t groupIndex) {
    if (!object) return;
    auto* owner = static_cast<GroupOwner*>(self);
    auto* value = static_cast<Object*>(object);
    if (value->Redirect && value->Redirect->Membership.Metadata.RedirectGroup != 0xff) value = value->Redirect;
    // The original restarts its scan after each erasure, and searches all ten groups.
    while (value->Id != 0x3fffff) {
        int group = 0;
        for (; group < 10; ++group) {
            auto& entries = owner->Groups[group];
            if (!entries.Vector) continue;
            bool found = false;
            for (int i = 0; i < entries.ActiveCount; ++i) if (entries.Vector[i] == value->Id) { found = true; break; }
            if (found) break;
        }
        if (group == 10) break;
        auto& entries = owner->Groups[group];
        if (entries.Vector) {
            for (int i = 0; i < entries.ActiveCount; ++i) if (entries.Vector[i] == value->Id) {
                Erase_Dword_Vector_BP(&entries, i); break;
            }
        }
    }
    const auto id = value->Id;
    auto& destination = owner->Groups[groupIndex];
    if (destination.Vector) for (int i = 0; i < destination.ActiveCount; ++i) if (destination.Vector[i] == id) return;
    const int capacity = destination.VectorMax;
    if (destination.ActiveCount >= capacity) {
        const int growth = capacity / 10 < 10 ? 10 : capacity / 10;
        foundation::set_dword_vector_capacity(&destination, static_cast<std::uint32_t>(capacity + growth), 0, 1);
    }
    destination.Vector[destination.ActiveCount] = id;
    ++destination.ActiveCount;
    if (self == Current_Pointer(::players::Primary_Field<void>())) value->Group = static_cast<std::uint8_t>(groupIndex);
}
REIMPL_REPLACE(0x14027f560, leaf::Move_Object_To_Group_KX);

std::uint32_t Load_Word_Key_List_KX(void* self, ChunkReaderClass* reader) { return Load_Key_List<false>(static_cast<KeyList*>(self), reader); }
REIMPL_REPLACE(0x140282e90, leaf::Load_Word_Key_List_KX);
std::uint32_t Load_Flag_Key_List_KX(void* self, ChunkReaderClass* reader) { return Load_Key_List<true>(static_cast<KeyList*>(self), reader); }
REIMPL_REPLACE(0x1402830c0, leaf::Load_Flag_Key_List_KX);

bool Save_Timed_Record_Map_KX(void* self, ChunkWriterClass* writer) {
    if (!writer) return false;
    auto* map = static_cast<TimedMap*>(self);
    bool success = writer->Begin_Chunk(0);
    auto* node = map->Head->Left;
    while (node != map->Head) {
        if (node->First != node->Last) {
            success &= writer->Begin_Chunk(1);
            success &= writer->Begin_Chunk(2);
            success &= Write_Micro(writer, 0, &node->Key, 4);
            success &= writer->End_Chunk();
            for (auto* record = node->First; record != node->Last; ++record) {
                success &= writer->Begin_Chunk(3);
                success &= static_cast<std::uint8_t>(Save_Timed_Record_CO(record, writer)) != 0;
                success &= writer->End_Chunk();
            }
            success &= writer->End_Chunk();
        }
        node = Next_Timed_Node(node);
    }
    return writer->End_Chunk() & success;
}
REIMPL_REPLACE(0x140286360, leaf::Save_Timed_Record_Map_KX);

bool Save_Flag_Key_List_KX(void* self, ChunkWriterClass* writer) {
    if (!writer) return false;
    auto* list = static_cast<KeyList*>(self);
    bool success = writer->Begin_Chunk(0);
    for (auto* node = list->Head->Next; node != list->Head; node = node->Next) {
        success &= writer->Begin_Chunk(1);
        bool entry = writer->Begin_Chunk(0);
        entry &= Write_Micro(writer, 0, &node->First.Flag, 1);
        entry &= Write_Micro(writer, 1, &node->Second, 4);
        entry &= Write_Micro(writer, 2, &node->Third, 4);
        entry &= writer->End_Chunk();
        entry &= writer->Begin_Chunk(1);
        entry &= Save_Timed_Type_CA(&node->Key, writer);
        entry &= writer->End_Chunk();
        entry &= writer->End_Chunk();
        success &= entry;
    }
    return writer->End_Chunk() & success;
}
REIMPL_REPLACE(0x1402865e0, leaf::Save_Flag_Key_List_KX);

// Count live types before the first campaign update without disturbing the shared filter results.
void Trace_Scale_Registry_KX(const void* self) {
    const auto& head = static_cast<const FilterOwner*>(self)->Default.Head;
    std::map<std::string,unsigned> counts;
    for (auto* node = head.Prev; node != &head; node = node->Prev) {
        if (!node->Identity) continue;
        const auto* object = reinterpret_cast<const std::uint8_t*>(node->Identity) - offsetof(Object, Identity);
        const auto* type = *reinterpret_cast<const std::uint8_t* const*>(object + 0x298);
        if (type) ++counts[reinterpret_cast<const game_stl::String*>(type + 0xf8)->c_str()];
    }
    for (const auto& [name,count] : counts)
        std::fprintf(stderr,"Fork scale type: name=%s count=%u\n",name.c_str(),count);
}

void* Filter_Objects_KX(void* self, std::int32_t category, std::int32_t index, std::int32_t excludedOwner, const float* point, float radius, std::int32_t limit, std::int32_t relatedOwner) {
    auto* owner = static_cast<FilterOwner*>(self);
    owner->Results.ActiveCount = 0;
    ObjectChain* chain;
    if (index != -1) chain = owner->Indexed + index;
    else if (category == 2) chain = &owner->Category2;
    else if (category == 3) chain = &owner->Category3;
    else chain = &owner->Default;
    const double squareRadius = static_cast<double>(radius) * static_cast<double>(radius);
    for (auto* node = chain->Head.Prev; node != &chain->Head; node = node->Prev) {
        // Node identity points to the embedded identity member, rather than object start.
        Object* object = node->Identity ? reinterpret_cast<Object*>(reinterpret_cast<std::uint8_t*>(node->Identity) - offsetof(Object, Identity)) : nullptr;
        if (object->OwnerId == excludedOwner) continue;
        if (relatedOwner != -1 && !Relate_Related_Owner_Pair_Entry(object, static_cast<std::uint32_t>(relatedOwner), 0)) continue;
        if (category != -1 && object->Membership.Categories[category] == 0xff) continue;
        if (radius != 0.0f) {
            const float copy[3] = {point[0], point[1], point[2]};
            const double distance = gameobject::Get_Squared_Distance_To_Point(reinterpret_cast<GameObjectClass*>(object), copy);
            if (!(squareRadius > distance)) continue;
        }
        Append_Object(&owner->Results, object);
        if (owner->Results.ActiveCount >= limit) break;
    }
    return &owner->Results;
}
REIMPL_REPLACE(0x1402a9ff0, leaf::Filter_Objects_KX);

bool Split_Pending_Owner_Objects_KX(void* self, void* secondOwner, void* firstOwner) {
    auto* owner = static_cast<FilterOwner*>(self);
    if (owner->Pending.ActiveCount == 0) return false;
    auto* pending = owner->Pending.Vector;
    auto* object = collision::Find_Object_By_Id(self, static_cast<std::uint32_t>(pending[0]));
    const auto first = pending[1], second = pending[2];
    auto* children = static_cast<DynamicVectorClass<Object*>*>(statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object));
    if (!children) return false;
    for (std::int32_t i = 0; i < children->ActiveCount; ++i) {
        auto* child = children->Vector[i];
        if (!child || (child->Membership.Metadata.ObjectFlags & 2)) continue;
        if (child->OwnerId == first) Append_Object(static_cast<DynamicVectorClass<void*>*>(firstOwner), child);
        else if (child->OwnerId == second) Append_Object(static_cast<DynamicVectorClass<void*>*>(secondOwner), child);
    }
    return true;
}
REIMPL_REPLACE(0x1402ad100, leaf::Split_Pending_Owner_Objects_KX);

bool Save_Owner_Records_KX(void* self, ChunkWriterClass* writer) {
    auto* owner = static_cast<SavedOwner*>(self);
    bool success = writer->Begin_Chunk(0xb);
    for (std::int32_t i = 0; i < Owner_Count(); ++i) {
        auto* entry = static_cast<OwnerIndex*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), i));
        if (!entry) continue;
        std::int32_t index = entry->Index;
        auto* vector = owner->Records + index;
        if (!vector) continue;
        for (std::int32_t j = 0; j < vector->ActiveCount; ++j) {
            auto* record = vector->Vector[j];
            success &= writer->Begin_Chunk(0xc);
            success &= Write_Micro(writer, 0xd, &index, 4);
            success &= Write_Micro(writer, 0xe, &record, 8);
            success &= Write_Micro(writer, 0xf, record->Data, 0x28);
            success &= Write_Micro(writer, 0x10, &record->Value, 4);
            success &= Write_Micro(writer, 0x11, &record->Flag, 1);
            success &= Write_Micro(writer, 0x1d, &record->Extra, 4);
            success &= writer->End_Chunk();
            foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(record));
        }
    }
    return writer->End_Chunk() & success;
}
REIMPL_REPLACE(0x1402bb820, leaf::Save_Owner_Records_KX);
}
