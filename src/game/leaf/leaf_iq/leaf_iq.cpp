#include "game/events/ev_b/set_ability_autofire_event.hpp"
#include "game/foundation/name_references.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
// Leaf group iq: STL helper instantiations (STL round, see STL_ROUND.txt).

#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_iq/leaf_api_iq.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

using game_stl::ListNode;

// ---------------------------------------------------------------------------
// Shared layouts
// ---------------------------------------------------------------------------

// Two std::strings: First at +0, Second at +0x20.
struct StringPair40 {
    game_stl::String First;
    game_stl::String Second;
};
static_assert(sizeof(StringPair40) == 0x40);
static_assert(offsetof(StringPair40, Second) == 0x20);

// 0x50-byte list node: link at +0, the string pair at +0x10.
struct PairListNode50 {
    ListNode Link;
    StringPair40 Pair;
};
static_assert(sizeof(PairListNode50) == 0x50);
static_assert(offsetof(PairListNode50, Pair) == 0x10);

// 0x50-byte element with a destructor; only the size matters here.
struct Record50 {
    std::uint8_t Unknown00[0x50];
};
static_assert(sizeof(Record50) == 0x50);

// 0x28-byte element with a destructor at +8; only the size matters here.
struct Record40 {
    std::uint8_t Unknown00[0x28];
};
static_assert(sizeof(Record40) == 0x28);

// 0x30-byte element: a std::string at +8 (tidied by 0x14001ec10), the rest unknown.
struct Name8Record30 {
    std::uint8_t Unknown00[8];
    game_stl::String Name08;
    std::uint8_t Unknown28[8];
};
static_assert(sizeof(Name8Record30) == 0x30);
static_assert(offsetof(Name8Record30, Name08) == 0x8);

// 0x30-byte element: a std::string at +0, an owned pointer at +0x20.
struct OwnedNameRecord30 {
    game_stl::String Name00;
    void* Owned20;
    std::uint8_t Unknown28[8];
};
static_assert(sizeof(OwnedNameRecord30) == 0x30);
static_assert(offsetof(OwnedNameRecord30, Owned20) == 0x20);

// 0xa0-byte record: a string at +0, plain fields, and a vector at +0x88.
struct Record160 {
    game_stl::String Name00;
    std::uint32_t Dword20;
    std::uint8_t Unknown24[4];
    game_stl::Vector<std::uint8_t> Vector28;  // moved: the source is cleared
    std::uint64_t Qword40;
    std::uint64_t Qword48;
    std::uint32_t Dword50;
    std::uint32_t Dword54;
    std::uint64_t Qword58;
    std::uint64_t Qword60;
    std::uint64_t Qword68;
    std::uint64_t Qword70;
    std::uint64_t Qword78;
    std::uint32_t Dword80;
    std::uint8_t Unknown84[4];
    game_stl::Vector<std::uint8_t> Vector88;
};
static_assert(sizeof(Record160) == 0xa0);
static_assert(offsetof(Record160, Dword20) == 0x20);
static_assert(offsetof(Record160, Vector28) == 0x28);
static_assert(offsetof(Record160, Dword50) == 0x50);
static_assert(offsetof(Record160, Qword58) == 0x58);
static_assert(offsetof(Record160, Dword80) == 0x80);
static_assert(offsetof(Record160, Vector88) == 0x88);

// 0x74-byte record: four dwords, a 16-byte block (Copy_Float4), three dwords,
// then 18 plain dwords.
struct Record116 {
    std::uint32_t Dwords00[4];
    std::uint32_t Block10[4];
    std::uint32_t Dwords20[3];
    std::uint32_t Tail2C[18];
};
static_assert(sizeof(Record116) == 0x74);
static_assert(offsetof(Record116, Block10) == 0x10);
static_assert(offsetof(Record116, Tail2C) == 0x2c);

// 12-byte heap entry keyed by the float at +0.
struct FloatKeyRecord12 {
    float Key;
    std::uint32_t Payload04;
    std::uint32_t Payload08;
};
static_assert(sizeof(FloatKeyRecord12) == 0xc);

