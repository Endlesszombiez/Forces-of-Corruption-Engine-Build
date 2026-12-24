#include "game/behaviors/planetary_update.hpp"
#include "game/leaf/leaf_in/tactical_display.hpp"
#include "game/audio/speech_database.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/render/radar_database.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/manager.hpp"
// Leaf group in: small original routines from leaf_in/ASSIGNMENT.txt that
// earlier workers skipped. Every direct callee is recovered (called through its
// leaf:: or leaf_ex:: entry point) or is original code called with
// reimpl::call and a known signature. Constructors and destructors whose class
// still has unrecovered virtual slots are not registered here (see REPORT.txt).
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"

namespace {

// ---- 0x1402ac980 ------------------------------------------------------------
// Original name unknown. Returns the counter at +0x620 after capping 0x3ffffe
// to 0x3fffff, and stores that value plus one. When the byte at +0x63e is set,
// it instead tail-calls the capped counter of the global at 0x140b153e0
// (0x14028a9e0) and returns its result.
struct Counter_Owner_1402ac980 {
    std::uint8_t Pad_000[0x620];
    std::uint32_t Counter_620;
    std::uint8_t Pad_624[0x63e - 0x624];
    std::uint8_t Flag_63e;
};
static_assert(offsetof(Counter_Owner_1402ac980, Counter_620) == 0x620);
static_assert(offsetof(Counter_Owner_1402ac980, Flag_63e) == 0x63e);

std::uint32_t Capped_Counter_620_Or_Global_80(void* self) {
    auto* owner = static_cast<Counter_Owner_1402ac980*>(self);
    if (owner->Flag_63e != 0) {
        return leaf::Increment_Capped_Counter_80(engine::modes::Manager_Field<void,0x0>());
    }
    std::uint32_t value = owner->Counter_620;
    if (value == 0x3ffffe) value = 0x3fffff;
    owner->Counter_620 = value + 1;
    return value;
}
REIMPL_REPLACE(0x1402ac980, Capped_Counter_620_Or_Global_80);

// ---- 0x1403226e0 ------------------------------------------------------------
// Original name unknown. Clears the qword at 0x140b2b3a0 and the dwords at
// 0x140a17250 and 0x140b2b398, sets the word at the argument to 1, then adds the
// callback 0x140322400 to the vector at 0x140b2b378 (0x140046fc0). The original
// builds a stack array of four pointers and only the first one is written; the
// callee copies one qword. Returns true.
bool Reset_Globals_And_Add_Callback(std::uint16_t* flag) {
    // Append may allocate: publish the conversation only after it succeeds.
    void* callback = reinterpret_cast<void*>(&leaf::Advance_Hero_Clash_TI);
    leaf::Add_Vector_Pointer_BV(audio::Speech_Field<void,0x78>(), &callback);
    *audio::Speech_Conversation_Field<std::uint64_t,0x8>() = 0;
    *flag = 1;
    *reinterpret_cast<std::uint32_t*>(&audio::Speech_Conversation_Phase()) = 0;
    *audio::Speech_Conversation_Field<std::uint32_t,0x0>() = 0;

    return true;
}
REIMPL_REPLACE(0x1403226e0, Reset_Globals_And_Add_Callback);

// ---- 0x140374310 ------------------------------------------------------------
// Original name unknown. Returns the float at +0x3b0 when it is greater than
// zero (NaN takes the other path); otherwise tail-calls
// leaf::Scaled_Field_38C_By_Mode (0x140372560) with the same object.
struct Scaled_Owner_374310 {
    std::uint8_t Pad_000[0x3b0];
    float Value_3b0;
};
static_assert(offsetof(Scaled_Owner_374310, Value_3b0) == 0x3b0);

float Positive_Value_3b0_Or_Scaled_38C(void* self) {
    auto* owner = static_cast<Scaled_Owner_374310*>(self);
    if (owner->Value_3b0 > 0.0f) return owner->Value_3b0;
    return leaf::Scaled_Field_38C_By_Mode(self);
}
REIMPL_REPLACE(0x140374310, Positive_Value_3b0_Or_Scaled_38C);

// ---- 0x140396450 ------------------------------------------------------------
// Original name unknown. Returns the pointer at +0xa8 plus 8 when it is not
// null; otherwise returns the address of the global at 0x140b2ebf0. The object
// type is not known, so the result is an opaque pointer.
struct Child_Owner_396450 {
    std::uint8_t Pad_000[0xa8];
    void* Child_A8;
};
static_assert(offsetof(Child_Owner_396450, Child_A8) == 0xa8);

void* Child_A8_Plus_8_Or_Global(void* self) {
    auto* owner = static_cast<Child_Owner_396450*>(self);
    if (owner->Child_A8 != nullptr) {
        return static_cast<std::uint8_t*>(owner->Child_A8) + 8;
    }
    return reimpl::at<void>(0x140b2ebf0);
}
REIMPL_REPLACE(0x140396450, Child_A8_Plus_8_Or_Global);

// ---- 0x1404b8090 ------------------------------------------------------------
// Original name unknown. Reads the 32-bit id at the start of entry `index` of
// the 24-byte table at +0x10 and returns Find_Record_By_Id_BX (0x140407db0) of
// the global at 0x140b2f020 with that id.
struct Id_Record_1404b8090 {
    std::uint32_t Id_00;
    std::uint8_t Pad_04[20];
};
static_assert(sizeof(Id_Record_1404b8090) == 24);

struct Table_Owner_1404b8090 {
    std::uint8_t Pad_00[0x10];
    Id_Record_1404b8090* Records_10;
};
static_assert(offsetof(Table_Owner_1404b8090, Records_10) == 0x10);

void* Find_Record_By_Index_Id(void* self, std::int32_t index) {
    auto* owner = static_cast<Table_Owner_1404b8090*>(self);
    const std::uint32_t id = owner->Records_10[index].Id_00;
    return leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), id);
}
REIMPL_REPLACE(0x1404b8090, Find_Record_By_Index_Id);


