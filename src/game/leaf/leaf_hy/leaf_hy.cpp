#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_hy/leaf_api_hy.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/budget_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group hy: small original routines with no direct callers (see
// CALLBACK_ROUND.txt). Almost all of them are entries of the perceptual
// evaluator table: (object, unused rdx, double* out) -> bool, where true means
// the routine stored a value in *out. Original names are unknown for all of
// them; the names describe what each routine computes. Routines whose callee
// cannot be called directly are listed in REPORT.txt, not written here.

#include "game/lua/script/blocking_status.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"

// Recovered elsewhere: 0x1406927d0 (leaf_au.cpp) and 0x1403976f0 (leaf_k.cpp,
// external linkage at file scope). Declared here so they can be called directly.
namespace leaf {
std::uint64_t Forward_Target_80_To_0x140612d60(void* self);
}  // namespace leaf
namespace leaf {
float Clamped_Ratio_Of_Child_Value_Entry(void* self);  // 0x1403976f0 (leaf_k)
}  // namespace leaf

namespace {

// Constants and globals. Literal constants come from .rdata; anything in
// writable data is read at run time.
constexpr std::uintptr_t kInt_0a320 = 0x140b0a320;     // int32 global A
constexpr std::uintptr_t kInt_0a340 = 0x140b0a340;     // int32 global B
constexpr std::uintptr_t kFloat_0a344 = 0x140b0a344;   // float global C
constexpr std::uintptr_t kInt_168c8 = 0x10c8;     // int32 global
constexpr std::uintptr_t kInt_43e00 = 0x140a43e00;     // int32 flag (routine G)
constexpr std::uintptr_t kInt_43db8 = 0x140a43db8;     // int32 flag (routine H)
constexpr std::uintptr_t kInt_43dfc = 0x140a43dfc;     // int32 flag (routine I)
constexpr std::uintptr_t kString_8bea80 = 0x1408bea80; // report format string

// .rdata constants: 1.0 (double) at 0x140854f30, 1.0f at 0x1407ffaf8, and the
// default double 0x14085b8c0 (bits 0x43abc16d60000000).
constexpr double kDouble_One = 1.0;
constexpr float kFloat_One = 1.0f;
constexpr double kDouble_Default = 999999984306749440.0;

// Two's complement 32-bit subtraction, as sub eax, edx does.
std::int32_t Wrap_Sub(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

// ---- Object layouts (only the fields these routines touch) -----------------

struct Subject;
struct Sub_A8;
struct Sub_B8;
struct Subject_298;

// The evaluator; its +0x98 pointer is the subject object.
struct Evaluator_Holder {
    std::uint8_t pad_0000[0x98];
    Subject* subject_98;
};
static_assert(offsetof(Evaluator_Holder, subject_98) == 0x98);

// The subject object (pointed to by the evaluator's +0x98).
struct Subject {
    std::uint8_t pad_0000[0x4c];
    std::int32_t field_4c;
    std::uint8_t pad_0050[0xa8 - 0x50];
    Sub_A8* field_a8;
    std::uint8_t pad_00b0[0xb8 - 0xb0];
    Sub_B8* field_b8;
    std::uint8_t pad_00c0[0x298 - 0xc0];
    Subject_298* field_298;
    std::uint8_t pad_02a0[0x35b - 0x2a0];
    std::uint8_t flag_35b;
    std::uint8_t pad_035c[0x36e - 0x35c];
    std::uint8_t flag_36e;
};
static_assert(offsetof(Subject, field_4c) == 0x4c);
static_assert(offsetof(Subject, field_a8) == 0xa8);
static_assert(offsetof(Subject, field_b8) == 0xb8);
static_assert(offsetof(Subject, field_298) == 0x298);
static_assert(offsetof(Subject, flag_35b) == 0x35b);
static_assert(offsetof(Subject, flag_36e) == 0x36e);

struct Sub_A8 {
    std::uint8_t pad_0000[0xd0];
    std::uint8_t flag_d0;
};
static_assert(offsetof(Sub_A8, flag_d0) == 0xd0);

struct Sub_B8 {
    std::uint8_t pad_0000[0x2f0];
    std::int32_t field_2f0;
};
static_assert(offsetof(Sub_B8, field_2f0) == 0x2f0);

// Object at subject+0x298.
struct Subject_298 {
    std::uint8_t pad_0000[0xba];
    std::uint8_t flag_ba;
    std::uint8_t pad_00bb[0x1fb0 - 0xbb];
    float field_1fb0;
};
static_assert(offsetof(Subject_298, flag_ba) == 0xba);
static_assert(offsetof(Subject_298, field_1fb0) == 0x1fb0);

// Subobject returned by statics::Field_Subobject_Or_Null<0xb8, 0xd8>
// (the subject's +0xb8 pointer plus 0xd8).
struct Subobject_D8 {
    std::uint8_t pad_0000[0x10];
    std::int32_t field_10;
};
static_assert(offsetof(Subobject_D8, field_10) == 0x10);

// The evaluator itself, for the routines that read its fields directly.
struct Evaluator_Fields {
    std::uint8_t pad_0000[0xa8];
    std::int32_t field_a8;
    std::int32_t field_ac;
    std::int32_t field_b0;
    std::int32_t field_b4;
    std::uint8_t pad_00b8[0xd8 - 0xb8];
    std::int32_t field_d8;
    std::int32_t field_dc;
    std::int32_t field_e0;
};
static_assert(offsetof(Evaluator_Fields, field_a8) == 0xa8);
static_assert(offsetof(Evaluator_Fields, field_b4) == 0xb4);
static_assert(offsetof(Evaluator_Fields, field_d8) == 0xd8);
static_assert(offsetof(Evaluator_Fields, field_e0) == 0xe0);

// The global context object at the pointer in global kPtr_15418.
struct Global_Context {
    std::uint8_t pad_0000[0x10];
    std::int32_t field_10;
    std::uint8_t pad_0014[0x30 - 0x14];
    void* field_30;
};
static_assert(offsetof(Global_Context, field_10) == 0x10);
static_assert(offsetof(Global_Context, field_30) == 0x30);

struct Context_Target {
    std::uint8_t pad_0000[0x1c];
    std::int32_t field_1c;
};
static_assert(offsetof(Context_Target, field_1c) == 0x1c);

// ---- 0x14065e800 ------------------------------------------------------------
// Original name unknown. Needs a non-null subject. Value = global int
// (0x140b168c8) minus the int at +0x10 of the subobject given by
// Field_Subobject_Or_Null<0xb8, 0xd8>(subject); returned as a double. The
// subobject is read without a null check, as the original does.
bool Global_Minus_Subobject_D8_Value(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    auto* sub = static_cast<Subobject_D8*>(statics::Field_Subobject_Or_Null<0xb8, 0xd8>(subject));
    const std::int32_t global = *engine::config::Game_Constants_Offset<std::int32_t>(kInt_168c8);
    *out = static_cast<double>(Wrap_Sub(global, sub->field_10));
    return true;
}
REIMPL_REPLACE(0x14065e800, Global_Minus_Subobject_D8_Value);

// ---- 0x14065e9f0 ------------------------------------------------------------
// Original name unknown. Needs a non-null subject; the byte at subject+0x298
// +0xba selects 1.0 (non-zero) or 0.0.
bool Subject_298_Flag_To_Unit(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    const Subject_298* nested = static_cast<Subject*>(subject)->field_298;
    *out = nested->flag_ba == 0 ? 0.0 : kDouble_One;
    return true;
}
REIMPL_REPLACE(0x14065e9f0, Subject_298_Flag_To_Unit);

// ---- 0x14065f0c0, 0x14065f160, 0x14065f1b0 ---------------------------------
// Scaled difference of an evaluator int field: when the field is negative the
// result is the fixed default; otherwise (global int A - field) times the
// float global C, computed as doubles.
bool Scaled_Difference_Of_Field(std::int32_t field, double* out) {
    if (field < 0) {
        *out = kDouble_Default;
        return true;
    }
    const std::int32_t diff = Wrap_Sub(*engine::simulation::Synchronizer_Field<std::int32_t,0>(), field);
    const double scale = static_cast<double>(*engine::simulation::Synchronizer_Field<float,0x24>());
    *out = static_cast<double>(diff) * scale;
    return true;
}

// Original name unknown (field +0xe0).
bool Scaled_Difference_Field_E0(void* self, std::uintptr_t, double* out) {
    return Scaled_Difference_Of_Field(static_cast<Evaluator_Fields*>(self)->field_e0, out);
}
REIMPL_REPLACE(0x14065f0c0, Scaled_Difference_Field_E0);

// Original name unknown (field +0xdc).
bool Scaled_Difference_Field_DC(void* self, std::uintptr_t, double* out) {
    return Scaled_Difference_Of_Field(static_cast<Evaluator_Fields*>(self)->field_dc, out);
}
REIMPL_REPLACE(0x14065f160, Scaled_Difference_Field_DC);

// Original name unknown (field +0xd8).
bool Scaled_Difference_Field_D8(void* self, std::uintptr_t, double* out) {
    return Scaled_Difference_Of_Field(static_cast<Evaluator_Fields*>(self)->field_d8, out);
}
REIMPL_REPLACE(0x14065f1b0, Scaled_Difference_Field_D8);

// ---- 0x14065f110 ------------------------------------------------------------
// Original name unknown. Needs a non-null subject and a non-null subject+0xb8
// object. Difference = (global context int +0x10, or 0 when the global context
// pointer is null) minus the int at +0x2f0 of the +0xb8 object. The difference
// is converted to float through rax, where the 32-bit result is zero-extended,
// so a negative difference converts as its unsigned 32-bit value. The float is
// multiplied by the float global C and widened to double.
bool Scaled_Float_Difference_Field_2F0(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    Sub_B8* owned = static_cast<Subject*>(subject)->field_b8;
    if (owned == nullptr) {
        return false;
    }
    const auto* context = *engine::modes::Manager_Field<Global_Context*,0x38>();
    const std::int32_t base = context != nullptr ? context->field_10 : 0;
    const std::int32_t diff = Wrap_Sub(base, owned->field_2f0);
    const auto zero_extended = static_cast<std::int64_t>(static_cast<std::uint32_t>(diff));
    const float product = static_cast<float>(zero_extended) * *engine::simulation::Synchronizer_Field<float,0x24>();
    *out = static_cast<double>(product);
    return true;
}
REIMPL_REPLACE(0x14065f110, Scaled_Float_Difference_Field_2F0);

// ---- 0x1406689f0, 0x140668a30, 0x140668a70 ----------------------------------
// Original names unknown. Calls 0x140668490 (self, rdx, out, flag) and, when it
// returns true and the value at *out is above 1.0, stores 1.0 there. The flag
// is an int32 global read before the call. The callee's result is returned.
bool Clamp_Callback_To_One(void* self, std::uintptr_t rdx, double* out, std::int32_t flag) {
    const bool ok = static_cast<bool>(leaf::Count_Eligible_Evaluations_WH(self, reinterpret_cast<void*>(rdx), out, static_cast<std::uint32_t>(flag)));
    if (ok && *out > kDouble_One) {
        *out = kDouble_One;
    }
    return ok;
}

bool Clamp_Callback_To_One_Flag_43E00(void* self, std::uintptr_t rdx, double* out) {
    return Clamp_Callback_To_One(self, rdx, out, *reinterpret_cast<std::int32_t*>(&engine::ai::Perception_Token_Slot(kInt_43e00)));
}
REIMPL_REPLACE(0x1406689f0, Clamp_Callback_To_One_Flag_43E00);

bool Clamp_Callback_To_One_Flag_43DB8(void* self, std::uintptr_t rdx, double* out) {
    return Clamp_Callback_To_One(self, rdx, out, *reinterpret_cast<std::int32_t*>(&engine::ai::Perception_Token_Slot(kInt_43db8)));
}
REIMPL_REPLACE(0x140668a30, Clamp_Callback_To_One_Flag_43DB8);

bool Clamp_Callback_To_One_Flag_43DFC(void* self, std::uintptr_t rdx, double* out) {
    return Clamp_Callback_To_One(self, rdx, out, *reinterpret_cast<std::int32_t*>(&engine::ai::Perception_Token_Slot(kInt_43dfc)));
}
REIMPL_REPLACE(0x140668a70, Clamp_Callback_To_One_Flag_43DFC);

// ---- 0x14066b860, 0x14066b8b0, 0x14066b900, 0x14066b950 ---------------------
// Original names unknown. Ratio (global A minus the field) / global B, as
// doubles; a field equal to -1 gives the fixed default.
bool Global_Span_Ratio(std::int32_t field, double* out) {
    if (field == -1) {
        *out = kDouble_Default;
        return true;
    }
    const std::int32_t diff = Wrap_Sub(*engine::simulation::Synchronizer_Field<std::int32_t,0>(), field);
    *out = static_cast<double>(diff) / static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    return true;
}

bool Global_Span_Ratio_Field_B4(void* self, std::uintptr_t, double* out) {
    return Global_Span_Ratio(static_cast<Evaluator_Fields*>(self)->field_b4, out);
}
REIMPL_REPLACE(0x14066b860, Global_Span_Ratio_Field_B4);

bool Global_Span_Ratio_Field_AC(void* self, std::uintptr_t, double* out) {
    return Global_Span_Ratio(static_cast<Evaluator_Fields*>(self)->field_ac, out);
}
REIMPL_REPLACE(0x14066b8b0, Global_Span_Ratio_Field_AC);

bool Global_Span_Ratio_Field_B0(void* self, std::uintptr_t, double* out) {
    return Global_Span_Ratio(static_cast<Evaluator_Fields*>(self)->field_b0, out);
}
REIMPL_REPLACE(0x14066b900, Global_Span_Ratio_Field_B0);

bool Global_Span_Ratio_Field_A8(void* self, std::uintptr_t, double* out) {
    return Global_Span_Ratio(static_cast<Evaluator_Fields*>(self)->field_a8, out);
}
REIMPL_REPLACE(0x14066b950, Global_Span_Ratio_Field_A8);

// ---- 0x140698f30 ------------------------------------------------------------
// Original name unknown (factory). Allocates 0x30 bytes, runs the base
// constructor 0x1407d8d80, installs the vtable of ForeverBlockStatus
// (0x1408b7958, RTTI name checked) and stores the argument at +0x20. Returns
// the object.
struct Forever_Block_Status {
    std::uint8_t pad_0000[0x20];
    std::int32_t field_20;
};
static_assert(offsetof(Forever_Block_Status, field_20) == 0x20);

Forever_Block_Status* Create_Forever_Block_Status(std::int32_t value) {
    return static_cast<Forever_Block_Status*>(engine::lua::New_Blocking_Status(static_cast<std::uint32_t>(value),true));
}
REIMPL_REPLACE(0x140698f30, Create_Forever_Block_Status);

// ---- 0x1406bcdb0 ------------------------------------------------------------
// Original name unknown (factory). Allocates 0x30 bytes and passes the object
// to 0x1406bc8b0 with rdx = 0. The value is then stored at +0x20 of the
// pointer that call returns, which is what the original does, and that pointer
// is returned.
struct Value_Holder_20 {
    std::uint8_t pad_0000[0x20];
    std::int32_t field_20;
};
static_assert(offsetof(Value_Holder_20, field_20) == 0x20);

void* Create_Object_With_Value_20(std::int32_t value) {
    return engine::lua::New_Budget_Wrapper(value);
}
REIMPL_REPLACE(0x1406bcdb0, Create_Object_With_Value_20);

// ---- 0x1406bcfb0 ------------------------------------------------------------
// Original name unknown (BudgetWrapper::Flush_Unallocated_Resources). The third
// argument is a vector-like object (begin at +0x10, end at +0x18, 8-byte
// elements). A non-empty vector calls the report function 0x140248190 with the
// format "...Invalid number of parameters: %d should be 0." and the element
// count; the rdx argument is passed as both the first and the fourth argument,
// as the original does. An empty vector forwards self->+0x28->+0x88 to
// leaf::Forward_Target_80_To_0x140612d60. Always returns 0.
struct Count_Vector {
    std::uint8_t pad_0000[0x10];
    std::uint8_t* first_10;
    std::uint8_t* last_18;
};
static_assert(offsetof(Count_Vector, last_18) == 0x18);

struct Flush_Owner_28 {
    std::uint8_t pad_0000[0x28];
    std::uint8_t* field_28;
};
static_assert(offsetof(Flush_Owner_28, field_28) == 0x28);

struct Flush_Target_88 {
    std::uint8_t pad_0000[0x88];
    std::uint8_t* field_88;
};
static_assert(offsetof(Flush_Target_88, field_88) == 0x88);

std::uint32_t Report_Count_Or_Forward_Target(void* self, std::uintptr_t rdx, void* elements) {
    auto* vector = static_cast<Count_Vector*>(elements);
    const auto count = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vector->last_18) -
                                                 reinterpret_cast<std::uintptr_t>(vector->first_10)) >> 3;
    if (count != 0) {
        leaf::Script_Error_VR(reinterpret_cast<void*>(rdx), reimpl::at<const char>(kString_8bea80),
                           static_cast<std::uint64_t>(count), rdx);
        return 0;
    }
    auto* owner = reinterpret_cast<Flush_Owner_28*>(static_cast<std::uint8_t*>(self));
    auto* target = reinterpret_cast<Flush_Target_88*>(owner->field_28);
    leaf::Forward_Target_80_To_0x140612d60(target->field_88);
    return 0;
}
REIMPL_REPLACE(0x1406bcfb0, Report_Count_Or_Forward_Target);

