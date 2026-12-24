#include "game/behaviors/locomotor_runtime.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/diagnostics.hpp"
// Leaf group jd: ready-retry routines whose callees are all recovered (or CRT).
// Original names are unknown for these; the names describe the behaviour. See
// REPORT.txt for the addresses left unregistered and why.

#include "core/hook.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// ---- Shared layout: MSVC std::map/_Tree node -----------------------------------
// left +0, parent +8, right +0x10, color +0x18, isnil +0x19, key +0x20 (int32),
// mapped pointer +0x28. The header node is the sentinel; header->parent is the root.
struct Mapped_Record_JD {
    std::uint8_t Pad_00[0x30];
    std::int32_t Value_30;
};
static_assert(offsetof(Mapped_Record_JD, Value_30) == 0x30);

struct Tree_Node_JD {
    Tree_Node_JD* Left_00;
    Tree_Node_JD* Parent_08;
    Tree_Node_JD* Right_10;
    std::uint8_t Color_18;
    std::uint8_t IsNil_19;
    std::uint8_t Pad_1a[0x20 - 0x1a];
    std::int32_t Key_20;
    Mapped_Record_JD* Value_28;
};
static_assert(offsetof(Tree_Node_JD, IsNil_19) == 0x19);
static_assert(offsetof(Tree_Node_JD, Key_20) == 0x20);
static_assert(offsetof(Tree_Node_JD, Value_28) == 0x28);

// Lower bound of `key` in the tree below `header` (MSVC _Tree algorithm): the first
// node whose key is not less than `key`, or the header when there is none.
Tree_Node_JD* Lower_Bound_JD(Tree_Node_JD* header, std::int32_t key) {
    Tree_Node_JD* candidate = header;
    Tree_Node_JD* node = header->Parent_08;
    while (node->IsNil_19 == 0) {
        if (node->Key_20 >= key) {
            candidate = node;
            node = node->Left_00;
        } else {
            node = node->Right_10;
        }
    }
    return candidate;
}

// ---- 0x1404ec620: set the dword of the record whose key equals the object's key -----
// rcx is a holder whose first qword is the tree header; rdx is an object with the key
// dword at +0x50 and a record pointer at +0x298 whose byte +0x88 must be non-zero. The
// lower bound of the key is looked up; when its key equals the key and it is not the
// header, the mapped record gets the dword r9d at +0x30. r8 is overwritten (header)
// before it is read, so it is only a placeholder parameter. Returns nothing.
struct Tree_Holder_JD {
    Tree_Node_JD* Header_00;
};

struct Flag_Owner_JD {
    std::uint8_t Pad_00[0x88];
    std::uint8_t Flag_88;
};
static_assert(offsetof(Flag_Owner_JD, Flag_88) == 0x88);

struct Keyed_Object_JD {
    std::uint8_t Pad_00[0x50];
    std::int32_t Key_50;
    std::uint8_t Pad_54[0x298 - 0x54];
    Flag_Owner_JD* Owner_298;
};
static_assert(offsetof(Keyed_Object_JD, Key_50) == 0x50);
static_assert(offsetof(Keyed_Object_JD, Owner_298) == 0x298);

void Keyed_Tree_Set_Mapped_Dword_JD(void* holder_arg, void* object_arg, void* /*r8: overwritten before use*/,
                                    std::int32_t value) {
    if (object_arg == nullptr) return;
    auto* object = static_cast<Keyed_Object_JD*>(object_arg);
    if (object->Owner_298->Flag_88 == 0) return;
    Tree_Node_JD* header = static_cast<Tree_Holder_JD*>(holder_arg)->Header_00;
    const std::int32_t key = object->Key_50;
    Tree_Node_JD* candidate = Lower_Bound_JD(header, key);
    if (candidate->IsNil_19 != 0) return;
    if (key < candidate->Key_20) return;
    if (candidate == header) return;
    candidate->Value_28->Value_30 = value;
}
REIMPL_REPLACE(0x1404ec620, Keyed_Tree_Set_Mapped_Dword_JD);