// ---- 0x1404f8890 ------------------------------------------------------------
// Original name unknown. When the owner at +0x28 has a child at +0x208 whose
// byte at +8 is zero, tail-calls the original 0x1404f88b0 with (this, owner),
// which is void. Otherwise returns.
struct Flagged_Child_1404f8890 {
    std::uint8_t Pad_00[8];
    std::uint8_t Flag_08;
};

struct Owner_1404f8890 {
    std::uint8_t Pad_000[0x208];
    Flagged_Child_1404f8890* Child_208;
};
static_assert(offsetof(Owner_1404f8890, Child_208) == 0x208);

struct Object_1404f8890 {
    std::uint8_t Pad_00[0x28];
    Owner_1404f8890* Owner_28;
};
static_assert(offsetof(Object_1404f8890, Owner_28) == 0x28);

void Forward_If_Child_Flag_Clear(void* self) {
    auto* object = static_cast<Object_1404f8890*>(self);
    Owner_1404f8890* owner = object->Owner_28;
    if (owner == nullptr) return;
    Flagged_Child_1404f8890* child = owner->Child_208;
    if (child == nullptr) return;
    if (child->Flag_08 == 0) {
        leaf::Mark_Object_Terrain_ZQ(self, owner);
    }
}
REIMPL_REPLACE(0x1404f8890, Forward_If_Child_Flag_Clear);

// ---- 0x1405a4c10 ------------------------------------------------------------
// Original name unknown. Stores the int argument (r9d) at +0x128, sets the
// float at the out pointer to zero, clears the byte at +0x148, and tail-calls
// Check_Path_Segment_CM (0x1405a50d0) with distance -1.0f (the value at
// 0x14080080c in .rdata, read from the binary) and the same arguments.
struct Path_Check_Object_1405a4c10 {
    std::uint8_t Pad_000[0x128];
    std::int32_t Field_128;
    std::uint8_t Pad_12c[0x148 - 0x12c];
    std::uint8_t Flag_148;
};
static_assert(offsetof(Path_Check_Object_1405a4c10, Field_128) == 0x128);
static_assert(offsetof(Path_Check_Object_1405a4c10, Flag_148) == 0x148);

bool Check_Path_Segment_Set_Field_128(void* self, const float* start, const float* end,
                                      std::int32_t field_128, float* clear_distance) {
    auto* object = static_cast<Path_Check_Object_1405a4c10*>(self);
    object->Field_128 = field_128;
    *clear_distance = 0.0f;
    object->Flag_148 = 0;
    return leaf::Check_Path_Segment_CM(self, start, end, -1.0f, clear_distance);
}
REIMPL_REPLACE(0x1405a4c10, Check_Path_Segment_Set_Field_128);

// ---- 0x1405c30d0 ------------------------------------------------------------
// Original name unknown. When the pointer at +0x3b0 is non-null and the first
// qword it points to is non-null, tail-calls Step_Cycle_Index (0x140380110)
// with that qword. Void.
struct First_Child_Owner_1405c30d0 {
    std::uint8_t Pad_000[0x3b0];
    void* Child_3b0;
};
static_assert(offsetof(First_Child_Owner_1405c30d0, Child_3b0) == 0x3b0);

