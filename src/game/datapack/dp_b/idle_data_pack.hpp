#pragma once
// IdleDataPackClass (RTTI name): IdleBehaviorClass's data on the game object
// (+0xd8, creator 0x140390930). 0x60 bytes: four ints, a frame pair
// and a std::unordered_map<int, int> (0x18-byte nodes).
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/foundation/hash_map_layout.hpp"

class IdleDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899890;
    static constexpr std::size_t kSize = 0x60;

    IdleDataPackClass();    // 0x140553220
    // 0x1405532b0. Not virtual: the owner's destructor calls it directly.
    ~IdleDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0 (0x1405534b0)
    bool Load(ChunkReaderClass* reader) override;   // slot 1 (0x1405532d0)

    // Original names unknown; chunk 1 micro chunk ids in comments.
    std::int32_t Field_08;                                  // +0x08, id 0
    std::int32_t Field_0C;                                  // +0x0c, id 4
    foundation::HashMapLayout<std::int32_t, std::int32_t> Map;  // +0x10, chunk 3
    std::int32_t Pair_50[2];                                // +0x50, id 8 (dword pair)
    std::int32_t Field_58;                                  // +0x58, id 6
    std::int32_t Field_5C;                                  // +0x5c, id 7 (constructed as -1)
};

static_assert(sizeof(IdleDataPackClass) == 0x60);
static_assert(offsetof(IdleDataPackClass, Field_08) == 0x08);
static_assert(offsetof(IdleDataPackClass, Map) == 0x10);
static_assert(offsetof(IdleDataPackClass, Pair_50) == 0x50);
static_assert(offsetof(IdleDataPackClass, Field_58) == 0x58);
static_assert(offsetof(IdleDataPackClass, Field_5C) == 0x5c);