// 0xb8-byte record moved field by field (five vectors, several plain fields).
struct MoveRecordB8 {
    std::uint32_t Dwords00[7];
    std::uint8_t Unknown1C[4];
    game_stl::Vector<std::uint8_t> Vector20;
    std::uint32_t Dwords38[7];
    std::uint8_t Byte54;
    std::uint8_t Unknown55[3];
    std::uint64_t Qword58;
    game_stl::Vector<std::uint8_t> Vector60;
    game_stl::Vector<std::uint8_t> Vector78;
    std::uint8_t Byte90;
    std::uint8_t Byte91;
    std::uint8_t Unknown92[6];
    game_stl::Vector<std::uint8_t> Vector98;
    std::uint8_t Byte_B0;
    std::uint8_t Byte_B1;
};
static_assert(offsetof(MoveRecordB8, Vector20) == 0x20);
static_assert(offsetof(MoveRecordB8, Dwords38) == 0x38);
static_assert(offsetof(MoveRecordB8, Qword58) == 0x58);
static_assert(offsetof(MoveRecordB8, Vector60) == 0x60);
static_assert(offsetof(MoveRecordB8, Vector78) == 0x78);
static_assert(offsetof(MoveRecordB8, Byte90) == 0x90);
static_assert(offsetof(MoveRecordB8, Vector98) == 0x98);
static_assert(offsetof(MoveRecordB8, Byte_B0) == 0xb0);

// Three strings and a vector: strings at +0, +0x20, +0x40; vector at +0x88.
struct StringsAndVectorRecord {
    game_stl::String Name00;
    game_stl::String Name20;
    game_stl::String Name40;
    std::uint8_t Unknown60[0x28];
    game_stl::Vector<std::uint8_t> Vector88;
};
static_assert(offsetof(StringsAndVectorRecord, Name20) == 0x20);
static_assert(offsetof(StringsAndVectorRecord, Name40) == 0x40);
static_assert(offsetof(StringsAndVectorRecord, Vector88) == 0x88);

// Record with a string, plain fields, two pointer vectors and a DynamicVectorClass<int>.
struct CopyRecord {
    std::uint8_t Byte00;
    std::uint8_t Byte01;
    std::uint32_t Dword04;
    std::uint32_t Dword08;
    std::uint32_t Dword0C;
    std::uint32_t Dword10;
    std::uint32_t Dword14;
    std::uint32_t Dword18;
    std::uint8_t Unknown1C[4];
    std::uint64_t Qword20;
    std::uint8_t Byte28;
    std::uint8_t Unknown29[7];
    game_stl::Vector<void*> PointerVector30;
    game_stl::Vector<void*> PointerVector48;
    std::uint64_t IntVectorVptr60;  // DynamicVectorClass<int> vptr (not copied)
    std::int32_t* IntData68;
    std::int32_t IntCount70;
    std::uint32_t IntCapacity74;    // bit 31 kept by the vector, low 31 bits = capacity
};
static_assert(offsetof(CopyRecord, Qword20) == 0x20);
static_assert(offsetof(CopyRecord, PointerVector30) == 0x30);
static_assert(offsetof(CopyRecord, PointerVector48) == 0x48);
static_assert(offsetof(CopyRecord, IntVectorVptr60) == 0x60);
static_assert(offsetof(CopyRecord, IntData68) == 0x68);
static_assert(offsetof(CopyRecord, IntCount70) == 0x70);
static_assert(offsetof(CopyRecord, IntCapacity74) == 0x74);

// Bucket of a string-keyed hash table: first and last node of the chain.
struct HashBucket {
    ListNode* First;
    ListNode* Last;
};
static_assert(sizeof(HashBucket) == 0x10);

// Hash table header: list sentinel at +8, bucket array at +0x18, mask at +0x30.
struct StringHashMapHeader {
    std::uint8_t Unknown00[8];
    ListNode* Head;
    std::uint8_t Unknown10[8];
    HashBucket* Buckets;
    std::uint8_t Unknown20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(StringHashMapHeader, Head) == 0x8);
static_assert(offsetof(StringHashMapHeader, Buckets) == 0x18);
static_assert(offsetof(StringHashMapHeader, Mask) == 0x30);

// Two list node pointers returned by the hash lookup.
struct NodePair {
    ListNode* First;
    ListNode* Second;
};
static_assert(sizeof(NodePair) == 0x10);