// ---- 0x1406d2860 ------------------------------------------------------------
// Original name unknown. Needs a non-null subject. Value is 1.0 when the
// subject's +0xa8 pointer is null or the byte at its +0xd0 is non-zero, and
// 0.0 otherwise.
bool Sub_A8_Flag_D0_To_One_Or_Zero(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    const Sub_A8* sub = static_cast<Subject*>(subject)->field_a8;
    if (sub == nullptr || sub->flag_d0 != 0) {
        *out = static_cast<double>(kFloat_One);
    } else {
        *out = 0.0;
    }
    return true;
}
REIMPL_REPLACE(0x1406d2860, Sub_A8_Flag_D0_To_One_Or_Zero);

// ---- 0x1406d7170 ------------------------------------------------------------
// Original name unknown. Needs a non-null subject. When the byte at +0x36e is
// 0xff the value is 0.0; otherwise the float at subject+0x298 +0x1fb0.
bool Subject_36E_Ff_Gives_Zero_Else_1FB0(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    auto* typed = static_cast<Subject*>(subject);
    if (typed->flag_36e == 0xff) {
        *out = 0.0;
        return true;
    }
    *out = static_cast<double>(typed->field_298->field_1fb0);
    return true;
}
REIMPL_REPLACE(0x1406d7170, Subject_36E_Ff_Gives_Zero_Else_1FB0);

