#pragma once
// TransportDataPackClass (RTTI name): TransportBehaviorClass's data on the game
// object. 0xd0 bytes. Original member names are unknown; fields are named by
// offset.
//
// Layout written by the constructor (0x1404ed470):
//   +0x08  GameObjectVectorClass (DynamicVectorClass<GameObjectClass*>),
//          IsAllocated set to -1
//   +0x20  std::wstring (small-buffer layout: 16 bytes of buffer, size +0x30,
//          capacity +0x38 = 7). Its destructor is the original tidy helper
//          0x14001eb00.
//   +0x78  a vector of 12-byte elements, zeroed (begin, end, capacity), freed
//          by 0x1401415b0
//   +0x98  vtable pointer of an embedded object (0x14085b930 in the
//          constructor, 0x14085b900 in the destructor). Its class is not
//          recovered.
//   +0xa0  GameObjectVectorClass, IsAllocated clear
//   +0xc0  floats 1.0f and 2.0f
//
// Save (0x1404edd00) and Load (0x1404ed840) are recovered. Chunk layout: chunk 0
// holds child chunks 0 (Objects, micro 4 per reference), 9 (Entries, micro 3 per
// 12-byte record) and 0xb (Second, micro 4); chunk 1 holds micro chunks 1-0x13.
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"

class TransportDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087a180;
    // Vtable written at +0x98 by the constructor and destructor.
    static constexpr std::uintptr_t kSubobjectVTableCtor = 0x14085b930;
    static constexpr std::uintptr_t kSubobjectVTableDtor = 0x14085b900;

    TransportDataPackClass();   // 0x1404ed470
    // 0x1404ed540. Not virtual: GameObjectClass's destructor calls it directly.
    ~TransportDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0 (0x1404edd00)
    bool Load(ChunkReaderClass* reader) override;   // slot 1 (0x1404ed840)

    // +0x08: GameObject references.
    GameObjectVectorClass Objects;
    // +0x20: std::wstring storage (see the layout note above).
    std::uint64_t Name_Buffer[2];   // +0x20, first word zeroed by the constructor
    std::uint64_t Name_Size;        // +0x30
    std::uint64_t Name_Capacity;    // +0x38
    std::uint64_t Value_40;         // +0x40, zeroed; a GameObject reference (micro 2)
    // +0x48: target object. Save reads its dword at +0x11c; Load sets it from
    // the saved id through the lookup 0x140407db0 (micro 3).
    void* Target_48;
    std::int32_t Value_50;          // +0x50, zeroed (micro 4)
    std::uint8_t Pad_54[4];         // +0x54, not written by the constructor
    std::uint64_t Value_58;         // +0x58, zeroed; not saved
    std::int32_t Value_60;          // +0x60, zeroed (micro 0x13, first dword)
    std::int32_t Value_64;          // +0x64, zeroed (micro 0x13, second dword)
    std::int32_t Value_68;          // +0x68, zeroed (micro 7)
    std::uint8_t Pad_6c[4];         // +0x6c, not written by the constructor
    std::uint64_t Value_70;         // +0x70, zeroed; a GameObject reference (micro 8)
    // +0x78: vector of 12-byte elements (begin, end, capacity). Freed by 0x1401415b0.
    std::uint64_t Entries[3];
    std::int32_t Value_90;          // +0x90, zeroed (micro 0xa)
    std::uint8_t Pad_94[4];         // +0x94, not written by the constructor
    void* Subobject_VTable;         // +0x98, see the layout note above
    // +0xa0: GameObject vector with IsAllocated clear, destroyed by 0x140046490.
    GameObjectVectorClass Second;
    std::int32_t Value_b8;          // +0xb8, zeroed (micro 0xc)
    std::uint8_t Value_bc;          // +0xbc, zeroed (micro 0xd, one byte)
    std::uint8_t Value_bd;          // +0xbd, zeroed (micro 0xe, one byte)
    std::uint8_t Pad_be[2];         // +0xbe, not written by the constructor
    float Scale_c0;                 // +0xc0, 1.0f (micro 0xf)
    float Scale_c4;                 // +0xc4, 2.0f (micro 0x10)
    std::uint8_t Value_c8;          // +0xc8, zeroed (micro 0x11, one byte)
    std::uint8_t Value_c9;          // +0xc9, zeroed (micro 0x12, one byte)
    std::uint8_t Pad_ca[6];         // +0xca, not written by the constructor
};

static_assert(sizeof(TransportDataPackClass) == 0xd0);
static_assert(offsetof(TransportDataPackClass, Objects) == 0x08);
static_assert(offsetof(TransportDataPackClass, Name_Buffer) == 0x20);
static_assert(offsetof(TransportDataPackClass, Name_Size) == 0x30);
static_assert(offsetof(TransportDataPackClass, Name_Capacity) == 0x38);
static_assert(offsetof(TransportDataPackClass, Value_40) == 0x40);
static_assert(offsetof(TransportDataPackClass, Target_48) == 0x48);
static_assert(offsetof(TransportDataPackClass, Value_50) == 0x50);
static_assert(offsetof(TransportDataPackClass, Value_58) == 0x58);
static_assert(offsetof(TransportDataPackClass, Value_60) == 0x60);
static_assert(offsetof(TransportDataPackClass, Value_64) == 0x64);
static_assert(offsetof(TransportDataPackClass, Value_68) == 0x68);
static_assert(offsetof(TransportDataPackClass, Value_70) == 0x70);
static_assert(offsetof(TransportDataPackClass, Entries) == 0x78);
static_assert(offsetof(TransportDataPackClass, Value_90) == 0x90);
static_assert(offsetof(TransportDataPackClass, Subobject_VTable) == 0x98);
static_assert(offsetof(TransportDataPackClass, Second) == 0xa0);
static_assert(offsetof(TransportDataPackClass, Value_b8) == 0xb8);
static_assert(offsetof(TransportDataPackClass, Value_bc) == 0xbc);
static_assert(offsetof(TransportDataPackClass, Value_bd) == 0xbd);
static_assert(offsetof(TransportDataPackClass, Scale_c0) == 0xc0);
static_assert(offsetof(TransportDataPackClass, Scale_c4) == 0xc4);
static_assert(offsetof(TransportDataPackClass, Value_c8) == 0xc8);
static_assert(offsetof(TransportDataPackClass, Value_c9) == 0xc9);
