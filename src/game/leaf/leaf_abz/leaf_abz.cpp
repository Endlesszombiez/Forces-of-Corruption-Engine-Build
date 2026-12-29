#include "game/statics/tiny_templates.hpp"
#include "game/ai/decision_trace.hpp"
#include "game/ai/planet_target.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/modes/resources.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/packet_sender.hpp"
// Leaf group abz. Original names are unknown; names describe the recovered work.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abz/leaf_api_abz.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_abx/leaf_api_abx.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U64 = std::uint64_t;
#define FIELD_ABZ(T, F, O) static_assert(offsetof(T, F) == O)

// PlayerClass fields read by the two session callbacks, 14009c7e0/14009c8d0.
struct Player_ABZ {
    std::uint8_t Pad00[0x28];
    game_stl::WString Name;
    std::uint8_t Pad48[4];
    I32 Id;
    std::uint8_t Pad50[0x12];
    std::uint8_t Human;
    std::uint8_t Pad63[0x11d];
    std::uint8_t Connected;
};
FIELD_ABZ(Player_ABZ, Name, 0x28);
FIELD_ABZ(Player_ABZ, Id, 0x4c);
FIELD_ABZ(Player_ABZ, Human, 0x62);
FIELD_ABZ(Player_ABZ, Connected, 0x180);
struct Connection_ABZ { I32 Kind; };
FIELD_ABZ(Connection_ABZ, Kind, 0);

I32 Player_Count_ABZ() {
    const auto span = static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>() -
                                               *::players::Primary_Field<std::uintptr_t>());
    return static_cast<I32>(span >> 3);
}

// MSVC unordered_map<void*, int>, inlined lookups at 1406c8ebd/1406c9219.
struct Goal_Count_Node_ABZ {
    Goal_Count_Node_ABZ* Next;
    Goal_Count_Node_ABZ* Previous;
    U64 Key;
    I32 Count;
};
FIELD_ABZ(Goal_Count_Node_ABZ, Next, 0);
FIELD_ABZ(Goal_Count_Node_ABZ, Previous, 8);
FIELD_ABZ(Goal_Count_Node_ABZ, Key, 0x10);
FIELD_ABZ(Goal_Count_Node_ABZ, Count, 0x18);
struct Goal_Count_Bucket_ABZ { Goal_Count_Node_ABZ* First; Goal_Count_Node_ABZ* Last; };
FIELD_ABZ(Goal_Count_Bucket_ABZ, First, 0);
FIELD_ABZ(Goal_Count_Bucket_ABZ, Last, 8);
static_assert(sizeof(Goal_Count_Bucket_ABZ) == 0x10);
struct Goal_Count_Map_ABZ {
    std::uint8_t Traits[8];
    Goal_Count_Node_ABZ* Head;
    U64 Size;
    Goal_Count_Bucket_ABZ* Buckets;
    void* BucketsLast;
    void* BucketsEnd;
    U64 Mask;
    U64 MaxIndex;
};
FIELD_ABZ(Goal_Count_Map_ABZ, Head, 8);
FIELD_ABZ(Goal_Count_Map_ABZ, Buckets, 0x18);
FIELD_ABZ(Goal_Count_Map_ABZ, Mask, 0x30);
static_assert(sizeof(Goal_Count_Map_ABZ) == 0x40);

