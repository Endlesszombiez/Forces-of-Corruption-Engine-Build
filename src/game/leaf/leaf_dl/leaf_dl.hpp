#pragma once
// Layouts and helpers shared by the leaf_dl virtual methods. Only the fields
// these functions touch are named; the rest is padding. Original class names
// come from RTTI (TextButtonComponentClass, ShellComponentClass,
// SpaceModeClass, alD3dEffectStateManager). The owner object at +0x80 of the
// TextButton and Shell components is not identified; it is named by its bytes.
#include <cstddef>
#include <cstdint>

namespace leaf_dl {

// Calls the virtual method in vtable slot `slot` (vtable offset slot * 8) of
// `object`. Fn is the exact function-pointer type of that slot.
template <class Fn>
Fn Virtual_Slot(void* object, std::size_t slot) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<Fn>(vtable[slot]);
}

// Owner object reached through +0x80 of TextButtonComponentClass and
// ShellComponentClass (original name unknown).
struct ComponentOwner {
    std::uint8_t Pad0[0x3e1];
    std::uint8_t Flags_3e1;  // +0x3e1 (bit 3 used)
    std::uint8_t Flags_3e2;  // +0x3e2
    std::uint8_t Flags_3e3;  // +0x3e3 (bit 6 used)
    std::uint8_t Flags_3e4;  // +0x3e4 (bit 1 used)
};
static_assert(offsetof(ComponentOwner, Flags_3e1) == 0x3e1);
static_assert(offsetof(ComponentOwner, Flags_3e3) == 0x3e3);
static_assert(offsetof(ComponentOwner, Flags_3e4) == 0x3e4);

// Four floats written by the original 0x1401f9470 (Float4_From_Byte_Args).
struct Float4Block {
    float Values[4];
};
static_assert(sizeof(Float4Block) == 0x10);

// Object of TextButtonComponentClass. Sub-object sizes are unknown; only the
// addresses of Sub_668 and Sub_6b8 are used, so their arrays stop before the
// next named field.
struct TextButtonComponentClass {
    std::uint8_t Pad000[0x80];
    ComponentOwner* Owner_080;  // +0x080
    std::uint8_t Pad088[0x17c - 0x088];
    std::int32_t Value_17c;  // +0x17c
    std::uint8_t Pad180[0x304 - 0x180];
    std::int32_t Value_304;  // +0x304
    std::uint8_t Pad308[0x354 - 0x308];
    std::int32_t Value_354;  // +0x354
    std::uint8_t Pad358[0x3a4 - 0x358];
    std::int32_t Value_3a4;  // +0x3a4
    std::uint8_t Pad3a8[0x3f4 - 0x3a8];
    std::int32_t Value_3f4;  // +0x3f4
    std::uint8_t Pad3f8[0x444 - 0x3f8];
    std::int32_t Value_444;  // +0x444
    std::uint8_t Pad448[0x494 - 0x448];
    std::int32_t Value_494;  // +0x494
    std::uint8_t Pad498[0x4e4 - 0x498];
    std::int32_t Value_4e4;  // +0x4e4
    std::uint8_t Pad4e8[0x534 - 0x4e8];
    std::int32_t Value_534;  // +0x534
    std::uint8_t Pad538[0x584 - 0x538];
    std::int32_t Value_584;  // +0x584
    std::uint8_t Pad588[0x5d4 - 0x588];
    std::int32_t Value_5d4;  // +0x5d4
    std::uint8_t Pad5d8[0x608 - 0x5d8];
    std::uint8_t Record_608[0x10];  // +0x608, passed by address
    void* Pointer_618;              // +0x618, non-null enables the first call
    std::uint8_t Pad620[0x628 - 0x620];
    std::uint8_t Record_628[0x10];  // +0x628, passed by address
    void* Pointer_638;              // +0x638, non-null enables the second call
    std::uint8_t Pad640[0x668 - 0x640];
    std::uint8_t Sub_668[0x684 - 0x668];  // sub-object at +0x668, address only
    Float4Block Block_684;                // +0x684
    std::int32_t Value_694;               // +0x694
    std::uint8_t Pad698[0x6ac - 0x698];
    std::int32_t Value_6ac;  // +0x6ac
    std::uint8_t Pad6b0[0x6b8 - 0x6b0];
    std::uint8_t Sub_6b8[0x6d4 - 0x6b8];  // sub-object at +0x6b8, address only
    Float4Block Block_6d4;                // +0x6d4
    std::int32_t Value_6e4;               // +0x6e4
    std::uint8_t Pad6e8[0x6fc - 0x6e8];
    std::int32_t Value_6fc;  // +0x6fc
    std::uint8_t Pad700[0x7b4 - 0x700];
    float Float_7b4;         // +0x7b4
    std::int32_t Dword_7b8;  // +0x7b8
    float Float_7bc;         // +0x7bc
    std::int32_t Dword_7c0;  // +0x7c0
    std::uint8_t Pad7c4[0x7dd - 0x7c4];
    std::uint8_t Flag_7dd;  // +0x7dd
};
static_assert(offsetof(TextButtonComponentClass, Owner_080) == 0x80);
static_assert(offsetof(TextButtonComponentClass, Value_17c) == 0x17c);
static_assert(offsetof(TextButtonComponentClass, Value_5d4) == 0x5d4);
static_assert(offsetof(TextButtonComponentClass, Record_608) == 0x608);
static_assert(offsetof(TextButtonComponentClass, Pointer_618) == 0x618);
static_assert(offsetof(TextButtonComponentClass, Record_628) == 0x628);
static_assert(offsetof(TextButtonComponentClass, Pointer_638) == 0x638);
static_assert(offsetof(TextButtonComponentClass, Block_684) == 0x684);
static_assert(offsetof(TextButtonComponentClass, Value_694) == 0x694);
static_assert(offsetof(TextButtonComponentClass, Value_6ac) == 0x6ac);
static_assert(offsetof(TextButtonComponentClass, Block_6d4) == 0x6d4);
static_assert(offsetof(TextButtonComponentClass, Value_6e4) == 0x6e4);
static_assert(offsetof(TextButtonComponentClass, Value_6fc) == 0x6fc);
static_assert(offsetof(TextButtonComponentClass, Float_7b4) == 0x7b4);
static_assert(offsetof(TextButtonComponentClass, Dword_7b8) == 0x7b8);
static_assert(offsetof(TextButtonComponentClass, Float_7bc) == 0x7bc);
static_assert(offsetof(TextButtonComponentClass, Dword_7c0) == 0x7c0);
static_assert(offsetof(TextButtonComponentClass, Flag_7dd) == 0x7dd);

