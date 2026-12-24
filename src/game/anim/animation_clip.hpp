#pragma once
// Animation clip layouts. Quantized and raw clips are polymorphic classes whose
// vtables (0x14081bea0 and 0x14081be10) are declared here in slot order. Slots 0,
// 1 and 3 are the shared reference-count base (RefCountClass, vtable 0x1407ff8b8);
// slots 4 to 7 are shared between both clips. Offsets were read from the Ghidra
// output and the constructors/destructors that use them.
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "game/anim/animation_bits.hpp"
#include "game/render/ref_count.hpp"

// Operator new block of one sample channel (raw record +0x28, 3 channels).
struct AnimationSampleStorage {
    std::uint64_t VTableIdentity;  // +0x00
    void* Backing;                 // +0x08
    std::uint32_t Count;           // +0x10
    std::uint32_t Flags;           // +0x14
};
static_assert(sizeof(AnimationSampleStorage) == 0x18);

// One quantized track. 0x88 bytes. Copied field by field by the record copy.
struct QuantizedAnimationRecord {
    std::string Name;                  // +0x00 std::string (track name)
    std::uint32_t Word20;              // +0x20 copied; meaning not recovered
    std::uint8_t Flags24;              // +0x24 bit 0 is the track flag
    std::uint8_t Reserved25[3];        // +0x25
    float Offset28[3];                 // +0x28 translation base (x, y, z)
    float Scale34[3];                  // +0x34 translation scale (x, y, z)
    std::uint16_t TranslationIndex;    // +0x40 0xffff = no quantized translation
    std::uint8_t Pad42[2];             // +0x42
    std::uint32_t Word44;              // +0x44 copied; meaning not recovered
    std::uint32_t Word48;              // +0x48
    std::uint32_t Word4C;              // +0x4c
    std::uint32_t Word50;              // +0x50
    std::uint32_t Word54;              // +0x54
    std::uint32_t Word58;              // +0x58
    std::uint16_t ScaleIndex;          // +0x5c 0xffff = no scale table
    std::uint16_t DefaultRotation[4];  // +0x5e fallback quantized quaternion
    std::uint16_t RotationIndex;       // +0x66 0xffff = no quantized rotation
    AnimationBits Aux68;               // +0x68 per-frame flag bits
    AnimationBits Aux78;               // +0x78 per-frame flag bits
};
static_assert(sizeof(QuantizedAnimationRecord) == 0x88);
static_assert(offsetof(QuantizedAnimationRecord, Name) == 0x00);
static_assert(offsetof(QuantizedAnimationRecord, Flags24) == 0x24);
static_assert(offsetof(QuantizedAnimationRecord, Offset28) == 0x28);
static_assert(offsetof(QuantizedAnimationRecord, Scale34) == 0x34);
static_assert(offsetof(QuantizedAnimationRecord, TranslationIndex) == 0x40);
static_assert(offsetof(QuantizedAnimationRecord, Word58) == 0x58);
static_assert(offsetof(QuantizedAnimationRecord, ScaleIndex) == 0x5c);
static_assert(offsetof(QuantizedAnimationRecord, DefaultRotation) == 0x5e);
static_assert(offsetof(QuantizedAnimationRecord, RotationIndex) == 0x66);
static_assert(offsetof(QuantizedAnimationRecord, Aux68) == 0x68);
static_assert(offsetof(QuantizedAnimationRecord, Aux78) == 0x78);

// One raw track. 0x90 bytes.
struct RawAnimationRecord {
    std::string Name;                       // +0x00
    std::uint64_t Opaque20;                 // +0x20
    AnimationSampleStorage Samples[3];      // +0x28
    AnimationBits Aux70;                    // +0x70
    AnimationBits Aux80;                    // +0x80
};
static_assert(sizeof(RawAnimationRecord) == 0x90);
static_assert(offsetof(RawAnimationRecord, Samples) == 0x28);
static_assert(offsetof(RawAnimationRecord, Aux70) == 0x70);
static_assert(offsetof(RawAnimationRecord, Aux80) == 0x80);

// Owning array of raw records with the DynamicVectorClass layout: vtable,
// element pointer, active count, and a flags word whose top bit selects a
// HeapAlloc block (instead of an operator new[] block with a count cookie).
struct RawRecordVector {
    void* VTable;               // +0x00
    RawAnimationRecord* Data;   // +0x08
    std::int32_t Count;         // +0x10
    std::uint32_t Flags;        // +0x14 bit 31: HeapAlloc block; low 31 bits: capacity
};
static_assert(sizeof(RawRecordVector) == 0x18);
static_assert(offsetof(RawRecordVector, Data) == 0x08);
static_assert(offsetof(RawRecordVector, Count) == 0x10);
static_assert(offsetof(RawRecordVector, Flags) == 0x14);

// Shared base of the raw and quantized clips. Slots 0 to 3 come from RefCountClass
// (render/ref_count.hpp: AddRef, Release, deleting destructor, Destroy). Slots 4 to 7
// are the accessors both clips use; their implementations are the shared addresses
// 0x14019f3f0, 0x14019f3b0, 0x14019f3e0 and 0x14019f3c0.
class AnimationClipBase : public RefCountClass {
public:
    // Abstract: its slots are verified against alQuantizedAnim's vtable, which
    // shares slots 0-7 with alRawAnim.
    static constexpr std::uintptr_t kVTable = 0x14081bea0;

