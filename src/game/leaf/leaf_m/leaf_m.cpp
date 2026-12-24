#include "game/foundation/memory.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/console/storage.hpp"
// Leaf group m: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted.
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"

namespace {

// The game's allocator (WORKER_GUIDE: operator new 0x140769c58, delete 0x140769c94).
constexpr std::uintptr_t kOperatorNew = 0x140769c58;
constexpr std::uintptr_t kOperatorDelete = 0x140769c94;

// Console lazy storage and lifetime are owned by game/console/storage.cpp.

// ---- 0x140047a20 ----------------------------------------------------------
// Owned buffer header. Bit 31 of the flags word is set when the data was
// allocated from GetProcessHeap rather than operator new.
struct OwnedBufferHeader {
    std::int32_t Field_0;
    std::int32_t Field_4;
    std::uint8_t Pad8[8];
    void* Data_10;
    std::int32_t Count_18;
    std::uint32_t Flags_1c;
    void* Field_20;
    void* Field_28;
    std::uint8_t Flag_30;
};
static_assert(offsetof(OwnedBufferHeader, Field_4) == 0x4);
static_assert(offsetof(OwnedBufferHeader, Data_10) == 0x10);
static_assert(offsetof(OwnedBufferHeader, Count_18) == 0x18);
static_assert(offsetof(OwnedBufferHeader, Flags_1c) == 0x1c);
static_assert(offsetof(OwnedBufferHeader, Field_20) == 0x20);
static_assert(offsetof(OwnedBufferHeader, Field_28) == 0x28);
static_assert(offsetof(OwnedBufferHeader, Flag_30) == 0x30);

// Original name unknown. Frees the data block (if any) and resets the header.
// Only the flag bit 31 survives; the low flag bits are cleared.
void Reset_Owned_Buffer(void* self) {
    auto* header = static_cast<OwnedBufferHeader*>(self);
    header->Field_0 = 0;
    header->Field_4 = -1;
    void* data = header->Data_10;
    if (data != nullptr) {
        if ((header->Flags_1c & 0x80000000u) == 0) {
            foundation::Deallocate(data);
        } else {
            HeapFree(GetProcessHeap(), 0, data);
        }
        header->Flags_1c &= 0x80000000u;
        header->Data_10 = nullptr;
        header->Count_18 = 0;
    }
    header->Field_20 = nullptr;
    header->Field_28 = nullptr;
    header->Flag_30 = 1;
}
REIMPL_REPLACE(0x140047a20, Reset_Owned_Buffer);

// ---- 0x140066590 ----------------------------------------------------------
// Layout of DynamicVectorClass<std::string> (game/io/dynamic_vector.hpp): the
// flags word holds VectorMax in bits 0-30 and IsAllocated in bit 31.
struct StringDynamicVector {
    void* VTable_0;
    void* Vector_8;
    std::int32_t ActiveCount_10;
    std::uint32_t Flags_14;
};
static_assert(offsetof(StringDynamicVector, Vector_8) == 0x8);
static_assert(offsetof(StringDynamicVector, ActiveCount_10) == 0x10);
static_assert(offsetof(StringDynamicVector, Flags_14) == 0x14);

// Body of the DynamicVectorClass<std::string> destructor (base method; the
// derived destructors call it). Sets the class vtable, frees the element
// array and clears the count and capacity.
void String_DynamicVector_Destroy_Body(void* self) {
    auto* vector = static_cast<StringDynamicVector*>(self);
    engine::modes::Install_Vector_Table(self,engine::modes::Vector_Kind::Strings);
    void* data = vector->Vector_8;
    if (data != nullptr) {
        if ((vector->Flags_14 & 0x80000000u) == 0) {
            leaf::Delete_Strings_KO(data, std::uint32_t{3});
        } else {
            HeapFree(GetProcessHeap(), 0, data);
        }
        vector->Flags_14 &= 0x80000000u;
        vector->Vector_8 = nullptr;
        vector->ActiveCount_10 = 0;
    }
}
REIMPL_REPLACE(0x140066590, String_DynamicVector_Destroy_Body);

// ---- 0x14013d250 ----------------------------------------------------------
// Original name unknown. Returns the pointer at +0x38, or null for a null object.
struct Field38Owner {
    std::uint8_t Pad0[0x38];
    void* Field_38;
};
static_assert(offsetof(Field38Owner, Field_38) == 0x38);

void* Get_Field_38_Or_Null(void* self) {
    if (self == nullptr) {
        return nullptr;
    }
    return static_cast<Field38Owner*>(self)->Field_38;
}
REIMPL_REPLACE(0x14013d250, Get_Field_38_Or_Null);


// ---- 0x140172d60 ----------------------------------------------------------
// Searches the holder list at owner+0xd0..+0xd8 for the first holder whose
// object at +0x118 has an int32 id at +0x410 equal to `id`. When `index_out`
// is not null it receives the holder's index, or 0xffffffff when none matches.
struct IdObject {
    std::uint8_t Pad0[0x410];
    std::int32_t Id_410;
};
static_assert(offsetof(IdObject, Id_410) == 0x410);

struct IdHolder {
    std::uint8_t Pad0[0x118];
    IdObject* Object_118;
};
static_assert(offsetof(IdHolder, Object_118) == 0x118);

struct HolderListOwner {
    std::uint8_t Pad0[0xd0];
    IdHolder** Begin_d0;
    IdHolder** End_d8;
};
static_assert(offsetof(HolderListOwner, Begin_d0) == 0xd0);
static_assert(offsetof(HolderListOwner, End_d8) == 0xd8);


// ---- 0x1401a83f0 ----------------------------------------------------------
// Address of element `index` of a strided array. Mode 0: the base address
// plus index * stride, where the product is a 32-bit multiply. Any other mode:
// the element of a pointer array.
struct StridedArray {
    std::int32_t Mode_0;
    std::uint8_t Pad4[4];
    void* Data_8;
    std::int32_t Stride_10;
};
static_assert(offsetof(StridedArray, Data_8) == 0x8);
static_assert(offsetof(StridedArray, Stride_10) == 0x10);



// ---- 0x1401c3a80 ----------------------------------------------------------
// Keyed dispatch over the list at owner+0x90 (sentinel head). Does nothing
// unless the pointer at +0x98 is set. Finds the first node whose entry has
// flag byte +0xe0 equal to zero and int32 key +0 equal to `key`. The object
// named by `name` in that entry (0x1401e1ef0) is then handed to 0x1401eb330
// as a tail call: (object, p4, p5, p6, p7). The original stores p7 over the low
// byte of the stack slot holding p5 before jumping, so the target sees p7 as
// its fifth argument. This is equivalent to passing p7 as the fifth argument.
// Seven arguments: four in registers, three on the stack (confirmed at callers).
struct KeyedEntry {
    std::int32_t Key_0;
    std::uint8_t Pad4[0xdc];
    std::uint8_t Flag_e0;
};
static_assert(offsetof(KeyedEntry, Flag_e0) == 0xe0);

struct KeyedNode {
    KeyedNode* Next_0;
    std::uint8_t Pad8[8];
    KeyedEntry* Entry_10;
};
static_assert(offsetof(KeyedNode, Entry_10) == 0x10);

struct KeyedListOwner {
    std::uint8_t Pad0[0x90];
    KeyedNode* Sentinel_90;
    void* Gate_98;
};
static_assert(offsetof(KeyedListOwner, Sentinel_90) == 0x90);
static_assert(offsetof(KeyedListOwner, Gate_98) == 0x98);

void Dispatch_Keyed_Entry(void* self, std::int32_t key, void* name, void* p4, void* p5,
                          std::int32_t p6, std::uint8_t p7) {
    auto* owner = static_cast<KeyedListOwner*>(self);
    if (owner->Gate_98 == nullptr) {
        return;
    }
    KeyedNode* sentinel = owner->Sentinel_90;
    KeyedNode* node = sentinel->Next_0;
    if (node == sentinel) {
        return;
    }
    KeyedEntry* entry = nullptr;
    for (;;) {
        KeyedEntry* candidate = node->Entry_10;
        if (candidate->Flag_e0 == 0 && candidate->Key_0 == key) {
            entry = candidate;
            break;
        }
        node = node->Next_0;
        if (node == sentinel) {
            return;
        }
    }
    if (entry == nullptr) {
        return;
    }
    void* object = leaf::Find_Entry_By_Name(entry, static_cast<const std::string*>(name));
    if (object == nullptr) {
        return;
    }
    leaf::Set_Custom_Image_PO(object, p4, static_cast<const float*>(p5), p6, p7);
}
REIMPL_REPLACE(0x1401c3a80, Dispatch_Keyed_Entry);

}  // namespace

