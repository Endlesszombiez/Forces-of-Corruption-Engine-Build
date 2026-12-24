#pragma once
// TeamDataPackClass (RTTI name): TeamBehaviorClass's data on the game object.
// 0xc8 bytes. Original member names are unknown; fields are named by offset.
//
// Layout written by the constructor (0x1404ec680):
//   +0x08  GameObjectVectorClass (DynamicVectorClass<GameObjectClass*>),
//          IsAllocated set to -1
//   +0x70  DynamicVectorClass<Vector3> (vtable 0x14081bde0), IsAllocated 0
//   +0x8c  two Vector3-sized float groups, both 0.0f (the original computes
//          0 * 0.5f)
// The destructor (0x1404ec7f0) writes the vtable, destroys the Vector3 vector
// through 0x14019f060 and tail-calls the GameObject vector destructor.
//
// Save and Load are recovered (chunk layout below); Load/Save use the same
// micro ids. Micro ids and the fields they carry:
//   chunk 1: micro 0 (+0x20, +0x24, +0x28), 1 (+0x30 identity), 2 (id of the
//   object +0x30 resolves to; loaded into +0x3c), 3 (+0x44 byte), 4 (+0x45
//   byte), 5 (+0x48), 6 (id of the object at +0x50), 7 (+0x60, +0x64, +0x68),
//   9 (Vector_8c), 0xa (Vector_98), 0xb (+0x88), 0xc (+0xa4..+0xac), 0xd
//   (+0xb0..+0xb8), 0xe (+0x40), 0x10 (+0xbc byte), 0x11 (+0xc0), 0x12 (+0xbd
//   byte), 0x13 (id of the object at +0x58).
//   chunk 0: nested chunk 0xf (GameObject list: micro 4 per element, 8 bytes)
//   and nested chunk 8 (Vector3 list: micro 4 per element, 12 bytes).
#include <cstddef>
#include <cstdint>

#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/io/dynamic_vector.hpp"

struct TeamVector3 {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(TeamVector3) == 0x0c);

class TeamDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087a160;
    // DynamicVectorClass<Vector3>::vftable, the vtable of Vectors (+0x70).
    static constexpr std::uintptr_t kVectorVTable = 0x14081bde0;

    TeamDataPackClass();   // 0x1404ec680
    // 0x1404ec7f0. Not virtual: GameObjectClass's destructor calls it directly.
    ~TeamDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0 (0x1404ece10)
    bool Load(ChunkReaderClass* reader) override;   // slot 1 (0x1404ec840)

    // +0x08: GameObject references. Destroyed by the destructor.
    GameObjectVectorClass Objects;
    std::int32_t Value_20;         // +0x20, zeroed (micro 0)
    std::int32_t Value_24;         // +0x24, zeroed (micro 0)
    std::int32_t Value_28;         // +0x28, zeroed (micro 0)
    std::uint8_t Pad_2c[4];        // +0x2c, not written by the constructor
    // +0x30: a saved identity (micro 1, 8 bytes). Load registers a reference
    // fix-up that replaces it with the live object; zeroed by the constructor.
    void* Value_30;
    std::int32_t Value_38;         // +0x38, -1
    std::int32_t Value_3c;         // +0x3c, zeroed (micro 2 on load)
    std::int32_t Value_40;         // +0x40, zeroed (micro 0x0e)
    std::uint8_t Value_44;         // +0x44, zeroed (micro 3, one byte)
    std::uint8_t Value_45;         // +0x45, zeroed (micro 4, one byte)
    std::uint8_t Pad_46[2];        // +0x46, not written by the constructor
    std::int32_t Value_48;         // +0x48, 9
    std::uint8_t Pad_4c[4];        // +0x4c, not written by the constructor
    // +0x50: object found by the id loaded in micro 6 (lookup 0x140407db0 in the
    // table at 0x140b2f020); its +0x11c dword is written as micro 6 on save.
    void* Value_50;
    // +0x58: object found by the id loaded in micro 0x13 (same lookup).
    void* Value_58;
    std::int32_t Value_60;         // +0x60, zeroed (micro 7)
    std::int32_t Value_64;         // +0x64, zeroed (micro 7)
    std::int32_t Value_68;         // +0x68, zeroed (micro 7)
    std::uint8_t Pad_6c[4];        // +0x6c, not written by the constructor
    // +0x70: DynamicVectorClass<Vector3>, vtable kVectorVTable. Destroyed by
    // the original at 0x14019f060 (called by the destructor).
    DynamicVectorClass<TeamVector3> Vectors;
    std::int32_t Value_88;         // +0x88, zeroed (micro 0xb)
    TeamVector3 Vector_8c;         // +0x8c, zero vector (0 * 0.5f)
    TeamVector3 Vector_98;         // +0x98, zero vector (0 * 0.5f)
    std::uint32_t Value_a4[6];     // +0xa4..0xbb, zeroed (micro 0xc, 0xd)
    std::uint8_t Value_bc;         // +0xbc, 1 (micro 0x10, one byte)
    std::uint8_t Value_bd;         // +0xbd, zeroed (micro 0x12, one byte)
    std::uint8_t Pad_be[2];        // +0xbe, not written by the constructor
    std::int32_t Value_c0;         // +0xc0, zeroed (micro 0x11)
    std::uint8_t Pad_c4[4];        // +0xc4, not written by the constructor
};

static_assert(sizeof(TeamDataPackClass) == 0xc8);
static_assert(offsetof(TeamDataPackClass, Objects) == 0x08);
static_assert(offsetof(TeamDataPackClass, Value_20) == 0x20);
static_assert(offsetof(TeamDataPackClass, Value_24) == 0x24);
static_assert(offsetof(TeamDataPackClass, Value_28) == 0x28);
static_assert(offsetof(TeamDataPackClass, Value_30) == 0x30);
static_assert(offsetof(TeamDataPackClass, Value_38) == 0x38);
static_assert(offsetof(TeamDataPackClass, Value_3c) == 0x3c);
static_assert(offsetof(TeamDataPackClass, Value_40) == 0x40);
static_assert(offsetof(TeamDataPackClass, Value_44) == 0x44);
static_assert(offsetof(TeamDataPackClass, Value_45) == 0x45);
static_assert(offsetof(TeamDataPackClass, Value_48) == 0x48);
static_assert(offsetof(TeamDataPackClass, Value_50) == 0x50);
static_assert(offsetof(TeamDataPackClass, Value_58) == 0x58);
static_assert(offsetof(TeamDataPackClass, Value_60) == 0x60);
static_assert(offsetof(TeamDataPackClass, Value_64) == 0x64);
static_assert(offsetof(TeamDataPackClass, Value_68) == 0x68);
static_assert(offsetof(TeamDataPackClass, Vectors) == 0x70);
static_assert(offsetof(TeamDataPackClass, Value_88) == 0x88);
static_assert(offsetof(TeamDataPackClass, Vector_8c) == 0x8c);
static_assert(offsetof(TeamDataPackClass, Vector_98) == 0x98);
static_assert(offsetof(TeamDataPackClass, Value_a4) == 0xa4);
static_assert(offsetof(TeamDataPackClass, Value_bc) == 0xbc);
static_assert(offsetof(TeamDataPackClass, Value_bd) == 0xbd);
static_assert(offsetof(TeamDataPackClass, Value_c0) == 0xc0);