// Construct_Goal_Map_Pair_LB writes through +0x98: each stack local is 0xa0,
// not just the 0x80 bytes of map storage shown in Ghidra's local arrays.
struct Goal_Storage_ABZ {
    std::uint8_t Maps[0x80];
    void* Owner;
    game_stl::Vector<void*> References;
};
FIELD_ABZ(Goal_Storage_ABZ, Owner, 0x80);
FIELD_ABZ(Goal_Storage_ABZ, References, 0x88);
static_assert(sizeof(Goal_Storage_ABZ) == 0xa0);
struct Goal_Settings_ABZ { std::uint8_t Pad00[0xe8]; U32 ExtraGoals; };
FIELD_ABZ(Goal_Settings_ABZ, ExtraGoals, 0xe8);
struct Goal_Context_ABZ { std::uint8_t Pad00[0x30]; Goal_Settings_ABZ* Settings; };
FIELD_ABZ(Goal_Context_ABZ, Settings, 0x30);
struct Goal_Manager_ABZ {
    std::uint8_t Pad00[0x28];
    Goal_Context_ABZ* Context;
    std::uint8_t Pad30[4];
    I32 Mode;
    std::uint8_t Pad38[0x10];
    void* PlanBehavior;
    std::uint8_t Pad50[8];
    void* TimedReferences;
};
FIELD_ABZ(Goal_Manager_ABZ, Context, 0x28);
FIELD_ABZ(Goal_Manager_ABZ, Mode, 0x34);
FIELD_ABZ(Goal_Manager_ABZ, PlanBehavior, 0x48);
FIELD_ABZ(Goal_Manager_ABZ, TimedReferences, 0x58);
struct Goal_Selector_ABZ {
    std::uint8_t Pad00[0x28];
    Goal_Manager_ABZ* Manager;
    std::uint8_t Pad30[8];
    Goal_Storage_ABZ Current;
    std::uint8_t PadD8[0xb8];
    std::uint8_t Budget[0x90];
    Goal_Count_Map_ABZ Limits;
    Goal_Count_Map_ABZ Counts;
    game_stl::Vector<void*> Overrides;
};
FIELD_ABZ(Goal_Selector_ABZ, Manager, 0x28);
FIELD_ABZ(Goal_Selector_ABZ, Current, 0x38);
FIELD_ABZ(Goal_Selector_ABZ, Budget, 0x190);
FIELD_ABZ(Goal_Selector_ABZ, Limits, 0x220);
FIELD_ABZ(Goal_Selector_ABZ, Counts, 0x260);
FIELD_ABZ(Goal_Selector_ABZ, Overrides, 0x2a0);
static_assert(offsetof(Goal_Selector_ABZ, Overrides) + offsetof(game_stl::Vector<void*>, Last) == 0x2a8);

// InstantiatedGoalClass, constructor 140691660, RTTI primary vtable 1408b6cd8.
// Goal definition holder +48, evaluator +58, target +60, plan +68, limit +7c.
struct Goal_Definition_ABZ { std::uint8_t Pad00[0x20]; U32 Flags; };
FIELD_ABZ(Goal_Definition_ABZ, Flags, 0x20);
struct Goal_Holder_ABZ { Goal_Definition_ABZ* Value; };
FIELD_ABZ(Goal_Holder_ABZ, Value, 0);
struct Goal_Target_Type_ABZ { std::uint8_t Pad00[0xa8]; std::uint8_t Immediate; };
FIELD_ABZ(Goal_Target_Type_ABZ, Immediate, 0xa8);
struct Goal_Target_ABZ { std::uint8_t Pad00[0x60]; Goal_Target_Type_ABZ* Type; };
FIELD_ABZ(Goal_Target_ABZ, Type, 0x60);
struct Goal_ABZ {
    void* Vtable;
    std::uint8_t Pad08[0x40];
    Goal_Holder_ABZ* Definition;
    std::uint8_t Pad50[8];
    void* Evaluator;
    Goal_Target_ABZ* Target;
    void* Plan;
    std::uint8_t Pad70[0xc];
    float Limit;
};
FIELD_ABZ(Goal_ABZ, Vtable, 0);
FIELD_ABZ(Goal_ABZ, Definition, 0x48);
FIELD_ABZ(Goal_ABZ, Evaluator, 0x58);
FIELD_ABZ(Goal_ABZ, Target, 0x60);
FIELD_ABZ(Goal_ABZ, Plan, 0x68);
FIELD_ABZ(Goal_ABZ, Limit, 0x7c);
struct Weighted_Goal_ABZ { void* Goal; float CumulativeWeight; };
FIELD_ABZ(Weighted_Goal_ABZ, Goal, 0);
FIELD_ABZ(Weighted_Goal_ABZ, CumulativeWeight, 8);
static_assert(sizeof(Weighted_Goal_ABZ) == 0x10);