    virtual const char* Resource_Name() const;   // slot 4, 0x14019f3f0
    virtual std::int32_t Frame_Count() const;    // slot 5, 0x14019f3b0
    virtual std::int32_t Last_Frame() const;     // slot 6, 0x14019f3e0
    virtual float Frame_Rate() const;            // slot 7, 0x14019f3c0 (returned in xmm0)

    std::string Name;          // +0x10 resource name
    std::int32_t FrameCount;   // +0x30
    float FrameRate;    // +0x34
};
static_assert(offsetof(AnimationClipBase, Name) == 0x10);
static_assert(offsetof(AnimationClipBase, FrameCount) == 0x30);
static_assert(offsetof(AnimationClipBase, FrameRate) == 0x34);
static_assert(sizeof(AnimationClipBase) == 0x38);

// Quantized animation clip. Vtable 0x14081bea0 (16 slots).
// Slots: 0 AddRef, 1 Release, 2 deleting destructor, 3 Destroy (RefCountClass);
// 4 Resource_Name, 5 Frame_Count, 6 Last_Frame, 7 Frame_Rate (AnimationClipBase);
// 8 Track_Count, 9 Track_Name, 10 Find_Track, 11 Sample_Matrices, 12 Sample_Matrix,
// 13 Sample_Track, 14 Auxiliary_Enabled, 15 Track_Flag.
class QuantizedAnimation : public AnimationClipBase {
public:
    static constexpr std::uintptr_t kVTable = 0x14081bea0;

    QuantizedAnimation();
    ~QuantizedAnimation() override;                          // slot 2, deleting destructor 0x1401a1c30
    virtual std::int64_t Track_Count() const;                // slot 8, 0x1401a1c70
    virtual const char* Track_Name(std::int32_t index) const;  // slot 9, 0x1401a0120
    virtual std::int32_t Find_Track(const char* name) const;   // slot 10, 0x1401a0140
    virtual void Sample_Matrices(float t, float* out) const;   // slot 11, 0x1401a01c0
    virtual void Sample_Matrix(std::int32_t index, float t, float* out) const;  // slot 12, 0x1401a0240
    virtual void Sample_Track(std::int32_t index, float t, float* out_quaternion,
                              float* out_translation) const;   // slot 13, 0x1401a02d0
    virtual bool Auxiliary_Enabled(std::int32_t index, float t) const;  // slot 14, 0x1401a0570
    virtual std::uint32_t Track_Flag(std::int32_t index) const;         // slot 15, 0x1401a1ca0

    // +0x38 std::vector-style triple of records.
    QuantizedAnimationRecord* RecordBegin;
    QuantizedAnimationRecord* RecordEnd;
    QuantizedAnimationRecord* RecordCap;
    std::vector<std::uint16_t> RotationWords;        // +0x50 rotation word table
    std::vector<std::uint16_t> TranslationWords;     // +0x68 translation word table
    std::vector<std::uint8_t> Bytes80;               // +0x80 not recovered
    std::int32_t RotationStride;                     // +0x98 words per frame in the rotation table
    std::int32_t TranslationStride;                  // +0x9c words per frame in the translation table
    std::uint64_t Unrecovered_A0;                    // +0xa0
};
static_assert(sizeof(QuantizedAnimation) == 0xa8);
static_assert(offsetof(QuantizedAnimation, RecordBegin) == 0x38);
static_assert(offsetof(QuantizedAnimation, RecordEnd) == 0x40);
static_assert(offsetof(QuantizedAnimation, RotationWords) == 0x50);
static_assert(offsetof(QuantizedAnimation, TranslationWords) == 0x68);
static_assert(offsetof(QuantizedAnimation, Bytes80) == 0x80);
static_assert(offsetof(QuantizedAnimation, RotationStride) == 0x98);
static_assert(offsetof(QuantizedAnimation, TranslationStride) == 0x9c);

// Raw animation clip. Vtable 0x14081be10 (16 slots).
// Slots: as QuantizedAnimation for 0 to 7; 8 Track_Count, 9 Track_Name, 10 Find_Track,
// 11 Sample_Matrices, 12 Sample_Matrix, 13 Sample_Track, 14 Auxiliary_Enabled,
// 15 Track_Flag_Default.
class RawAnimation : public AnimationClipBase {
public:
    static constexpr std::uintptr_t kVTable = 0x14081be10;
    // Vtable of the embedded DynamicVectorClass<alRawJointAnim> header at +0x38.
    static constexpr std::uintptr_t kTrackVectorVTable = 0x14081be00;

    RawAnimation();
    ~RawAnimation() override;                                // slot 2, deleting destructor 0x14019f240
    virtual std::int32_t Track_Count() const;                // slot 8, 0x14019f3d0
    virtual const char* Track_Name(std::int32_t index) const;  // slot 9, 0x14019e660
    virtual std::int32_t Find_Track(const char* name) const;   // slot 10, 0x14019e680
    virtual void Sample_Matrices(float t, float* out) const;   // slot 11, 0x14019e700
    virtual void Sample_Matrix(std::int32_t index, float t, float* out) const;  // slot 12, 0x14019e780
    virtual void Sample_Track(std::int32_t index, float t, float* out_quaternion,
                              float* out_translation) const;   // slot 13, 0x14019ea50
    virtual bool Auxiliary_Enabled(std::int32_t index, float t) const;  // slot 14, 0x14019eba0
    virtual bool Track_Flag_Default() const;                            // slot 15, 0x14013b7d0 (shared stub)

    RawRecordVector Tracks;   // +0x38 (vtable, records at +0x40, count at +0x48, flags at +0x4c)
};
static_assert(sizeof(RawAnimation) == 0x50);
static_assert(offsetof(RawAnimation, Tracks) == 0x38);

