#include "game/modes/land_search.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include <string>
#include "game/foundation/property_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Ready-retry group lb. Names without an RTTI class are descriptive; original names unknown.
#include "core/hook.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <immintrin.h>
#include <cstring>
#include <type_traits>

float Wrap_Degrees_180(float angle);
namespace collision { void* Find_Object_By_Id(void* registry, std::uint32_t id); }
namespace leaf_gg { void Tidy_Vector8_At_20_Then_Vector18_At_0(void* self); }
namespace leaf_ea { void Clear_Pair_At_Index_If_Second_Matches(void* self, std::int32_t index, void* value); }

namespace {
using game_stl::Vector;
#define LB_FIELD(T, F, O) static_assert(offsetof(T, F) == O)

// MSVC unordered-map header, as initialized by all three constructors below.
struct HashHeader {
    std::uint8_t Traits;
    std::uint8_t Pad01[3];
    float MaxLoad;
    game_stl::ListNode* Head;
    std::uint64_t Size;
    Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
LB_FIELD(HashHeader, Traits, 0); LB_FIELD(HashHeader, MaxLoad, 4);
LB_FIELD(HashHeader, Head, 8); LB_FIELD(HashHeader, Size, 0x10);
LB_FIELD(HashHeader, Buckets, 0x18); LB_FIELD(HashHeader, Mask, 0x30);
LB_FIELD(HashHeader, BucketCount, 0x38); static_assert(sizeof(HashHeader) == 0x40);

void Construct_Hash(HashHeader* map, std::uint64_t node_bytes) {
    map->Traits = 0; map->MaxLoad = 0.0f; map->Head = nullptr; map->Size = 0;
    auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(node_bytes));
    head->Next = head; head->Prev = head; map->Head = head;
    map->Buckets.First = nullptr; map->Buckets.Last = nullptr; map->Buckets.End = nullptr;
    map->Mask = 7; map->BucketCount = 8; map->MaxLoad = 1.0f;
    leaf::Assign_Qword_Storage_KO(&map->Buckets, 16, reinterpret_cast<std::uint64_t>(map->Head));
}

// PlanDefinitionClass, RTTI 0x1408b4a78. Constructor writes through +0xdb.
#pragma pack(push, 1)
struct PlanDefinition {
    void* Vtable;
    std::uint32_t Value08;
    std::uint8_t Pad0c[4];
    Vector<void*> Entries10;
    Vector<void*> Entries28;
    game_stl::String Name40;
    HashHeader Map60;
    void* ValueA0;
    std::uint8_t FlagA8, FlagA9, FlagAA;
    std::uint8_t PadAB;
    std::uint64_t ValueAC;
    std::uint8_t FlagB4;
    std::uint8_t PadB5[3];
    Vector<void*> EntriesB8;
    std::uint8_t FlagD0, FlagD1;
    std::uint8_t PadD2[2];
    std::uint64_t ValueD4;
};
#pragma pack(pop)
LB_FIELD(PlanDefinition, Vtable, 0); LB_FIELD(PlanDefinition, Value08, 8);
LB_FIELD(PlanDefinition, Entries10, 0x10); LB_FIELD(PlanDefinition, Entries28, 0x28);
LB_FIELD(PlanDefinition, Name40, 0x40); LB_FIELD(PlanDefinition, Map60, 0x60);
LB_FIELD(PlanDefinition, ValueA0, 0xa0); LB_FIELD(PlanDefinition, FlagA8, 0xa8);
LB_FIELD(PlanDefinition, FlagA9, 0xa9); LB_FIELD(PlanDefinition, FlagAA, 0xaa);
LB_FIELD(PlanDefinition, ValueAC, 0xac); LB_FIELD(PlanDefinition, FlagB4, 0xb4);
LB_FIELD(PlanDefinition, EntriesB8, 0xb8); LB_FIELD(PlanDefinition, FlagD0, 0xd0);
LB_FIELD(PlanDefinition, FlagD1, 0xd1); LB_FIELD(PlanDefinition, ValueD4, 0xd4);

struct GoalMapPair {
    HashHeader First;
    HashHeader Second;
    void* Owner80;
    void* Value88;
    void* Value90;
    void* Value98;
};
LB_FIELD(GoalMapPair, First, 0); LB_FIELD(GoalMapPair, Second, 0x40);
LB_FIELD(GoalMapPair, Owner80, 0x80); LB_FIELD(GoalMapPair, Value88, 0x88);
LB_FIELD(GoalMapPair, Value90, 0x90); LB_FIELD(GoalMapPair, Value98, 0x98);

// TacticalLocationPerceptualEvaluatorClass, primary and secondary RTTI vtables.
struct TacticalEvaluator {
    void* Primary;
    std::uint8_t Base08[0x10];
    void* Secondary18;
    std::uint8_t Base20[0x68];
    void* Secondary88;
    Vector<void*> Entries90;
    void* ValueA8;
    HashHeader MapB0;
    void* ValueF0;
    std::uint32_t InvalidX, InvalidY, InvalidZ;
};
LB_FIELD(TacticalEvaluator, Primary, 0); LB_FIELD(TacticalEvaluator, Secondary18, 0x18);
LB_FIELD(TacticalEvaluator, Secondary88, 0x88); LB_FIELD(TacticalEvaluator, Entries90, 0x90);
LB_FIELD(TacticalEvaluator, ValueA8, 0xa8); LB_FIELD(TacticalEvaluator, MapB0, 0xb0);
LB_FIELD(TacticalEvaluator, ValueF0, 0xf0); LB_FIELD(TacticalEvaluator, InvalidX, 0xf8);
LB_FIELD(TacticalEvaluator, InvalidY, 0xfc); LB_FIELD(TacticalEvaluator, InvalidZ, 0x100);

// 0xb8-byte records moved at 1406be320 and destroyed at 1406bf0d0.
struct PlanRecord {
    std::uint32_t Values00[7];
    std::uint8_t Pad1c[4];
    Vector<std::uint32_t> Words20;
    std::uint32_t Values38[7];
    std::uint8_t Flag54;
    std::uint8_t Pad55[3];
    std::uint64_t Value58;
    Vector<void*> Pointers60;
    Vector<std::uint32_t> Words78;
    std::uint8_t Flag90, Flag91;
    std::uint8_t Pad92[6];
    Vector<void*> Pointers98;
    std::uint8_t FlagB0, FlagB1;
    std::uint8_t PadB2[6];
};
LB_FIELD(PlanRecord, Values00, 0); LB_FIELD(PlanRecord, Words20, 0x20);
LB_FIELD(PlanRecord, Values38, 0x38); LB_FIELD(PlanRecord, Flag54, 0x54);
LB_FIELD(PlanRecord, Value58, 0x58); LB_FIELD(PlanRecord, Pointers60, 0x60);
LB_FIELD(PlanRecord, Words78, 0x78); LB_FIELD(PlanRecord, Flag90, 0x90);
LB_FIELD(PlanRecord, Flag91, 0x91); LB_FIELD(PlanRecord, Pointers98, 0x98);
LB_FIELD(PlanRecord, FlagB0, 0xb0); LB_FIELD(PlanRecord, FlagB1, 0xb1);
static_assert(sizeof(PlanRecord) == 0xb8);

void Move_Pointer_Vector(Vector<void*>* target, Vector<void*>* source) {
    if (target == source) return;
    if (target->First) game_stl::Free_Storage(target);
    target->First = source->First; target->Last = source->Last; target->End = source->End;
    source->First = nullptr; source->Last = nullptr; source->End = nullptr;
}

// Object-id keyed unordered-map: node payload is an object with id at +0xd8.
struct IdObject { std::uint8_t Pad00[0xd8]; std::uint32_t Id; };
struct IdNode { IdNode* Next; IdNode* Prev; IdObject* Object; };
struct IdBucket { IdNode* First; IdNode* Last; };
struct IdMap {
    std::uint8_t Pad00[8]; IdNode* Head; std::uint64_t Size;
    Vector<IdBucket> Buckets; std::uint64_t Mask; std::uint64_t BucketCount;
};
LB_FIELD(IdObject, Id, 0xd8); LB_FIELD(IdNode, Next, 0); LB_FIELD(IdNode, Prev, 8);
LB_FIELD(IdNode, Object, 0x10); LB_FIELD(IdBucket, First, 0); LB_FIELD(IdBucket, Last, 8);
LB_FIELD(IdMap, Head, 8); LB_FIELD(IdMap, Buckets, 0x18);
LB_FIELD(IdMap, Mask, 0x30); LB_FIELD(IdMap, BucketCount, 0x38);
// Exact list splice store order, including adjacent-node cases.
void Splice_Node(IdNode* node, IdNode* next, IdNode* before) {
    IdNode* previous = node->Prev;
    previous->Next = next;
    IdNode* last = next->Prev;
    last->Next = before;
    IdNode* prior = before->Prev;
    prior->Next = node;
    before->Prev = last;
    next->Prev = previous;
    node->Prev = prior;
}

// Script debugger: Lua owner +0xf0, thread +0xf8; 40-byte source-line records.
struct ScriptContext { std::uint8_t Pad00[0xf0]; void* Lua; std::int32_t Thread; };
struct SourceLine { game_stl::String Text; std::uint8_t Metadata20[8]; };
struct ScriptScanner { std::uint8_t Pad00[8]; ScriptContext* Context; SourceLine* First; SourceLine* Last; };
LB_FIELD(ScriptContext, Lua, 0xf0); LB_FIELD(ScriptContext, Thread, 0xf8);
LB_FIELD(SourceLine, Text, 0); static_assert(sizeof(SourceLine) == 0x28);
LB_FIELD(ScriptScanner, Context, 8); LB_FIELD(ScriptScanner, First, 0x10); LB_FIELD(ScriptScanner, Last, 0x18);

// Shared game-object fields used by the angle and collision routines.
struct ObjectType {
    std::uint8_t Pad00[0x39c]; float BankLimit;
    std::uint8_t Pad3a0[0x23fc - 0x3a0]; std::int32_t HeadingCount;
};
struct SpatialObject {
    std::uint8_t Pad00[0x78]; float Position[3]; float Angles[3];
    std::uint8_t Pad90[0x298 - 0x90]; ObjectType* Type;
};
struct AngleOwner { std::uint8_t Pad00[0x28]; SpatialObject* Object; };
LB_FIELD(ObjectType, BankLimit, 0x39c); LB_FIELD(ObjectType, HeadingCount, 0x23fc);
LB_FIELD(SpatialObject, Position, 0x78); LB_FIELD(SpatialObject, Angles, 0x84);
LB_FIELD(SpatialObject, Type, 0x298); LB_FIELD(AngleOwner, Object, 0x28);

float Negate(float value) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) ^ 0x80000000u); }
float Abs(float value) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) & 0x7fffffffu); }
// MINSS/MAXSS select the second operand on equality or unordered operands.
float Min_SS(float a, float b) { return a < b ? a : b; }
float Max_SS(float a, float b) { return a > b ? a : b; }
bool Unordered(float a, float b) { return std::isnan(a) || std::isnan(b); }
bool Below(float a, float b) { return a < b || Unordered(a, b); }