// ---- 0x1406d71b0 ------------------------------------------------------------
// Original name unknown. Needs a non-null subject. Byte +0x36e of 0xff gives
// 0.0, anything else gives 1.0.
bool Subject_36E_Ff_Gives_Zero_Else_One(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    *out = static_cast<Subject*>(subject)->flag_36e == 0xff ? 0.0 : static_cast<double>(kFloat_One);
    return true;
}
REIMPL_REPLACE(0x1406d71b0, Subject_36E_Ff_Gives_Zero_Else_One);

// ---- 0x1406e1fb0 ------------------------------------------------------------
// Original name unknown. Ignores its object. Reads the flags byte at global
// 0x140b154bc: bit 0x20 clear gives 1.0; bit 0x20 set and bit 0x10 clear gives
// 0.0; both set gives 1.0f. Always returns true.
bool Global_Flags_To_Unit_Value(void*, std::uintptr_t, double* out) {
    const std::uint8_t flags = *engine::modes::Manager_Field<std::uint8_t,0xdc>();
    if ((flags & 0x20) == 0) {
        *out = kDouble_One;
    } else if ((flags & 0x10) == 0) {
        *out = 0.0;
    } else {
        *out = static_cast<double>(kFloat_One);
    }
    return true;
}
REIMPL_REPLACE(0x1406e1fb0, Global_Flags_To_Unit_Value);