namespace engine::ui {
void Set_Named_Custom_Image(void* manager,std::uint32_t id,const void* name,void* texture,const float* color,std::uint32_t blend,std::uint8_t borders) {
    Dispatch_Keyed_Entry(manager,std::bit_cast<std::int32_t>(id),const_cast<void*>(name),texture,const_cast<float*>(color),std::bit_cast<std::int32_t>(blend),borders);
}
}

// ---- 0x14012d480 ----------------------------------------------------------
// Forwarded from recovered code, so registered under the leaf namespace.
// Original name unknown. Copies the 0x30-byte record into the row at `index`
// of the table at owner+0xe8 (rows start at +0x58 of that table), then sets
// bit 5 of the flag byte at owner+0x30.
namespace {

struct RecordRow {
    std::uint32_t Words[12];
};
static_assert(sizeof(RecordRow) == 0x30);

struct RecordRowTable {
    std::uint8_t Pad0[0x58];
    RecordRow* Rows_58;
};
static_assert(offsetof(RecordRowTable, Rows_58) == 0x58);

struct RecordOwner {
    std::uint8_t Pad0[0x30];
    std::uint8_t Flags_30;
    std::uint8_t Pad31[0xb7];
    RecordRowTable* Table_e8;
};
static_assert(offsetof(RecordOwner, Flags_30) == 0x30);
static_assert(offsetof(RecordOwner, Table_e8) == 0xe8);

}  // namespace

