#pragma once
// DynamicVectorClass<GameObjectClass*> (vtable 0x140800488): 0x18 bytes, one
// 8-byte object reference per element. Its destructor (0x140046490) and chunk
// loader (0x14033f6e0) are original code, called through reimpl::call; the
// reference fix-up now uses the native foundation service.
#include <cstdint>

#include "game/io/dynamic_vector.hpp"

using GameObjectVectorClass = DynamicVectorClass<void*>;
static_assert(sizeof(GameObjectVectorClass) == 0x18);

constexpr std::uintptr_t kGameObjectVectorVTable = 0x140800488;
constexpr std::uintptr_t kGameObjectVectorDestructor = 0x140046490;
constexpr std::uintptr_t kGameObjectVectorLoad = 0x14033f6e0;

class ChunkReaderClass;
bool Load_Game_Object_References(ChunkReaderClass* reader, void* storage);