// ---- 0x1405dac50: store the mapped pointer of a key into +0xe8 ------------------
// The object keeps the tree header at +0xd8 and receives the result at +0xe8. The
// result is cleared first. If the lower bound of the key equals it (and is not the
// header), +0xe8 gets that record's mapped pointer. Otherwise a non-zero key is
// retried once with key 0. Callers read +0xe8 afterwards, not rax.
struct Tree_Result_Object_JD {
    std::uint8_t Pad_00[0xd8];
    Tree_Node_JD* Header_d8;
    std::uint8_t Pad_e0[0xe8 - 0xe0];
    void* Result_e8;
};
static_assert(offsetof(Tree_Result_Object_JD, Header_d8) == 0xd8);
static_assert(offsetof(Tree_Result_Object_JD, Result_e8) == 0xe8);

void Tree_Lookup_Store_Mapped_JD(void* self_arg, std::int32_t key) {
    auto* self = static_cast<Tree_Result_Object_JD*>(self_arg);
    self->Result_e8 = nullptr;
    std::int32_t search_key = key;
    for (;;) {
        Tree_Node_JD* header = self->Header_d8;
        Tree_Node_JD* candidate = Lower_Bound_JD(header, search_key);
        if (candidate->IsNil_19 == 0 && !(search_key < candidate->Key_20) && candidate != header) {
            self->Result_e8 = candidate->Value_28;
            return;
        }
        if (search_key == 0) return;
        search_key = 0;
    }
}
REIMPL_REPLACE(0x1405dac50, Tree_Lookup_Store_Mapped_JD);

// ---- 0x1405822e0: throw std::range_error(message) -----------------------------
// Builds the exception object with the leaf_it constructor 0x140570210 and throws it
// through _CxxThrowException (0x14076b00c) with ThrowInfo 0x1409cae48. Never returns.
void Throw_Range_Error_JD(const char* message) {
    alignas(8) std::uint8_t exception_object[0x18];
    leaf::Construct_StdRangeError_Entry(static_cast<void*>(exception_object), message);
    reimpl::call<void>(0x14076b00c, static_cast<void*>(exception_object), reimpl::at<void>(0x1409cae48));
}
REIMPL_REPLACE(0x1405822e0, Throw_Range_Error_JD);

// ---- 0x1405b1cc0: rounded scaled power, or -1 ----------------------------------
// rdx is only tested. r8 is an object whose record at +0x298 holds a count at +0x870;
// r9 is an object whose pointer at +0xb8 holds an int at +0x350. The result is
// powf(self->+0x18c, exponent) * count, rounded by Round_Float_To_Int (0x14022f9c0);
// -1 is returned when a pointer is null, the count is not positive, or the product
// is negative (comiss with the operands in this order: a NaN product is rounded).
struct Power_Self_JD {
    std::uint8_t Pad_00[0x18c];
    float Base_18c;
};
static_assert(offsetof(Power_Self_JD, Base_18c) == 0x18c);

struct Power_Count_JD {
    std::uint8_t Pad_000[0x870];
    std::int32_t Count_870;
};
static_assert(offsetof(Power_Count_JD, Count_870) == 0x870);

struct Power_Counted_JD {
    std::uint8_t Pad_000[0x298];
    Power_Count_JD* Counts_298;
};
static_assert(offsetof(Power_Counted_JD, Counts_298) == 0x298);

struct Power_Exponent_JD {
    std::uint8_t Pad_000[0x350];
    std::int32_t Exponent_350;
};
static_assert(offsetof(Power_Exponent_JD, Exponent_350) == 0x350);

struct Power_Exponent_Holder_JD {
    std::uint8_t Pad_000[0xb8];
    Power_Exponent_JD* Exponent_b8;
};
static_assert(offsetof(Power_Exponent_Holder_JD, Exponent_b8) == 0xb8);

std::int32_t Scaled_Power_Round_Or_Minus_One_JD(void* self_arg, void* first_arg, void* second_arg, void* third_arg) {
    if (first_arg == nullptr || second_arg == nullptr || third_arg == nullptr) return -1;
    const std::int32_t count = static_cast<Power_Counted_JD*>(second_arg)->Counts_298->Count_870;
    if (count <= 0) return -1;
    Power_Exponent_JD* exponent_object = static_cast<Power_Exponent_Holder_JD*>(third_arg)->Exponent_b8;
    if (exponent_object == nullptr) return -1;
    const float exponent = static_cast<float>(exponent_object->Exponent_350);
    const float base = static_cast<Power_Self_JD*>(self_arg)->Base_18c;
    // 0x1407829d0 is the CRT single-precision power routine (xmm0 base, xmm1 exponent).
    const float power = reimpl::call<float>(0x1407829d0, base, exponent);
    const float value = power * static_cast<float>(count);
    if (0.0f > value) return -1;
    return leaf::Round_Float_To_Int(value);
}
REIMPL_REPLACE(0x1405b1cc0, Scaled_Power_Round_Or_Minus_One_JD);