void Sin_Cos(float radians, float& sine, float& cosine) {
    const auto exponent = std::bit_cast<std::uint32_t>(radians) & 0x7f800000u;
    sine = radians;
    if (exponent > 0x1d000000u) sine = foundation::Sine(radians);
    cosine = 1.0f; // 0x1407ffaf8
    if (exponent > 0x1d000000u) cosine = foundation::Cosine(radians);
}

float Consume_Angle(float angle, float delta, float* budget) {
    if (delta > 0.0f) {
        float remaining = *budget;
        if (delta > remaining) { angle = angle + remaining; *budget = 0.0f; }
        else { remaining = remaining - delta; angle = angle + delta; *budget = remaining; }
    } else if (0.0f > delta) {
        float remaining = *budget;
        if (Negate(delta) > remaining) { angle = angle - remaining; *budget = 0.0f; }
        else { remaining = remaining + delta; angle = angle + delta; *budget = remaining; }
    }
    return angle;
}

// Shared instruction sequence of 14063d530/140646550, differing in gating and final heading wrap.
void Advance_Angles(void* self, const float* current, const float* target, float* heading_budget,
                    float* pitch_budget, float* output, bool gate, bool positive_heading) {
    float copied_target[3] = {target[0], target[1], target[2]};
    output[0] = current[0]; output[1] = current[1]; output[2] = current[2];
    float difference[3];
    leaf::Subtract_Euler_Once_CE(copied_target, difference, current);
    const float delta = Wrap_Degrees_180(difference[2]);
    float heading = Wrap_Degrees_180(current[2]);
    float bank = Wrap_Degrees_180(current[0]);
    auto* owner = static_cast<AngleOwner*>(self);
    const float rate = leaf::Scale_By_Mode_Table_KT_Entry(owner->Object->Type);
    // COMISS 0,NaN takes JBE, choosing the positive sign in the original.
    const float bank_sign = 0.0f > bank ? -1.0f : 1.0f;
    const float delta_sign = 0.0f > delta ? -1.0f : 1.0f;
    if (!gate || bank_sign == Negate(delta_sign)) heading = Consume_Angle(heading, delta, heading_budget);
    const float step = Negate(delta) * 5.0f - bank; // 0x140803520
    if (rate > Abs(step)) bank = bank + step;
    else if (step > 0.0f) bank = bank + rate;
    else bank = bank - rate;
    const float limit = owner->Object->Type->BankLimit;
    float clamped_bank = Negate(limit);
    if (!(clamped_bank > bank)) clamped_bank = Min_SS(limit, bank);
    const float wrapped_heading = positive_heading ? leaf::Wrap_Degrees_To_0_360(heading) : Wrap_Degrees_180(heading);
    const float pitch_delta = Wrap_Degrees_180(difference[1]);
    float pitch = Wrap_Degrees_180(current[1]);
    pitch = Consume_Angle(pitch, pitch_delta, pitch_budget);
    const float wrapped_pitch = Wrap_Degrees_180(pitch);
    output[0] = clamped_bank; output[2] = wrapped_heading; output[1] = wrapped_pitch;
}
} // namespace

