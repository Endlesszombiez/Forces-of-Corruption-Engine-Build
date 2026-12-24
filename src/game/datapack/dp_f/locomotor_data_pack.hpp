#pragma once
// LocomotorDataPackClass (RTTI name): the locomotor behavior's data on the
// game object. 0x2c0 bytes. Original member names are unknown; fields are
// named by offset.
//
// Constructor 0x140553f00 writes the vtable (0x1408998b0) and the fields
// below. The sub-object at +0x200 is built by the recovered constructor
// 0x14054e620 and destroyed by 0x14054e660 (0x48 bytes; see
// LocomotorSubObject).
//
// The original at 0x14038a050 is not a complete-object destructor: it does
// not write the vtable. It frees, in order: the sub-object at +0x200, the
// element vector at +0x138 (each element's sub-object, then its vector), the
// record vector at +0xf8, the word vector at +0xb8 and the record vector at
// +0x68. Declaring the containers in offset order and letting the compiler
// destroy them in reverse gives the same order.
//
// Save and Load paths use recovered typed members and containers.
#include <cstddef>
#include <cstdint>
#include <vector>

#include "core/hook.hpp"
#include "game/datapack/base_data_pack.hpp"
#include "game/leaf/leaf_api.hpp"

// Original type names unknown. These are the serialized 52-byte path keys
// and 0x48-byte path state used both by locomotors and queued orders.
struct LocomotorPathKey {
    float Position[3];
    float Direction[3];
    std::uint32_t Value_18;
    float Orientation[4];
    std::uint32_t Value_2c, Value_30;
    bool Save(ChunkWriterClass* writer);
    std::uint32_t Load(ChunkReaderClass* reader);
};
static_assert(sizeof(LocomotorPathKey) == 0x34);
static_assert(offsetof(LocomotorPathKey,Orientation) == 0x1c);
static_assert(offsetof(LocomotorPathKey,Value_30) == 0x30);
class LocomotorSubObject {
public:
    using KeyVector = std::vector<LocomotorPathKey>;
    using WordVector = std::vector<std::uint32_t>;
    LocomotorSubObject() : Keys(), Words() { leaf::Init_Default_Record(this); }
    ~LocomotorSubObject();
    static LocomotorPathKey* Default_Key() noexcept; // Original a43a90;shared writable default.
    LocomotorPathKey* Key_Or_Default(std::uint32_t index); // Original54fc00.
    float Key_Speed(std::uint32_t index); // Original54ff10.
    void Set_Key_Speed(std::uint32_t index,float value); // Original550cb0.
    float Key_Time(std::uint32_t index); // Original54fc80.
    void Set_Key_Time(std::uint32_t index,float value); // Original550c20.
    void Reset(); // Original54e720;retain vector capacity and stamp live frame.
    void Set_Key_Direction(std::uint32_t index,const float* direction); // Original550bd0
    LocomotorSubObject(const LocomotorSubObject& other);
    LocomotorSubObject& operator=(const LocomotorSubObject& other);
    bool Save(ChunkWriterClass* writer);
    std::uint32_t Load(ChunkReaderClass* reader);
    std::uint32_t Checksum();
    bool Sample_Position_And_Direction(float distance, float* position, float* direction); // 0x14054eee0
    bool Sample_Distance(float distance, std::uint32_t* index, float* fraction, float* output); // 0x14054ead0
    void Insert_Position(const float* position, std::uint32_t index); // 0x140550130
    bool Advance_Position(float distance, std::uint32_t* index, float* fraction, float* output); // 0x14054ff50
    void Add_Unique_Word(std::int32_t value); // 0x14054e6d0
    bool Contains_Word(std::int32_t value); // 0x1405501d0
    float Maximum_Key_Scalar(); // 0x14054f5b0
    void Extend_Last_Key(float distance); // 0x14054f030
    float Distance_At_Key(std::uint32_t index, float fraction); // 0x14054f9d0
    // Explicit lifetime management preserves the original cleanup's nulling.
    union { KeyVector Keys; };
    union { WordVector Words; };
    std::uint32_t Value_30, Value_34;
    std::int32_t Value_38;
    std::uint32_t Value_3c, Value_40;
    std::uint8_t Value_44;
    std::uint8_t Padding_45[3];
};
static_assert(sizeof(LocomotorSubObject) == 0x48);
static_assert(offsetof(LocomotorSubObject,Words) == 0x18);
static_assert(offsetof(LocomotorSubObject,Value_30) == 0x30);
static_assert(offsetof(LocomotorSubObject,Value_38) == 0x38);
static_assert(offsetof(LocomotorSubObject,Value_44) == 0x44);

