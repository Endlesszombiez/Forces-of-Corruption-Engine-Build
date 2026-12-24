#include "game/foundation/property_registry.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_dy/record_access.hpp"
// Leaf group dy: small record routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"

namespace leaf_dy {
namespace {

// Record of 0x30 bytes: a NameRef-like value (char* plus qword, copied through
// 0x1404c3d60) at +0, and a std::string copy-constructed at +0x10 through
// 0x14001e680.
struct NameRefAndText {
    std::uint8_t NameRef00[0x10];
    std::uint8_t Text10[0x20];
};
static_assert(sizeof(NameRefAndText) == 0x30);
static_assert(offsetof(NameRefAndText, Text10) == 0x10);

// Record of 0x28 bytes: qword key at +0, DynamicVectorClass<NameReferenceClass>
// at +8 (0x20 bytes, built by 0x1404c3a80).
struct QwordKeyVectorRecord {
    std::uint64_t Key00;
    std::uint8_t Vector08[0x20];
};
static_assert(sizeof(QwordKeyVectorRecord) == 0x28);
static_assert(offsetof(QwordKeyVectorRecord, Vector08) == 0x8);

// Record of 0x28 bytes: dword key at +0, std::string at +8 (0x14001e680).
struct DwordKeyTextRecord {
    std::int32_t Key00;
    std::uint8_t Unknown04[4];
    std::uint8_t Text08[0x20];
};
static_assert(sizeof(DwordKeyTextRecord) == 0x28);
static_assert(offsetof(DwordKeyTextRecord, Text08) == 0x8);

// Record of 0x28 bytes: dword key at +0, DynamicVectorClass at +8 (0x1404c3ad0).
struct DwordKeyVectorRecord {
    std::int32_t Key00;
    std::uint8_t Unknown04[4];
    std::uint8_t Vector08[0x20];
};
static_assert(sizeof(DwordKeyVectorRecord) == 0x28);
static_assert(offsetof(DwordKeyVectorRecord, Vector08) == 0x8);

// Qword key record of 0x28 bytes (see QwordKeyVectorRecord).
struct QwordKeyRecord {
    std::uint64_t Key00;
    std::uint8_t Vector08[0x20];
};
static_assert(sizeof(QwordKeyRecord) == 0x28);

// std::string as laid out by the game's STL: inline buffer at +0 (16 bytes),
// size at +0x10, capacity at +0x18.
struct EmptyTextString {
    std::uint64_t Buffer00;
    std::uint8_t Buffer08[8];
    std::uint64_t Size10;
    std::uint64_t Capacity18;
};
static_assert(sizeof(EmptyTextString) == 0x20);
static_assert(offsetof(EmptyTextString, Size10) == 0x10);
static_assert(offsetof(EmptyTextString, Capacity18) == 0x18);

// Two empty strings, the second at +0x20.
struct TwoEmptyTexts {
    EmptyTextString First;
    EmptyTextString Second;
};
static_assert(sizeof(TwoEmptyTexts) == 0x40);
static_assert(offsetof(TwoEmptyTexts, Second) == 0x20);

// Vector of 0x28-byte records (begin at +0x28, end at +0x30) whose element holds
// an owned pointer at +0x10.
struct OwnedRecord {
    std::uint8_t Unknown00[0x10];
    void* Owned10;
    std::uint8_t Unknown18[0x10];
};
static_assert(sizeof(OwnedRecord) == 0x28);
static_assert(offsetof(OwnedRecord, Owned10) == 0x10);

struct OwnedRecordVector {
    std::uint8_t Unknown00[0x28];
    OwnedRecord* Begin28;
    OwnedRecord* End30;
};
static_assert(offsetof(OwnedRecordVector, Begin28) == 0x28);
static_assert(offsetof(OwnedRecordVector, End30) == 0x30);

}  // namespace

// 0x140515dc0. Builds a NameRef-like value from the second argument (0x1404c3d60)
// and copy-constructs the std::string from the third argument (0x14001e680).
// Returns self.
void* Construct_NameRef_And_Text(void* self, const void* name, const void* text) {
    auto* record = static_cast<NameRefAndText*>(self);
    static_cast<void*>(leaf::Copy_Registered_String_QE(self, name));
    try {leaf::Copy_String_Construct(static_cast<void*>(record->Text10), text);}
    catch(...) {foundation::Destroy_Name_Reference(self);throw;}
    return self;
}
REIMPL_REPLACE(0x140515dc0, leaf_dy::Construct_NameRef_And_Text);

// 0x140515df0. Stores the qword at *source as the key, then builds the
// NameRef vector at +8 from the third argument (0x1404c3a80). Returns self.
void* Construct_Qword_Key_And_Vector(void* self, const void* key, const void* other) {
    return foundation::Construct_Name_Reference_Record(self,key,other,true);
}
REIMPL_REPLACE(0x140515df0, leaf_dy::Construct_Qword_Key_And_Vector);

// 0x140515e20. Stores the dword at *source as the key, then copy-constructs the
// std::string at +8 from the third argument (0x14001e680). Returns self.
void* Construct_Dword_Key_And_Text(void* self, const void* key, const void* text) {
    auto* record = static_cast<DwordKeyTextRecord*>(self);
    record->Key00 = *static_cast<const std::int32_t*>(key);
    leaf::Copy_String_Construct(static_cast<void*>(record->Text08), text);
    return self;
}
REIMPL_REPLACE(0x140515e20, leaf_dy::Construct_Dword_Key_And_Text);

// 0x140515e50. Stores the dword at *source as the key, then builds the NameRef
// vector at +8 from the third argument (0x1404c3a80). Returns self.
void* Construct_Dword_Key_And_Vector(void* self, const void* key, const void* other) {
    return foundation::Construct_Name_Reference_Record(self,key,other,false);
}
REIMPL_REPLACE(0x140515e50, leaf_dy::Construct_Dword_Key_And_Vector);

// 0x140515eb0. Makes an object of two empty std::strings (at +0 and +0x20). Only
// the first qword of each inline buffer is written; the original leaves bytes
// 8..15 alone and so does this. Returns self.
void* Init_Two_Empty_Text_Strings(void* self) {
    auto* pair = static_cast<TwoEmptyTexts*>(self);
    pair->First.Buffer00 = 0;
    pair->First.Size10 = 0;
    pair->First.Capacity18 = 0xf;
    pair->Second.Buffer00 = 0;
    pair->Second.Size10 = 0;
    pair->Second.Capacity18 = 0xf;
    return self;
}
REIMPL_REPLACE(0x140515eb0, leaf_dy::Init_Two_Empty_Text_Strings);

// 0x1405177e0. Releases the owned pointer at +0x10 of every record (0x1404c4770,
// recovered as leaf::Release_Owned_Pointer_Base), then sets end = begin.
// Returns nothing meaningful.
void Release_Owned_Records_And_Clear(void* self) {
    auto* vector = static_cast<OwnedRecordVector*>(self);
    OwnedRecord* record = vector->Begin28;
    OwnedRecord* end = vector->End30;
    for (; record != end; ++record) {
        leaf::Release_Owned_Pointer_Base(&record->Owned10);
    }
    vector->End30 = vector->Begin28;
}
REIMPL_REPLACE(0x1405177e0, leaf_dy::Release_Owned_Records_And_Clear);

// 0x140518c50. Wrapper with no logic of its own: calls 0x1405180d0 with the
// table at 0x140a2bf90, the object's first qword as the sorted array (count
// 0x37e) and the two stack arguments forwarded as its last two. The name of the
// routine is unknown; the wrapper only forwards.
bool Lookup_Sorted_Table_Entry(void* self, const void* name, void* value, void* parser,
                               void* target, std::uint8_t flag) {
    const void* sorted = *static_cast<void**>(self);
    return leaf::Parse_Named_Property(self, name, value, parser, foundation::Property_Descriptors(0x140a2bf90), sorted,
                                      0x37e, target, flag);
}
REIMPL_REPLACE(0x140518c50, leaf_dy::Lookup_Sorted_Table_Entry);

// 0x14051f040. Initializes count records: key 0 (dword) and the NameRef vector
// at +8 through 0x1404c3ad0 (recovered as leaf::Construct_NameRef_Vector_Register_Flag).
// The first argument is not read. Returns the end pointer.
void* Init_Dword_Key_Records(void*, void* begin, std::uint64_t count) {
    return foundation::Initialize_Name_Reference_Record_Range(begin,count,false);
}
REIMPL_REPLACE(0x14051f040, leaf_dy::Init_Dword_Key_Records);

// 0x14051f090. Same as Init_Dword_Key_Records with a qword key of 0.
void* Init_Qword_Key_Records(void*, void* begin, std::uint64_t count) {
    return foundation::Initialize_Name_Reference_Record_Range(begin,count,true);
}
REIMPL_REPLACE(0x14051f090, leaf_dy::Init_Qword_Key_Records);

}  // namespace leaf_dy