namespace leaf {
void* Construct_Plan_Definition_LB(void* self) {
    auto* p = static_cast<PlanDefinition*>(self);
    p->Name40.Capacity = 15; p->Value08 = 0;
    engine::ai::Install_Plan_Record_Table(p);
    p->Entries10 = {}; p->Entries28 = {};
    // Only this qword of the SSO buffer is cleared; +0x48 is untouched.
    p->Name40.Pointer = nullptr; p->Name40.Size = 0;
    p->Map60={};
    p->ValueA0 = nullptr; p->FlagA8 = 0; p->FlagA9 = 1; p->FlagAA = 0;
    p->ValueAC = 0; p->FlagB4 = 0; p->EntriesB8 = {};
    p->FlagD0 = 1; p->FlagD1 = 1; p->ValueD4 = 0;
    try{foundation::Initialize_Identity_Map(reinterpret_cast<foundation::IdentityMap*>(&p->Map60));}
    catch(...){leaf::PlanDefinitionClass_Delete_RF(p,0);throw;}
    return self;
}
REIMPL_REPLACE(0x14066ec20, leaf::Construct_Plan_Definition_LB);

void* Construct_Goal_Map_Pair_LB(void* self) {
    auto* p = static_cast<GoalMapPair*>(self);
    auto* first=reinterpret_cast<foundation::IdentityMap*>(&p->First);
    auto* second=reinterpret_cast<foundation::IdentityMap*>(&p->Second);
    foundation::Initialize_Identity_Map(first);
    try { foundation::Initialize_Identity_Map(second); }
    catch (...) { foundation::Destroy_Identity_Map(first); throw; }
    p->Owner80 = nullptr; p->Value88 = nullptr; p->Value90 = nullptr; p->Value98 = nullptr;
    return self;
}
REIMPL_REPLACE(0x140721360, leaf::Construct_Goal_Map_Pair_LB);

void* Construct_Tactical_Location_Evaluator_LB(void* self) {return engine::ai::Construct_Tactical_Location_Evaluator(self);}
REIMPL_REPLACE(0x14072c560, leaf::Construct_Tactical_Location_Evaluator_LB);

void* Move_Plan_Records_LB(void* first, void* last, void* destination) {
    auto* source = static_cast<PlanRecord*>(first);
    auto* end = static_cast<PlanRecord*>(last);
    auto* out = static_cast<PlanRecord*>(destination);
    // Erasing a rejected candidate shifts all following rows left by one.
    // Only the erased row owns displaced buffers. Transfer the tail as a
    // block, then disarm the duplicate row before the caller destroys it.
    static_assert(std::is_trivially_copyable_v<PlanRecord>);
    if (source != end && out + 1 == source) {
        if (out->Words20.First) game_stl::Free_Storage(&out->Words20);
        if (out->Pointers60.First) game_stl::Free_Storage(&out->Pointers60);
        if (out->Words78.First) game_stl::Free_Storage(&out->Words78);
        if (out->Pointers98.First) game_stl::Free_Storage(&out->Pointers98);
        std::memmove(out, source, (end - source) * sizeof(PlanRecord));
        auto* tail = end - 1;
        tail->Words20 = {};
        tail->Pointers60 = {};
        tail->Words78 = {};
        tail->Pointers98 = {};
        return tail;
    }
    for (; source != end; ++source, ++out) {
        for (unsigned i = 0; i != 7; ++i) out->Values00[i] = source->Values00[i];
        Move_Dword_Vector_LB_Entry(&out->Words20, &source->Words20);
        for (unsigned i = 0; i != 7; ++i) out->Values38[i] = source->Values38[i];
        out->Flag54 = source->Flag54; out->Value58 = source->Value58;
        Move_Pointer_Vector(&out->Pointers60, &source->Pointers60);
        Move_Dword_Vector_LB_Entry(&out->Words78, &source->Words78);
        out->Flag90 = source->Flag90; out->Flag91 = source->Flag91;
        Move_Pointer_Vector(&out->Pointers98, &source->Pointers98);
        out->FlagB0 = source->FlagB0; out->FlagB1 = source->FlagB1;
    }
    return out;
}
REIMPL_REPLACE(0x1406be320, leaf::Move_Plan_Records_LB);

void* Reset_Plan_Record_Storage_LB(void* self, void* storage, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<Vector<PlanRecord>*>(self);
    PlanRecord* begin = vector->First;
    if (begin) {
        PlanRecord* const old_end = vector->Last;
        for (auto* item = begin; item != old_end; ++item) Destroy_Four_Vectors_KT(item);
        const auto bytes = static_cast<std::uint64_t>(vector->End - vector->First) * sizeof(PlanRecord);
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    auto* buffer = static_cast<PlanRecord*>(storage);
    vector->First = buffer; vector->Last = buffer + count; vector->End = buffer + capacity;
    return vector->End;
}
REIMPL_REPLACE(0x1406c5fa0, leaf::Reset_Plan_Record_Storage_LB);

std::uint32_t Sift_Reverse_Goal_Heap_LB(std::uint32_t* end, std::int64_t hole, std::uint64_t count,
                                      const std::uint32_t* value, const void* weights) {
    const auto bottom_parent = static_cast<std::int64_t>(count - 1) >> 1;
    const std::int64_t top = hole;
    std::int64_t child = hole;
    while (child < bottom_parent) {
        const auto twice = child * 2;
        const auto left_value = end[-twice - 2];
        const float right_weight = Query_Goal_Record_Weight_CX(weights, end[-twice - 3]);
        const float left_weight = Query_Goal_Record_Weight_CX(weights, left_value);
        child = twice + 1 + static_cast<std::int64_t>(!(left_weight > right_weight));
        end[-hole - 1] = end[-child - 1]; hole = child;
    }
    if (child == bottom_parent && (count & 1) == 0) {
        end[-hole - 1] = end[-static_cast<std::int64_t>(count)]; hole = static_cast<std::int64_t>(count - 1);
    }
    while (top < hole) {
        const auto candidate = *value;
        const auto parent = (hole - 1) >> 1;
        const float parent_weight = Query_Goal_Record_Weight_CX(weights, end[-parent - 1]);
        const float weight = Query_Goal_Record_Weight_CX(weights, candidate);
        if (!(weight > parent_weight)) break;
        end[-hole - 1] = end[-parent - 1]; hole = parent;
    }
    const auto result = *value; end[-hole - 1] = result;
    return result;
}
REIMPL_REPLACE(0x1406c7580, leaf::Sift_Reverse_Goal_Heap_LB);

void Rehash_Object_Id_Map_LB(void* self, std::uint64_t requested) {
    if (requested > (std::uint64_t{1} << 59)) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x140800788));
        __assume(0);
    }
    auto* map = static_cast<IdMap*>(self);
    IdNode* const head = map->Head;
    const auto bits = std::bit_width((requested - 1) | std::uint64_t{1});
    const auto buckets = std::uint64_t{1} << (bits & 63);
    Assign_Qword_Storage_KO(&map->Buckets, buckets * 2, reinterpret_cast<std::uint64_t>(head));
    map->Mask = buckets - 1; map->BucketCount = buckets;
    for (IdNode* node = map->Head->Next; node != head;) {
        IdNode* next = node->Next;
        const auto key = node->Object->Id;
        auto& bucket = map->Buckets.First[(static_cast<std::uint64_t>(key) ^ 0xdeadbeefULL) & map->Mask];
        if (bucket.First == head) {
            bucket.First = node; bucket.Last = node;
        } else {
            IdNode* candidate = bucket.Last;
            if (key >= candidate->Object->Id) {
                IdNode* before = candidate->Next;
                if (before != node) Splice_Node(node, next, before);
                bucket.Last = node;
            } else {
                while (candidate != bucket.First) {
                    candidate = candidate->Prev;
                    if (key >= candidate->Object->Id) break;
                }
                if (key < candidate->Object->Id) {
                    Splice_Node(node, next, candidate); bucket.First = node;
                } else Splice_Node(node, next, candidate->Next);
            }
        }
        node = next;
    }
}
REIMPL_REPLACE(0x1406bb850, leaf::Rehash_Object_Id_Map_LB);

