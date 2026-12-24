#include "selection_cache.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "core/hook.hpp"
#include <array>
#include <stdexcept>
namespace engine::ai {
namespace {
struct Goal_Record {
    std::uint32_t Values[7]; std::uint8_t Pad1c[4];
    game_stl::Vector<std::uint32_t> A;
    std::uint32_t State[7]; std::uint8_t Flag54; std::uint8_t Pad55[3];
    std::uint64_t Value58; game_stl::Vector<std::uint64_t> B;
    game_stl::Vector<std::uint32_t> C; std::uint16_t Flags90; std::uint8_t Pad92[6];
    game_stl::Vector<std::uint64_t> D; std::uint16_t FlagsB0; std::uint8_t PadB2[6];
};
static_assert(sizeof(Goal_Record)==0xb8 && alignof(Goal_Record)==8);
static_assert(offsetof(Goal_Record,A)==0x20 && offsetof(Goal_Record,B)==0x60);
static_assert(offsetof(Goal_Record,C)==0x78 && offsetof(Goal_Record,D)==0x98);
struct alignas(8) Record24 { std::uint8_t Bytes[24]; };
static_assert(sizeof(Record24)==24);
enum class Phase : unsigned char { Cold, Constructing, Ready };
struct Cache {
    game_stl::Vector<Goal_Record> GoalRecords{};
    game_stl::Vector<void*> Candidates{},Contexts{},BuildObjects{};
    game_stl::Vector<std::uint32_t> IgnoredIndices{},SelectedIndices{};
    game_stl::Vector<float> Scores{};
    game_stl::Vector<Record24> PrimaryValues{},PrimaryWeights{},SecondaryValues{},SecondaryWeights{},ProductionRecords{};
    std::uint8_t Special{},Flag526{},Flag527{},PrimaryReady{},SecondaryReady{};
    std::uint32_t ProductionCount{},PopulationCapacity{},Kind0Count{},Kind1Count{};
    std::uint64_t CategoryMask{};
    float Tolerance{};
    float CandidateScoreMaximum{};
    foundation::IdentityMap Identities{};
    Phase MapPhase{};
    ~Cache();
};
Cache& Storage() { static Cache cache;return cache; }
void Free_Map(Cache& cache) noexcept {
    if(cache.MapPhase!=Phase::Ready)return;
    auto& map=cache.Identities;
    // Original07b260: buckets, then ring tail break, nonowning nodes, sentinel.
    game_stl::Deallocate_Bytes(map.buckets,static_cast<std::uint64_t>(map.buckets_end-map.buckets)*sizeof(foundation::IdentityBucket));
    map.buckets=map.buckets_end=map.buckets_capacity=nullptr;
    auto* head=map.sentinel;head->previous->next=nullptr;
    for(auto* node=head->next;node;){auto* next=node->next;game_stl::Game_Delete(node,sizeof(foundation::IdentityNode));node=next;}
    game_stl::Game_Delete(head,sizeof(foundation::IdentityNode));
    map={};cache.MapPhase=Phase::Cold;
}
void Free_Buffer(Cache& cache,Selection_Buffer kind) {
    switch(kind) {
    case Selection_Buffer::GoalRecords:
        if(cache.GoalRecords.First){for(auto* p=cache.GoalRecords.First;p!=cache.GoalRecords.Last;++p)leaf::Destroy_Four_Vectors_KT(p);game_stl::Free_Storage(&cache.GoalRecords);}break;
    case Selection_Buffer::Candidates: if(cache.Candidates.First)game_stl::Free_Storage(&cache.Candidates);break;
    case Selection_Buffer::IgnoredIndices: if(cache.IgnoredIndices.First)game_stl::Free_Storage(&cache.IgnoredIndices);break;
    case Selection_Buffer::SelectedIndices: if(cache.SelectedIndices.First)game_stl::Free_Storage(&cache.SelectedIndices);break;
    case Selection_Buffer::PrimaryValues: if(cache.PrimaryValues.First)game_stl::Free_Storage(&cache.PrimaryValues);break;
    case Selection_Buffer::PrimaryWeights: if(cache.PrimaryWeights.First)game_stl::Free_Storage(&cache.PrimaryWeights);break;
    case Selection_Buffer::SecondaryValues: if(cache.SecondaryValues.First)game_stl::Free_Storage(&cache.SecondaryValues);break;
    case Selection_Buffer::SecondaryWeights: if(cache.SecondaryWeights.First)game_stl::Free_Storage(&cache.SecondaryWeights);break;
    case Selection_Buffer::Contexts: if(cache.Contexts.First)game_stl::Free_Storage(&cache.Contexts);break;
    case Selection_Buffer::Scores: if(cache.Scores.First)game_stl::Free_Storage(&cache.Scores);break;
    case Selection_Buffer::ProductionRecords: if(cache.ProductionRecords.First)game_stl::Free_Storage(&cache.ProductionRecords);break;
    case Selection_Buffer::BuildObjects: if(cache.BuildObjects.First)game_stl::Free_Storage(&cache.BuildObjects);break;
    }
}
void Shutdown(Cache& cache) {
    // Inverse of original startup registration chronology, map included in place.
    Free_Buffer(cache,Selection_Buffer::IgnoredIndices);
    Free_Buffer(cache,Selection_Buffer::PrimaryValues);
    Free_Buffer(cache,Selection_Buffer::Contexts);
    Free_Buffer(cache,Selection_Buffer::SecondaryValues);
    Free_Buffer(cache,Selection_Buffer::ProductionRecords);
    Free_Map(cache);
    Free_Buffer(cache,Selection_Buffer::GoalRecords);
    Free_Buffer(cache,Selection_Buffer::Candidates);
    Free_Buffer(cache,Selection_Buffer::BuildObjects);
    Free_Buffer(cache,Selection_Buffer::SelectedIndices);
    Free_Buffer(cache,Selection_Buffer::Scores);
    Free_Buffer(cache,Selection_Buffer::SecondaryWeights);
    Free_Buffer(cache,Selection_Buffer::PrimaryWeights);
}
Cache::~Cache() { Shutdown(*this); }
template<Selection_Buffer Kind> std::int32_t Register_Buffer_Lifetime() { (void)Storage();return 0; }
template<Selection_Buffer Kind> void Destroy_Buffer_Global() { Destroy_Selection_Cache_Buffer(Kind); }
void Initialize_Map_Global() { (void)Selection_Cache_Identity_Map(); }
}
void* Selection_Buffer_Storage(Selection_Buffer kind) noexcept {
    auto& cache=Storage();
    switch(kind) { case Selection_Buffer::GoalRecords:return &cache.GoalRecords;
    case Selection_Buffer::Candidates:return &cache.Candidates;
    case Selection_Buffer::IgnoredIndices:return &cache.IgnoredIndices;
    case Selection_Buffer::SelectedIndices:return &cache.SelectedIndices;
    case Selection_Buffer::PrimaryValues:return &cache.PrimaryValues;
    case Selection_Buffer::PrimaryWeights:return &cache.PrimaryWeights;
    case Selection_Buffer::SecondaryValues:return &cache.SecondaryValues;
    case Selection_Buffer::SecondaryWeights:return &cache.SecondaryWeights;
    case Selection_Buffer::Contexts:return &cache.Contexts;
    case Selection_Buffer::Scores:return &cache.Scores;
    case Selection_Buffer::ProductionRecords:return &cache.ProductionRecords;
    case Selection_Buffer::BuildObjects:return &cache.BuildObjects; }
    return nullptr;
}
void* Selection_Value_Storage(Selection_Value kind) noexcept {
    auto& cache=Storage();
    switch(kind) { case Selection_Value::Special:return &cache.Special;
    case Selection_Value::Flag526:return &cache.Flag526;
    case Selection_Value::Flag527:return &cache.Flag527;
    case Selection_Value::PrimaryReady:return &cache.PrimaryReady;
    case Selection_Value::SecondaryReady:return &cache.SecondaryReady;
    case Selection_Value::ProductionCount:return &cache.ProductionCount;
    case Selection_Value::PopulationCapacity:return &cache.PopulationCapacity;
    case Selection_Value::Kind0Count:return &cache.Kind0Count;
    case Selection_Value::CategoryMask:return &cache.CategoryMask;
    case Selection_Value::Kind1Count:return &cache.Kind1Count;
    case Selection_Value::Tolerance:return &cache.Tolerance;
    case Selection_Value::CandidateScoreMaximum:return &cache.CandidateScoreMaximum; }
    return nullptr;
}
foundation::IdentityMap& Selection_Cache_Identity_Map() {
    auto& cache=Storage();
    if(cache.MapPhase==Phase::Ready)return cache.Identities;
    if(cache.MapPhase==Phase::Constructing)throw std::logic_error("Recursive selection cache map initialization");
    cache.MapPhase=Phase::Constructing;
    foundation::IdentityMap pending{};
    try {
        foundation::Initialize_Identity_Map(&pending);
        cache.Identities=pending;cache.MapPhase=Phase::Ready;
    } catch(...) { cache.MapPhase=Phase::Cold;throw; }
    return cache.Identities;
}
void Destroy_Selection_Cache_Identity_Map() noexcept { Free_Map(Storage()); }
void Destroy_Selection_Cache_Buffer(Selection_Buffer kind) { Free_Buffer(Storage(),kind); }
void Shutdown_Selection_Cache() { Shutdown(Storage()); }
}
REIMPL_REPLACE(0x14001c960,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::GoalRecords>));
REIMPL_REPLACE(0x14001c950,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::Candidates>));
REIMPL_REPLACE(0x1407f8f40,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::Candidates>));
REIMPL_REPLACE(0x14001ca40,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::IgnoredIndices>));
REIMPL_REPLACE(0x1407f92b0,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::IgnoredIndices>));
REIMPL_REPLACE(0x14001c920,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::SelectedIndices>));
REIMPL_REPLACE(0x1407f8dd0,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::SelectedIndices>));
REIMPL_REPLACE(0x14001ca30,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::PrimaryValues>));
REIMPL_REPLACE(0x1407f9220,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::PrimaryValues>));
REIMPL_REPLACE(0x14001c8f0,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::PrimaryWeights>));
REIMPL_REPLACE(0x1407f8c40,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::PrimaryWeights>));
REIMPL_REPLACE(0x14001ca10,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::SecondaryValues>));
REIMPL_REPLACE(0x1407f9120,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::SecondaryValues>));
REIMPL_REPLACE(0x14001c900,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::SecondaryWeights>));
REIMPL_REPLACE(0x1407f8cd0,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::SecondaryWeights>));
REIMPL_REPLACE(0x14001ca20,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::Contexts>));
REIMPL_REPLACE(0x1407f91b0,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::Contexts>));
REIMPL_REPLACE(0x14001c910,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::Scores>));
REIMPL_REPLACE(0x1407f8d60,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::Scores>));
REIMPL_REPLACE(0x14001ca00,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::ProductionRecords>));
REIMPL_REPLACE(0x1407f9090,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::ProductionRecords>));
REIMPL_REPLACE(0x14001c940,(engine::ai::Register_Buffer_Lifetime<engine::ai::Selection_Buffer::BuildObjects>));
REIMPL_REPLACE(0x1407f8ed0,(engine::ai::Destroy_Buffer_Global<engine::ai::Selection_Buffer::BuildObjects>));
REIMPL_REPLACE(0x14001c970,engine::ai::Initialize_Map_Global);
REIMPL_REPLACE(0x1407f9080,engine::ai::Destroy_Selection_Cache_Identity_Map);