// Owner of a DynamicVectorClass<int> at +0x48 (vptr, element pointer, count,
// capacity word), plus a source count, a dword at +0x64 and a byte at +0x68.
struct IntAppendOwner {
    std::uint8_t Unknown00[0x48];
    std::uint64_t Header48;  // DynamicVectorClass<int> vptr (not written here)
    std::int32_t* Data50;
    std::int32_t Count58;
    std::uint32_t Capacity5C;
    std::int32_t SourceCount60;
    std::uint32_t Value64;
    std::uint8_t Flag68;
};
static_assert(offsetof(IntAppendOwner, Data50) == 0x50);
static_assert(offsetof(IntAppendOwner, Count58) == 0x58);
static_assert(offsetof(IntAppendOwner, Capacity5C) == 0x5c);
static_assert(offsetof(IntAppendOwner, SourceCount60) == 0x60);
static_assert(offsetof(IntAppendOwner, Flag68) == 0x68);

// Source list of object pointers: element array at +8, count at +0x10.
struct HolderList {
    std::uint8_t Unknown00[8];
    struct Holder** Items;
    std::int32_t Count;
};
static_assert(offsetof(HolderList, Items) == 0x8);
static_assert(offsetof(HolderList, Count) == 0x10);

struct Holder {
    std::uint8_t Unknown00[0x50];
    std::uint32_t Value50;
};
static_assert(offsetof(Holder, Value50) == 0x50);

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

// Destructor body of a StringPair40: the second string is tidied first.
void Tidy_String_Pair40(StringPair40* pair) {
    game_stl::Tidy(&pair->Second);
    game_stl::Tidy(&pair->First);
}

// Moves one std::string into raw storage: the destination takes the source's
// 0x20 bytes, then the source becomes empty.
void Move_String_Uninitialized(game_stl::String* destination, game_stl::String* source) {
    *destination = *source;
    game_stl::Construct_Empty(source);
}

}  // namespace

// ---------------------------------------------------------------------------
// Recovered functions
// ---------------------------------------------------------------------------