// ---- 0x1407337f0 ------------------------------------------------------------
// Original name unknown. Without a subject, stores 0.0 and returns false. Else
// stores (double) of 0x140396df0(subject) (a float) and returns true.
bool Float_Callback_0x140396df0_Of_Subject(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        *out = 0.0;
        return false;
    }
    const float value = static_cast<float>(leaf::Get_Speed_Fraction_RN(subject));
    *out = static_cast<double>(value);
    return true;
}
REIMPL_REPLACE(0x1407337f0, Float_Callback_0x140396df0_Of_Subject);

// ---- 0x140733830 -----------------------------------------------------------
// Original name unknown. Needs a non-null subject. Byte +0x35b of 0xff gives
// 0.0, anything else gives 1.0.
bool Subject_35B_Ff_Gives_Zero_Else_One(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    *out = static_cast<Subject*>(subject)->flag_35b == 0xff ? 0.0 : static_cast<double>(kFloat_One);
    return true;
}
REIMPL_REPLACE(0x140733830, Subject_35B_Ff_Gives_Zero_Else_One);

// ---- 0x140733920 -----------------------------------------------------------
// Original name unknown. Without a subject, stores 0.0 and returns false. Else
// stores (double) of Clamped_Ratio_Of_Child_Value(subject) (0x1403976f0).
bool Clamped_Ratio_Child_Of_Subject(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        *out = 0.0;
        return false;
    }
    const float value = leaf::Clamped_Ratio_Of_Child_Value_Entry(subject);
    *out = static_cast<double>(value);
    return true;
}
REIMPL_REPLACE(0x140733920, Clamped_Ratio_Child_Of_Subject);