void Find_Script_Block_LB(void* self, std::uint32_t* first, std::uint32_t* last) {
    auto* scanner = static_cast<ScriptScanner*>(self);
    auto* context = scanner->Context;
    const auto lua = tiny::Get_Qword_Field<0x48>(context->Lua);
    const auto line = Query_Last_Lua_Stack_Line_CU(reinterpret_cast<void*>(lua), context->Thread);
    if (line < 0) return;
    std::uint32_t index = static_cast<std::uint32_t>(line);
    for (;;) {
        *first = index;
        const auto comparison = foundation::Compare_Case_Insensitive_Bounded(scanner->First[index].Text.c_str(), "function", std::uint64_t{8});
        index = *first;
        if (comparison == 0 || index == 0) break;
        --index;
    }
    std::int32_t nesting = 1; *last = index;
    do {
        ++*last;
        const auto count = static_cast<std::int64_t>(scanner->Last - scanner->First);
        if (static_cast<std::uint64_t>(*last) >= static_cast<std::uint64_t>(count - 1)) {
            *last = static_cast<std::uint32_t>(count - 1); return;
        }
        const char* text = scanner->First[*last].Text.c_str();
        if (foundation::Compare_Case_Insensitive_Bounded(text, "end", std::uint64_t{3}) == 0) --nesting;
        else if (foundation::Compare_Case_Insensitive_Bounded(text, "do", std::uint64_t{2}) == 0 ||
                 foundation::Compare_Case_Insensitive_Bounded(text, "while", std::uint64_t{5}) == 0 ||
                 foundation::Compare_Case_Insensitive_Bounded(text, "if", std::uint64_t{2}) == 0 ||
                 foundation::Compare_Case_Insensitive_Bounded(text, "for", std::uint64_t{3}) == 0) ++nesting;
    } while (nesting > 0);
}
REIMPL_REPLACE(0x1405fc210, leaf::Find_Script_Block_LB);

float* Select_Equivalent_Heading_LB(void* self, float* output, const float* current, const float* candidate) {
    const auto count = static_cast<AngleOwner*>(self)->Object->Type->HeadingCount;
    if (count == 1) { output[0] = candidate[0]; output[1] = candidate[1]; output[2] = candidate[2]; }
    else if (count <= 0) { output[0] = current[0]; output[1] = current[1]; output[2] = current[2]; }
    else {
        const float candidate_y = candidate[1]; float heading = candidate[2];
        const float candidate_x = candidate[0];
        const float step = 360.0f / static_cast<float>(count); // 0x1408007f4
        float direction[2]; Degrees_To_Cos_Sin_LB_Entry(current, direction);
        const float radians_per_degree = (3.1415927410125732f * 2.0f) / 360.0f;
        float best = -1.0f, x = current[0], y = current[1], z = current[2];
        std::uint64_t remaining = static_cast<std::uint32_t>(count);
        do {
            float sine, cosine; Sin_Cos(radians_per_degree * heading, sine, cosine);
            const float dot = direction[0] * cosine + direction[1] * sine;
            if (dot > best) { best = dot; x = candidate_x; y = candidate_y; z = heading; }
            heading = heading + step;
        } while (--remaining != 0);
        output[0] = x; output[1] = y; output[2] = z;
    }
    return output;
}
REIMPL_REPLACE(0x14061ca90, leaf::Select_Equivalent_Heading_LB);

void Advance_Banked_Angles_LB(void* self, const float* current, const float* target, float* heading_budget,
                              float* pitch_budget, float* output, bool gate) {
    Advance_Angles(self, current, target, heading_budget, pitch_budget, output, gate, false);
}
REIMPL_REPLACE(0x14063d530, leaf::Advance_Banked_Angles_LB);
void Advance_Positive_Heading_LB(void* self, const float* current, const float* target, float* heading_budget,
                                float* pitch_budget, float* output) {
    Advance_Angles(self, current, target, heading_budget, pitch_budget, output, true, true);
}
REIMPL_REPLACE(0x140646550, leaf::Advance_Positive_Heading_LB);
} // namespace leaf

