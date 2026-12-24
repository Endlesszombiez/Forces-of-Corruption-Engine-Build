#include "game/ai/instantiated_goal.hpp"
#include "game/ai/free_store.hpp"
#include "game/leaf/leaf_dc/leaf_api_dc.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group dc: small original routines called from one place each. Original
// names are unknown unless the RTTI class name is given. Structs below declare
// only the fields the disassembly touches, at the offsets the original uses.
// Routines that could not be reproduced exactly are listed in REPORT.txt.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"

// Recovered in leaf_au (0x140694b30); declared here so the call is direct.
namespace leaf {
float Scaled_Reduction_Min_One(void* self);
}  // namespace leaf

namespace {

// Bit pattern 0x5d5e0b6b is the float 1.0e18 that the original loads from
// .rdata at 0x140800804 (it is also the "unset" sentinel stored by 0x1406956f0).
constexpr std::uint32_t kSentinelBits = 0x5d5e0b6b;

float Sentinel_1e18() {
    float value;
    std::memcpy(&value, &kSentinelBits, sizeof(value));
    return value;
}

// ---- 0x140690420 / 0x140690980 ---------------------------------------------
// Constructors of SpaceFreeStoreClass and LandFreeStoreClass. The base
// constructor 0x1404d22b0 receives this, the untouched rdx (forwarded as
// `arg`) and r8b = 0. Both classes use two vtables (primary at +0x0 and a
// secondary at +0x28; RTTI names come from the vtable).
struct FreeStoreLayout {
    void* Vtable_0;
    std::uint8_t Pad8[0x28 - 0x8];
    void* Vtable_28;
};
static_assert(offsetof(FreeStoreLayout, Vtable_28) == 0x28);

void* Construct_SpaceFreeStoreClass(void* self, std::uintptr_t arg) {
    leaf::Construct_AI_Free_Store_XO(self, reinterpret_cast<void*>(arg), std::uint8_t{0});  // xor r8d, r8d
    engine::ai::Install_Free_Store_Tables(self, engine::ai::Free_Store_Kind::Space);
    return self;
}
REIMPL_REPLACE(0x140690420, Construct_SpaceFreeStoreClass);

void* Construct_LandFreeStoreClass(void* self, std::uintptr_t arg) {
    leaf::Construct_AI_Free_Store_XO(self, reinterpret_cast<void*>(arg), std::uint8_t{0});  // xor r8d, r8d
    engine::ai::Install_Free_Store_Tables(self, engine::ai::Free_Store_Kind::Land);
    return self;
}
REIMPL_REPLACE(0x140690980, Construct_LandFreeStoreClass);

// ---- 0x140691660 -----------------------------------------------------------
// Constructor of InstantiatedGoalClass (RTTI). It has three vtables: the first
// two stores at +0x0/+0x10 are first set to RefCountClass/SignalListenerClass
// and then overwritten, as in the original. The sub-object at +0x20 is built
// by 0x1405f6520 (the AI diagnostics constructor), which writes into +0x20..+0x41
// before the final vtable at +0x20 is stored.
struct InstantiatedGoalLayout {
    void* Vtable_0;             // 0x00
    std::uint32_t Zero_08;      // 0x08 (dword store)
    std::uint32_t Pad_0c;
    void* Vtable_10;            // 0x10
    std::uintptr_t Zero_18;     // 0x18
    void* Vtable_20;            // 0x20
    std::uint8_t Pad_28[0x48 - 0x28];
    std::uintptr_t Zero_48[9];  // 0x48 .. 0x88
    std::uintptr_t Param_90;    // 0x90
};
static_assert(offsetof(InstantiatedGoalLayout, Vtable_10) == 0x10);
static_assert(offsetof(InstantiatedGoalLayout, Vtable_20) == 0x20);
static_assert(offsetof(InstantiatedGoalLayout, Zero_48) == 0x48);
static_assert(offsetof(InstantiatedGoalLayout, Param_90) == 0x90);
static_assert(sizeof(InstantiatedGoalLayout) == 0x98);

void* Construct_InstantiatedGoalClass(void* self, std::uintptr_t arg) {
    auto* object = static_cast<InstantiatedGoalLayout*>(self);
    engine::ai::Install_Goal_Reference_Base(self);  // RefCountClass (overwritten below)
    object->Zero_08 = 0;
    engine::ai::Install_Goal_Listener_Base(&object->Vtable_10);  // SignalListenerClass (overwritten below)
    object->Zero_18 = 0;
    leaf::Construct_AIDiagnostics_Object21(&object->Vtable_20);
    engine::ai::Install_Instantiated_Goal_Tables(self);
    for (std::uintptr_t& slot : object->Zero_48) {
        slot = 0;
    }
    object->Param_90 = arg;
    return self;
}
REIMPL_REPLACE(0x140691660, Construct_InstantiatedGoalClass);

// ---- Holder at +0x48 (used by 0x140692c80 and 0x140692d30) -----------------
// self->+0x48 points to a Ref48 whose first qword is the target object.
struct Ref48 {
    void* Target;
};

struct Holder48Object {
    std::uint8_t Pad0[0x48];
    Ref48* Ref_48;
    std::uint8_t Pad50[0x58 - 0x50];
    std::uintptr_t Key_58;
};
static_assert(offsetof(Holder48Object, Ref_48) == 0x48);
static_assert(offsetof(Holder48Object, Key_58) == 0x58);

// Original name unknown. Returns the c_str() of the std::string that the
// holder at +0x48 points to. For short strings (capacity <= 15) the original
// returns the address of the object's inline buffer, which c_str() also does.
const char* Holder48_String_CStr(void* self) {
    auto* object = static_cast<Holder48Object*>(self);
    auto* text = static_cast<std::string*>(object->Ref_48->Target);
    return text->c_str();
}
REIMPL_REPLACE(0x140692c80, Holder48_String_CStr);

// Original name unknown. Two objects "match" when both have a non-null +0x48
// holder, the qword at +0x58 is equal, and 0x1406b83c0 says their targets
// match. The original tests b before a.
bool Holder48_Payloads_Match(void* a, void* b) {
    if (b == nullptr) {
        return false;
    }
    auto* object_b = static_cast<Holder48Object*>(b);
    if (object_b->Ref_48 == nullptr) {
        return false;
    }
    auto* object_a = static_cast<Holder48Object*>(a);
    if (object_a->Ref_48 == nullptr) {
        return false;
    }
    if (object_a->Key_58 != object_b->Key_58) {
        return false;
    }
    return static_cast<bool>(leaf::Contains_Qword_KN(object_a->Ref_48->Target, reinterpret_cast<std::uint64_t>(object_b->Ref_48->Target)));
}
REIMPL_REPLACE(0x140692d30, Holder48_Payloads_Match);

// ---- 0x140693950 -----------------------------------------------------------
// Stores value clamped to [0, 1e18] at +0x54. The original uses maxss/minss
// operand order, so a NaN input is returned unchanged rather than clamped to 0
// or 1e18 (maxss returns the source when unordered; minss likewise).
struct Float54Object {
    std::uint8_t Pad0[0x54];
    float Value_54;
};
static_assert(offsetof(Float54Object, Value_54) == 0x54);

void Set_Float54_Clamped_0_To_1e18(void* self, float value) {
    // maxss xmm2(0), value: 0 if 0 > value, else value.
    const float lower = (0.0f > value) ? 0.0f : value;
    // minss xmm0(1e18), lower: 1e18 if 1e18 < lower, else lower.
    const float sentinel = Sentinel_1e18();
    static_cast<Float54Object*>(self)->Value_54 = (sentinel < lower) ? sentinel : lower;
}
REIMPL_REPLACE(0x140693950, Set_Float54_Clamped_0_To_1e18);

// ---- 0x140695420 -----------------------------------------------------------
// Stores value at +0x88 only when 0 <= value <= 1.0. The original uses
// comiss + ja, which jumps (skips) only when 0 > value or value > 1.0, so a NaN
// is stored (the source Ghidra output shows `<=` and disagrees on NaN).
struct Float88Object {
    std::uint8_t Pad0[0x88];
    float Value_88;
};
static_assert(offsetof(Float88Object, Value_88) == 0x88);

void Set_Float88_If_Unit_Range(void* self, float value) {
    if (0.0f > value || value > 1.0f) {
        return;
    }
    static_cast<Float88Object*>(self)->Value_88 = value;
}
REIMPL_REPLACE(0x140695420, Set_Float88_If_Unit_Range);

// ---- 0x1406956f0 -----------------------------------------------------------
// Stores the pointer at +0x28. Float at +0x40 is -1.0 when the pointer is
// non-null, otherwise the 1e18 sentinel.
struct Target28Object {
    std::uint8_t Pad0[0x28];
    void* Target_28;
    std::uint8_t Pad30[0x40 - 0x30];
    float Value_40;
};
static_assert(offsetof(Target28Object, Target_28) == 0x28);
static_assert(offsetof(Target28Object, Value_40) == 0x40);

void Set_Target28_And_Float40(void* self, void* target) {
    auto* object = static_cast<Target28Object*>(self);
    object->Target_28 = target;
    object->Value_40 = (target != nullptr) ? -1.0f : Sentinel_1e18();
}
REIMPL_REPLACE(0x1406956f0, Set_Target28_And_Float40);

// ---- 0x140695720 -----------------------------------------------------------
// Stores target (rdx) at +0x20, r8 at +0x30 and r9 at +0x38, then sets the int
// flag at +0x54: 1 when target is set and not blocked, else 0. Blocked means
// the target has a positive count at +0x86c and either a nonzero value at
// +0xf0c or 0x140370320(target, 0x5f, -1) returning true.
struct Target20Object {
    std::uint8_t Pad0[0x20];
    void* Target_20;
    std::uint8_t Pad28[0x30 - 0x28];
    std::uintptr_t Arg_30;
    std::uintptr_t Arg_38;
    std::uint8_t Pad40[0x54 - 0x40];
    std::int32_t Flag_54;
};
static_assert(offsetof(Target20Object, Target_20) == 0x20);
static_assert(offsetof(Target20Object, Arg_30) == 0x30);
static_assert(offsetof(Target20Object, Arg_38) == 0x38);
static_assert(offsetof(Target20Object, Flag_54) == 0x54);

struct TargetCounts {
    std::uint8_t Pad0[0x86c];
    std::int32_t Count_86c;
    std::uint8_t Pad870[0xf0c - 0x870];
    std::int32_t Value_f0c;
};
static_assert(offsetof(TargetCounts, Count_86c) == 0x86c);
static_assert(offsetof(TargetCounts, Value_f0c) == 0xf0c);

void Set_Target20_Args_And_Flag54(void* self, void* target, std::uintptr_t arg30, std::uintptr_t arg38) {
    auto* object = static_cast<Target20Object*>(self);
    object->Target_20 = target;
    object->Arg_30 = arg30;
    object->Arg_38 = arg38;
    if (target != nullptr) {
        auto* counts = static_cast<TargetCounts*>(target);
        if (counts->Count_86c > 0) {
            if (counts->Value_f0c != 0) {
                object->Flag_54 = 0;
                return;
            }
            if (leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(target), 0x5f, -1)) {
                object->Flag_54 = 0;
                return;
            }
        }
        object->Flag_54 = 1;
    }
}
REIMPL_REPLACE(0x140695720, Set_Target20_Args_And_Flag54);

