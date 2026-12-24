#pragma once
// HintDataPackClass (RTTI name): HintBehaviorClass's data on the game object
// (+0x1c0). 0x28 bytes: a vtable and one std::string. Vtable 0x14087a1a0.
// Save and Load (slots 0 and 1) are shared with MarkerDataPackClass; the body
// lives here as Save_Name_Chunk / Load_Name_Chunk.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/datapack/base_data_pack.hpp"

class HintDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087a1a0;

    HintDataPackClass();    // 0x1404ee250
    ~HintDataPackClass();   // 0x1404ee270, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x1404ee370 (shared2)
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x1404ee2e0 (shared2)

    // The text, saved as micro 1 of chunk 0. Original name unknown.
    std::string Name;   // +0x08, 0x20 bytes
};

// Chunk 0 with one micro chunk (id 1) holding the NUL-terminated text.
bool Save_Name_Chunk(ChunkWriterClass* writer, const std::string& name);
// Reads every micro chunk 1 of each chunk 0; unknown chunks are skipped; always true.
bool Load_Name_Chunk(ChunkReaderClass* reader, std::string& name);

static_assert(sizeof(HintDataPackClass) == 0x28);
static_assert(offsetof(HintDataPackClass, Name) == 0x08);