// ---- 0x1405ca390: speed of the owner, or the half-limit of the sub record -------
// The sub record is the owner's +0xa8 record (or that of the owner at +0x2b0 when set).
// When its pointer at +0x1f0 is set, Collision_Last_Ticket(sub) is non-null, and the
// flags of the last element of the vector at +0x1f0 have bit 1 of +0x48 and a non-null
// +0x28, the float field 0x21c of the +0x1f0 object is returned. Otherwise the type
// speed of the owner's object at +0x298 is returned.
struct Speed_Sub_JD {
    std::uint8_t Pad_000[0x1f0];
    void* Ptr_1f0;
};
static_assert(offsetof(Speed_Sub_JD, Ptr_1f0) == 0x1f0);

struct Speed_Owner_JD {
    std::uint8_t Pad_000[0xa8];
    Speed_Sub_JD* Sub_a8;
    std::uint8_t Pad_b0[0x298 - 0xb0];
    void* Ptr_298;
    std::uint8_t Pad_2a0[0x2b0 - 0x2a0];
    Speed_Owner_JD* Other_2b0;
};
static_assert(offsetof(Speed_Owner_JD, Sub_a8) == 0xa8);
static_assert(offsetof(Speed_Owner_JD, Ptr_298) == 0x298);
static_assert(offsetof(Speed_Owner_JD, Other_2b0) == 0x2b0);

struct Speed_Holder_JD {
    std::uint8_t Pad_000[0x28];
    Speed_Owner_JD* Owner_28;
};
static_assert(offsetof(Speed_Holder_JD, Owner_28) == 0x28);

struct Speed_Flags_JD {
    std::uint8_t Pad_00[0x28];
    void* Ptr_28;
    std::uint8_t Pad_30[0x48 - 0x30];
    std::uint32_t Flags_48;
};
static_assert(offsetof(Speed_Flags_JD, Ptr_28) == 0x28);
static_assert(offsetof(Speed_Flags_JD, Flags_48) == 0x48);

float Owner_Speed_Or_Sub_Field_JD(void* self) {
    auto* holder = static_cast<Speed_Holder_JD*>(self);
    Speed_Owner_JD* owner = holder->Owner_28;
    Speed_Owner_JD* source = owner->Other_2b0 != nullptr ? owner->Other_2b0 : owner;
    Speed_Sub_JD* sub = source->Sub_a8;
    if (sub->Ptr_1f0 != nullptr && collision::Collision_Last_Ticket(sub) != nullptr) {
        auto* flags = static_cast<Speed_Flags_JD*>(
            foundation::Last_Movement_Command(static_cast<std::uint8_t*>(sub->Ptr_1f0)));
        if (((flags->Flags_48 >> 1) & 1) != 0 && flags->Ptr_28 != nullptr) {
            return tiny::Get_Float_Field<0x21c>(sub->Ptr_1f0);
        }
    }
    return collision::Collision_Type_Speed(owner->Ptr_298, owner);
}
REIMPL_REPLACE(0x1405ca390, Owner_Speed_Or_Sub_Field_JD);

// ---- 0x1405f64f0: AIDiagnostics-style constructor with two extra pointers --------
// Same object as the zero-extra constructor 0x1405f6520 (vtable 0x1408a8ac8, named
// AIDiagnosticsClass in RTTI): stores the two pointer arguments at +8 and +0x10,
// zeroes +0x18 and sets the byte at +0x20.
struct Diagnostics_Pair_JD {
    void* VTable_00;
    void* Field_08;
    void* Field_10;
    void* Field_18;
    std::uint8_t Flag_20;
};
static_assert(offsetof(Diagnostics_Pair_JD, Field_08) == 0x08);
static_assert(offsetof(Diagnostics_Pair_JD, Flag_20) == 0x20);

