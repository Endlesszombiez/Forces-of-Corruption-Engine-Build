#pragma once
// BaseDataPackClass (RTTI name): per-object data a behavior keeps on its game
// object (GameObjectClass fields listed in game/gameobject/behavior_data.cpp).
// The base is vptr-only with two pure slots: Save and Load through the chunk
// writer/reader. Concrete classes are also PooledObjectClass<X, N,
// EmptyLockerClass> in the RTTI, but the creators allocate them with plain
// operator new (0x140769c58), so no pool code is involved here.
#include <cstdint>

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"

class BaseDataPackClass {
public:
    // Slot 0: writes the data; true when every chunk call succeeded. The
    // original evaluates every call (no short circuit) and ANDs the results.
    virtual bool Save(ChunkWriterClass* writer) = 0;
    // Slot 1: reads the data back; unknown micro chunks are skipped.
    virtual bool Load(ChunkReaderClass* reader) = 0;
};

static_assert(sizeof(BaseDataPackClass) == 0x08);