// ---- 0x140735ea0 -----------------------------------------------------------
// Original name unknown. Without a subject, returns false and leaves *out
// alone. Otherwise stores 0.0 and returns true; the value becomes 1.0 when the
// subject's int at +0x4c equals the int at +0x1c of the global context's +0x30
// target (the context is read without a null check, as in the original). A
// null +0x30 pointer also leaves 0.0.
bool Subject_4C_Matches_Global_Target(void* self, std::uintptr_t, double* out) {
    auto* subject = static_cast<Evaluator_Holder*>(self)->subject_98;
    if (subject == nullptr) {
        return false;
    }
    *out = 0.0;
    const auto* context = *engine::modes::Manager_Field<Global_Context*,0x38>();
    auto* target = static_cast<Context_Target*>(context->field_30);
    if (target == nullptr) {
        return true;
    }
    if (static_cast<Subject*>(subject)->field_4c == target->field_1c) {
        *out = kDouble_One;
    }
    return true;
}
REIMPL_REPLACE(0x140735ea0, Subject_4C_Matches_Global_Target);

}  // namespace

std::uintptr_t engine::lua::Flush_Budget_Unallocated(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return Report_Count_Or_Forward_Target(p,s,reinterpret_cast<void*>(a));}
namespace leaf {bool Player_Subject_Matches_Target_HY(void* p,void* in,double* out){return ::Subject_4C_Matches_Global_Target(p,reinterpret_cast<std::uintptr_t>(in),out);}}
namespace leaf { bool Game_Mode_Flags_HY(void* p,void* in,double* out) { return ::Global_Flags_To_Unit_Value(p,reinterpret_cast<std::uintptr_t>(in),out); } }
namespace leaf {bool Tactical_Unit_Child_Ratio_HY(void* p,void* in,double* out){return ::Clamped_Ratio_Child_Of_Subject(p,reinterpret_cast<std::uintptr_t>(in),out);}}
namespace leaf {bool Tactical_Unit_Speed_HY(void* p,void* in,double* out){return ::Float_Callback_0x140396df0_Of_Subject(p,reinterpret_cast<std::uintptr_t>(in),out);}}
namespace leaf {bool Tactical_Unit_Flag_HY(void* p,void* in,double* out){return ::Subject_35B_Ff_Gives_Zero_Else_One(p,reinterpret_cast<std::uintptr_t>(in),out);}}
namespace leaf {bool Ship_Subobject_Flag_HY(void* p,void* in,double* out){return ::Sub_A8_Flag_D0_To_One_Or_Zero(p,reinterpret_cast<std::uintptr_t>(in),out);}}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e800(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Global_Minus_Subobject_D8_Value(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e9f0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Subject_298_Flag_To_Unit(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65f0c0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Scaled_Difference_Field_E0(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65f160(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Scaled_Difference_Field_DC(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65f1b0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Scaled_Difference_Field_D8(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65f110(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Scaled_Float_Difference_Field_2F0(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_6689f0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Clamp_Callback_To_One_Flag_43E00(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_668a30(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Clamp_Callback_To_One_Flag_43DB8(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_668a70(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Clamp_Callback_To_One_Flag_43DFC(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66b860(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Global_Span_Ratio_Field_B4(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66b8b0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Global_Span_Ratio_Field_AC(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66b900(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Global_Span_Ratio_Field_B0(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66b950(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(::Global_Span_Ratio_Field_A8(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out)))!=0;}
}