namespace {

// 1400c3c60. std::vector<0x50-byte>: destroys the old range through
// 0x1401cb250, frees the old block (capacity rounded down to 0x50), then sets
// First/Last/End from the arguments (count and capacity are element counts).
void Assign_Storage_Record50(game_stl::Vector<Record50>* vector, Record50* first, std::uint64_t count,
                             std::uint64_t capacity) {
    if (vector->First != nullptr) {
        statics::Destroy_Range<0x1401cb250, 0x50>(nullptr, reinterpret_cast<std::uint8_t*>(vector->First),
                                                  reinterpret_cast<std::uint8_t*>(vector->Last));
        game_stl::Deallocate_Bytes(vector->First, vector->capacity() * sizeof(Record50));
    }
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
}

// 14051eba0. std::vector<0x28-byte>: destroys the old range through 0x1404c46c0
// (called with each element at +8), frees the old block (capacity rounded down
// to 0x28), then sets First/Last/End from the arguments.
void Assign_Storage_Record40(game_stl::Vector<Record40>* vector, Record40* first, std::uint64_t count,
                             std::uint64_t capacity) {
    foundation::Adopt_Name_Reference_Record_Storage(vector,first,count,capacity);
}

// 1401c06b0. Clears a std::list of 0x50-byte nodes that holds string pairs
// (the holder's first pointer is the sentinel head): cuts the chain at the
// last node, then tidies and frees every node in order, and finally the head.
void Tidy_Pair_List_Map50(void* holder) {
    auto** list = static_cast<PairListNode50**>(holder);
    PairListNode50* head = *list;
    head->Link.Prev->Next = nullptr;
    ListNode* node = head->Link.Next;
    while (node != nullptr) {
        auto* element = reinterpret_cast<PairListNode50*>(node);
        ListNode* next = element->Link.Next;
        Tidy_String_Pair40(&element->Pair);
        game_stl::Game_Delete(element, 0x50);
        node = next;
    }
    game_stl::Game_Delete(head, 0x50);
}

// 1400ce590. Builds the save-game list control name (narrow "IDC_SAVE_GAME_LIST"
// in a 0x20-byte block) and a wide output string, calls 0x1401c45d0 with them
// and stores the result, calls 0x1400ce370, then tidies both strings.
void Read_Save_Game_List_Control() {
    game_stl::WString wide;
    wide.Buffer[0] = 0;
    wide.Size = 0;
    wide.Capacity = 7;

    game_stl::String name;
    name.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    name.Size = 0x12;
    name.Capacity = 0x1f;
    std::memcpy(name.Pointer, "IDC_SAVE_GAME_LIST", 0x13);

    const std::uint32_t result = static_cast<std::uint32_t>(leaf::Read_Entry_Wide_Text_BP(
        engine::ui::Primary_GUI_Field<std::uint8_t,0>(), *reimpl::at<std::int32_t>(0x140a11adc),
        reinterpret_cast<const std::string*>(&name), &wide, nullptr, nullptr, nullptr));

    game_stl::Tidy(&name);
    *reimpl::at<std::uint32_t>(0x140a11ae0) = result;
    leaf::Close_Load_Game_Dialog_CW();
    game_stl::Tidy(&wide);
}

// 1402152e0. Hash lookup of a std::string key in an unordered_map whose
// buckets are [first, last] node ranges. Returns {node->Next, node} for the
// node holding the key, {sentinel, null} for an empty bucket, and {node, null}
// when the key is absent from a non-empty bucket. The original compares the key
// size first, then memcmp.
NodePair* Find_String_Hash_Node(StringHashMapHeader* map, NodePair* result, const game_stl::String* key,
                                std::uint64_t hash) {
    HashBucket* bucket = &map->Buckets[map->Mask & hash];
    ListNode* node = bucket->Last;
    if (node == map->Head) {
        result->First = map->Head;
        result->Second = nullptr;
        return result;
    }
    ListNode* first = bucket->First;
    const std::uint64_t size = key->Size;
    const char* keyText = key->c_str();
    while (true) {
        auto* element = reinterpret_cast<PairListNode50*>(node);
        if (size == element->Pair.First.Size &&
            foundation::Compare_Byte_Spans( keyText, element->Pair.First.c_str(), size) == 0) {
            break;
        }
        if (node == first) {
            result->First = node;
            result->Second = nullptr;
            return result;
        }
        node = node->Prev;
    }
    result->First = node->Next;
    result->Second = node;
    return result;
}

// 14021bc60. std::string::find(const string& pattern, size_type pos): returns
// the first match at or after pos, or npos. Searches with memchr (0x14076c9d0)
// for the first character and compares with memcmp (0x14076c5d0).
std::uint64_t String_Find_String(game_stl::String* text, const game_stl::String* pattern, std::uint64_t position) {
    constexpr std::uint64_t kNpos = ~std::uint64_t{0};
    const std::uint64_t patternSize = pattern->Size;
    if (patternSize > text->Size) return kNpos;
    const std::uint64_t lastStart = text->Size - patternSize;
    if (position > lastStart) return kNpos;
    const char* data = text->c_str();
    const char* needle = pattern->c_str();
    if (patternSize == 0) return position;
    const int firstChar = static_cast<int>(needle[0]);
    void* hit = reimpl::call<void*>(0x14076c9d0, data + position, firstChar, lastStart + 1 - position);
    while (hit != nullptr) {
        const std::uint64_t offset = static_cast<std::uint64_t>(static_cast<const char*>(hit) - data);
        if (foundation::Compare_Byte_Spans( hit, needle, patternSize) == 0) return offset;
        const std::uint64_t next = offset + 1;
        hit = reimpl::call<void*>(0x14076c9d0, data + next, firstChar, lastStart + 1 - next);
    }
    return kNpos;
}

// 14025d1a0. Uninitialized move of 0xa0-byte records [first, last) into
// destination: the string moves (the source becomes empty), the plain fields
// are copied (the padding is not), and the vector at +0x88 moves and the
// source is zeroed. Returns the end of the destination.
Record160* Uninitialized_Move_Record160(Record160* first, Record160* last, Record160* destination) {
    for (; first != last; ++first, ++destination) {
        Move_String_Uninitialized(&destination->Name00, &first->Name00);
        destination->Dword20 = first->Dword20;
        destination->Vector28 = first->Vector28;
        first->Vector28 = game_stl::Vector<std::uint8_t>{nullptr, nullptr, nullptr};
        destination->Qword40 = first->Qword40;
        destination->Qword48 = first->Qword48;
        destination->Dword50 = first->Dword50;
        destination->Dword54 = first->Dword54;
        destination->Qword58 = first->Qword58;
        destination->Qword60 = first->Qword60;
        destination->Qword68 = first->Qword68;
        destination->Qword70 = first->Qword70;
        destination->Qword78 = first->Qword78;
        destination->Dword80 = first->Dword80;
        destination->Vector88 = first->Vector88;
        first->Vector88 = game_stl::Vector<std::uint8_t>{nullptr, nullptr, nullptr};
    }
    return destination;
}

// 1402c3b00. MSVC _Adjust_heap (original name unknown) over 12-byte records
// keyed by the float at +0: the hole moves down to a leaf (the right child wins
// when left <= right, NaN goes to the left child), then the value is pushed up
// while the parent's key is smaller than the value's.
void Heap_Adjust_Float_Key_12(FloatKeyRecord12* first, std::int64_t start, std::uint64_t length,
                              const FloatKeyRecord12* value) {
    const std::int64_t bottom = static_cast<std::int64_t>(length - 1) >> 1;
    std::int64_t hole = start;
    while (hole < bottom) {
        const std::int64_t left = 2 * hole + 1;
        const std::int64_t right = left + 1;
        const bool rightWins = !(first[left].Key > first[right].Key);  // comiss/setbe: unordered picks right
        const std::int64_t child = rightWins ? right : left;
        first[hole] = first[child];
        hole = child;
    }
    std::int64_t position = hole;
    if (hole == bottom && (length & 1) == 0) {
        first[hole] = first[length - 1];
        position = static_cast<std::int64_t>(length) - 1;
    }
    while (start < position) {
        const std::int64_t parent = (position - 1) >> 1;
        const float parentKey = first[parent].Key;
        if (!(parentKey <= value->Key && value->Key != parentKey)) break;
        first[position] = first[parent];
        position = parent;
    }
    first[position] = *value;
}

// 140380370. Uninitialized move of 0x74-byte records [first, last): the dwords
// are copied, the 16-byte block at +0x10 goes through Copy_Float4 and the
// tail dwords are copied. Returns the end of the destination. The first
// argument is unused by the original.
Record116* Uninitialized_Move_Record116(void* /*unused*/, Record116* first, Record116* last,
                                        Record116* destination) {
    for (; first != last; ++first, ++destination) {
        for (std::size_t k = 0; k < 4; ++k) destination->Dwords00[k] = first->Dwords00[k];
        leaf::Copy_Float4(reinterpret_cast<float*>(destination->Block10),
                          reinterpret_cast<const float*>(first->Block10));
        for (std::size_t k = 0; k < 3; ++k) destination->Dwords20[k] = first->Dwords20[k];
        for (std::size_t k = 0; k < 18; ++k) destination->Tail2C[k] = first->Tail2C[k];
    }
    return destination;
}

// 140478c80. Scalar/array deleting destructor of 0x30-byte records. Flag bit 2
// set: the array count is read from the cookie before the elements (it is
// stored in the qword below the first element); elements are destroyed from
// last to first (owned pointer released, then the string tidied), and the block
// is freed with size count*0x30+8 when bit 0 is set; returns the cookie base.
// Flag bit 2 clear: destroys the single element, frees it with size 0x30 when
// bit 0 is set, and returns it.
void* Deleting_Owned_Name_Record30(OwnedNameRecord30* self, std::uint64_t flags) {
    if ((flags & 2) == 0) {
        statics::Destroy_String_And_Member<0x20, 0x1404c4770>(reinterpret_cast<std::uint8_t*>(self));
        if ((flags & 1) != 0) game_stl::Game_Delete(self, 0x30);
        return self;
    }
    auto* cookie = reinterpret_cast<std::uint64_t*>(self) - 1;
    const std::uint64_t count = *cookie;
    std::uint64_t remaining = count;
    OwnedNameRecord30* element = self + count;
    while (true) {
        if (remaining == 0) {
            if ((flags & 1) != 0) game_stl::Game_Delete(cookie, count * 0x30 + 8);
            return cookie;
        }
        --element;
        --remaining;
        leaf::Release_Owned_Pointer_Base(&element->Owned20);
        game_stl::Tidy(&element->Name00);
    }
}

// 1404b3900. Appends the dword at +0x50 of every holder (pointers in the source
// list) to the DynamicVectorClass<int> at +0x48 of the owner (growth: capacity
// plus max(capacity / 10, 10) through set_dword_vector_capacity), stores the
// source count at +0x60, the dword at +0x64 and the byte at +0x68. The original
// returns a value whose low byte is 1; the bool result carries that.
bool Append_Int_Values_From_Holders(IntAppendOwner* owner, HolderList* source, std::uint32_t tag,
                                    std::uint8_t flag) {
    owner->SourceCount60 = source->Count;
    std::int32_t count = owner->Count58;
    for (std::int32_t i = 0; i < source->Count; ++i) {
        const std::uint32_t value = source->Items[i]->Value50;
        const std::int32_t capacity = static_cast<std::int32_t>(owner->Capacity5C * 2) >> 1;
        if (capacity <= count) {
            std::int32_t growth = capacity / 10;
            if (growth < 10) growth = 10;
            foundation::set_dword_vector_capacity(&owner->Header48, static_cast<std::uint32_t>(growth + capacity), 0,
                                                  1);
            count = owner->Count58;
        }
        owner->Data50[count] = static_cast<std::int32_t>(value);
        owner->Count58 = count + 1;
        count = owner->Count58;
    }
    owner->Value64 = tag;
    owner->Flag68 = flag;
    return true;
}

// 1404c5b80. Clears a std::vector of 0x30-byte records with a string at +8:
// tidies every string (0x14001ec10), sets Last to First, then frees the
// storage as 0x1404c5ac0 does (nothing is freed when First is null).
void Clear_Name8_Vector_30(game_stl::Vector<Name8Record30>* vector) {
    for (Name8Record30* record = vector->First; record != vector->Last; ++record) {
        game_stl::Tidy(&record->Name08);
    }
    vector->Last = vector->First;
    if (vector->First == nullptr) return;
    game_stl::Free_Storage(vector);
}

// 140492560. Copy assignment of CopyRecord: the scalar fields are copied, the
// two pointer vectors are copy-assigned through 0x140046b30, and the
// DynamicVectorClass<int> at +0x60 is reset and refilled (its capacity word
// keeps the source's low 31 bits; a zero capacity copies nothing). Returns this.
CopyRecord* Copy_Record_With_Int_Vector(CopyRecord* self, CopyRecord* source) {
    self->Byte00 = source->Byte00;
    self->Byte01 = source->Byte01;
    self->Dword04 = source->Dword04;
    self->Dword08 = source->Dword08;
    self->Dword0C = source->Dword0C;
    self->Dword10 = source->Dword10;
    self->Dword14 = source->Dword14;
    self->Dword18 = source->Dword18;
    self->Qword20 = source->Qword20;
    self->Byte28 = source->Byte28;
    leaf::Assign_Pointer_Vector_BP(&self->PointerVector30, &source->PointerVector30);
    leaf::Assign_Pointer_Vector_BP(&self->PointerVector48, &source->PointerVector48);
    if (self != source) {
        foundation::free_dynamic_vector_storage(&self->IntVectorVptr60);
        const std::uint32_t kept = self->IntCapacity74 ^ ((self->IntCapacity74 ^ source->IntCapacity74) & 0x7fffffffu);
        self->IntCapacity74 = ((kept ^ source->IntCapacity74) & 0x7fffffffu) ^ source->IntCapacity74;
        const std::int32_t capacity = static_cast<std::int32_t>(self->IntCapacity74 * 2) >> 1;
        if (capacity != 0) {
            foundation::set_dword_vector_capacity(&self->IntVectorVptr60, static_cast<std::uint32_t>(capacity), 0, 1);
            const std::int32_t count = source->IntCount70;
            for (std::int32_t i = 0; i < count; ++i) self->IntData68[i] = source->IntData68[i];
            self->IntCount70 = count;
        }
    }
    return self;
}

// 1405f0730. Tidies a record: the vector at +0x88 is freed (bytes rounded down
// to 8), then the strings at +0x40, +0x20 and +0 are tidied in that order.
void Tidy_Three_Strings_Vector88(StringsAndVectorRecord* self) {
    if (self->Vector88.First != nullptr) {
        const std::uint64_t bytes =
            (reinterpret_cast<std::uintptr_t>(self->Vector88.End) - reinterpret_cast<std::uintptr_t>(self->Vector88.First)) &
            ~std::uintptr_t{7};
        game_stl::Deallocate_Bytes(self->Vector88.First, bytes);
        self->Vector88.First = nullptr;
        self->Vector88.Last = nullptr;
        self->Vector88.End = nullptr;
    }
    game_stl::Tidy(&self->Name40);
    game_stl::Tidy(&self->Name20);
    game_stl::Tidy(&self->Name00);
}

// 1406be780. Uninitialized move of 0xb8-byte records: the plain fields are
// copied, each vector moves (the source is zeroed), the first argument is
// unused by the original.
void Move_Record_B8_Typed(MoveRecordB8* destination, MoveRecordB8* source) {
    for (std::size_t k = 0; k < 7; ++k) destination->Dwords00[k] = source->Dwords00[k];
    destination->Vector20 = source->Vector20;
    source->Vector20 = game_stl::Vector<std::uint8_t>{nullptr, nullptr, nullptr};
    for (std::size_t k = 0; k < 7; ++k) destination->Dwords38[k] = source->Dwords38[k];
    destination->Byte54 = source->Byte54;
    destination->Qword58 = source->Qword58;
    destination->Vector60 = source->Vector60;
    source->Vector60 = game_stl::Vector<std::uint8_t>{nullptr, nullptr, nullptr};
    destination->Vector78 = source->Vector78;
    source->Vector78 = game_stl::Vector<std::uint8_t>{nullptr, nullptr, nullptr};
    destination->Byte90 = source->Byte90;
    destination->Byte91 = source->Byte91;
    destination->Vector98 = source->Vector98;
    source->Vector98 = game_stl::Vector<std::uint8_t>{nullptr, nullptr, nullptr};
    destination->Byte_B0 = source->Byte_B0;
    destination->Byte_B1 = source->Byte_B1;
}

}  // namespace

