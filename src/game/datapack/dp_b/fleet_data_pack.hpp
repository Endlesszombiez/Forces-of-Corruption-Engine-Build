#pragma once
// FleetDataPackClass (RTTI name), FleetBehaviorClass data at GameObject+0xc0.
// Field names describe serialization where their gameplay meaning is unknown.
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/datapack/base_data_pack.hpp"
#include "game/io/dynamic_vector.hpp"

class GameObjectClass;
class FleetDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899870;
    static constexpr std::size_t kSize = 0x98;
    struct FleetTypeRecord {
        std::uint8_t Reserved_00[0x11c];
        std::uint32_t Identifier;
    };
    FleetDataPackClass(); // Already registered by leaf::Construct_FleetDataPack.
    ~FleetDataPackClass(); // Complete object destructor, not a virtual slot.
    bool Save(ChunkWriterClass* writer) override; // slot0, 0x140552e10
    bool Load(ChunkReaderClass* reader) override; // slot1, 0x140552a70

    std::uint32_t Load_Metadata(ChunkReaderClass* reader); // 0x140552b90

    DynamicVectorClass<GameObjectClass*> Objects;
    // Lifetime is explicitly managed: original constructor and tidy helper.
    union { std::wstring Name; };
    std::uint64_t Saved_40;
    std::int32_t Saved_48, Saved_4c;
    std::uint64_t Saved_50, Unknown_58;
    std::uint32_t Saved_60, Saved_64, Saved_68;
    std::uint8_t Reserved_6c[4];
    FleetTypeRecord* Type;
    std::uint32_t Saved_78;
    std::uint8_t Flag_7c, Flag_7d;
    std::uint8_t Reserved_7e[2];
    std::uint64_t Saved_80, Unknown_88;
    std::int32_t Unknown_90;
    std::uint8_t Flag_94, Flag_95, Flag_96;
    std::uint8_t Reserved_97;
};
static_assert(sizeof(FleetDataPackClass) == 0x98);
static_assert(offsetof(FleetDataPackClass, Objects) == 0x8);
static_assert(offsetof(FleetDataPackClass, Name) == 0x20);
static_assert(offsetof(FleetDataPackClass, Saved_40) == 0x40);
static_assert(offsetof(FleetDataPackClass, Saved_48) == 0x48);
static_assert(offsetof(FleetDataPackClass, Saved_50) == 0x50);
static_assert(offsetof(FleetDataPackClass, Saved_60) == 0x60);
static_assert(offsetof(FleetDataPackClass, Saved_64) == 0x64);
static_assert(offsetof(FleetDataPackClass, Saved_68) == 0x68);
static_assert(offsetof(FleetDataPackClass, Type) == 0x70);
static_assert(offsetof(FleetDataPackClass, Saved_78) == 0x78);
static_assert(offsetof(FleetDataPackClass, Flag_7c) == 0x7c);
static_assert(offsetof(FleetDataPackClass, Saved_80) == 0x80);
static_assert(offsetof(FleetDataPackClass, Unknown_90) == 0x90);
static_assert(offsetof(FleetDataPackClass, Flag_94) == 0x94);
static_assert(offsetof(FleetDataPackClass, Flag_96) == 0x96);
static_assert(offsetof(FleetDataPackClass::FleetTypeRecord, Identifier) == 0x11c);