// InstantiatedGoalClass / RefCountClass slots 0/1, 1401f92b0/1401f92c0:
// both read only RCX, return the 32-bit reference count. All reference
// calls in Select_Category_Goals_ABZ dispatch through these primary slots.
void Add_Reference_ABZ(void* goal) {
    using Fn = I32 (*)(void*);
    (*static_cast<Fn**>(goal))[0](goal);
}
void Release_Reference_ABZ(void* goal) {
    using Fn = I32 (*)(void*);
    (*static_cast<Fn**>(goal))[1](goal);
}
void Release_If_Set_ABZ(void* goal) { if (goal) Release_Reference_ABZ(goal); }
U32 Category_Size_ABZ(void* storage, I32 category) {
    return static_cast<U32>(leaf::Find_Key_Vector_Size_KN(storage, category));
}
float Goal_Weight_ABZ(void* goal) {
    return reimpl::original<float (*)(void*)>(0x1406927f0)(goal);
}
bool Budget_Empty_ABZ(void* budget, I32 category) {
    return reimpl::original<bool (*)(void*, I32)>(0x140613af0)(budget, category);
}

Goal_Count_Node_ABZ* Find_Count_ABZ(Goal_Count_Map_ABZ* map, U64 key, I32 hash) {
    const auto index = static_cast<U64>(static_cast<std::int64_t>(hash)) & map->Mask;
    auto* node = map->Buckets[index].Last;
    if (node != map->Head) {
        auto* first = map->Buckets[index].First;
        if (node->Key > key) {
            do {
                if (node == first) return map->Head;
                node = node->Previous;
            } while (key < node->Key);
        }
        if (node->Key >= key) return node ? node : map->Head;
    }
    return map->Head;
}
// Pointer-key hash used by both inlined map lookups, including the signed
// correction of the Park-Miller result before applying the bucket mask.
bool Goal_Has_Quota_ABZ(Goal_Selector_ABZ* owner, Goal_ABZ* goal) {
    const U64 key = reinterpret_cast<U64>(goal->Definition->Value);
    if (((reinterpret_cast<U64>(owner->Overrides.Last) -
          reinterpret_cast<U64>(owner->Overrides.First)) & ~U64{7}) != 0) return false;
    const U32 value = (static_cast<U32>(key) ^ 0xdeadbeefU) & 0x7fffffffU;
    const I32 mixed = static_cast<I32>((value % 0x1f31dU) * 0x41a7U - (value / 0x1f31dU) * 0xb14U);
    const I32 hash = mixed < 0 ? static_cast<I32>(static_cast<U32>(mixed) + 0x7fffffffU) : mixed;
    auto* limit = Find_Count_ABZ(&owner->Limits, key, hash);
    if (limit == owner->Limits.Head || limit->Count <= 0) return false;
    auto* count = Find_Count_ABZ(&owner->Counts, key, hash);
    return count == owner->Counts.Head || count->Count == 0;
}
// One reference per entry, transferred from Lookup_Reference_Element_NL.
// Keep capacity between draws, but never reuse weights or eligibility results.
struct Weighted_Goals_ABZ {
    Weighted_Goals_ABZ() = default;
    Weighted_Goals_ABZ(const Weighted_Goals_ABZ&) = delete;
    Weighted_Goals_ABZ& operator=(const Weighted_Goals_ABZ&) = delete;
    std::vector<Weighted_Goal_ABZ> Entries;
    void Clear() {
        for (const auto& item : Entries) Release_Reference_ABZ(item.Goal);
        Entries.clear();
    }
    ~Weighted_Goals_ABZ() { Clear(); }
};
} // namespace

