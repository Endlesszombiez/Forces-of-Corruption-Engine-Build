#pragma once
#include <cstdint>
class ChunkReaderClass;
namespace engine::players {
// Loads the player chunks written by Save_Manager_State_PZ; no original image.
std::uint32_t Load_Player(void*,ChunkReaderClass*,std::uint8_t);
}