void Step_Cycle_Index_Of_First_Child(void* self) {
    auto* owner = static_cast<First_Child_Owner_1405c30d0*>(self);
    void* child = owner->Child_3b0;
    if (child == nullptr) return;
    void* first = *static_cast<void**>(child);
    if (first != nullptr) {
        leaf::Step_Cycle_Index(first);
    }
}
REIMPL_REPLACE(0x1405c30d0, Step_Cycle_Index_Of_First_Child);

// ---- 0x1405d9dd0 ------------------------------------------------------------
// Original name unknown. When the pointer at +0xe8 and the argument are both
// non-null, calls Read_Sub_Words_48_4c (0x1402618e0) with the argument as the
// object and the dwords at +0xac and +0xb0 as the out pointers. Otherwise
// returns. The original's early exit leaves the argument in rax; every caller
// discards the result (the callee is void), so this is a void routine.
struct Read_Owner_1405d9dd0 {
    std::uint8_t Pad_00[0xac];
    std::uint32_t Word_ac;
    std::uint32_t Word_b0;
    std::uint8_t Pad_b4[0xe8 - 0xb4];
    void* Pointer_e8;
};
static_assert(offsetof(Read_Owner_1405d9dd0, Word_ac) == 0xac);
static_assert(offsetof(Read_Owner_1405d9dd0, Word_b0) == 0xb0);
static_assert(offsetof(Read_Owner_1405d9dd0, Pointer_e8) == 0xe8);

void Read_Two_Words_Of_Owner(void* self, void* value) {
    auto* owner = static_cast<Read_Owner_1405d9dd0*>(self);
    if (owner->Pointer_e8 == nullptr || value == nullptr) return;
    leaf::Read_Sub_Words_48_4c_Entry(value, &owner->Word_ac, &owner->Word_b0);
}
REIMPL_REPLACE(0x1405d9dd0, Read_Two_Words_Of_Owner);

// ---- 0x140532aa0 ------------------------------------------------------------
// Original name unknown. When the dword at +0x18 is non-zero, tail-calls
// Forward_Sub78_Call (0x140355de0) with the global at 0x140b2bcb0, the count
// zero-extended, and the argument. Every caller discards the result.
struct Count_Owner_532aa0 {
    std::uint8_t Pad_00[0x18];
    std::uint32_t Count_18;
};
static_assert(offsetof(Count_Owner_532aa0, Count_18) == 0x18);

void Forward_Count_To_Sub78(void* self, void* arg) {
    auto* owner = static_cast<Count_Owner_532aa0*>(self);
    const std::uint32_t count = owner->Count_18;
    if (count == 0) return;
    leaf_ex::Forward_Sub78_Call(engine::graphics::Radar_Field<void,0x0>(), count, arg);
}
REIMPL_REPLACE(0x140532aa0, Forward_Count_To_Sub78);

// ---- 0x140630d90 ------------------------------------------------------------
// Original name unknown. When the pointer at +0x28 and the argument are both
// non-null, tail-calls the unrecovered 0x14038d580 with (target, argument).
// Every caller discards the result, so the routine is void.
struct Target_Owner_630d90 {
    std::uint8_t Pad_00[0x28];
    void* Target_28;
};
static_assert(offsetof(Target_Owner_630d90, Target_28) == 0x28);

void Forward_Target_28_With_Argument(void* self, void* arg) {
    auto* owner = static_cast<Target_Owner_630d90*>(self);
    void* target = owner->Target_28;
    if (target == nullptr || arg == nullptr) return;
    static_cast<void*>(leaf::Create_Attached_Object_AAD(target, arg));
}
REIMPL_REPLACE(0x140630d90, Forward_Target_28_With_Argument);

// ---- 0x1406319d0 ------------------------------------------------------------
// Original name unknown. Follows the owner at +0x28 to its child at +0xf0 and
// clears the byte at child +0xf6. When the argument's low byte is non-zero it
// tail-calls the unrecovered 0x140631de0 with (this, child). Void.
struct Flag_Child_6319d0 {
    std::uint8_t Pad_00[0xf6];
    std::uint8_t Flag_f6;
};
static_assert(offsetof(Flag_Child_6319d0, Flag_f6) == 0xf6);

struct Owner_6319d0 {
    std::uint8_t Pad_00[0xf0];
    Flag_Child_6319d0* Child_f0;
};
static_assert(offsetof(Owner_6319d0, Child_f0) == 0xf0);