// 12-byte records (element size inferred from the 0xc divisor in the
// original's free helper 0x1401415b0). Contents unknown.
struct LocomotorRecord12 {
    std::uint32_t Words[3];
};
static_assert(sizeof(LocomotorRecord12) == 0x0c);

// 0x70-byte element of the vector at +0x138. +0x00 is a vector freed after
// the sub-object at +0x18.
struct LocomotorElement {
    struct IdPair { std::uint32_t First, Second; };
    using IdVector = std::vector<IdPair>;
    LocomotorElement();
    LocomotorElement(const LocomotorElement& other);
    LocomotorElement& operator=(const LocomotorElement& other);
    ~LocomotorElement();
    union { IdVector Ids; };         // +0x00
    union { LocomotorSubObject Sub; };           // +0x18
    std::uint32_t Value_60, Value_64, Value_68;
    std::uint8_t Value_6c, Value_6d;
    std::uint8_t Padding_6e[2];
    bool Save(ChunkWriterClass* writer);
    std::uint32_t Load(ChunkReaderClass* reader);
    std::uint32_t Checksum();
};
static_assert(sizeof(LocomotorElement) == 0x70);
static_assert(offsetof(LocomotorElement, Sub) == 0x18);
static_assert(offsetof(LocomotorElement, Value_60) == 0x60);
static_assert(offsetof(LocomotorElement, Value_6c) == 0x6c);

// Qword constructor stores overlap separately serialized dwords.
struct LocomotorDwordPair { std::int32_t First, Second; };
struct LocomotorBytePair { std::uint8_t First, Second; };
static_assert(sizeof(LocomotorDwordPair) == 8);
static_assert(sizeof(LocomotorBytePair) == 2);

