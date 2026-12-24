#pragma once
// SpecialAbilityDataPackClass (RTTI name): special ability behavior's data on
// the game object. 0x3b8 bytes. Original member names are unknown; fields are
// named by offset.
//
// Constructor 0x14055d530 writes the vtable (0x140899980), an opaque manager
// sub-object at +0x08 (ctor 0x14037b430), two MSVC std::list heads at +0x50
// and +0xa8 (16 bytes each: head pointer and size), a vector of 16 list
// iterators at +0x60 and +0xb8 (each assigned the end iterator of its list),
// a 16-byte-buffer string-like field at +0x158, four DynamicVectorClass
// objects at +0x1a8, +0x1c0, +0x1d8 and +0x1f0, and the fields below.
//
// The full recovered destructor is leaf::Destroy_Special_Ability_Data_UN and
// still has guarded helper calls. The compiler member destructor is sufficient
// only for fresh data whose native raw-pointer/vector fields remain empty.
// Save/Load retain their recovered implementations and remaining dependencies.
#include <cstddef>
#include <cstdint>
#include <list>
#include <vector>

#include "core/hook.hpp"
#include "game/datapack/base_data_pack.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"

// Opaque 0x40-byte manager sub-object at +0x08. Native constructor/destructor
// retain the recovered SpecialAbilityManagerClass methods and fields.
class SpecialAbilityManagerSubObject {
public:
    SpecialAbilityManagerSubObject() { leaf::Construct_Special_Ability_Manager_LU(this); }
    ~SpecialAbilityManagerSubObject() { leaf::Destroy_Ability_Manager_TX(this); }

    alignas(8) std::uint8_t Bytes[0x40];
};
static_assert(sizeof(SpecialAbilityManagerSubObject) == 0x40);

// List element types. Only the node sizes are known: a node of the list at
// +0x50 is 0x28 bytes (16-byte links plus 0x18 of value), a node of the list
// at +0xa8 is 0x30 bytes (16-byte links plus 0x20 of value).
struct SpecialAbilityEntryA {
    std::uint8_t Bytes[0x18];
};
struct SpecialAbilityEntryB {
    std::uint8_t Bytes[0x20];
};
static_assert(sizeof(SpecialAbilityEntryA) == 0x18);
static_assert(sizeof(SpecialAbilityEntryB) == 0x20);

class SpecialAbilityDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140899980;
    // DynamicVectorClass vtables embedded in the object.
    static constexpr std::uintptr_t kSmartPtrVectorVTable = 0x140899970;   // +0x1a8
    static constexpr std::uintptr_t kObjectVectorVTable = 0x140800488;     // +0x1c0
    static constexpr std::uintptr_t kIntVectorVTable = 0x1407ff900;        // +0x1d8, +0x1f0

    using EntryIteratorA = std::list<SpecialAbilityEntryA>::iterator;
    using EntryIteratorB = std::list<SpecialAbilityEntryB>::iterator;

    SpecialAbilityDataPackClass();   // 0x14055d530

    bool Save(ChunkWriterClass* writer) override;   // slot 0, recovered (0x14055f1c0)
    bool Load(ChunkReaderClass* reader) override;   // slot 1, recovered (0x14055e380)

    SpecialAbilityManagerSubObject Manager_08;   // +0x08, built by 0x14037b430
    std::uint8_t Value_48;           // +0x48, zeroed
    std::uint8_t Pad_49[3];          // +0x49, not written
    float Float_4c;                  // +0x4c, 1.0f (the constructor zeroes it first)
    std::list<SpecialAbilityEntryA> Entries_50;   // +0x50, list head and size
    std::vector<EntryIteratorA> Iterators_60;     // +0x60, 16 copies of Entries_50.end()
    std::uint64_t Value_78;          // +0x78, 7
    std::uint64_t Value_80;          // +0x80, 8
    std::uint64_t Value_88;          // +0x88, zeroed
    std::uint64_t Value_90;          // +0x90, zeroed
    std::uint16_t Value_98;          // +0x98, zeroed
    std::uint8_t Value_9a;           // +0x9a, zeroed
    std::uint8_t Pad_9b[5];          // +0x9b, not written
    std::uint8_t Value_a0;           // +0xa0, zeroed
    std::uint8_t Pad_a1[3];          // +0xa1, not written
    float Float_a4;                  // +0xa4, 1.0f
    std::list<SpecialAbilityEntryB> Entries_a8;   // +0xa8, list head and size
    std::vector<EntryIteratorB> Iterators_b8;     // +0xb8, 16 copies of Entries_a8.end()
    std::uint64_t Value_d0;          // +0xd0, 7
    std::uint64_t Value_d8;          // +0xd8, 8
    std::uint64_t Value_e0;          // +0xe0, zeroed
    std::uint8_t Value_e8;           // +0xe8, zeroed
    std::uint8_t Pad_e9[7];          // +0xe9, not written
    std::uint64_t Value_f0;          // +0xf0, zeroed
    std::uint64_t Value_f8;          // +0xf8, zeroed
    std::uint64_t Value_100;         // +0x100, zeroed
    std::uint64_t Value_108;         // +0x108, zeroed
    std::uint8_t Value_110;          // +0x110, zeroed
    std::uint8_t Pad_111[7];         // +0x111, not written
    std::uint64_t Value_118;         // +0x118, zeroed
    std::uint64_t Value_120;         // +0x120, zeroed
    std::uint64_t Value_128;         // +0x128, zeroed
    std::uint64_t Value_130;         // +0x130, zeroed
    std::uint32_t Value_138;         // +0x138, zeroed
    std::uint32_t Value_13c[2];      // +0x13c, -1 (unaligned qword)
    std::uint8_t Pad_144[4];         // +0x144, not written
    std::uint64_t Value_148;         // +0x148, zeroed
    std::uint8_t Value_150;          // +0x150, zeroed
    std::uint8_t Pad_151[3];         // +0x151, not written
    std::int32_t Value_154;          // +0x154, -1
    // +0x158: MSVC std::string layout (16-byte buffer, size, capacity). Only
    // the first qword of the buffer is written, as zero.
    std::uint64_t Name_158;          // +0x158, zeroed (buffer)
    std::uint8_t Pad_160[8];         // +0x160, not written (buffer)
    std::uint64_t Name_168;          // +0x168, zeroed (size)
    std::uint64_t Name_170;          // +0x170, 0xf (capacity)
    std::uint32_t Value_178;         // +0x178, 0x3fffff
    std::uint8_t Value_17c;          // +0x17c, zeroed
    std::uint8_t Pad_17d[3];         // +0x17d, not written
    std::uint64_t Value_180;         // +0x180, zeroed
    std::uint64_t Value_188;         // +0x188, zeroed
    std::uint64_t Value_190;         // +0x190, zeroed
    std::uint64_t Value_198;         // +0x198, 0x3fffff
    std::uint32_t Value_1a0;         // +0x1a0, zeroed
    std::uint8_t Pad_1a4[4];         // +0x1a4, not written
    // +0x1a8..0x1bf: DynamicVectorClass of 8-byte elements (the element type is
    // a smart pointer to LightningEffectClass; only its size is used here).
    DynamicVectorClass<void*> Effects_1a8;
    // +0x1c0..0x1d7: GameObject references.
    GameObjectVectorClass Objects_1c0;
    // +0x1d8..0x1ef: DynamicVectorClass<int>.
    DynamicVectorClass<std::int32_t> Ints_1d8;
    // +0x1f0..0x207: DynamicVectorClass<int>.
    DynamicVectorClass<std::int32_t> Ints_1f0;
    std::uint64_t Value_208;         // +0x208, zeroed
    std::uint32_t Value_210;         // +0x210, zeroed
    std::uint32_t Value_214[2];      // +0x214, zeroed (unaligned qword)
    std::uint8_t Value_21c;          // +0x21c, zeroed
    std::uint8_t Pad_21d[3];         // +0x21d, not written
    std::uint64_t Value_220;         // +0x220, zeroed
    std::uint16_t Value_228;         // +0x228, zeroed
    std::uint8_t Pad_22a[2];         // +0x22a, not written
    std::uint32_t Value_22c;         // +0x22c, zeroed
    std::uint8_t Value_230;          // +0x230, zeroed
    std::uint8_t Pad_231[7];         // +0x231, not written
    std::uint64_t Value_238[8];      // +0x238..0x277, zeroed
    std::int32_t Value_278;          // +0x278, -1
    std::uint8_t Pad_27c[4];         // +0x27c, not written
    std::uint64_t Value_280;         // +0x280, zeroed
    std::int32_t Value_288;          // +0x288, -1
    std::uint8_t Value_28c;          // +0x28c, zeroed
    std::uint8_t Pad_28d[3];         // +0x28d, not written
    std::uint64_t Value_290;         // +0x290, zeroed
    std::uint32_t Value_298;         // +0x298, zeroed
    float Float_29c;                 // +0x29c, 1.0f
    float Float_2a0;                 // +0x2a0, 1.0f
    std::uint8_t Value_2a4;          // +0x2a4, zeroed
    std::uint8_t Pad_2a5[3];         // +0x2a5, not written
    // +0x2a8: colour (r, g, b, a). The constructor fills it with
    // FUN_1401f93e0(0, 0, 0, 0xff): each byte divided by 255.
    float Color_2a8[4];
    std::uint64_t Value_2b8;         // +0x2b8, zeroed
    std::uint32_t Value_2c0;         // +0x2c0, zeroed
    std::uint32_t Value_2c4[2];      // +0x2c4, 0x3fffff (unaligned qword)
    std::uint32_t Value_2cc[2];      // +0x2cc, zeroed (unaligned qword)
    std::uint8_t Value_2d4;          // +0x2d4, zeroed
    std::uint8_t Pad_2d5[3];         // +0x2d5, not written
    std::uint64_t Value_2d8;         // +0x2d8, zeroed
    std::uint32_t Value_2e0;         // +0x2e0, zeroed
    std::uint32_t Value_2e4;         // +0x2e4, 0x3fffff
    std::uint32_t Value_2e8;         // +0x2e8, 0x3fffff
    std::uint8_t Pad_2ec[4];         // +0x2ec, not written
    std::uint64_t Value_2f0;         // +0x2f0, zeroed
    std::uint64_t Value_2f8;         // +0x2f8, zeroed
    std::uint8_t Pad_300[8];         // +0x300, not written
    std::int32_t Value_308;          // +0x308, -1
    std::uint8_t Pad_30c[12];        // +0x30c, not written
    std::uint64_t Value_318;         // +0x318, zeroed
    std::uint8_t Pad_320[16];        // +0x320, not written
    std::uint64_t Value_330;         // +0x330, zeroed
    std::int32_t Value_338;          // +0x338, -1
    std::uint32_t Value_33c[2];      // +0x33c, zeroed (unaligned qword)
    std::uint8_t Value_344;          // +0x344, zeroed
    std::uint8_t Pad_345[3];         // +0x345, not written
    std::uint64_t Value_348;         // +0x348, zeroed
    std::uint64_t Value_350;         // +0x350, zeroed
    std::uint64_t Value_358;         // +0x358, zeroed
    std::uint64_t Value_360;         // +0x360, zeroed
    std::uint64_t Value_368;         // +0x368, zeroed
    std::uint32_t Value_370;         // +0x370, zeroed
    std::uint32_t Value_374[2];      // +0x374, 0x3fffff (unaligned qword)
    std::uint8_t Pad_37c[4];         // +0x37c, not written
    std::uint64_t Value_380;         // +0x380, zeroed
    std::uint64_t Value_388;         // +0x388, zeroed
    std::uint64_t Value_390;         // +0x390, zeroed
    std::uint32_t Value_398;         // +0x398, 0x3fffff
    std::uint32_t Value_39c[2];      // +0x39c, 0x3fffff (unaligned qword)
    std::uint32_t Value_3a4[2];      // +0x3a4, zeroed (unaligned qword)
    std::uint32_t Value_3ac[2];      // +0x3ac, zeroed (unaligned qword)
    std::uint32_t Value_3b4;         // +0x3b4, zeroed
};