namespace {
// Weighted physics state (140614340): list nodes contain the body pointer at +0x18.
struct PhysicsImpulse {
    std::uint8_t Pad00[0x28];
    float Debt, Maximum, Lifetime, ScaledDelta, Accumulated, Extra, Floor;
};
struct PhysicsBody {
    std::uint8_t Pad00[0x38];
    float Rate, Weight;
    std::uint8_t Pad40[4];
    float Bias;
    std::uint8_t Pad48[4];
    float Accumulated, ScaledRate;
    std::uint8_t Pad54[0x14];
    PhysicsImpulse** First; PhysicsImpulse** Last;
};
struct PhysicsNode {
    PhysicsNode* Next; PhysicsNode* Prev;
    std::uint8_t Pad10[8]; PhysicsBody* Body;
};
struct PhysicsLimit { std::uint8_t Pad00[0x70]; float Value; };
struct PhysicsLink { std::uint8_t Pad00[0x28]; PhysicsLimit* Limit; };
struct PhysicsParent {
    std::uint8_t Pad00[0x28]; PhysicsLink* Link;
    std::uint8_t Pad30[4]; std::int32_t Mode;
};
struct PhysicsOwner {
    std::uint8_t Pad00[0x30]; PhysicsNode* Head;
    std::uint8_t Pad38[0x30]; float Ratio;
    std::uint8_t Pad6c[4]; float Step; std::uint8_t Reset;
    std::uint8_t Pad75[3]; PhysicsParent* Parent; float Base;
};
LB_FIELD(PhysicsImpulse, Debt, 0x28); LB_FIELD(PhysicsImpulse, Maximum, 0x2c);
LB_FIELD(PhysicsImpulse, Lifetime, 0x30); LB_FIELD(PhysicsImpulse, ScaledDelta, 0x34);
LB_FIELD(PhysicsImpulse, Accumulated, 0x38); LB_FIELD(PhysicsImpulse, Extra, 0x3c); LB_FIELD(PhysicsImpulse, Floor, 0x40);
LB_FIELD(PhysicsBody, Rate, 0x38); LB_FIELD(PhysicsBody, Weight, 0x3c); LB_FIELD(PhysicsBody, Bias, 0x44);
LB_FIELD(PhysicsBody, Accumulated, 0x4c); LB_FIELD(PhysicsBody, ScaledRate, 0x50);
LB_FIELD(PhysicsBody, First, 0x68); LB_FIELD(PhysicsBody, Last, 0x70);
LB_FIELD(PhysicsNode, Next, 0); LB_FIELD(PhysicsNode, Body, 0x18);
LB_FIELD(PhysicsLimit, Value, 0x70); LB_FIELD(PhysicsLink, Limit, 0x28);
LB_FIELD(PhysicsParent, Link, 0x28); LB_FIELD(PhysicsParent, Mode, 0x34);
LB_FIELD(PhysicsOwner, Head, 0x30); LB_FIELD(PhysicsOwner, Ratio, 0x68);
LB_FIELD(PhysicsOwner, Step, 0x70); LB_FIELD(PhysicsOwner, Reset, 0x74);
LB_FIELD(PhysicsOwner, Parent, 0x78); LB_FIELD(PhysicsOwner, Base, 0x80);

// DynamicLandPathFinderClass (RTTI 0x1408b5050), destructor and endpoint selector.
struct PathPoint { float Position[3]; std::uint8_t Pad0c[0xc]; std::uint32_t Kind; };
struct NestedVectors { std::uint8_t Storage[0x38]; };
struct PathFinder {
    void* Vtable;
    Vector<void*> Owned08;
    NestedVectors Nested20;
    std::uint8_t Pad58[8];
    Vector<std::uint8_t> Records60;
    std::uint8_t Pad78[8];
    Vector<std::uint32_t> Words80;
    Vector<std::uint32_t> Words98;
    std::uint8_t PadB0[8];
    Vector<std::uint32_t> WordsB8;
    HashHeader* MapD0;
    LocomotorSubObject PathD8;
    float Start[3]; float End[3];
    std::uint8_t Pad138[8];
    std::uint8_t Active;
    std::uint8_t Pad141[7];
    Vector<PathPoint*> Points148;
    Vector<void*> Points160;
    Vector<void*> Points178;
    std::int32_t EndId;
    std::uint8_t FixedStart;
};
LB_FIELD(PathPoint, Position, 0); LB_FIELD(PathPoint, Kind, 0x18);
LB_FIELD(PathFinder, Vtable, 0); LB_FIELD(PathFinder, Owned08, 8); LB_FIELD(PathFinder, Nested20, 0x20);
LB_FIELD(PathFinder, Records60, 0x60); LB_FIELD(PathFinder, Words80, 0x80);
LB_FIELD(PathFinder, Words98, 0x98); LB_FIELD(PathFinder, WordsB8, 0xb8);
LB_FIELD(PathFinder, MapD0, 0xd0); LB_FIELD(PathFinder, PathD8, 0xd8);
LB_FIELD(PathFinder, Start, 0x120); LB_FIELD(PathFinder, End, 0x12c);
LB_FIELD(PathFinder, Active, 0x140); LB_FIELD(PathFinder, Points148, 0x148);
LB_FIELD(PathFinder, Points160, 0x160); LB_FIELD(PathFinder, Points178, 0x178);
LB_FIELD(PathFinder, EndId, 0x190); LB_FIELD(PathFinder, FixedStart, 0x194);

// Global registry owner, collision state, and paired transition snapshots.
struct RegistryOwner { std::uint8_t Pad00[0x18]; void* Registry; };
struct CollisionState { std::uint8_t Pad00[0x78]; std::int32_t State; std::uint32_t ObjectId; };
struct PairedTransition {
    std::uint8_t Pad00[0x18]; SpatialObject* First; SpatialObject* Second;
    std::uint8_t Pad28[0x18]; std::uint32_t State;
    std::uint8_t Pad44[0x24];
    float FirstTarget[3]; float SecondTarget[3];
    float FirstPosition[3]; float SecondPosition[3];
    float FirstAngles[3]; float SecondAngles[3];
    std::uint32_t StartFrame, EndFrame;
};
LB_FIELD(RegistryOwner, Registry, 0x18); LB_FIELD(CollisionState, State, 0x78); LB_FIELD(CollisionState, ObjectId, 0x7c);
LB_FIELD(PairedTransition, First, 0x18); LB_FIELD(PairedTransition, Second, 0x20); LB_FIELD(PairedTransition, State, 0x40);
LB_FIELD(PairedTransition, FirstTarget, 0x68); LB_FIELD(PairedTransition, SecondTarget, 0x74);
LB_FIELD(PairedTransition, FirstPosition, 0x80); LB_FIELD(PairedTransition, SecondPosition, 0x8c);
LB_FIELD(PairedTransition, FirstAngles, 0x98); LB_FIELD(PairedTransition, SecondAngles, 0xa4);
LB_FIELD(PairedTransition, StartFrame, 0xb0); LB_FIELD(PairedTransition, EndFrame, 0xb4);

// PotentialPlanClass references: 80-byte keyed records contain index vectors at +0x10.
struct PlanKeyRecord {
    void* Key; std::uint8_t Pad08[8]; Vector<std::int32_t> Indices;
    std::uint8_t Pad28[0x28];
};
struct PlanReference { std::uint8_t Pad00[0xd0]; void* PairOwner; };
struct PlanTarget {
    std::uint8_t Pad00[0x86c]; std::int32_t Count;
    std::uint8_t Pad870[0xf0c - 0x870]; std::uint32_t Flags;
};
struct PotentialPlan {
    std::uint8_t Pad00[0x58]; PlanTarget** Targets;
    std::uint8_t Pad60[0x88]; Vector<PlanKeyRecord> Keys;
    std::uint8_t Active; std::uint8_t Pad101[0x67];
    Vector<std::int32_t> Indices;
    PlanReference** References;
};
LB_FIELD(PlanKeyRecord, Key, 0); LB_FIELD(PlanKeyRecord, Indices, 0x10); static_assert(sizeof(PlanKeyRecord) == 0x50);
LB_FIELD(PlanReference, PairOwner, 0xd0); LB_FIELD(PlanTarget, Count, 0x86c); LB_FIELD(PlanTarget, Flags, 0xf0c);
LB_FIELD(PotentialPlan, Targets, 0x58); LB_FIELD(PotentialPlan, Keys, 0xe8);
LB_FIELD(PotentialPlan, Active, 0x100); LB_FIELD(PotentialPlan, Indices, 0x168);
LB_FIELD(PotentialPlan, References, 0x180);
struct RequiredPair { void* First; void* Second; };
LB_FIELD(RequiredPair, First, 0); LB_FIELD(RequiredPair, Second, 8);

bool Use_Second_Pair(PlanTarget* target) {
    if (target->Count <= 0) return true;
    if (target->Flags != 0) return false;
    return !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(target), 0x5f, -1);
}
} // namespace