void* Construct_AIDiagnostics_Two_Extras_JD(void* self, void* first, void* second) {
    engine::ai::Install_Diagnostics_Table(self);
    auto* object = static_cast<Diagnostics_Pair_JD*>(self);
    object->Field_08 = first;
    object->Field_10 = second;
    object->Field_18 = nullptr;
    object->Flag_20 = 1;
    return self;
}
// Not registered: leaf_cx calls 0x1405f64f0 through reimpl::call, so progress.py reports
// a PROBLEM for it. The entry point below is ready for the caller rewrite.

// ---- 0x14064f370 and 0x140651fd0: perceptual evaluator subclasses ----------------
// Allocate 0x90 bytes (0 when the owner is null or the allocation fails), run the
// PerceptualEvaluator base constructor, store the owner at +0x88, install the primary
// vtable at +0 and the diagnostics vtable at +0x18. The two functions differ only in
// the vtables: FunctionPerceptualEvaluatorClass (0x1408b4160 / 0x1408b41b0) and
// ScriptPerceptualEvaluatorClass (0x1408b43e0 / 0x1408b4430) in RTTI.
struct Perceptual_Evaluator_Derived_JD {
    void* VTable_00;
    std::uint8_t Pad_08[0x10];
    void* Diagnostics_VTable_18;
    std::uint8_t Pad_20[0x88 - 0x20];
    void* Owner_88;
};
static_assert(sizeof(Perceptual_Evaluator_Derived_JD) == 0x90);
static_assert(offsetof(Perceptual_Evaluator_Derived_JD, Diagnostics_VTable_18) == 0x18);
static_assert(offsetof(Perceptual_Evaluator_Derived_JD, Owner_88) == 0x88);

void* Construct_Function_Perceptual_Evaluator_JD(void* owner) {
    return engine::ai::New_Function_Evaluator(owner);
}
REIMPL_REPLACE(0x14064f370, Construct_Function_Perceptual_Evaluator_JD);

void* Construct_Script_Perceptual_Evaluator_JD(void* owner) {
    return engine::ai::New_Script_Evaluator(owner);
}
REIMPL_REPLACE(0x140651fd0, Construct_Script_Perceptual_Evaluator_JD);

// ---- 0x14065e3e0: ratio of a capped count to a global, stored as a double -------
// Reads the object at +0x98 (returns false and writes nothing when it is null). The
// count is leaf_s's Capped_Value_92c_Or_Delegate(object->+0x298, object) as uint32;
// *out = (double)count / (double)(uint32)global(0x140b158f8). rdx is overwritten
// before it is read, so it is only a placeholder parameter.
struct Object98_JD {
    std::uint8_t Pad_000[0x298];
    void* Owner_298;
};
static_assert(offsetof(Object98_JD, Owner_298) == 0x298);

struct Object98_Holder_JD {
    std::uint8_t Pad_000[0x98];
    Object98_JD* Object_98;
};
static_assert(offsetof(Object98_Holder_JD, Object_98) == 0x98);

bool Capped_Count_Ratio_To_Global_JD(void* self_arg, void* /*rdx: overwritten before use*/, double* out) {
    Object98_JD* object = static_cast<Object98_Holder_JD*>(self_arg)->Object_98;
    if (object == nullptr) return false;
    const std::uint32_t count = leaf::Capped_Value_92c_Or_Delegate_Entry(object->Owner_298, static_cast<void*>(object));
    *out = static_cast<double>(count) / static_cast<double>(*engine::config::Game_Constants_Field<std::uint32_t,0xf8>());
    return true;
}
REIMPL_REPLACE(0x14065e3e0, Capped_Count_Ratio_To_Global_JD);

}  // namespace

namespace leaf {
void* Construct_AIDiagnostics_Two_Extras(void* self, void* first, void* second) {  // 0x1405f64f0
    return Construct_AIDiagnostics_Two_Extras_JD(self, first, second);
}
}  // namespace leaf
REIMPL_REPLACE(0x1405f64f0, leaf::Construct_AIDiagnostics_Two_Extras);

namespace leaf {void Select_Text_Crawl_Language(void* self,std::int32_t key){Tree_Lookup_Store_Mapped_JD(self,key);}}

float behaviors::Locomotor_Commanded_Speed(void* locomotor){return ::Owner_Speed_Or_Sub_Field_JD(locomotor);}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e3e0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Capped_Count_Ratio_To_Global_JD(self,context,const_cast<double*>(output)))!=0;}
}