static_assert(sizeof(SpecialAbilityDataPackClass) == 0x3b8);
static_assert(offsetof(SpecialAbilityDataPackClass, Manager_08) == 0x08);
static_assert(offsetof(SpecialAbilityDataPackClass, Float_4c) == 0x4c);
static_assert(offsetof(SpecialAbilityDataPackClass, Entries_50) == 0x50);
static_assert(offsetof(SpecialAbilityDataPackClass, Iterators_60) == 0x60);
static_assert(offsetof(SpecialAbilityDataPackClass, Float_a4) == 0xa4);
static_assert(offsetof(SpecialAbilityDataPackClass, Entries_a8) == 0xa8);
static_assert(offsetof(SpecialAbilityDataPackClass, Iterators_b8) == 0xb8);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_e8) == 0xe8);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_138) == 0x138);
static_assert(offsetof(SpecialAbilityDataPackClass, Name_158) == 0x158);
static_assert(offsetof(SpecialAbilityDataPackClass, Name_170) == 0x170);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_198) == 0x198);
static_assert(offsetof(SpecialAbilityDataPackClass, Effects_1a8) == 0x1a8);
static_assert(offsetof(SpecialAbilityDataPackClass, Objects_1c0) == 0x1c0);
static_assert(offsetof(SpecialAbilityDataPackClass, Ints_1d8) == 0x1d8);
static_assert(offsetof(SpecialAbilityDataPackClass, Ints_1f0) == 0x1f0);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_208) == 0x208);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_238) == 0x238);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_278) == 0x278);
static_assert(offsetof(SpecialAbilityDataPackClass, Color_2a8) == 0x2a8);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_2c4) == 0x2c4);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_308) == 0x308);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_338) == 0x338);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_374) == 0x374);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_398) == 0x398);
static_assert(offsetof(SpecialAbilityDataPackClass, Value_3b4) == 0x3b4);

namespace datapack {
void Install_Special_Ability_Data_Table(void* data) noexcept;
void Install_Special_Ability_Effects_Table(void* vector) noexcept;
}