namespace leaf {
void Update_Weighted_Physics_LB(void* self, float elapsed) {
    auto* owner = static_cast<PhysicsOwner*>(self);
    if (owner->Parent->Mode != 0) return;
    void* clock = Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0);
    if (!clock) return;
    const float step = engine::config::Game_Constants_Float<0x180>();
    // JAE after COMISS 0,step excludes ordered nonpositive values, allowing NaN.
    if (0.0f >= step) return;
    float total = owner->Base;
    const float limit = owner->Parent->Link->Limit->Value;
    owner->Ratio = elapsed / step;
    for (PhysicsNode* node = owner->Head->Next; node != owner->Head; node = node->Next) {
        node->Body->Accumulated = node->Body->Bias;
        auto* body = node->Body;
        const float old_rate = body->ScaledRate;
        body->ScaledRate = body->Rate * owner->Ratio;
        body = node->Body;
        for (PhysicsImpulse** it = body->First; it != body->Last; ++it) {
            auto* impulse = *it;
            float delta = 0.0f;
            if (old_rate > 0.0f) delta = (impulse->ScaledDelta / old_rate) * body->ScaledRate;
            const float debt = impulse->Debt;
            float change;
            if (!Below(0.0f, impulse->Lifetime)) change = delta - Max_SS(0.0f, debt) / step;
            else change = 0.0f - (delta - Max_SS(0.0f, debt) / impulse->Lifetime);
            if (change > 0.0f) {
                const float minimum = 0.0001f / step; // 0x140815de4 = 0x38d1b717
                if (!(change > minimum)) change = minimum;
            } else change = 0.0f;
            impulse->Accumulated = change * step + impulse->Accumulated;
            impulse->Maximum = Max_SS(impulse->Maximum, impulse->Floor);
            body = node->Body;
            auto* current = *it;
            body->Accumulated = (delta - change) * step + body->Accumulated;
            const float contribution = current->Extra + current->Accumulated;
            body = node->Body;
            body->Accumulated = contribution + body->Accumulated;
            const float lifetime = current->Lifetime - step;
            current->Lifetime = lifetime;
            if (0.0f > lifetime) current->Lifetime = 0.0f;
            body = node->Body;
        }
        body->Rate = body->Weight;
        body = node->Body;
        total = total + body->Accumulated;
    }
    const float residual = limit - total;
    for (PhysicsNode* node = owner->Head->Next; node != owner->Head; node = node->Next) {
        if (owner->Reset != 0) node->Body->Accumulated = total * node->Body->Weight;
        auto* body = node->Body;
        body->Accumulated = residual * body->Weight + body->Accumulated;
    }
    owner->Step = step; owner->Reset = 0;
}
REIMPL_REPLACE(0x140614340, leaf::Update_Weighted_Physics_LB);

void Destroy_Dynamic_Land_Path_Finder_LB(void* self) {
    auto* p = static_cast<PathFinder*>(self);
    HashHeader* map = p->MapD0;
    engine::modes::Install_Dynamic_Land_Pathfinder_Table(&p->Vtable);
    if (map) {
        statics::Destroy_Hash_Map_Trivial<0x58>(reinterpret_cast<std::uint8_t*>(map));
        game_stl::Game_Delete(map, 0x40); p->MapD0 = nullptr;
    }
    Release_Pointer_Vector_Elements_LB_Entry(self);
    p->Active = 0;
    if (p->Points178.First) game_stl::Free_Storage(&p->Points178);
    if (p->Points160.First) game_stl::Free_Storage(&p->Points160);
    if (p->Points148.First) game_stl::Free_Storage(&p->Points148);
    p->PathD8.~LocomotorSubObject();
    if (p->WordsB8.First) game_stl::Free_Storage(&p->WordsB8);
    if (p->Words98.First) game_stl::Free_Storage(&p->Words98);
    if (p->Words80.First) game_stl::Free_Storage(&p->Words80);
    statics::Tidy_Vector<0x28>(reinterpret_cast<std::uint8_t**>(&p->Records60));
    leaf_gg::Tidy_Vector8_At_20_Then_Vector18_At_0(&p->Nested20);
    Clear_Owned_Entries_Then_Tidy_LB_Entry(&p->Owned08);
}
REIMPL_REPLACE(0x140673e20, leaf::Destroy_Dynamic_Land_Path_Finder_LB);