// Two-field record read through a pointer: a float, then a dword.
struct FloatDwordPair {
    float Value;
    std::uint32_t Dword;
};
static_assert(sizeof(FloatDwordPair) == 0x08);

// Object of alD3dEffectStateManager (IUnknown-style: vtable, then refcount).
struct AlD3dEffectStateManager {
    void* Vtable_00;            // +0x00
    std::uint32_t RefCount_08;  // +0x08
};
static_assert(offsetof(AlD3dEffectStateManager, RefCount_08) == 0x08);
static_assert(sizeof(AlD3dEffectStateManager) == 0x10);

// 128-bit GUID as two little-endian qwords, the form the QueryInterface
// comparisons read it in.
struct Guid {
    std::uint64_t Lo;
    std::uint64_t Hi;
};
static_assert(sizeof(Guid) == 0x10);

// Object of ShellComponentClass.
struct ShellComponentClass {
    std::uint8_t Pad000[0x80];
    ComponentOwner* Owner_080;  // +0x080
    std::uint8_t Pad088[0xac - 0x88];
    float Float_0ac;         // +0x0ac
    std::uint8_t Pad0b0[0xb4 - 0xb0];
    std::int32_t Dword_0b4;  // +0x0b4
    std::uint8_t Pad0b8[0xc0 - 0xb8];
    std::uint8_t Flags_0c0;  // +0x0c0
    std::uint8_t Pad0c1[0xc8 - 0xc1];
    void* Object_0c8;        // +0x0c8
    std::uint8_t Flag_0d0;   // +0x0d0
};
static_assert(offsetof(ShellComponentClass, Owner_080) == 0x80);
static_assert(offsetof(ShellComponentClass, Float_0ac) == 0xac);
static_assert(offsetof(ShellComponentClass, Dword_0b4) == 0xb4);
static_assert(offsetof(ShellComponentClass, Flags_0c0) == 0xc0);
static_assert(offsetof(ShellComponentClass, Object_0c8) == 0xc8);
static_assert(offsetof(ShellComponentClass, Flag_0d0) == 0xd0);

// Child object returned by the original 0x1402648b0: the dword at +0xc4 is
// set by ShellComponentClass_Set_Child_Dword_C4.
struct ChildWithC4 {
    std::uint8_t Pad000[0xc4];
    std::uint32_t Dword_c4;  // +0xc4
};
static_assert(offsetof(ChildWithC4, Dword_c4) == 0xc4);

// Object of SpaceModeClass; only the dword at +0x8 is used.
struct SpaceModeClass {
    std::uint8_t Pad000[0x8];
    std::int32_t Dword_08;  // +0x08
};
static_assert(offsetof(SpaceModeClass, Dword_08) == 0x08);

}  // namespace leaf_dl