// ---- 0x1406aacc0 / 0x1406ab920 -------------------------------------------
// Constructors of ActionDrivenHeroClashClass and MeleeHeroClashClass. Their base
// constructor 0x1407247c0 stores r8 at +0x8 and rdx at +0x10, so both are
// forwarded arguments of these routines.
struct ActionDrivenHeroClashLayout {
    void* Vtable_0;
    std::uintptr_t Base_Arg_8;
    std::uintptr_t Base_Arg_10;
    std::uintptr_t Zero_18[7];  // 0x18 .. 0x48
};
static_assert(offsetof(ActionDrivenHeroClashLayout, Zero_18) == 0x18);
static_assert(sizeof(ActionDrivenHeroClashLayout) == 0x50);

void* Construct_ActionDrivenHeroClashClass(void* self, std::uintptr_t rdx_arg, std::uintptr_t r8_arg) {
    leaf::Construct_HeroClashInterface_Pair(self, rdx_arg, r8_arg);
    auto* object = static_cast<ActionDrivenHeroClashLayout*>(self);
    reimpl::use_original_vtable(self, 0x1408bd978);
    for (std::uintptr_t& slot : object->Zero_18) {
        slot = 0;
    }
    return self;
}
REIMPL_REPLACE(0x1406aacc0, Construct_ActionDrivenHeroClashClass);