class LocomotorDataPackClass : public BaseDataPackClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408998b0;

    LocomotorDataPackClass();   // 0x140553f00
    // 0x14038a050. Not virtual, and writes no vtable (the original is only
    // the member cleanup). Members are destroyed in reverse declaration order.
    ~LocomotorDataPackClass();

    bool Save(ChunkWriterClass* writer) override;   // slot 0, 0x140557ca0
    bool Load(ChunkReaderClass* reader) override;   // slot 1, 0x140556ad0
    std::uint32_t Load_Metadata(ChunkReaderClass* reader); // 0x140556dc0
    std::uint32_t Load_Elements(ChunkReaderClass* reader); // 0x140557920
    void Notify_Queued_Path_Changed(void* object); // 0x140559260
    void Clear_Queued_Elements(void* object, std::int32_t force); // 0x140554480
    void Pop_Last_Queued_Element(void* object); // 0x140557b10
    void Remove_Marked_Queued_Elements(); // 0x140559410
    std::uint32_t Checksum(); // 0x140554930
    bool Has_Queued_Marker(std::int32_t marker); // 0x1405569f0
    bool Has_Flagged_Queued_Path(); // 0x140556a70
    void Reset_Path_Timer(); // 0x140554640
    void Add_Last_Record_Offset(float value); // 0x140554440

    union { std::uint64_t Value_08; LocomotorDwordPair Parts_08; };          // +0x08, zeroed
    union { std::uint64_t Value_10; LocomotorDwordPair Parts_10; };          // +0x10, zeroed
    union { std::uint64_t Value_18; LocomotorDwordPair Parts_18; };          // +0x18, zeroed
    union { std::uint64_t Value_20; LocomotorDwordPair Parts_20; };          // +0x20, zeroed
    union { std::uint64_t Value_28; LocomotorDwordPair Parts_28; };          // +0x28, zeroed
    union { std::uint64_t Value_30; LocomotorDwordPair Parts_30; };          // +0x30, zeroed
    union { std::uint64_t Value_38; LocomotorDwordPair Parts_38; };          // +0x38, zeroed
    union { std::uint64_t Value_40; LocomotorDwordPair Parts_40; };          // +0x40, zeroed
    union { std::uint64_t Value_48; LocomotorDwordPair Parts_48; };          // +0x48, zeroed
    union { std::uint64_t Value_50; LocomotorDwordPair Parts_50; };          // +0x50, 9
    union { std::uint64_t Value_58; LocomotorDwordPair Parts_58; };          // +0x58, zeroed
    std::uint32_t Value_60;          // +0x60, zeroed
    std::uint8_t Pad_64[4];          // +0x64, not written
    std::vector<LocomotorRecord12> Items_68;   // +0x68, 12-byte records
    std::uint32_t Value_80;          // +0x80, zeroed
    union { std::uint16_t Value_84; LocomotorBytePair Bytes_84; };          // +0x84, zeroed
    std::uint8_t Pad_86[2];          // +0x86, not written
    union { std::uint64_t Value_88; LocomotorDwordPair Parts_88; };          // +0x88, zeroed
    union { std::uint64_t Value_90; LocomotorDwordPair Parts_90; };          // +0x90, zeroed
    union { std::uint64_t Value_98; LocomotorDwordPair Parts_98; };          // +0x98, zeroed
    union { std::uint64_t Value_a0; LocomotorDwordPair Parts_a0; };          // +0xa0, zeroed
    union { std::uint64_t Value_a8; LocomotorDwordPair Parts_a8; };          // +0xa8, zeroed
    union { std::uint64_t Value_b0; LocomotorDwordPair Parts_b0; };          // +0xb0, zeroed
    std::vector<std::uint32_t> Words_b8;       // +0xb8, 4-byte words
    union { std::uint16_t Value_d0; LocomotorBytePair Bytes_d0; };          // +0xd0, 1
    std::uint8_t Pad_d2[2];          // +0xd2, not written
    std::int32_t Value_d4;           // +0xd4, -1
    union { std::uint64_t Value_d8; LocomotorDwordPair Parts_d8; };          // +0xd8, zeroed
    union { std::uint64_t Value_e0; LocomotorDwordPair Parts_e0; };          // +0xe0, zeroed
    union { std::uint64_t Value_e8; LocomotorDwordPair Parts_e8; };          // +0xe8, zeroed
    union { std::uint64_t Value_f0; LocomotorDwordPair Parts_f0; };          // +0xf0, zeroed
    std::vector<LocomotorRecord12> Records_f8; // +0xf8, 12-byte records
    union { std::uint64_t Value_110; LocomotorDwordPair Parts_110; };         // +0x110, zeroed
    union { std::uint64_t Value_118; LocomotorDwordPair Parts_118; };         // +0x118, zeroed
    union { std::uint64_t Value_120; LocomotorDwordPair Parts_120; };         // +0x120, zeroed
    union { std::uint64_t Value_128; LocomotorDwordPair Parts_128; };         // +0x128, zeroed
    union { std::uint64_t Value_130; LocomotorDwordPair Parts_130; };         // +0x130, zeroed
    std::vector<LocomotorElement> Elements_138;   // +0x138, 0x70-byte elements
    union { std::uint64_t Value_150; LocomotorDwordPair Parts_150; };         // +0x150, zeroed
    union { std::uint64_t Value_158; LocomotorDwordPair Parts_158; };         // +0x158, zeroed
    std::uint8_t Value_160;          // +0x160, zeroed
    std::uint8_t Pad_161[3];         // +0x161, not written
    float Float_164;                 // +0x164, 1.0f (the qword write's low half)
    std::uint32_t Value_168;         // +0x168, zeroed (the qword write's high half)
    std::uint32_t Value_16c[2];      // +0x16c, zeroed
    std::uint32_t Value_174;         // +0x174, zeroed
    float Float_178;                 // +0x178, 1.0f
    std::uint32_t Value_17c;         // +0x17c, zeroed
    std::uint32_t Value_180[2];      // +0x180, zeroed
    std::uint32_t Value_188;         // +0x188, zeroed
    float Float_18c;                 // +0x18c, 1.0f
    std::uint32_t Value_190;         // +0x190, zeroed
    float Float_194;                 // +0x194, 1.0f
    std::uint32_t Value_198;         // +0x198, zeroed
    std::uint32_t Value_19c[2];      // +0x19c, zeroed
    std::uint32_t Value_1a4;         // +0x1a4, zeroed
    float Float_1a8;                 // +0x1a8, 1.0f
    std::uint32_t Value_1ac;         // +0x1ac, zeroed
    std::uint32_t Value_1b0[2];      // +0x1b0, zeroed
    std::uint32_t Value_1b8;         // +0x1b8, zeroed
    float Float_1bc;                 // +0x1bc, 1.0f
    std::uint32_t Value_1c0;         // +0x1c0, zeroed
    std::uint32_t Value_1c4[2];      // +0x1c4, -1 (unaligned qword)
    std::uint32_t Value_1cc[2];      // +0x1cc, -1 (unaligned qword)
    std::uint8_t Value_1d4;          // +0x1d4, zeroed
    std::uint8_t Pad_1d5[3];         // +0x1d5, not written
    union { std::uint64_t Value_1d8; LocomotorDwordPair Parts_1d8; };         // +0x1d8, zeroed
    union { std::uint64_t Value_1e0; LocomotorDwordPair Parts_1e0; };         // +0x1e0, zeroed
    std::uint32_t Value_1e8;         // +0x1e8, zeroed
    std::uint8_t Pad_1ec[4];         // +0x1ec, not written
    union { std::uint64_t Value_1f0; LocomotorDwordPair Parts_1f0; };         // +0x1f0, zeroed
    union { std::uint64_t Value_1f8; LocomotorDwordPair Parts_1f8; };         // +0x1f8, zeroed
    LocomotorSubObject Sub_200;      // +0x200, built by 0x14054e620
    std::uint32_t Value_248;         // +0x248, zeroed
    std::uint32_t Value_24c[2];      // +0x24c, -1 (unaligned qword)
    std::uint32_t Value_254[2];      // +0x254, zeroed (unaligned qword)
    float Float_25c;                 // +0x25c, 1.0f
    std::uint8_t Value_260;          // +0x260, zeroed
    std::uint8_t Pad_261[3];         // +0x261, not written
    std::uint32_t Value_264[2];      // +0x264, zeroed (unaligned qword)
    std::uint32_t Value_26c[2];      // +0x26c, zeroed (unaligned qword)
    std::uint8_t Value_274;          // +0x274, global dividend % global divisor
    std::uint8_t Value_275;          // +0x275, the same remainder (second idiv)
    std::uint8_t Value_276;          // +0x276, 1
    std::uint8_t Pad_277[1];         // +0x277, not written
    union { std::uint64_t Value_278; LocomotorDwordPair Parts_278; };         // +0x278, zeroed
    union { std::uint64_t Value_280; LocomotorDwordPair Parts_280; };         // +0x280, zeroed
    std::int32_t Value_288;          // +0x288, global int at 0x140b0a320
    union { std::uint16_t Value_28c; LocomotorBytePair Bytes_28c; };         // +0x28c, zeroed
    std::uint8_t Value_28e;          // +0x28e, zeroed
    std::uint8_t Pad_28f[1];         // +0x28f, not written
    std::int32_t Value_290;          // +0x290, -1
    std::uint32_t Value_294;         // +0x294, 0xffff
    float Float_298;                 // +0x298, 1.0f
    std::uint8_t Value_29c;          // +0x29c, zeroed
    std::uint8_t Pad_29d[3];         // +0x29d, not written
    std::uint32_t Value_2a0;         // +0x2a0, zeroed
    std::uint8_t Value_2a4;          // +0x2a4, zeroed
    std::uint8_t Pad_2a5[3];         // +0x2a5, not written
    std::uint32_t Value_2a8;         // +0x2a8, zeroed
    std::int32_t Value_2ac;          // +0x2ac, (int) of global float 0x140b16d5c
    union { std::uint32_t Value_2b0; std::uint8_t Bytes_2b0[4]; };         // +0x2b0, zeroed
    std::uint32_t Value_2b4[2];      // +0x2b4, zeroed (unaligned qword)
    std::uint8_t Pad_2bc[4];         // +0x2bc, not written
};