void Select_Nearest_Path_Endpoints_LB(void* self) {
    auto* p = static_cast<PathFinder*>(self);
    p->Start[0] = engine::pathfinding::Query().Start[0];
    p->Start[1] = engine::pathfinding::Query().Start[1];
    p->Start[2] = engine::pathfinding::Query().Start[2];
    if (p->Points160.Last - p->Points160.First != 0 && p->FixedStart == 0) {
        float nearest = -1.0f;
        if (static_cast<std::uint32_t>(p->Owned08.Last - p->Owned08.First) != 0) {
            std::uint32_t i = 0;
            do {
                const auto count = static_cast<std::uint64_t>(p->Owned08.Last - p->Owned08.First);
                if (i < count) {
                    auto* point = static_cast<PathPoint*>(p->Owned08.First[i]);
                    if (point && point->Kind != 5) {
                        const float x = point->Position[0], y = point->Position[1], z = point->Position[2];
                        const float dx = x - engine::pathfinding::Query().Start[0];
                        const float dy = y - engine::pathfinding::Query().Start[1];
                        const float dz = z - engine::pathfinding::Query().Start[2];
                        const float distance = foundation::Square_Root((dx * dx + dy * dy) + dz * dz);
                        if (nearest == -1.0f || nearest > distance) {
                            p->Start[0] = x; p->Start[1] = y; p->Start[2] = z; nearest = distance;
                        }
                    }
                }
                ++i;
            } while (i < static_cast<std::uint32_t>(p->Owned08.Last - p->Owned08.First));
        }
    }
    p->End[0] = engine::pathfinding::Query().End[0];
    p->End[1] = engine::pathfinding::Query().End[1];
    p->End[2] = engine::pathfinding::Query().End[2];
    if (p->EndId != 0x3fffff) {
        float nearest = -1.0f;
        if (static_cast<std::uint32_t>(p->Owned08.Last - p->Owned08.First) != 0) {
            std::uint32_t i = 0;
            do {
                const auto count = static_cast<std::uint64_t>(p->Owned08.Last - p->Owned08.First);
                if (i < count) {
                    auto* point = static_cast<PathPoint*>(p->Owned08.First[i]);
                    if (point && point->Kind != 6) {
                        const float x = point->Position[0], y = point->Position[1], z = point->Position[2];
                        const float dx = x - engine::pathfinding::Query().End[0];
                        const float dy = y - engine::pathfinding::Query().End[1];
                        const float dz = z - engine::pathfinding::Query().End[2];
                        const float distance = foundation::Square_Root((dy * dy + dx * dx) + dz * dz);
                        if (nearest == -1.0f || nearest > distance) {
                            p->End[0] = x; p->End[1] = y; p->End[2] = z; nearest = distance;
                        }
                    }
                }
                ++i;
            } while (i < static_cast<std::uint32_t>(p->Owned08.Last - p->Owned08.First));
        }
    }
}
REIMPL_REPLACE(0x1406741f0, leaf::Select_Nearest_Path_Endpoints_LB);

bool Update_Collision_Pass_State_LB(void* self) {
    auto* state = static_cast<CollisionState*>(self);
    auto* game = *engine::modes::Manager_Field<RegistryOwner*,0x38>();
    auto* object = static_cast<SpatialObject*>(collision::Find_Object_By_Id(game->Registry, state->ObjectId));
    if (!object) { state->State = 6; return true; }
    auto* peer = static_cast<SpatialObject*>(collision::Collision_Select_Peer(self, object));
    const float x = object->Position[0], y = object->Position[1];
    const float peer_x = peer->Position[0], peer_y = peer->Position[1];
    const float radius = collision::Collision_Object_Radius(object);
    const float peer_radius = collision::Collision_Object_Radius(peer);
    const float radii = peer_radius + radius;
    float sine, cosine;
    Sin_Cos(((3.1415927410125732f * 2.0f) / 360.0f) * object->Angles[2], sine, cosine);
    const float length = foundation::Square_Root(cosine * cosine + sine * sine);
    if (static_cast<double>(length) > 0.0) {
        const float inverse = 1.0f / length; sine = inverse * sine; cosine = inverse * cosine;
    }
    const float projection = (peer_x - x) * cosine + sine * (peer_y - y);
    if (Negate(radii) > projection) { state->State = 5; return true; }
    return false;
}
REIMPL_REPLACE(0x140683ee0, leaf::Update_Collision_Pass_State_LB);

float Estimate_Collision_Clearance_Time_LB(void* /*unused*/, void* first, void* second, const float* heading) {
    if (!first || !second) return 0.0f;
    auto* a = static_cast<SpatialObject*>(first); auto* b = static_cast<SpatialObject*>(second);
    ObjectType* const type_a = a->Type; ObjectType* const type_b = b->Type;
    const float radius_a = Length_From_Two_Outputs_LB_Entry(reinterpret_cast<std::uint64_t>(type_a));
    const float radius_b = Length_From_Two_Outputs_LB_Entry(reinterpret_cast<std::uint64_t>(type_b));
    float direction[2]; Degrees_To_Cos_Sin_LB_Entry(heading, direction);
    float sine = direction[1], cosine = direction[0];
    const float length = foundation::Square_Root(sine * sine + cosine * cosine);
    if (static_cast<double>(length) > 0.0) {
        const float inverse = 1.0f / length; cosine = cosine * inverse; sine = sine * inverse;
    }
    const float speed = collision::Collision_Type_Speed(type_a, a);
    const float dy = b->Position[1] - a->Position[1];
    const float dx = b->Position[0] - a->Position[0];
    sine = sine * speed; cosine = cosine * speed;
    const float projection = sine * dy + cosine * dx;
    float time = -1.0f, distance = 0.0f;
    bool overlap = false;
    if (0.0f > projection) {
        const float radii = radius_b + radius_a;
        const float length_xy = foundation::Square_Root(dy * dy + dx * dx);
        distance = radii - length_xy;
        if (0.0f > distance) { time = 0.0f; overlap = true; }
    } else if (projection > 0.0f) {
        const float length_xy = foundation::Square_Root(dy * dy + dx * dx);
        distance = length_xy + (radius_b + radius_a);
        if (0.0f > distance) { time = 0.0f; overlap = true; }
    }
    if (!overlap && projection != 0.0f) {
        const float absolute = static_cast<float>(foundation::Absolute(static_cast<double>(projection)));
        time = distance / absolute;
    }
    const float side = sine * dx + cosine * Negate(dy);
    if (side != 0.0f) {
        const bool unset = time == -1.0f;
        const float lateral_time = (radius_b + radius_a) / side;
        if (unset || time > lateral_time) time = lateral_time;
    }
    if (0.0f > time) return 0.0f;
    float difference[3]; Subtract_Euler_Once_CE(heading, difference, a->Angles);
    const float turn = Wrap_Degrees_180(difference[2]);
    const float absolute_turn = static_cast<float>(foundation::Absolute(static_cast<double>(turn)));
    const float rate = Scaled_Field_38C_By_Mode(type_a);
    return absolute_turn / rate + time;
}
REIMPL_REPLACE(0x140686b20, leaf::Estimate_Collision_Clearance_Time_LB);

