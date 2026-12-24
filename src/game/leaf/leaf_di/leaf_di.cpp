#include "game/leaf/leaf_di/leaf_api_di.hpp"
#include "game/modes/manager.hpp"
// Leaf group di: small original routines called from a few places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown; routines are named by what they
// do. Routines that could not be reproduced exactly are listed in REPORT.txt,
// not written here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"

// Recovered object registry lookup (collision/object_lookup.cpp, REIMPL 0x1402aca60).
namespace collision {
void* Find_Object_By_Id(void* registry, std::uint32_t id);
}  // namespace collision

namespace {

// ---- layouts ----------------------------------------------------------------

// Global at 0x140b15418 holds a pointer to this holder (read at run time).
// Original name unknown.
struct ServiceHolder {
    std::uint8_t Pad_0[0x18];
    void* Target_18;
};
static_assert(offsetof(ServiceHolder, Target_18) == 0x18);

// Record reached through owner+0x178. Original name unknown.
struct RecordObject {
    std::uint8_t Pad_0[0x8];
    std::int32_t Value_8;
    std::uint8_t Flag_c;
};
static_assert(offsetof(RecordObject, Value_8) == 0x8);
static_assert(offsetof(RecordObject, Flag_c) == 0xc);

// Object reached through owner+0x1a0. Original name unknown.
struct InnerObject {
    std::uint8_t Pad_0[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(InnerObject, Value_50) == 0x50);

// Object reached through owner+0x1d0. Original name unknown.
struct FloatHolder {
    std::uint8_t Pad_0[0x8];
    float Value_8;
};
static_assert(offsetof(FloatHolder, Value_8) == 0x8);

// Object reached through owner+0x1f0. Original name unknown.
struct LevelObject {
    std::uint8_t Pad_0[0x58];
    std::int32_t Value_58;
};
static_assert(offsetof(LevelObject, Value_58) == 0x58);

// Descriptor that 0x140397d90 returns for id 0x26. Original name unknown.
struct DescriptorObject {
    std::uint8_t Pad_0[0xa0];
    std::int32_t Value_a0;
};
static_assert(offsetof(DescriptorObject, Value_a0) == 0xa0);

// Owner object reached through the +0x28 pointer of the routines' object.
// Original name unknown; only the pointers the routines read are named.
struct OwnerObject {
    std::uint8_t Pad_0[0x178];
    RecordObject* Record_178;
    std::uint8_t Pad_180[0x20];
    InnerObject* Inner_1a0;
    std::uint8_t Pad_1a8[0x28];
    FloatHolder* Float_1d0;
    std::uint8_t Pad_1d8[0x18];
    LevelObject* Level_1f0;
};
static_assert(offsetof(OwnerObject, Record_178) == 0x178);
static_assert(offsetof(OwnerObject, Inner_1a0) == 0x1a0);
static_assert(offsetof(OwnerObject, Float_1d0) == 0x1d0);
static_assert(offsetof(OwnerObject, Level_1f0) == 0x1f0);

// Object whose +0x28 pointer leads to the owner. Original name unknown.
struct DiObject {
    std::uint8_t Pad_0[0x28];
    OwnerObject* Owner_28;
};
static_assert(offsetof(DiObject, Owner_28) == 0x28);

// 0x78-byte record initialized by Init_Defaults_Record. Original name unknown.
struct DefaultsRecord {
    std::uint64_t Pointers_0[8];  // 0x00-0x3f, zeroed
    std::int32_t Count_40;
    std::int32_t Value_44;
    std::int32_t Value_48;
    std::int32_t Value_4c;
    std::int32_t Value_50;
    float Scale_54;
    float Scale_58;
    std::int32_t Zero_5c;
    float Scale_60;
    float Scale_64;
    std::int32_t Value_68;
    std::uint8_t Flag_6c;
    std::uint8_t Pad_6d[3];
    std::int32_t Value_70;
    std::int32_t Value_74;
};
static_assert(offsetof(DefaultsRecord, Count_40) == 0x40);
static_assert(offsetof(DefaultsRecord, Value_44) == 0x44);
static_assert(offsetof(DefaultsRecord, Value_48) == 0x48);
static_assert(offsetof(DefaultsRecord, Value_4c) == 0x4c);
static_assert(offsetof(DefaultsRecord, Value_50) == 0x50);
static_assert(offsetof(DefaultsRecord, Scale_54) == 0x54);
static_assert(offsetof(DefaultsRecord, Scale_58) == 0x58);
static_assert(offsetof(DefaultsRecord, Zero_5c) == 0x5c);
static_assert(offsetof(DefaultsRecord, Scale_60) == 0x60);
static_assert(offsetof(DefaultsRecord, Scale_64) == 0x64);
static_assert(offsetof(DefaultsRecord, Value_68) == 0x68);
static_assert(offsetof(DefaultsRecord, Flag_6c) == 0x6c);
static_assert(offsetof(DefaultsRecord, Value_70) == 0x70);
static_assert(offsetof(DefaultsRecord, Value_74) == 0x74);
static_assert(sizeof(DefaultsRecord) == 0x78);

// 0x30-byte element copied by Copy_Records_Forward. Original name unknown; the
// copy moves the eight dwords at +0, the byte at +0x20 and the qword at +0x28.
struct Record30 {
    std::uint32_t Words_0[8];
    std::uint8_t Flag_20;
    std::uint8_t Pad_21[7];
    std::uint64_t Handle_28;
};
static_assert(sizeof(Record30) == 0x30);
static_assert(offsetof(Record30, Flag_20) == 0x20);
static_assert(offsetof(Record30, Handle_28) == 0x28);

// ---- routines ---------------------------------------------------------------

// Original name unknown. Returns the int32 at +0x50 of the object at
// owner+0x1a0, or -1 when that object is absent.
std::int32_t Get_Inner_Int_50_Or_Minus_One(DiObject* self) {
    InnerObject* inner = self->Owner_28->Inner_1a0;
    if (inner == nullptr) {
        return -1;
    }
    return inner->Value_50;
}
REIMPL_REPLACE(0x14058bb40, Get_Inner_Int_50_Or_Minus_One);

// Original name unknown. Returns the float at +8 of the object at owner+0x1d0,
// or 1.0f when that object is absent (1.0f is the .rdata constant at 0x1407ffaf8).
float Get_Float_8_Or_One(DiObject* self) {
    FloatHolder* holder = self->Owner_28->Float_1d0;
    if (holder == nullptr) {
        return 1.0f;
    }
    return holder->Value_8;
}
REIMPL_REPLACE(0x14058cd80, Get_Float_8_Or_One);

// Original name unknown. Calls 0x140397d90(owner, 0x26), which returns a
// descriptor, then returns (level->+0x58 >= descriptor->+0xa0) as a signed
// comparison. The level pointer is read before that call.
bool Level_At_Least_Descriptor_Value(DiObject* self) {
    OwnerObject* owner = self->Owner_28;
    LevelObject* level = owner->Level_1f0;
    DescriptorObject* descriptor =
        static_cast<DescriptorObject*>(leaf::Scan_Records_From_Index_Entry(owner, std::uint64_t{0x26}));
    return level->Value_58 >= descriptor->Value_a0;
}
REIMPL_REPLACE(0x14058f840, Level_At_Least_Descriptor_Value);

// Original name unknown. Calls 0x1404c36f0 (true when the counter at +0x3c is
// positive); when that is false, calls 0x1404c30b0 (advances the counter). Then,
// unless the record at owner+0x178 is absent or already holds 0x3fffff at +8,
// calls collision::Find_Object_By_Id (0x1402aca60) with the record's +8 value
// as its id (edx, zero-extended by the original's `mov edx, dword`). When that
// returns non-null, calls 0x1402a64f0 with the global holder's target and the
// result. Finally the record gets 0x3fffff at +8 and 0 at +0xc.
void Refresh_Record_Unless_Default(DiObject* self) {
    if (!static_cast<bool>(leaf::Has_Positive_Count_SB(self))) {
        // BehaviorClass::Count_Up (0x1404c30b0), called directly rather than
        // through the vtable.
        reinterpret_cast<BehaviorClass*>(self)->BehaviorClass::Count_Up();
    }
    OwnerObject* owner = self->Owner_28;
    RecordObject* record = owner->Record_178;
    if (record == nullptr || record->Value_8 == 0x3fffff) {
        return;
    }
    ServiceHolder* holder = *engine::modes::Manager_Field<ServiceHolder*,0x38>();
    void* found = collision::Find_Object_By_Id(holder->Target_18,
                                               static_cast<std::uint32_t>(record->Value_8));
    if (found != nullptr) {
        holder = *engine::modes::Manager_Field<ServiceHolder*,0x38>();
        leaf::Queue_Object_Removal_ZJ(holder->Target_18, found);
    }
    record->Value_8 = 0x3fffff;
    record->Flag_c = 0;
}
REIMPL_REPLACE(0x140592420, Refresh_Record_Unless_Default);

// Original name unknown. Writes the default values of a 0x78-byte record and
// returns the record pointer (the original leaves `this` in rax).
DefaultsRecord* Init_Defaults_Record(DefaultsRecord* self) {
    for (std::uint64_t& pointer : self->Pointers_0) {
        pointer = 0;
    }
    self->Count_40 = 0;
    self->Value_44 = -1;
    self->Value_48 = 0x3fffff;
    self->Value_4c = 0x3fffff;
    self->Value_50 = 0;
    self->Scale_54 = 1.0f;
    self->Scale_58 = 1.0f;
    self->Zero_5c = 0;
    self->Scale_60 = 1.0f;
    self->Scale_64 = 1.0f;
    self->Value_68 = 0x1000000;
    self->Flag_6c = 1;
    self->Value_70 = 0x3f;
    self->Value_74 = 0x1010100;
    return self;
}
REIMPL_REPLACE(0x1405967d0, Init_Defaults_Record);

// Original name unknown. Returns true for the inputs 6, 7, 15, 16, 17, 18, 20,
// 21 and 22 (a jump table over 6..22 at 0x14059e6b0 whose other inputs, and
// everything outside the range, return false).
bool Is_Kind_In_Set_6_To_22(std::int32_t kind) {
    switch (kind) {
        case 6:
        case 7:
        case 15:
        case 16:
        case 17:
        case 18:
        case 20:
        case 21:
        case 22:
            return true;
        default:
            return false;
    }
}
REIMPL_REPLACE(0x14059e6b0, Is_Kind_In_Set_6_To_22);

// Original name unknown. Copies the n elements in [first, last) to dest, in
// order, with a forward loop that steps the source by 0x30 until it equals last
// (so a misaligned range overruns, as the original does). The first argument
// register (rcx) is not read. The original's rax on exit is the end pointer
// after a copy and garbage when the range is empty; callers are assumed not to
// use it.
void Copy_Records_Forward(void*, Record30* first, Record30* last, Record30* dest) {
    for (Record30* source = first; source != last; ++source, ++dest) {
        for (std::size_t word = 0; word < 8; ++word) {
            dest->Words_0[word] = source->Words_0[word];
        }
        dest->Flag_20 = source->Flag_20;
        dest->Handle_28 = source->Handle_28;
    }
}
REIMPL_REPLACE(0x14059ed30, Copy_Records_Forward);

}  // namespace

namespace leaf_di {void Copy_Records48_Forward(void* owner,void* first,void* last,void* destination){::Copy_Records_Forward(owner,static_cast<Record30*>(first),static_cast<Record30*>(last),static_cast<Record30*>(destination));}}

namespace leaf_di {
void* Initialize_Path_Request(void* self) {
    return Init_Defaults_Record(static_cast<DefaultsRecord*>(self));
}
}

namespace leaf_di {
bool Is_Fast_Path_Move(std::uint32_t mode) {
    return ::Is_Kind_In_Set_6_To_22(static_cast<std::int32_t>(mode));
}
}
