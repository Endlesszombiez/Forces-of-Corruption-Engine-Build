#pragma once
#include "game/io/dynamic_vector.hpp"
#include <cstdint>
namespace players {
// Complete native owner of the deferred/quitting-player queue (original a2aaf0).
DynamicVectorClass<std::int32_t>& Deferred_Players();
// Appends preserve duplicates and order. Reset retains storage and capacity.
std::int32_t Initialize_Deferred_Players();
void Append_Deferred_Player(std::int32_t id);
void Reset_Deferred_Players();
void Shutdown_Deferred_Players();
}