std::uint32_t Begin_Paired_Transition_LB(void* self, std::uint32_t frame) {
    auto* p = static_cast<PairedTransition*>(self);
    p->State = 2; p->StartFrame = frame;
    for (unsigned i = 0; i != 3; ++i) p->FirstPosition[i] = p->First->Position[i];
    for (unsigned i = 0; i != 3; ++i) p->FirstAngles[i] = p->First->Angles[i];
    for (unsigned i = 0; i != 3; ++i) p->SecondPosition[i] = p->Second->Position[i];
    for (unsigned i = 0; i != 3; ++i) p->SecondAngles[i] = p->Second->Angles[i];
    float dx = p->First->Position[0] - p->FirstTarget[0];
    float dy = p->First->Position[1] - p->FirstTarget[1];
    float dz = p->First->Position[2] - p->FirstTarget[2];
    const float first_distance = foundation::Square_Root((dx * dx + dy * dy) + dz * dz);
    dx = p->Second->Position[0] - p->SecondTarget[0];
    dy = p->Second->Position[1] - p->SecondTarget[1];
    dz = p->Second->Position[2] - p->SecondTarget[2];
    const float second_distance = foundation::Square_Root((dx * dx + dy * dy) + dz * dz);
    float first_angles[3], second_angles[3];
    Direction_To_Euler_BV(first_angles, p->FirstTarget, p->SecondTarget);
    Direction_To_Euler_BV(second_angles, p->SecondTarget, p->FirstTarget);
    float first_turn = static_cast<float>(foundation::Absolute(static_cast<double>(p->First->Angles[2] - first_angles[2])));
    float second_turn = static_cast<float>(foundation::Absolute(static_cast<double>(p->Second->Angles[2] - second_angles[2])));
    if (first_turn > 180.0f) first_turn = first_turn - 180.0f; // 0x1408524f8
    if (second_turn > 180.0f) second_turn = second_turn - 180.0f;
    const float distance = Max_SS(first_distance, second_distance);
    const float clamped_distance = 0.0f > distance ? 0.0f : Min_SS(3.0f, distance);
    const float turn = Max_SS(first_turn, second_turn);
    const float clamped_turn = 0.0f > turn ? 0.0f : Min_SS(180.0f, turn);
    const float distance_fraction = (clamped_distance - 0.0f) / (3.0f - 0.0f);
    const float turn_fraction = (clamped_turn - 0.0f) / (180.0f - 0.0f);
    // Do the subtractions as float operations: the original reads 0.5, 0.1 and 1.0.
    const float distance_duration = (0.5f - 0.1f) * distance_fraction + 0.1f;
    const float turn_duration = (1.0f - 0.1f) * turn_fraction + 0.1f;
    const float duration = Max_SS(distance_duration, turn_duration);
    const float frames = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * duration;
    const auto truncated = static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(frames)));
    const auto result = truncated + frame;
    p->EndFrame = result;
    return result;
}
REIMPL_REPLACE(0x1406aba30, leaf::Begin_Paired_Transition_LB);

void Clear_Potential_Plan_References_LB(void* self, void* key) {
    auto* p = static_cast<PotentialPlan*>(self);
    if (!p->Active) return;
    if (!key) {
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(p->Indices.Last - p->Indices.First); ++i) {
            const auto index = p->Indices.First[i];
            if (index == -1) continue;
            p->Indices.First[i] = -1;
            PlanReference* reference = p->References[i];
            if (!reference->PairOwner) continue;
            const bool second = Use_Second_Pair(p->Targets[i]);
            void* pairs = Pointer_Pair_At_38(reference->PairOwner, second ? 1 : 0);
            leaf_ea::Clear_Pair_At_Index_If_Second_Matches(pairs, index, self);
        }
    } else {
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(p->Keys.Last - p->Keys.First); ++i) {
            PlanKeyRecord* record = &p->Keys.First[i];
            if (record->Key != key) continue;
            for (std::int32_t j = 0; j < static_cast<std::int32_t>(record->Indices.Last - record->Indices.First); ++j) {
                const std::int64_t item = record->Indices.First[j];
                if (p->Indices.First[item] == -1) continue;
                PlanReference* reference = p->References[item];
                if (!reference->PairOwner) continue;
                const bool second = Use_Second_Pair(p->Targets[item]);
                auto* indices = p->Indices.First;
                void* pairs = Pointer_Pair_At_38(reference->PairOwner, second ? 1 : 0);
                leaf_ea::Clear_Pair_At_Index_If_Second_Matches(pairs, indices[item], self);
                p->Indices.First[item] = -1;
            }
        }
    }
}
REIMPL_REPLACE(0x1406c2520, leaf::Clear_Potential_Plan_References_LB);

std::uint32_t Parse_Required_Property_Pair_LB(void* self, void* cursor) {
    bool success = true;
    do {
        std::string name;
        const auto status = Xml_Cursor_Get_Name(cursor, &name);
        if (static_cast<std::int32_t>(status) < 0) success = false;
        else {
            std::string value;
            const auto value_status = Xml_Cursor_Get_Text(cursor, &value);
            if (static_cast<std::int32_t>(value_status) < 0) success = false;
            else {
                const auto parsed = statics::Script_Dispatch_Thunk<0x140a3fab0, 0x218, 2>(
                    static_cast<void*>(foundation::Property_Indexes()), reinterpret_cast<std::uint64_t>(&name),
                    reinterpret_cast<std::uint64_t>(&value), reinterpret_cast<std::uint64_t>(self),
                    reinterpret_cast<std::uint64_t>(cursor), false);
                if ((parsed & 0xff) == 0) success = false;
            }
        }
        // No early exit on an individual property failure: visit every sibling.
    } while (Xml_Cursor_Next_Sibling(cursor) == 0);
    auto* pair = static_cast<RequiredPair*>(self);
    return success && pair->First && pair->Second ? 1u : 0u;
}
REIMPL_REPLACE(0x140724960, leaf::Parse_Required_Property_Pair_LB);
} // namespace leaf
