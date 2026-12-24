#pragma once
// AIDataPackClass (RTTI name): UnitAIBehaviorClass's data on the game object
// (+0x108). 0x98 bytes: a list of perception grid entries, a bool vector and
// timers/state saved in chunk 0.
#include <cstddef>
#include <cstdint>
#include <array>
#include <vector>

#include "game/datapack/base_data_pack.hpp"
#include "game/io/dynamic_vector.hpp"

// PerceptionGridEntryClass (RTTI name, vtable 0x1408b4460): 0xb8 bytes,
// constructor 0x140653100, Load 0x1406570e0, Save 0x140658a80. Not recovered;
// AIDataPackClass only owns them through pointers.
class PerceptionGridEntryClass {
public:
    // Slot 0: scalar deleting destructor.
    virtual void* Deleting_Destructor(std::uint32_t flags) = 0;
    // Original field names unknown; native constructor 653100 initializes
    // these five vectors using the live player-registry count.
    std::uint64_t Value_08, Value_10;
    std::int32_t Value_18;
    float Value_1c;
    std::uint64_t Value_20, Value_28;
    std::int32_t Value_30;
    float Value_34;
    std::int32_t Value_38;
    std::uint8_t Pad_3c[4];
    std::vector<float> Values_40;
    std::vector<std::uint64_t> Values_58;
    std::vector<std::array<std::uint32_t, 3>> Values_70;
    std::vector<float> Values_88;
    std::vector<std::int32_t> Values_a0;
};

static_assert(sizeof(PerceptionGridEntryClass) == 0xb8);
static_assert(offsetof(PerceptionGridEntryClass, Values_40) == 0x40);
static_assert(offsetof(PerceptionGridEntryClass, Values_58) == 0x58);
static_assert(offsetof(PerceptionGridEntryClass, Values_70) == 0x70);
static_assert(offsetof(PerceptionGridEntryClass, Values_88) == 0x88);
static_assert(offsetof(PerceptionGridEntryClass, Values_a0) == 0xa0);

class AIDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408997d0;
    // DynamicVectorClass<PerceptionGridEntryClass*>
    static constexpr std::uintptr_t kEntryVectorVTable = 0x1408997b0;
    // DynamicVectorClass<bool>
    static constexpr std::uintptr_t kBoolVectorVTable = 0x1408997c0;

    AIDataPackClass();    // 0x140550ed0
    ~AIDataPackClass();   // 0x140551090, not virtual

    bool Save(ChunkWriterClass* writer) override;   // slot 0 (0x1405517d0)
    bool Load(ChunkReaderClass* reader) override;   // slot 1 (0x140551260)

    // 0x140551900: chunk 0, the scalar fields.
    bool Save_Fields(ChunkWriterClass* writer);
    // 0x140551540: chunk 0xd, the entry list (each entry in chunk 0xe).
    bool Load_Entries(ChunkReaderClass* reader);

    // Native cache metadata owns former padding byte +25; never serialized.
    static constexpr std::uint8_t CacheDirty = 1, CacheValid = 2,
        CacheRefreshing = 4, CacheInvalidatedDuringRefresh = 8;
    void Invalidate_Firepower_Cache() noexcept;
    bool Firepower_Cache_Valid() const noexcept;
    bool Firepower_Cache_Matches(const float* matrix) const noexcept;
    // Borrowed pack/object must outlive refresh callbacks, as in the caller.
    class FirepowerRefresh {
    public:
        explicit FirepowerRefresh(AIDataPackClass& pack) noexcept;
        ~FirepowerRefresh();
        FirepowerRefresh(const FirepowerRefresh&) = delete;
        FirepowerRefresh& operator=(const FirepowerRefresh&) = delete;
        explicit operator bool() const noexcept { return Active; }
        void Commit(const float* matrix) noexcept;
    private:
        AIDataPackClass& Pack;
        bool Active;
    };

    // Original names unknown. Micro chunk ids of chunk 0 in comments.
    DynamicVectorClass<PerceptionGridEntryClass*> Entries;   // +0x08, chunk 0xd
    std::int32_t Timer_20;            // +0x20, id 1: frame - random [0, 300]
    std::uint8_t Flag_24;             // +0x24, id 2
    std::uint8_t NativeCacheFlags;     // +0x25, native only
    std::uint8_t Pad_26[2];
    std::int32_t Triple_28[2];        // +0x28, id 3 (12 bytes with Timer_30)
    std::int32_t Timer_30;            // +0x30, part of id 3
    std::int32_t Timer_34;            // +0x34, id 5: frame - random [0, 150]
    std::uint8_t Flag_38;             // +0x38, id 4
    std::uint8_t Flag_39;             // +0x39, id 0xf (constructed as 1)
    std::uint8_t Pad_3a[2];
    std::uint8_t Block_3c[0x10];      // +0x3c, id 6
    std::int32_t Value_4c;            // +0x4c, id 7
    DynamicVectorClass<bool> Bools;   // +0x50, chunk 0xc (one id 4 per element)
    // +0x68, +0x78, +0x88: optional id 0xb; unread until valid.
    std::uint8_t Block_68[0x10];
    std::uint8_t Block_78[0x10];
    std::uint8_t Block_88[0x10];
};

static_assert(sizeof(AIDataPackClass) == 0x98);
static_assert(offsetof(AIDataPackClass, Entries) == 0x08);
static_assert(offsetof(AIDataPackClass, Timer_20) == 0x20);
static_assert(offsetof(AIDataPackClass, Flag_24) == 0x24);
static_assert(offsetof(AIDataPackClass, Triple_28) == 0x28);
static_assert(offsetof(AIDataPackClass, Timer_30) == 0x30);
static_assert(offsetof(AIDataPackClass, Timer_34) == 0x34);
static_assert(offsetof(AIDataPackClass, Flag_38) == 0x38);
static_assert(offsetof(AIDataPackClass, Flag_39) == 0x39);
static_assert(offsetof(AIDataPackClass, Block_3c) == 0x3c);
static_assert(offsetof(AIDataPackClass, Value_4c) == 0x4c);
static_assert(offsetof(AIDataPackClass, Bools) == 0x50);
static_assert(offsetof(AIDataPackClass, Block_68) == 0x68);
static_assert(offsetof(AIDataPackClass, NativeCacheFlags) == 0x25);
