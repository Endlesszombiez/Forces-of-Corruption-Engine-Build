#pragma once
#include "dispatcher_resources.hpp"
class ChunkReaderClass;
namespace engine::signals {
std::uint32_t Load_Deferred_Map(ChunkReaderClass& reader,Deferred_Map& map);
std::uint32_t Load_Dispatcher(ChunkReaderClass& reader,Dispatcher_Layout& dispatcher);
void Restore_Loaded_Listeners(void* dispatcher);
// Growth only: retains the active prefix and zeroes the new tail. Pending fixup
// destinations in the old storage are relocated before that storage is freed.
void Grow_Zero_Pointers(void* vector,std::uint64_t requested);
}
