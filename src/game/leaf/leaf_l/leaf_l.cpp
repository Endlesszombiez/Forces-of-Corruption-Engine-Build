#include "game/behaviors/locomotor_runtime.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/name_references.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group l: small original routines whose owning classes are unknown.
// Each struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>
#include <new>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_c/set_gui_index_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"

namespace {

// ---- 0x1403a0910 ----------------------------------------------------------
struct TargetField2f4 {
    std::uint8_t Pad0[0x2f4];
    std::int32_t Field_2f4;
};
static_assert(offsetof(TargetField2f4, Field_2f4) == 0x2f4);

struct OwnerTargetB8 {
    std::uint8_t Pad0[0xb8];
    TargetField2f4* Target_b8;
};
static_assert(offsetof(OwnerTargetB8, Target_b8) == 0xb8);

// False when the pointer at +0xb8 is null; otherwise whether the int32 at
// +0x2f4 of that object is not -1.
bool Target_Field_2f4_Not_Minus_One(void* self) {
    auto* owner = static_cast<OwnerTargetB8*>(self);
    if (owner->Target_b8 == nullptr) {
        return false;
    }
    return owner->Target_b8->Field_2f4 != -1;
}
REIMPL_REPLACE(0x1403a0910, Target_Field_2f4_Not_Minus_One);

// ---- 0x1403f9530 ----------------------------------------------------------
// Counts the non-null entries of the pointer list at +0xe0 (count at +0xe8)
// of the list object at +0xb8 whose flag byte at +0x3a0 lacks bit 2.
// The object is in rdx; rcx is not used.
struct FlagEntry3a0 {
    std::uint8_t Pad0[0x3a0];
    std::uint8_t Flags_3a0;
};
static_assert(offsetof(FlagEntry3a0, Flags_3a0) == 0x3a0);

struct EntryListE0 {
    std::uint8_t Pad0[0xe0];
    void** Items_e0;
    std::int32_t Count_e8;
};
static_assert(offsetof(EntryListE0, Items_e0) == 0xe0);
static_assert(offsetof(EntryListE0, Count_e8) == 0xe8);

struct OwnerListB8 {
    std::uint8_t Pad0[0xb8];
    EntryListE0* List_b8;
};
static_assert(offsetof(OwnerListB8, List_b8) == 0xb8);

std::int32_t Count_Entries_Without_Flag2(void* /*unused rcx*/, void* self) {
    auto* owner = static_cast<OwnerListB8*>(self);
    EntryListE0* list = owner->List_b8;
    std::int32_t count = 0;
    std::int32_t remaining = list->Count_e8;
    if (remaining > 0) {
        void** item = list->Items_e0;
        do {
            auto* entry = static_cast<FlagEntry3a0*>(*item);
            if (entry != nullptr && (entry->Flags_3a0 & 2) == 0) {
                count += 1;
            }
            ++item;
            --remaining;
        } while (remaining != 0);
    }
    return count;
}
REIMPL_REPLACE(0x1403f9530, Count_Entries_Without_Flag2);

// ---- 0x14042fde0 ----------------------------------------------------------
// Ability recharge countdown table reached through the object at +0x28 and
// its pointer at +0x1e8. Indices 1..0x4c are valid.
struct RechargeTable {
    std::uint8_t Pad0[8];
    std::uint32_t Countdown_8[0x4d];
    std::uint32_t Countdown_13c[0x4d];
    std::uint8_t Flag_270[0x4d];
};
static_assert(offsetof(RechargeTable, Countdown_8) == 0x8);
static_assert(offsetof(RechargeTable, Countdown_13c) == 0x13c);
static_assert(offsetof(RechargeTable, Flag_270) == 0x270);

struct ObjectWithTable1e8 {
    std::uint8_t Pad0[0x1e8];
    RechargeTable* Table_1e8;
};
static_assert(offsetof(ObjectWithTable1e8, Table_1e8) == 0x1e8);

struct AbilityOwner28 {
    std::uint8_t Pad0[0x28];
    void* Object_28;
};
static_assert(offsetof(AbilityOwner28, Object_28) == 0x28);

struct ElementWith28 {
    std::uint8_t Pad0[0x28];
    float Value_28;
};
static_assert(offsetof(ElementWith28, Value_28) == 0x28);

// Arms the countdown for ability `index` when the lookup 0x1403986b0 accepts it
// and the element it returns has a positive float at +0x28. The countdown
// value itself is set by 0x14042fae0; this routine clears the table dword and
// sets the flag byte afterwards. Index check is unsigned (index-1 > 0x4b).
void Reset_Ability_Countdown_If_Valid(void* self, std::int32_t index) {
    auto* owner = static_cast<AbilityOwner28*>(self);
    if (static_cast<std::uint32_t>(index) - 1u > 0x4bu) {
        return;
    }
    auto* object = static_cast<ObjectWithTable1e8*>(owner->Object_28);
    RechargeTable* table = object->Table_1e8;
    if (table == nullptr) {
        return;
    }
    if (!static_cast<bool>(leaf::Has_Unit_Ability_VO(owner->Object_28, index))) {
        return;
    }
    void* element = static_cast<void*>(leaf::Scan_Records_From_Index_Entry(owner->Object_28, index));
    const float value = static_cast<ElementWith28*>(element)->Value_28;
    if (!(value > 0.0f)) {
        return;
    }
    leaf::Set_Ability_Recharge_Countdown(self, index, value);
    table->Countdown_8[index] = 0;
    table->Flag_270[index] = 1;
}
REIMPL_REPLACE(0x14042fde0, Reset_Ability_Countdown_If_Valid);

// ---- 0x1404ad510 ----------------------------------------------------------
// Key record initializer: mask 0x3fffff, two zeroed qwords around -1 and a
// zeroed dword. Returns the object.
struct KeyRecord {
    std::int32_t Mask_0;
    std::uint8_t Pad_4[4];
    std::uint64_t Field_8;
    std::int64_t Field_10;
    std::int32_t Field_18;
};
static_assert(offsetof(KeyRecord, Mask_0) == 0x0);
static_assert(offsetof(KeyRecord, Field_8) == 0x8);
static_assert(offsetof(KeyRecord, Field_10) == 0x10);
static_assert(offsetof(KeyRecord, Field_18) == 0x18);

void* Init_Key_Record_Mask_3fffff(void* self) {
    auto* record = static_cast<KeyRecord*>(self);
    record->Mask_0 = 0x3fffff;
    record->Field_8 = 0;
    record->Field_18 = 0;
    record->Field_10 = -1;
    return self;
}
REIMPL_REPLACE(0x1404ad510, Init_Key_Record_Mask_3fffff);

// ---- 0x1404ad9f0 ----------------------------------------------------------
// Object: float at +0, flag index at +4. True when the flag at index in the
// owner (second argument) is clear and the float is greater than zero.
struct FloatWithFlagIndex {
    float Value_0;
    std::int32_t Flag_Index_4;
};
static_assert(offsetof(FloatWithFlagIndex, Flag_Index_4) == 0x4);

bool Flag_Clear_And_Value_Positive(void* self, void* owner) {
    auto* object = static_cast<FloatWithFlagIndex*>(self);
    if (!leaf::Flag_Table_Is_Clear(owner, object->Flag_Index_4)) {
        return false;
    }
    // comiss/jbe: an unordered (NaN) value takes the false branch too.
    return object->Value_0 > 0.0f;
}
REIMPL_REPLACE(0x1404ad9f0, Flag_Clear_And_Value_Positive);

// ---- 0x1404c3a80 and 0x1404c3ad0 -------------------------------------------
// Both construct an object with the vtable of DynamicVectorClass<NameReferenceClass>
// (0x140878d40), zero two qwords, then register the object through
// 0x140046fc0 with the global list at 0x140a28588. The third field is only
// written by 0x1404c3ad0. The layout beyond these fields is unknown.
struct NameRefVector {
    void* Vtable_0;
    void* Field_8;
    void* Field_10;
    std::uint8_t Flag_18;
};
static_assert(offsetof(NameRefVector, Field_8) == 0x8);
static_assert(offsetof(NameRefVector, Field_10) == 0x10);
static_assert(offsetof(NameRefVector, Flag_18) == 0x18);

// The second argument is rdx at entry: the original passes it through to
// 0x1404c4880 without setting it, so it is a parameter here.
void* Construct_NameRef_Vector_Compare_Then_Register(void* self, void* other) {
    return foundation::Construct_Name_Reference_Vector(self,other,true);
}
REIMPL_REPLACE(0x1404c3a80, Construct_NameRef_Vector_Compare_Then_Register);

void* Construct_NameRef_Vector_Register_Flag(void* self) {
    return foundation::Construct_Name_Reference_Vector(self,nullptr,false);
}
REIMPL_REPLACE(0x1404c3ad0, Construct_NameRef_Vector_Register_Flag);

// ---- 0x1404f3b80 ----------------------------------------------------------
// Look up the live list on every call. Removing a passenger shifts later
// members down, and removing the last member can retire the entire carrier.
void* Pointer_Element_At_C8(void* /*unused rcx*/, void* self, std::uint32_t index) {
    auto* owner = static_cast<GameObjectClass*>(self);
    auto* members = owner ? gameobject::Get_Transport_Objects(owner) : nullptr;
    if (!members || !members->Vector || members->Count() <= 0 ||
        index >= static_cast<std::uint32_t>(members->Count())) return nullptr;
    return (*members)[static_cast<int>(index)];
}
REIMPL_REPLACE(0x1404f3b80, Pointer_Element_At_C8);

// ---- 0x140538330 and 0x1405387f0 ------------------------------------------
// Vector of element pointers at +0x50 (begin) and +0x58 (end); each element
// has an int32 key at +0x20.
struct KeyedElement20 {
    std::uint8_t Pad0[0x20];
    std::int32_t Key_20;
};
static_assert(offsetof(KeyedElement20, Key_20) == 0x20);

struct ElementVector50 {
    std::uint8_t Pad0[0x50];
    KeyedElement20** Begin_50;
    KeyedElement20** End_58;
};
static_assert(offsetof(ElementVector50, Begin_50) == 0x50);
static_assert(offsetof(ElementVector50, End_58) == 0x58);

// Element count from the byte distance (arithmetic shift by 3, as the original).
std::intptr_t Element_Count_50(const ElementVector50* list) {
    return (reinterpret_cast<std::intptr_t>(list->End_58) - reinterpret_cast<std::intptr_t>(list->Begin_50)) >> 3;
}

// Returns the first element whose key at +0x20 equals the int32 argument.
void* Find_Element_By_Key_Int_20(void* self, std::int32_t key) {
    auto* list = static_cast<ElementVector50*>(self);
    const std::intptr_t count = Element_Count_50(list);
    for (std::intptr_t i = 0; i < count; ++i) {
        KeyedElement20* element = list->Begin_50[i];
        if (element->Key_20 == key) {
            return element;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1405387f0, Find_Element_By_Key_Int_20);

// The key is the int32 at +0x38 of the second argument, read only when the
// vector is not empty. A match tail-calls 0x1405d7c00 with the element and the
// original second argument.
struct KeySource38 {
    std::uint8_t Pad0[0x38];
    std::int32_t Key_38;
};
static_assert(offsetof(KeySource38, Key_38) == 0x38);

void* Find_Element_By_Key_From_Source_38(void* self, void* key_source) {
    auto* list = static_cast<ElementVector50*>(self);
    const std::intptr_t count = Element_Count_50(list);
    if (count == 0) {
        return nullptr;
    }
    const std::int32_t key = static_cast<KeySource38*>(key_source)->Key_38;
    for (std::intptr_t i = 0; i < count; ++i) {
        KeyedElement20* element = list->Begin_50[i];
        if (element->Key_20 == key) {
            return reinterpret_cast<void*>(static_cast<std::uintptr_t>(leaf::Query_Swept_Ellipse_YW(element, key_source)));
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140538330, Find_Element_By_Key_From_Source_38);

// ---- 0x14054e720 ----------------------------------------------------------
// Two vectors reset to empty by moving their end pointer to the begin pointer
// (only when non-empty; 52-byte elements in the first, 4-byte in the second),
// then fields 0x30 (qword), 0x38 (from global 0x140b0a320), 0x40 and 0x44.
struct ResetObject {
    void* Begin_00;
    void* End_08;
    std::uint8_t Pad_10[8];
    void* Begin_18;
    void* End_20;
    std::uint8_t Pad_28[8];
    std::uint64_t Field_30;
    std::int32_t Field_38;
    std::uint8_t Pad_3c[4];
    std::int32_t Field_40;
    std::uint8_t Field_44;
};
static_assert(offsetof(ResetObject, End_08) == 0x8);
static_assert(offsetof(ResetObject, Begin_18) == 0x18);
static_assert(offsetof(ResetObject, End_20) == 0x20);
static_assert(offsetof(ResetObject, Field_30) == 0x30);
static_assert(offsetof(ResetObject, Field_38) == 0x38);
static_assert(offsetof(ResetObject, Field_40) == 0x40);
static_assert(offsetof(ResetObject, Field_44) == 0x44);

void Reset_Two_Vectors_And_Fields(void* self) {
    auto* object = static_cast<ResetObject*>(self);
    // Division by 52 (truncating) decides whether the first vector is empty.
    const std::intptr_t bytes_first = reinterpret_cast<std::intptr_t>(object->End_08) -
                                      reinterpret_cast<std::intptr_t>(object->Begin_00);
    if (bytes_first / 52 != 0) {
        object->End_08 = object->Begin_00;
    }
    // Arithmetic shift by 2 decides whether the second vector is empty.
    const std::intptr_t bytes_second = reinterpret_cast<std::intptr_t>(object->End_20) -
                                       reinterpret_cast<std::intptr_t>(object->Begin_18);
    if ((bytes_second >> 2) != 0) {
        object->End_20 = object->Begin_18;
    }
    object->Field_30 = 0;
    object->Field_38 = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    object->Field_40 = 0;
    object->Field_44 = 0;
}
REIMPL_REPLACE(0x14054e720, Reset_Two_Vectors_And_Fields);

// ---- 0x14054fc00 ----------------------------------------------------------
// Vector of 52-byte elements (begin at +0, end at +8). Returns the element at
// the unsigned index, or the address of a global sentinel when out of range.
struct Vector52 {
    void* Begin_0;
    void* End_8;
};
static_assert(offsetof(Vector52, End_8) == 0x8);

void* Element52_At_Or_Sentinel(void* self, std::uint32_t index) {
    auto* vector = static_cast<Vector52*>(self);
    const std::int64_t count = (reinterpret_cast<std::intptr_t>(vector->End_8) -
                                reinterpret_cast<std::intptr_t>(vector->Begin_0)) / 52;
    const std::uint64_t position = index;
    if (position >= static_cast<std::uint64_t>(count)) {
        return LocomotorSubObject::Default_Key();
    }
    return static_cast<std::uint8_t*>(vector->Begin_0) + position * 52;
}
REIMPL_REPLACE(0x14054fc00, Element52_At_Or_Sentinel);

// ---- 0x140559b40 ----------------------------------------------------------
// Two-entry pointer array at +0x38. Index is unsigned; anything above 1
// (including negative values) returns null.
struct PairHolder38 {
    std::uint8_t Pad0[0x38];
    void* Items_38[2];
};
static_assert(offsetof(PairHolder38, Items_38) == 0x38);

void* Pointer_Pair_At_38(void* self, std::int32_t index) {
    auto* holder = static_cast<PairHolder38*>(self);
    if (static_cast<std::uint32_t>(index) > 1u) {
        return nullptr;
    }
    return holder->Items_38[index];
}
REIMPL_REPLACE(0x140559b40, Pointer_Pair_At_38);

// ---- 0x1405b1170 ----------------------------------------------------------
// Fleet drag and the event factory must install the same native virtual table.
void* Construct_SetGuiIndex_Event(void* self) {
    return ::new (self) SetGUIIndexEventClass();
}
REIMPL_REPLACE(0x1405b1170, Construct_SetGuiIndex_Event);

// ---- 0x1405b42c0 ----------------------------------------------------------
// Forwards to 0x140241df0 with a local record {int32 key; void* ptr} and a
// local output record; returns the byte at offset 8 of the output. Key -1 or a
// null pointer returns 0 without a call.
struct KeyPtrRecord {
    std::int32_t Key_0;
    std::uint8_t Pad_4[4];
    void* Ptr_8;
};
static_assert(offsetof(KeyPtrRecord, Ptr_8) == 0x8);

std::uint32_t Lookup_Key_Ptr_Flag(void* self, std::int32_t key, void* ptr) {
    if (key == -1 || ptr == nullptr) {
        return 0;
    }
    KeyPtrRecord record{key, {0, 0, 0, 0}, ptr};
    std::uint8_t output[16];  // written by 0x140241df0; only byte 8 is read
    static_cast<void*>(leaf::Insert_Integer_Pointer_QJ(self, output, &record));
    return output[8];
}
REIMPL_REPLACE(0x1405b42c0, Lookup_Key_Ptr_Flag);

// ---- 0x1405c4ec0 ----------------------------------------------------------
// Forwards to 0x1405c5060 with the int32 at +0x60 as the third argument and
// the fourth argument (r8 at entry) passed through in r9. Returns the second
// argument.
struct Field60Owner {
    std::uint8_t Pad0[0x60];
    std::int32_t Field_60;
};
static_assert(offsetof(Field60Owner, Field_60) == 0x60);

void* Forward_Field60_To_1405c5060(void* self, void* out, void* extra) {
    const std::int32_t count = static_cast<Field60Owner*>(self)->Field_60;
    leaf::Path_Bisector_OF(static_cast<void*>(self), static_cast<float*>(out), static_cast<std::uint32_t>(count));  // r9 unread
    return out;
}
REIMPL_REPLACE(0x1405c4ec0, Forward_Field60_To_1405c5060);

// ---- 0x1405f55c0 ----------------------------------------------------------
// Owner at +0x30 holds an index into the owner registry (global 0x140a16fd0).
// -1 gives null; otherwise the registry lookup (collision::Find_Owner_By_Index,
// registered at 0x140294bc0) is returned.
struct Owner30 {
    std::uint8_t Pad0[0x30];
    std::int32_t Index_30;
};
static_assert(offsetof(Owner30, Index_30) == 0x30);

void* Owner_Index_Lookup_Field30(void* self) {
    const std::int32_t index = static_cast<Owner30*>(self)->Index_30;
    if (index == -1) {
        return nullptr;
    }
    return collision::Find_Owner_By_Index(collision::Owner_Manager(), index);
}
REIMPL_REPLACE(0x1405f55c0, Owner_Index_Lookup_Field30);

// ---- 0x1405f6520 ----------------------------------------------------------
// Constructor of an object with vtable 0x1408a8ac8 (AIDiagnosticsClass RTTI
// name) that zeroes three pointers after the vtable and sets the byte at +0x20.
struct DiagnosticsObject21 {
    void* Vtable_0;
    void* Field_8;
    void* Field_10;
    void* Field_18;
    std::uint8_t Flag_20;
};
static_assert(offsetof(DiagnosticsObject21, Flag_20) == 0x20);

void* Construct_AIDiagnostics_Object21(void* self) {
    engine::ai::Install_Diagnostics_Table(self);
    auto* object = static_cast<DiagnosticsObject21*>(self);
    object->Field_8 = nullptr;
    object->Field_10 = nullptr;
    object->Field_18 = nullptr;
    object->Flag_20 = 1;
    return self;
}
REIMPL_REPLACE(0x1405f6520, Construct_AIDiagnostics_Object21);

}  // namespace

// Untyped entry point for other groups (leaf_api.hpp).
void* leaf::Construct_AIDiagnostics_Object21(void* self) {
    return ::Construct_AIDiagnostics_Object21(self);
}

// Entry point for other groups (leaf_api.hpp).
void* leaf::Construct_SetGuiIndex_Event(void* self) {
    return ::Construct_SetGuiIndex_Event(self);
}

namespace leaf {
bool Target_Field_2f4_Not_Minus_One(void* self) { return ::Target_Field_2f4_Not_Minus_One(self); }
}

namespace leaf { void* Construct_NameRef_Vector_Register_Flag(void* self) { return ::Construct_NameRef_Vector_Register_Flag(self); } }
namespace leaf { void* Construct_NameRef_Vector_Compare_Then_Register(void* self, void* other) { return ::Construct_NameRef_Vector_Compare_Then_Register(self, other); } }

namespace leaf { void* Pointer_Pair_At_38(void* self,std::int32_t index) { return ::Pointer_Pair_At_38(self,index); } }

namespace leaf { void* Owner_Index_Lookup_Field30(void* self) { return ::Owner_Index_Lookup_Field30(self); } }  // 0x1405f55c0
namespace leaf { std::int32_t Count_Entries_Without_Flag2_Entry(void* unused, void* self) { return ::Count_Entries_Without_Flag2(unused, self); } }  // 0x1403f9530
namespace leaf { void* Init_Key_Record_Mask_3fffff_Entry(void* self) { return ::Init_Key_Record_Mask_3fffff(self); } }  // 0x1404ad510
namespace leaf { std::uint32_t Lookup_Key_Ptr_Flag_Entry(void* self, std::int32_t key, void* ptr) { return ::Lookup_Key_Ptr_Flag(self, key, ptr); } }  // 0x1405b42c0

namespace leaf {
void* Find_Element_By_Key_Int_20_Entry(void* self, std::int32_t key) {
    return ::Find_Element_By_Key_Int_20(self, key);
}
}

namespace leaf {
bool Flag_Clear_And_Value_Positive_Entry(void* record,void* owner) {
    return ::Flag_Clear_And_Value_Positive(record,owner);
}
}

namespace leaf {
void* Find_Element_By_Key_From_Source_38_Entry(void* self,void* query) {
    return ::Find_Element_By_Key_From_Source_38(self,query);
}
std::uint32_t Query_Collision_Mask_Entry(void* self,void* query) {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(::Find_Element_By_Key_From_Source_38(self,query)));
}
}

void LocomotorSubObject::Reset() {
    ::Reset_Two_Vectors_And_Fields(this);
}

namespace {alignas(16) constinit LocomotorPathKey default_path_key{{},{},0,{},0x3fffff,0};}
LocomotorPathKey* LocomotorSubObject::Default_Key() noexcept {return &default_path_key;}
LocomotorPathKey* LocomotorSubObject::Key_Or_Default(std::uint32_t index) {
    return static_cast<LocomotorPathKey*>(::Element52_At_Or_Sentinel(this,index));
}

float* behaviors::Locomotor_Path_Bisector(void* path,void* output,void* context){return static_cast<float*>(::Forward_Field60_To_1405c5060(path,output,context));}

namespace leaf {void* Pointer_Element_At_C8_Entry(void* context,void* object,std::uint32_t index){return ::Pointer_Element_At_C8(context,object,index);}}