static_assert(sizeof(LocomotorDataPackClass) == 0x2c0);
static_assert(sizeof(std::vector<LocomotorRecord12>) == 0x18);
static_assert(offsetof(LocomotorDataPackClass, Items_68) == 0x68);
static_assert(offsetof(LocomotorDataPackClass, Value_80) == 0x80);
static_assert(offsetof(LocomotorDataPackClass, Words_b8) == 0xb8);
static_assert(offsetof(LocomotorDataPackClass, Value_d4) == 0xd4);
static_assert(offsetof(LocomotorDataPackClass, Records_f8) == 0xf8);
static_assert(offsetof(LocomotorDataPackClass, Elements_138) == 0x138);
static_assert(offsetof(LocomotorDataPackClass, Value_160) == 0x160);
static_assert(offsetof(LocomotorDataPackClass, Float_164) == 0x164);
static_assert(offsetof(LocomotorDataPackClass, Float_1bc) == 0x1bc);
static_assert(offsetof(LocomotorDataPackClass, Value_1c4) == 0x1c4);
static_assert(offsetof(LocomotorDataPackClass, Value_1d4) == 0x1d4);
static_assert(offsetof(LocomotorDataPackClass, Value_1f8) == 0x1f8);
static_assert(offsetof(LocomotorDataPackClass, Sub_200) == 0x200);
static_assert(offsetof(LocomotorDataPackClass, Value_248) == 0x248);
static_assert(offsetof(LocomotorDataPackClass, Value_274) == 0x274);
static_assert(offsetof(LocomotorDataPackClass, Value_288) == 0x288);
static_assert(offsetof(LocomotorDataPackClass, Value_290) == 0x290);
static_assert(offsetof(LocomotorDataPackClass, Value_2ac) == 0x2ac);
static_assert(offsetof(LocomotorDataPackClass, Value_2b4) == 0x2b4);

void Swap_Locomotor_Queued_Paths(GameObjectClass* first, GameObjectClass* second); // 0x140554660