struct MeleeHeroClashLayout {
    void* Vtable_0;
    std::uintptr_t Base_Arg_8;
    std::uintptr_t Base_Arg_10;
    std::uintptr_t Zero_18[5];   // 0x18 .. 0x38
    std::uint32_t Zero_40;       // 0x40 (dword)
    std::uint32_t Pad44;
    std::uintptr_t Zero_48;      // 0x48
    std::uint8_t Zero_50;        // 0x50 (byte)
    std::uint8_t Pad51[7];
    std::uintptr_t Zero_58[13];  // 0x58 .. 0xb8
};
static_assert(offsetof(MeleeHeroClashLayout, Zero_18) == 0x18);
static_assert(offsetof(MeleeHeroClashLayout, Zero_40) == 0x40);
static_assert(offsetof(MeleeHeroClashLayout, Zero_48) == 0x48);
static_assert(offsetof(MeleeHeroClashLayout, Zero_50) == 0x50);
static_assert(offsetof(MeleeHeroClashLayout, Zero_58) == 0x58);
static_assert(sizeof(MeleeHeroClashLayout) == 0xc0);

void* Construct_MeleeHeroClashClass(void* self, std::uintptr_t rdx_arg, std::uintptr_t r8_arg) {
    leaf::Construct_HeroClashInterface_Pair(self, rdx_arg, r8_arg);
    auto* object = static_cast<MeleeHeroClashLayout*>(self);
    reimpl::use_original_vtable(self, 0x1408bd9f0);
    for (std::uintptr_t& slot : object->Zero_18) {
        slot = 0;
    }
    object->Zero_40 = 0;
    object->Zero_48 = 0;
    object->Zero_50 = 0;
    for (std::uintptr_t& slot : object->Zero_58) {
        slot = 0;
    }
    return self;
}
REIMPL_REPLACE(0x1406ab920, Construct_MeleeHeroClashClass);