namespace leaf {
// 1406be780. Untyped entry point for the other leaf groups (the first argument is unused).
void Move_Record_B8(void* /*unused*/, void* destination, void* source) {
    Move_Record_B8_Typed(static_cast<MoveRecordB8*>(destination), static_cast<MoveRecordB8*>(source));
}
}  // namespace leaf

REIMPL_REPLACE(0x1400c3c60, Assign_Storage_Record50);
REIMPL_REPLACE(0x1400ce590, Read_Save_Game_List_Control);
REIMPL_REPLACE(0x1401c06b0, Tidy_Pair_List_Map50);
REIMPL_REPLACE(0x1402152e0, Find_String_Hash_Node);
REIMPL_REPLACE(0x14021bc60, String_Find_String);
REIMPL_REPLACE(0x14025d1a0, Uninitialized_Move_Record160);
REIMPL_REPLACE(0x1402c3b00, Heap_Adjust_Float_Key_12);
REIMPL_REPLACE(0x140380370, Uninitialized_Move_Record116);
REIMPL_REPLACE(0x140478c80, Deleting_Owned_Name_Record30);
REIMPL_REPLACE(0x1404b3900, Append_Int_Values_From_Holders);
REIMPL_REPLACE(0x1404c5b80, Clear_Name8_Vector_30);
REIMPL_REPLACE(0x140492560, Copy_Record_With_Int_Vector);
REIMPL_REPLACE(0x14051eba0, Assign_Storage_Record40);
REIMPL_REPLACE(0x1405f0730, Tidy_Three_Strings_Vector88);
REIMPL_REPLACE(0x1406be780, leaf::Move_Record_B8);
namespace leaf { void Read_Save_Game_List_Control_Entry() { ::Read_Save_Game_List_Control(); } }  // 0x1400ce590

namespace engine::graphics {void Tidy_Decal_FX_Definition(void* p) noexcept {::Tidy_Three_Strings_Vector88(static_cast<::StringsAndVectorRecord*>(p));}}

namespace leaf {void* Delete_Campaign_Name_Record(void* p,std::uint32_t flags){return ::Deleting_Owned_Name_Record30(static_cast<::OwnedNameRecord30*>(p),flags);}}

namespace events {
bool Initialize_Ability_Autofire(void* event, void* source, std::uint32_t ability, std::uint8_t enabled) {
    return ::Append_Int_Values_From_Holders(static_cast<::IntAppendOwner*>(event),
                                          static_cast<::HolderList*>(source), ability, enabled);
}
}  // namespace events

namespace engine::ui {
void Assign_Listbox_Column_Storage(void* vector,void* first,std::uint64_t count,std::uint64_t capacity) {
    ::Assign_Storage_Record50(static_cast<game_stl::Vector<::Record50>*>(vector),static_cast<::Record50*>(first),count,capacity);
}
}