namespace leaf {
// Rule 15: both session callbacks return only residual loop/callee RAX.
void Kick_Player_By_Vote_ABZ() {
    for (I32 index = 0; index < Player_Count_ABZ(); ++index) {
        auto* player = static_cast<Player_ABZ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
        if (!player->Human || !player->Connected) continue;
        const I32 votes = reimpl::original<I32 (*)(void*, I32, I32)>(0x140490750)(engine::modes::Global_Dialog_Votes(), 3, player->Id);
        const I32 required = static_cast<I32>(static_cast<U32>(Count_Flagged62_And_180(::players::Primary_Field<void>())) - 1U);
        if (votes < required) continue;
        Debug_Printf("Kicking player %ls from the game due to voting\012", player->Name.c_str());
        Mark_Player_Quit_And_Queue_CC(index);
        Process_Leaving_Players_ABX(0);
        reimpl::original<void (*)()>(0x14009b9f0)();
        return;
    }
}
REIMPL_REPLACE(0x14009c7e0, leaf::Kick_Player_By_Vote_ABZ);

void Kick_Disconnected_Players_ABZ() {
    for (I32 index = 0; index < Player_Count_ABZ(); ++index) {
        auto* player = static_cast<Player_ABZ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
        if (!player->Human || !player->Connected) continue;
        if (player == Current_Pointer(::players::Primary_Field<void>())) continue;
        auto* connection = net::Manager_By_Id<Connection_ABZ>(net::Primary_Connections(), index);
        if (!connection) continue;
        if (!net::Connection_Timed_Out(connection) && connection->Kind != 7) continue;
        Mark_Player_Quit_And_Queue_CC(index);
        Process_Leaving_Players_ABX(0);
        if (engine::ui::Dialog_Activity().Disconnect) {
            auto** pointer = reimpl::at<void*>(0x140a61e80);
            if (*pointer) {
                reimpl::call<void>(0x140769c94, *pointer, U64{0}); // Sized delete ignores residual RDX (rule 8).
                *pointer = nullptr;
            }
            Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<I32>(0x140a112c0), 1);
            *reimpl::at<I32>(0x140a112c0) = -1;
            engine::ui::Dialog_Activity().Disconnect = 0;
            net::Packet_Trace_Flag() = 0;
        }
    }
}
REIMPL_REPLACE(0x14009c8d0, leaf::Kick_Disconnected_Players_ABZ);

