#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

namespace leaf_dg {
namespace {

// ButtonComponentClass fields touched by the functions in this file.
struct ButtonComponent {
    std::uint8_t Unknown00[0x17c]; std::int32_t Field17c;
    std::uint8_t Unknown180[0xe8]; std::int32_t Field268; float Field26c;
    std::uint8_t Unknown270[0x8]; std::int32_t Field278, Field27c, Field280;
    std::uint8_t Unknown284[0x80]; std::int32_t Field304;
    std::uint8_t Unknown308[0x4c]; std::int32_t Field354;
    std::uint8_t Unknown358[0x4c]; std::int32_t Field3a4;
    std::uint8_t Unknown3a8[0x4c]; std::int32_t Field3f4;
    std::uint8_t Unknown3f8[0x44]; std::int32_t Field43c;
    std::uint8_t Unknown440[0x4]; std::int32_t Field444;
    std::uint8_t Unknown448[0x44]; std::int32_t Field48c;
    std::uint8_t Unknown490[0x4]; std::int32_t Field494;
    std::uint8_t Unknown498[0x4c]; std::int32_t Field4e4;
    std::uint8_t Unknown4e8[0x4c]; std::int32_t Field534;
    std::uint8_t Unknown538[0x4c]; std::int32_t Field584;
    std::uint8_t Unknown588[0x4c]; std::int32_t Field5d4;
};
static_assert(offsetof(ButtonComponent, Field17c) == 0x17c);
static_assert(offsetof(ButtonComponent, Field268) == 0x268);
static_assert(offsetof(ButtonComponent, Field26c) == 0x26c);
static_assert(offsetof(ButtonComponent, Field278) == 0x278);
static_assert(offsetof(ButtonComponent, Field27c) == 0x27c);
static_assert(offsetof(ButtonComponent, Field280) == 0x280);
static_assert(offsetof(ButtonComponent, Field304) == 0x304);
static_assert(offsetof(ButtonComponent, Field354) == 0x354);
static_assert(offsetof(ButtonComponent, Field3a4) == 0x3a4);
static_assert(offsetof(ButtonComponent, Field3f4) == 0x3f4);
static_assert(offsetof(ButtonComponent, Field43c) == 0x43c);
static_assert(offsetof(ButtonComponent, Field444) == 0x444);
static_assert(offsetof(ButtonComponent, Field48c) == 0x48c);
static_assert(offsetof(ButtonComponent, Field494) == 0x494);
static_assert(offsetof(ButtonComponent, Field4e4) == 0x4e4);
static_assert(offsetof(ButtonComponent, Field534) == 0x534);
static_assert(offsetof(ButtonComponent, Field584) == 0x584);
static_assert(offsetof(ButtonComponent, Field5d4) == 0x5d4);

struct IntFloatPair { std::int32_t Int; float Float; };
static_assert(sizeof(IntFloatPair) == 8);

struct Int32Triple { std::int32_t X, Y, Z; };
static_assert(sizeof(Int32Triple) == 0xc);

// Slot 30. Scales the float argument by the constant 100.0f (0x42c80000),
// truncates it toward zero (cvttss2si) and stores the result in one of two
// fields chosen by the flag (non-zero flag selects 0x48c). The stored int is
// also the return value (eax) on both paths.
std::int32_t ButtonComponentClass_Set_Percent_Field(ButtonComponent* self, float value, std::int32_t flag) {
    const float scaled = value * std::bit_cast<float>(0x42c80000u);
    const std::int32_t result = _mm_cvttss_si32(_mm_set_ss(scaled));
    if (flag != 0) {
        self->Field48c = result;
    } else {
        self->Field43c = result;
    }
    return result;
}
REIMPL_REPLACE(0x1403515d0, ButtonComponentClass_Set_Percent_Field);
extern "C" void* Owned_Component_Method_1403515d0() noexcept { return reinterpret_cast<void*>(&ButtonComponentClass_Set_Percent_Field); }

// Slot 73. A null pointer resets both fields to zero (0 and +0.0f); otherwise
// the int and float are copied from the pair. The original leaves eax set on
// the copy path only, so this is declared void.
void ButtonComponentClass_Set_Int_Float_Pair(ButtonComponent* self, const IntFloatPair* pair) {
    if (pair != nullptr) {
        self->Field268 = pair->Int;
        self->Field26c = pair->Float;
    } else {
        self->Field268 = 0;
        self->Field26c = 0.0f;
    }
}
REIMPL_REPLACE(0x1403536f0, ButtonComponentClass_Set_Int_Float_Pair);
extern "C" void* Owned_Component_Method_1403536f0() noexcept { return reinterpret_cast<void*>(&ButtonComponentClass_Set_Int_Float_Pair); }

// Slot 70. Copies three int32 values from the argument. A null argument is a
// no-op (the je jumps straight to the ret at +0x1f).
void ButtonComponentClass_Copy_Triple_278(ButtonComponent* self, const Int32Triple* triple) {
    if (triple != nullptr) {
        self->Field278 = triple->X;
        self->Field27c = triple->Y;
        self->Field280 = triple->Z;
    }
}
REIMPL_REPLACE(0x140354530, ButtonComponentClass_Copy_Triple_278);
extern "C" void* Owned_Component_Method_140354530() noexcept { return reinterpret_cast<void*>(&ButtonComponentClass_Copy_Triple_278); }

// Slot 4. Stores the int32 argument into 0x17c and into ten fields spaced 0x50
// apart starting at 0x304. Declared void: no path leaves a meaningful rax.
void ButtonComponentClass_Set_Eleven_Fields(ButtonComponent* self, std::int32_t value) {
    self->Field17c = value;
    self->Field304 = value;
    self->Field354 = value;
    self->Field3a4 = value;
    self->Field3f4 = value;
    self->Field444 = value;
    self->Field494 = value;
    self->Field4e4 = value;
    self->Field534 = value;
    self->Field584 = value;
    self->Field5d4 = value;
}
REIMPL_REPLACE(0x1403549a0, ButtonComponentClass_Set_Eleven_Fields);
extern "C" void* Owned_Component_Method_1403549a0() noexcept { return reinterpret_cast<void*>(&ButtonComponentClass_Set_Eleven_Fields); }

}  // namespace
}  // namespace leaf_dg