void leaf::Store_Record_And_Set_Flag20(void* owner, std::int32_t index, const void* record) {
    auto* self = static_cast<RecordOwner*>(owner);
    RecordRow* row = self->Table_e8->Rows_58 + index;
    const auto* source = static_cast<const RecordRow*>(record);
    for (std::size_t i = 0; i < 12; ++i) {
        row->Words[i] = source->Words[i];
    }
    self->Flags_30 = static_cast<std::uint8_t>(self->Flags_30 | 0x20);
}
REIMPL_REPLACE(0x14012d480, leaf::Store_Record_And_Set_Flag20);

// ---- 0x14012dca0 ----------------------------------------------------------
// Forwarded from recovered code, so registered under the leaf namespace.
// Original name unknown. Largest int32 at +0xc4 of the objects referenced by
// the 16-byte entries between owner+0xf0 and owner+0xf8; -1 when empty.
namespace {

struct ObjectWithC4 {
    std::uint8_t Pad0[0xc4];
    std::int32_t Value_c4;
};
static_assert(offsetof(ObjectWithC4, Value_c4) == 0xc4);

struct ObjectEntry {
    std::uint8_t Pad0[8];
    ObjectWithC4* Object_8;
};
static_assert(sizeof(ObjectEntry) == 0x10);

struct ObjectEntryOwner {
    std::uint8_t Pad0[0xf0];
    ObjectEntry* First_f0;
    ObjectEntry* End_f8;
};
static_assert(offsetof(ObjectEntryOwner, First_f0) == 0xf0);
static_assert(offsetof(ObjectEntryOwner, End_f8) == 0xf8);

}  // namespace

std::int32_t leaf::Max_Object_Field_C4(void* owner) {
    auto* self = static_cast<ObjectEntryOwner*>(owner);
    std::int32_t best = -1;
    const auto count = static_cast<std::size_t>(self->End_f8 - self->First_f0);
    for (std::size_t i = 0; i < count; ++i) {
        const std::int32_t value = self->First_f0[i].Object_8->Value_c4;
        if (value > best) {
            best = value;
        }
    }
    return best;
}
REIMPL_REPLACE(0x14012dca0, leaf::Max_Object_Field_C4);

namespace leaf {

// Entry point for other groups (0x140172d60 is registered above).

}  // namespace leaf

namespace leaf {
void Reset_Owned_Buffer(void* self) { ::Reset_Owned_Buffer(self); }
}
namespace leaf { void String_DynamicVector_Destroy_Body(void* self) { ::String_DynamicVector_Destroy_Body(self); } }  // 0x140066590