struct Object_6319d0 {
    std::uint8_t Pad_00[0x28];
    Owner_6319d0* Owner_28;
};
static_assert(offsetof(Object_6319d0, Owner_28) == 0x28);

void Clear_Child_Flag_And_Forward(void* self, std::uint8_t arg) {
    auto* object = static_cast<Object_6319d0*>(self);
    Owner_6319d0* owner = object->Owner_28;
    if (owner == nullptr) return;
    Flag_Child_6319d0* child = owner->Child_f0;
    if (child == nullptr) return;
    child->Flag_f6 = 0;
    if (arg == 0) return;
    leaf::Copy_Object_Color_PP(self, child);
}
REIMPL_REPLACE(0x1406319d0, Clear_Child_Flag_And_Forward);


// ---- 0x14028a4a0 ------------------------------------------------------------
// Original name unknown. When the pointer at +0x38 is non-null, tail-calls the
// append routine (0x140341f00) with the owner at that pointer's +0x28 and the
// argument. Every caller discards the result, so the routine is void.
struct Owner_Holder_28a4a0 {
    std::uint8_t Pad_00[0x28];
    void* Owner_28;
};
static_assert(offsetof(Owner_Holder_28a4a0, Owner_28) == 0x28);

struct Object_28a4a0 {
    std::uint8_t Pad_00[0x38];
    Owner_Holder_28a4a0* Holder_38;
};
static_assert(offsetof(Object_28a4a0, Holder_38) == 0x38);

void Append_Through_Holder_38(void* self, std::uintptr_t value) {
    auto* object = static_cast<Object_28a4a0*>(self);
    Owner_Holder_28a4a0* holder = object->Holder_38;
    if (holder == nullptr) return;
    leaf::Append_Element48_Or_Grow_Entry(holder->Owner_28, value);
}
REIMPL_REPLACE(0x14028a4a0, Append_Through_Holder_38);

}  // namespace

namespace leaf {

// ---- 0x1404c46c0 ------------------------------------------------------------
// Original name unknown. Removes the first occurrence of this object's pointer
// from the global pointer vector at 0x140a28588 (0x1400474a0), then tail-calls
// the complete-object destructor of the DynamicVectorClass instantiation with
// vtable 0x140878d40 (0x1404c45d0, the template body with array delete 0x1404c4a60).
void Remove_From_Global_Vector_Then_Destroy(void* self) {
    foundation::Unregister_Name_Reference_Vector(self);
}
REIMPL_REPLACE(0x1404c46c0, leaf::Remove_From_Global_Vector_Then_Destroy);

// ---- 0x140692cc0 ------------------------------------------------------------
// Original name unknown. When the pointer at +0x80 is null, returns -1.0f (the
// value at 0x14080080c). Otherwise tail-calls Compute_Clamped_Quotient
// (0x140613720) with (holder, this, value).
struct Holder_Owner_692cc0 {
    std::uint8_t Pad_00[0x80];
    void* Holder_80;
};
static_assert(offsetof(Holder_Owner_692cc0, Holder_80) == 0x80);

float Clamped_Quotient_Or_Default(void* self, float value) {
    auto* owner = static_cast<Holder_Owner_692cc0*>(self);
    if (owner->Holder_80 == nullptr) return -1.0f;
    return leaf::Compute_Clamped_Quotient(owner->Holder_80, self, value);
}
REIMPL_REPLACE(0x140692cc0, leaf::Clamped_Quotient_Or_Default);

}  // namespace leaf
namespace leaf { float Positive_Value_3b0_Or_Scaled_38C_Entry(void* self) { return Positive_Value_3b0_Or_Scaled_38C(self); } }  // 0x140374310

namespace leaf { void Append_Through_Holder_LH(void* self, std::uintptr_t value) { ::Append_Through_Holder_38(self,value); } } // 0x14028a4a0

namespace leaf {std::uint32_t Next_Registry_Object_ID_IN(void* self){return Capped_Counter_620_Or_Global_80(self);}}

namespace leaf {bool Initialize_Speech_Conversation_IN(std::uint16_t* flag){return Reset_Globals_And_Add_Callback(flag);}}

namespace leaf {void Read_Crawl_Words_IN(void* self,void* value){Read_Two_Words_Of_Owner(self,value);}}

namespace leaf {void Forward_Count_To_Sub78_IN(void* self,void* object){Forward_Count_To_Sub78(self,object);}}

namespace engine::graphics {void Step_Link_Line_Child(void* line){::Step_Cycle_Index_Of_First_Child(line);}}
