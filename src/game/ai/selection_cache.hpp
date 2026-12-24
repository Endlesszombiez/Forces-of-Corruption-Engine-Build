#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/identity_map.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::ai {
enum class Selection_Buffer : unsigned { GoalRecords, Candidates, IgnoredIndices, SelectedIndices, PrimaryValues, PrimaryWeights, SecondaryValues, SecondaryWeights, Contexts, Scores, ProductionRecords, BuildObjects };
enum class Selection_Value : unsigned { Special, Flag526, Flag527, PrimaryReady, SecondaryReady, ProductionCount, PopulationCapacity, Kind0Count, CategoryMask, Kind1Count, Tolerance, CandidateScoreMaximum };
// Shared storage retains the recovered leaf views and their exact header/field widths.
void* Selection_Buffer_Storage(Selection_Buffer) noexcept;
void* Selection_Value_Storage(Selection_Value) noexcept;
template<class View> View* Selection_Cache_Buffer(Selection_Buffer kind,std::size_t offset=0) noexcept {
    return reinterpret_cast<View*>(static_cast<unsigned char*>(Selection_Buffer_Storage(kind))+offset);
}
template<class Value> Value* Selection_Cache_Value(Selection_Value kind) noexcept {
    return static_cast<Value*>(Selection_Value_Storage(kind));
}
foundation::IdentityMap& Selection_Cache_Identity_Map();
void Destroy_Selection_Cache_Identity_Map() noexcept;
void Destroy_Selection_Cache_Buffer(Selection_Buffer);
void Shutdown_Selection_Cache();
}