// 1406c8970: retain eligible current goals, greedily admit the highest-ranked
// proposals, then fill remaining slots by cumulative-weight selection.
// Pdata at 1409b98cc and its chained ranges have no language EH handler.
bool Select_Category_Goals_ABZ(void* self, void* proposals, I32 category) {
    auto* owner = static_cast<Goal_Selector_ABZ*>(self);
    auto* current = &owner->Current;
    const U32 old_count = Category_Size_ABZ(current, category);
    const U32 incoming_count = Category_Size_ABZ(proposals, category);
    if (incoming_count == 0) {
        Prune_Instantiated_Goals_AAU(current, category, owner->Budget);
        return true;
    }
    const U32 maximum = owner->Manager->Context->Settings->ExtraGoals + old_count;
    Goal_Storage_ABZ eligible;
    Construct_Goal_Map_Pair_LB(&eligible);
    eligible.Owner = self;
    void* reference;
    for (U32 index = 0; index < incoming_count; ++index) {
        Lookup_Reference_Element_NL(proposals, &reference, static_cast<U32>(category), index);
        auto* goal = static_cast<Goal_ABZ*>(reference);
        if (!goal) continue;
        bool allowed;
        if (!goal->Evaluator) {
            allowed = (goal->Definition->Value->Flags & 0x10U) != 0;
        } else {
            // signature from call site 1406c8a64: RCX=evaluator,
            // EDX=definition flags, R8=context; R9 is the vtable scratch.
            using Fn = bool (*)(void*, U32, void*);
            auto* evaluator = goal->Evaluator;
            auto fn = (*static_cast<Fn**>(evaluator))[4];
            allowed = fn(evaluator, goal->Definition->Value->Flags, owner->Manager->Context);
        }
        if (allowed) Register_Goal_TW(&eligible, &reference);
        Release_If_Set_ABZ(reference);
    }
    if (Category_Size_ABZ(&eligible, category) == 0) {
        Prune_Instantiated_Goals_AAU(current, category, owner->Budget);
        Destroy_Goal_Reference_Storage_ABX(&eligible);
        return true;
    }
    Sort_Goal_Collections_WJ(&eligible);
    Goal_Storage_ABZ retained;
    Construct_Goal_Map_Pair_LB(&retained);
    Goal_Storage_ABZ deferred;
    Construct_Goal_Map_Pair_LB(&deferred);
    retained.Owner = self;
    deferred.Owner = self;
    if (old_count != 0) {
        float highest = -1.0f; // Original .rdata float 14080080c (checked bytes).
        if (Category_Size_ABZ(&eligible, category) != 0) {
            auto** first = Lookup_Reference_Element_NL(&eligible, &reference, static_cast<U32>(category), 0);
            highest = Goal_Weight_ABZ(*first);
            Release_If_Set_ABZ(reference);
        }
        for (U32 index = 0; index < old_count; ++index) {
            Lookup_Reference_Element_NL(current, &reference, static_cast<U32>(category), index);
            auto* goal = static_cast<Goal_ABZ*>(reference);
            bool discard = false;
            if (::tiny::Dword_Field_Equals<0x74, 3>(reference) ||
                !::engine::lua::Wrapped_Object_Value<void*>(reference)) {
                discard = true;
            } else if (Goal_Weight_ABZ(reference) >= highest ||
                       !reimpl::original<bool (*)(void*)>(0x140692740)(reference)) {
                Goal_Weight_ABZ(reference); // Kept even though the result is unused.
                if (goal->Plan) {
                    auto* target = ::engine::lua::Wrapped_Object_Value<Goal_Target_ABZ*>(reference);
                    // Rule 9: RDX/R8/R9 are volatile after the preceding calls;
                    // the context evaluator only forwards those extra positions.
                    if (target->Type->Immediate || static_cast<std::uint8_t>(Evaluate_Goal_Context_AAH(goal->Plan, 0, 0, 0))) {
                        Initialize_Object_Callbacks_XW(goal->Plan);
                        Register_Goal_TW(&retained, &reference);
                    } else if (goal->Plan) {
                        discard = true;
                    } else {
                        Register_Goal_TW(&retained, &reference);
                    }
                } else {
                    Register_Goal_TW(&retained, &reference);
                }
            } else {
                // The three extra arguments are don't-care tail pass-throughs
                // (rule 9); the preceding weight/settled calls clobbered them.
                if (goal->Plan && !static_cast<std::uint8_t>(Evaluate_Goal_Context_AAH(goal->Plan, 0, 0, 0))) discard = true;
                else Register_Goal_TW(&deferred, &reference);
            }
            if (discard) Remove_Queued_Production_WK(owner->Budget, reference);
            Release_If_Set_ABZ(reference);
        }
    }
    Sort_Goal_Collections_WJ(&retained);
    Sort_Goal_Collections_WJ(&deferred);
    Clear_Goal_Type_OW(current, static_cast<U32>(category));
    Prune_Instantiated_Goals_AAU(&retained, category, owner->Budget);
    Goal_Storage_ABZ candidates;
    Construct_Goal_Map_Pair_LB(&candidates);
    candidates.Owner = self;
    // Each loop's size is re-read after insertion and release, as in the image.
    if (Category_Size_ABZ(&deferred, category) != 0) {
        U32 index = 0;
        do {
            auto** result = Lookup_Reference_Element_NL(&deferred, &reference, static_cast<U32>(category), index);
            Register_Goal_TW(&candidates, result);
            Release_If_Set_ABZ(reference);
        } while (++index < Category_Size_ABZ(&deferred, category));
    }
    if (Category_Size_ABZ(&eligible, category) != 0) {
        U32 index = 0;
        do {
            auto** result = Lookup_Reference_Element_NL(&eligible, &reference, static_cast<U32>(category), index);
            Register_Goal_TW(&candidates, result);
            Release_If_Set_ABZ(reference);
        } while (++index < Category_Size_ABZ(&eligible, category));
    }
    Sort_Goal_Collections_WJ(&candidates);
    void* last_deferred = nullptr;
    if (Category_Size_ABZ(&deferred, category) != 0) {
        const U32 count = Category_Size_ABZ(&deferred, category);
        void* last_reference;
        auto** result = Lookup_Reference_Element_NL(&deferred, &last_reference, static_cast<U32>(category), count - 1U);
        if (*result) {
            last_deferred = *result;
            Add_Reference_ABZ(last_deferred);
        }
        Release_If_Set_ABZ(last_reference);
    }
    bool budget_empty = Budget_Empty_ABZ(owner->Budget, category);
    while (!budget_empty) {
        if (Category_Size_ABZ(&candidates, category) == 0) break;
        Lookup_Reference_Element_NL(&candidates, &reference, static_cast<U32>(category), 0);
        if (!reference) break;
        auto* goal = static_cast<Goal_ABZ*>(reference);
        if (!Goal_Has_Quota_ABZ(owner, goal)) {
            Release_Reference_ABZ(reference);
            break;
        }
        if (Contains_Target_Predicate_KT(&retained, &reference) || Contains_Target_Predicate_KT(current, &reference)) {
            Release_If_Set_ABZ(reference);
            break;
        }
        bool reject = goal->Plan && !static_cast<std::uint8_t>(Refresh_AI_Plan_Activation_CX(goal->Plan));
        if (!reject) reject = !Meets_Primary_Threshold_QR(owner->Budget, reference);
        if (!reject) {
            const float cost = reimpl::original<float (*)(void*, float)>(0x140692860)(reference, 0.0f);
            reject = static_cast<double>(cost) > 0.0 && goal->Limit > cost;
        }
        if (reject) {
            Add_Timed_Reference_TY(owner->Manager->TimedReferences, reference, 0);
            Release_If_Set_ABZ(reference);
            break;
        }
        if (goal->Plan) Initialize_Object_Callbacks_XW(goal->Plan);
        Remove_Goal_From_Category_QM(&candidates, &reference);
        Register_Goal_TW(&retained, &reference);
        if (!Has_Positive_Count_SG(reference)) {
            Add_Timed_Reference_TY(owner->Manager->TimedReferences, reference, 1);
            Initialize_Goal_Blocks_UK(reference);
        }
        if (owner->Manager->Mode == 0) Allocate_Goal_Budget_TW(owner->Budget, reference);
        if (last_deferred && reimpl::original<bool (*)(void*, void*)>(0x140692d30)(reference, last_deferred)) {
            Release_If_Set_ABZ(reference);
            break;
        }
        if (Category_Size_ABZ(&retained, category) >= maximum) {
            Release_If_Set_ABZ(reference);
            break;
        }
        Release_If_Set_ABZ(reference);
        budget_empty = Budget_Empty_ABZ(owner->Budget, category);
    }
    Weighted_Goals_ABZ weighted;
    while (Category_Size_ABZ(&retained, category) < maximum && Category_Size_ABZ(&candidates, category) != 0) {
        if (Category_Size_ABZ(&candidates, category) != 0) {
            U32 index = 0;
            do {
                void* candidate;
                Lookup_Reference_Element_NL(&candidates, &candidate, static_cast<U32>(category), index);
                if (!candidate) break;
                if (Meets_Primary_Threshold_QR(owner->Budget, candidate) &&
                    Goal_Has_Quota_ABZ(owner, static_cast<Goal_ABZ*>(candidate)) &&
                    !Contains_Target_Predicate_KT(&retained, &candidate) &&
                    !Contains_Target_Predicate_KT(current, &candidate)) {
                    const float weight = Goal_Weight_ABZ(candidate);
                    // COMISS zero,weight; JB admits both positive and NaN.
                    if (!(0.0f >= weight)) {
                        const float previous = weighted.Entries.empty() ? 0.0f : weighted.Entries.back().CumulativeWeight;
                        weighted.Entries.push_back({candidate, previous + weight});
                        candidate = nullptr;
                    }
                }
                Release_If_Set_ABZ(candidate);
            } while (++index < Category_Size_ABZ(&candidates, category));
        }
        if (weighted.Entries.empty()) break;
        const float total = weighted.Entries.back().CumulativeWeight;
        if (!(0.0f >= total)) {
            const double draw = static_cast<double>(leaf_h::Random_Float_Between(0.0f, total));
            U32 low = 0;
            U32 high = static_cast<U32>(weighted.Entries.size()) - 1U;
            const U32 last = high;
            U32 chosen;
            for (;;) {
                const U32 middle = (high + low) >> 1;
                const double previous = middle == 0 ? 0.0 : static_cast<double>(weighted.Entries[middle - 1U].CumulativeWeight);
                if (previous >= draw) {
                    if (middle == 0) { chosen = 0; break; }
                    high = middle - 1U;
                } else {
                    const double upper = static_cast<double>(weighted.Entries[middle].CumulativeWeight);
                    // COMISD draw,upper; JBE also takes the unordered branch.
                    if (!(draw > upper)) { chosen = middle; break; }
                    if (middle >= last) { chosen = last; break; }
                    low = middle + 1U;
                }
            }
            reference = weighted.Entries[chosen].Goal;
            if (reference) Add_Reference_ABZ(reference);
        } else {
            reference = nullptr;
        }
        Remove_Goal_From_Category_QM(&candidates, &reference);
        // Native intentionally dereferences a null selection when all weights
        // sum to a nonpositive value; preserve that path rather than add a guard.
        auto* goal = static_cast<Goal_ABZ*>(reference);
        bool reject = goal->Plan && !static_cast<std::uint8_t>(Refresh_AI_Plan_Activation_CX(goal->Plan));
        if (!reject) reject = !Meets_Primary_Threshold_QR(owner->Budget, reference);
        if (!reject) {
            const float cost = reimpl::original<float (*)(void*, float)>(0x140692860)(reference, 0.0f);
            reject = static_cast<double>(cost) > 0.0 && goal->Limit > cost;
        }
        if (reject) {
            if (Has_Positive_Count_SG(reference)) {
                Remove_Queued_Production_WK(owner->Budget, reference);
                Remove_GUI_Registrations_US(reference);
            }
            Add_Timed_Reference_TY(owner->Manager->TimedReferences, reference, 0);
        } else {
            if (goal->Plan) Initialize_Object_Callbacks_XW(goal->Plan);
            Register_Goal_TW(&retained, &reference);
            if (!Has_Positive_Count_SG(reference)) {
                // This phase reverses the greedy phase's two calls.
                Initialize_Goal_Blocks_UK(reference);
                Add_Timed_Reference_TY(owner->Manager->TimedReferences, reference, 1);
            }
            if (owner->Manager->Mode == 0) Allocate_Goal_Budget_TW(owner->Budget, reference);
        }
        Release_If_Set_ABZ(reference);
        weighted.Clear();
    }
    if (Category_Size_ABZ(&retained, category) != 0) {
        U32 index = 0;
        do {
            Lookup_Reference_Element_NL(&retained, &reference, static_cast<U32>(category), index);
            if (engine::ai::Trace_Decisions() && reference) {
                // Same fields as Print_AI_Goal_UW. Read the raw scores before attachment.
                const auto* selected = static_cast<const Goal_ABZ*>(reference);
                U32 scores[2];
                std::memcpy(scores, selected->Pad50, sizeof scores);
                const auto* name = reinterpret_cast<const game_stl::String*>(selected->Definition->Value);
                std::fprintf(stderr,"AI trace goal category=%d name=%s planet=%u scores=%08x,%08x\n",
                    category, name->c_str(), engine::ai::Trace_Planet_Id(selected->Evaluator), scores[0], scores[1]);
            }
            Attach_Proposal_Plan_Behavior_CW(owner->Manager->PlanBehavior, reference);
            Register_Goal_TW(current, &reference);
            Release_If_Set_ABZ(reference);
        } while (++index < Category_Size_ABZ(&retained, category));
    }
    if (Category_Size_ABZ(&candidates, category) != 0) {
        U32 index = 0;
        do {
            Lookup_Reference_Element_NL(&candidates, &reference, static_cast<U32>(category), index);
            if (Has_Positive_Count_SG(reference)) {
                Remove_Queued_Production_WK(owner->Budget, reference);
                Remove_GUI_Registrations_US(reference);
            }
            Release_If_Set_ABZ(reference);
        } while (++index < Category_Size_ABZ(&candidates, category));
    }
    Release_If_Set_ABZ(last_deferred);
    Destroy_Goal_Reference_Storage_ABX(&candidates);
    Destroy_Goal_Reference_Storage_ABX(&deferred);
    Destroy_Goal_Reference_Storage_ABX(&retained);
    Destroy_Goal_Reference_Storage_ABX(&eligible);
    return true;
}
REIMPL_REPLACE(0x1406c8970, leaf::Select_Category_Goals_ABZ);

} // namespace leaf