// ---- 0x1406aeaf0 -----------------------------------------------------------
// Calls 0x1407d9080(self, rdx) (rdx is forwarded), then stores the third
// argument (r8d, saved in edi before the call) as a dword at +0x30.
struct Field30Object {
    std::uint8_t Pad0[0x30];
    std::uint32_t Value_30;
};
static_assert(offsetof(Field30Object, Value_30) == 0x30);

void Set_Field30_After_Base_Call(void* self, std::uintptr_t rdx_arg, std::uint32_t value) {
    leaf::Set_Ref_Field_28(self, reinterpret_cast<void*>(rdx_arg));
    static_cast<Field30Object*>(self)->Value_30 = value;
}
REIMPL_REPLACE(0x1406aeaf0, Set_Field30_After_Base_Call);

// ---- 0x1406af3e0 -----------------------------------------------------------
// If the byte at +0x41 is nonzero, calls 0x1406aebf0 first, then returns the
// byte at +0x40 (movzx, so the result is a zero-extended 32-bit value).
struct Byte40Object {
    std::uint8_t Pad0[0x40];
    std::uint8_t Value_40;
    std::uint8_t Flag_41;
};
static_assert(offsetof(Byte40Object, Value_40) == 0x40);
static_assert(offsetof(Byte40Object, Flag_41) == 0x41);

std::uint32_t Get_Byte40_After_Optional_Refresh(void* self) {
    auto* object = static_cast<Byte40Object*>(self);
    if (object->Flag_41 != 0) {
        leaf::Resolve_Movement_Hop_ZR(self);
    }
    return object->Value_40;
}
REIMPL_REPLACE(0x1406af3e0, Get_Byte40_After_Optional_Refresh);

// ---- 0x1406b4100 -----------------------------------------------------------
// Strict axis-aligned overlap of two (x, y, w, h) float rectangles. Each of the
// four comparisons is "sum > other edge" as comiss/ja-style jbe skips do, so a
// NaN in any term makes the result false.
bool Rectangles_Overlap_Strict(const float* a, const float* b) {
    return (b[0] + b[2]) > a[0] && (b[1] + b[3]) > a[1] && (a[0] + a[2]) > b[0] &&
           (a[1] + a[3]) > b[1];
}
REIMPL_REPLACE(0x1406b4100, Rectangles_Overlap_Strict);

// ---- 0x1406b47a0 -----------------------------------------------------------
// Normalizes the 2-float vector in place using sqrtf (0x140776d48). The
// division is done in double (divsd) and rounded back to float. A zero length
// is skipped; a NaN length (unordered ucomisd) is divided by.
void Normalize_Vec2_In_Place(float* v) {
    const float length = foundation::Square_Root(v[0] * v[0] + v[1] * v[1]);
    const double divisor = static_cast<double>(length);
    if (divisor != 0.0) {
        v[0] = static_cast<float>(static_cast<double>(v[0]) / divisor);
        v[1] = static_cast<float>(static_cast<double>(v[1]) / divisor);
    }
}
REIMPL_REPLACE(0x1406b47a0, Normalize_Vec2_In_Place);

