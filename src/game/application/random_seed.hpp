#pragma once
#include "game/timing/performance_counter.hpp"
namespace engine::application {
// Deliberately two sequential queries and publications. The first draw seeds
// free effects; the next seeds the independent camera/cinematic stream.
void Seed_Random_Streams(engine::timing::Performance_Counter& counter=engine::timing::Counter());
}