// ---- 0x1406a9cd0 -----------------------------------------------------------
// Resizes a vector of 8-byte elements (begin, end, capacity end) to n elements.
// Shrinking moves end. Growing past capacity calls 0x1406a8d80 with a 32-byte
// scratch buffer; otherwise the new elements are zeroed.
struct QwordVector {
    std::uintptr_t* Begin;
    std::uintptr_t* End;
    std::uintptr_t* Capacity_End;
};
static_assert(offsetof(QwordVector, End) == 0x8);
static_assert(offsetof(QwordVector, Capacity_End) == 0x10);

void Qword_Vector_Resize_Zero_Fill(QwordVector* vector, std::uintptr_t count) {
    const std::uintptr_t size = static_cast<std::uintptr_t>(vector->End - vector->Begin);
    if (count < size) {
        vector->End = vector->Begin + count;
        return;
    }
    if (size < count) {
        const std::uintptr_t capacity = static_cast<std::uintptr_t>(vector->Capacity_End - vector->Begin);
        if (capacity < count) {
            leaf::Grow_Zero_Pairs_SV(static_cast<void*>(vector), count);  // r8 is not read
            return;
        }
        for (std::uintptr_t i = size; i < count; ++i) {
            *vector->End = 0;
            ++vector->End;
        }
    }
}
REIMPL_REPLACE(0x1406a9cd0, Qword_Vector_Resize_Zero_Fill);

// ---- 0x1406953c0 -----------------------------------------------------------
// Stores the float argument at +0x58. If the int at +0x80 is negative, it is
// recomputed as Round(float(G) * f) where G is the int global at 0x140b0a340 and
// f = 0x140694b30(self) (a float getter that reads only self). When the pointer
// global at 0x140b15418 is non-null, its int at +0x10 is added to the result.
struct Float58Int80Object {
    std::uint8_t Pad0[0x58];
    float Value_58;
    std::uint8_t Pad5c[0x80 - 0x5c];
    std::int32_t Value_80;
};
static_assert(offsetof(Float58Int80Object, Value_58) == 0x58);
static_assert(offsetof(Float58Int80Object, Value_80) == 0x80);

struct IntAt10Object {
    std::uint8_t Pad0[0x10];
    std::int32_t Value_10;
};
static_assert(offsetof(IntAt10Object, Value_10) == 0x10);

void Set_Float58_Then_Recompute_Int80(void* self, float value) {
    auto* object = static_cast<Float58Int80Object*>(self);
    object->Value_58 = value;
    if (object->Value_80 < 0) {
        const float fraction = leaf::Scaled_Reduction_Min_One(self);
        const std::int32_t scale = *engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
        const std::int32_t rounded = leaf::Round_Float_To_Int(static_cast<float>(scale) * fraction);
        void* extra = *engine::modes::Manager_Field<void*,0x38>();
        if (extra == nullptr) {
            object->Value_80 = rounded;
            return;
        }
        object->Value_80 = rounded + static_cast<IntAt10Object*>(extra)->Value_10;
    }
}
REIMPL_REPLACE(0x1406953c0, Set_Float58_Then_Recompute_Int80);

}  // namespace
namespace leaf { void Set_Field30_After_Base_Call_Entry(void* self, std::uintptr_t rdx_arg, std::uint32_t value) { ::Set_Field30_After_Base_Call(self, rdx_arg, value); } }  // 0x1406aeaf0
namespace leaf { void Normalize_Vec2_In_Place_DC_Entry(void* value) { ::Normalize_Vec2_In_Place(static_cast<float*>(value)); } } // 0x1406b47a0
namespace leaf {
void Set_Float54_Clamped_DC(void* self, float value) { ::Set_Float54_Clamped_0_To_1e18(self, value); }
void* Construct_Space_Free_Store_DC(void* self, void* owner) { return ::Construct_SpaceFreeStoreClass(self, reinterpret_cast<std::uintptr_t>(owner)); }
void* Construct_Land_Free_Store_DC(void* self, void* owner) { return ::Construct_LandFreeStoreClass(self, reinterpret_cast<std::uintptr_t>(owner)); }
}
