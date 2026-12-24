// Leaf group jp: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for most of them; the names here describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// Element of an array of 0x28 bytes: a narrow string at +0x08.
struct Record28 {
    std::uint8_t Unknown_00[0x08];
    game_stl::String Text_08;
};
static_assert(sizeof(Record28) == 0x28);
static_assert(offsetof(Record28, Text_08) == 0x08);

// Element of an array of 0x70 bytes: a wide string at +0x08 and a narrow string at +0x28.
struct Record70 {
    std::uint8_t Unknown_00[0x08];
    game_stl::WString Wide_08;
    game_stl::String Text_28;
    std::uint8_t Unknown_48[0x28];
};
static_assert(sizeof(Record70) == 0x70);
static_assert(offsetof(Record70, Wide_08) == 0x08);
static_assert(offsetof(Record70, Text_28) == 0x28);

// GameEntryStruct, the element of DynamicVectorClass<GameEntryStruct> (see
// REIMPL_DYNAMIC_VECTOR in vectors/dynamic_vector_instances.cpp): six wide strings.
struct GameEntryStruct {
    game_stl::WString Name_00;
    game_stl::WString Name_20;
    game_stl::WString Name_40;
    std::uint8_t Unknown_60[0x18];
    game_stl::WString Name_78;
    game_stl::WString Name_98;
    std::uint8_t Unknown_B8[0x20];
    game_stl::WString Name_D8;
    std::uint8_t Unknown_F8[0x10];
};
static_assert(sizeof(GameEntryStruct) == 0x108);
static_assert(offsetof(GameEntryStruct, Name_20) == 0x20);
static_assert(offsetof(GameEntryStruct, Name_40) == 0x40);
static_assert(offsetof(GameEntryStruct, Name_78) == 0x78);
static_assert(offsetof(GameEntryStruct, Name_98) == 0x98);
static_assert(offsetof(GameEntryStruct, Name_D8) == 0xd8);

// 0x120-byte object: two narrow strings, a FileClass sub-object at +0x58 and one more string.
struct Object120 {
    std::uint8_t Unknown_00[0x38];
    game_stl::String Text_38;
    std::uint8_t File_58[0x88];  // FileClass sub-object (destructor 0x1402132f0)
    game_stl::String Text_E0;
    game_stl::String Text_100;
};
static_assert(sizeof(Object120) == 0x120);
static_assert(offsetof(Object120, Text_38) == 0x38);
static_assert(offsetof(Object120, File_58) == 0x58);
static_assert(offsetof(Object120, Text_E0) == 0xe0);
static_assert(offsetof(Object120, Text_100) == 0x100);

// 0x58-byte record: a wide string, value fields and two 16-byte blocks copied by Float4 copy.
struct Record58 {
    game_stl::WString Name_00;
    std::uint64_t Value_20;
    std::uint32_t Value_28;
    std::uint32_t Block_2c[4];
    std::uint32_t Block_3c[4];
    std::uint8_t Flag_4c;
    std::uint8_t Flag_4d;
    std::uint32_t Value_50;
    std::uint32_t Value_54;
};
static_assert(sizeof(Record58) == 0x58);
static_assert(offsetof(Record58, Value_20) == 0x20);
static_assert(offsetof(Record58, Value_28) == 0x28);
static_assert(offsetof(Record58, Block_2c) == 0x2c);
static_assert(offsetof(Record58, Block_3c) == 0x3c);
static_assert(offsetof(Record58, Flag_4c) == 0x4c);
static_assert(offsetof(Record58, Flag_4d) == 0x4d);
static_assert(offsetof(Record58, Value_50) == 0x50);
static_assert(offsetof(Record58, Value_54) == 0x54);

// 0xac-byte record: std::vector<double> followed by fields and an 0x80-byte block.
struct Double_Vector_Record {
    game_stl::Vector<double> Values_00;
    double Value_18;
    double Value_20;
    std::uint32_t Value_28;
    std::uint8_t Block_2c[0x80];
};
static_assert(offsetof(Double_Vector_Record, Value_18) == 0x18);
static_assert(offsetof(Double_Vector_Record, Value_20) == 0x20);
static_assert(offsetof(Double_Vector_Record, Value_28) == 0x28);
static_assert(offsetof(Double_Vector_Record, Block_2c) == 0x2c);

// Owner of the chunk 0x900 writer: an object pointer for the 0x800 chunk, a text buffer,
// a dword and a byte, each written by the writer.
struct Chunk900_Owner {
    std::uint8_t Unknown_00[0xd0];
    void* Items_D0;
    char Text_D8[0x204];
    std::uint32_t Value_2DC;
    std::uint8_t Unknown_2E0[0x0d];
    std::uint8_t Byte_2ED;
};
static_assert(offsetof(Chunk900_Owner, Items_D0) == 0xd0);
static_assert(offsetof(Chunk900_Owner, Text_D8) == 0xd8);
static_assert(offsetof(Chunk900_Owner, Value_2DC) == 0x2dc);
static_assert(offsetof(Chunk900_Owner, Byte_2ED) == 0x2ed);

// Source of the chunk 0x1100 payload (0x44 bytes read).
struct Source1100 {
    std::uint32_t Value_00;
    float Float_04;
    float Float_08;
    float Float_0c;
    float Float_10;
    float Float_14;
    float Float_18;
    float Float_1c;
    float Float_20;
    std::uint8_t Byte_24;
    std::uint8_t Pad_25[3];
    float Float_28;
    std::uint8_t Byte_2c;
    std::uint8_t Pad_2d[3];
    float Float_30;
    std::uint8_t Pad_34[4];
    float Float_38;
    float Float_3c;
    float Float_40;
};
static_assert(sizeof(Source1100) == 0x44);
static_assert(offsetof(Source1100, Float_40) == 0x40);

// The 0x40-byte payload the original stages on the stack and writes in one call.
struct Payload1100 {
    std::uint32_t Value_00;
    float Float_04;
    float Float_08;
    float Float_0c;
    float Float_10;
    float Float_14;
    float Float_18;
    float Float_1c;
    float Float_20;
    std::uint8_t Byte_24;
    std::uint8_t Pad_25[3];
    float Float_28;
    std::uint8_t Byte_2c;
    std::uint8_t Pad_2d[3];
    float Float_30;
    float Float_34;
    float Float_38;
    float Float_3c;
};
static_assert(sizeof(Payload1100) == 0x40);
static_assert(offsetof(Payload1100, Float_30) == 0x30);
static_assert(offsetof(Payload1100, Float_3c) == 0x3c);

// Both chunk writers combine their Begin/End results with the same bool chain.
bool And_Results(bool left, bool right) {
    return left && right;
}

// Destroys the wide strings of a GameEntryStruct in the original order.
void Destroy_Game_Entry(GameEntryStruct* entry) {
    leaf::Tidy_WString_Member_Entry(&entry->Name_D8);
    leaf::Tidy_WString_Member_Entry(&entry->Name_98);
    leaf::Tidy_WString_Member_Entry(&entry->Name_78);
    leaf::Tidy_WString_Member_Entry(&entry->Name_40);
    leaf::Tidy_WString_Member_Entry(&entry->Name_20);
    leaf::Tidy_WString_Member_Entry(&entry->Name_00);
}

}  // namespace

namespace leaf {

// ---- 0x14001e680 -----------------------------------------------------------------
// Copy constructor of a narrow game string. Texts of fewer than 16 bytes copy the inline
// buffer (16 bytes); longer ones get a block of max(size|15, ...) + 1 bytes, clamped to
// 0x7fff...ffff, and the terminator is copied with the text. The destination is zeroed
// before the source is read, as the original does.
// Native implementation in game/foundation/string_records.cpp.

// ---- 0x14001f160 -----------------------------------------------------------------
// Deleting destructor of a 0x28-byte record. Bit 1 of flags selects the array form: the
// element count is stored just before the first element, the strings are tidied from the
// last element back to the first, and the block (count * 0x28 + 8 bytes) is freed when
// bit 0 is set. The scalar form destroys one string and frees 0x28 bytes. Returns the
// block start (array) or the object (scalar).


// ---- 0x1400583d0 -----------------------------------------------------------------
// Deleting destructor of a 0x70-byte record, same array/scalar scheme as 0x14001f160.
// Per element the narrow string at +0x28 is tidied inline, then the wide string at +0x08
// goes through its member destructor (0x14001eb00). The scalar form calls the element
// destructor 0x140058230.
void* Destroy_Record70_Vector(void* object, std::uint32_t flags) {
    if ((flags & 2) == 0) {
        Tidy_Text_And_Name_IY(object);
        if ((flags & 1) != 0) game_stl::Game_Delete(object, 0x70);
        return object;
    }
    auto* cookie = static_cast<std::uint8_t*>(object) - 8;
    const std::uint64_t count = *reinterpret_cast<std::uint64_t*>(cookie);
    auto* records = static_cast<Record70*>(object);
    for (std::uint64_t i = count; i != 0; --i) {
        Record70* record = &records[i - 1];
        game_stl::Tidy(&record->Text_28);
        Tidy_WString_Member_Entry(&record->Wide_08);
    }
    if ((flags & 1) != 0) foundation::Deallocate_Sized(cookie, count * 0x70 + 8);
    return cookie;
}

// ---- 0x14007bdf0 -----------------------------------------------------------------
// Deleting destructor of GameEntryStruct (0x108 bytes). Array form as above; each
// element's six wide strings are tidied from the highest offset down.
void* Destroy_GameEntry_Vector(void* object, std::uint32_t flags) {
    if ((flags & 2) == 0) {
        Destroy_Game_Entry(static_cast<GameEntryStruct*>(object));
        if ((flags & 1) != 0) game_stl::Game_Delete(object, 0x108);
        return object;
    }
    auto* cookie = static_cast<std::uint8_t*>(object) - 8;
    const std::uint64_t count = *reinterpret_cast<std::uint64_t*>(cookie);
    auto* entries = static_cast<GameEntryStruct*>(object);
    for (std::uint64_t i = count; i != 0; --i) {
        Destroy_Game_Entry(&entries[i - 1]);
    }
    if ((flags & 1) != 0) reimpl::call<void>(0x140769ca4, cookie, count * 0x108 + 8);
    return cookie;
}

// ---- 0x1400ccf10 -----------------------------------------------------------------
// Deleting destructor body of a 0x120-byte object: the string at +0x100, the string at
// +0xe0, the FileClass at +0x58 (its complete-object destructor, called without virtual
// dispatch as the original does), the string at +0x38; frees 0x120 bytes when bit 0 is set.
void* Destroy_Object_120(void* object, std::uint32_t flags) {
    auto* self = static_cast<Object120*>(object);
    game_stl::Tidy(&self->Text_100);
    game_stl::Tidy(&self->Text_E0);
    reinterpret_cast<FileClass*>(self->File_58)->FileClass::~FileClass();
    game_stl::Tidy(&self->Text_38);
    if ((flags & 1) != 0) game_stl::Game_Delete(object, 0x120);
    return object;
}

// ---- 0x1400f4ea0 -----------------------------------------------------------------
// Copy constructor of a 0x58-byte record. The wide string is copied as the game's wide
// string copy (short texts copy the inline buffer; longer ones get (size|7)+1 wide
// characters clamped to 0x7ffffffffffffffe, and size*2+2 bytes are copied). The 16-byte
// blocks are copied by the Float4 copy; the scalar fields are copied in the original order.
void* Copy_Record58(void* dest_bytes, const void* source_bytes) {
    auto* dest = static_cast<Record58*>(dest_bytes);
    const auto* source = static_cast<const Record58*>(source_bytes);
    dest->Name_00.Pointer = nullptr;
    dest->Name_00.Size = 0;
    dest->Name_00.Capacity = 0;
    const wchar_t* data = source->Name_00.c_str();
    const std::uint64_t size = source->Name_00.Size;
    if (size < 8) {
        std::memcpy(dest->Name_00.Buffer, data, sizeof dest->Name_00.Buffer);
        dest->Name_00.Size = size;
        dest->Name_00.Capacity = 7;
    } else {
        std::uint64_t capacity = size | 7;
        if (capacity > 0x7ffffffffffffffeu) capacity = 0x7ffffffffffffffeu;
        auto* block = static_cast<wchar_t*>(Allocate_Count_Wchars_IY(nullptr, capacity + 1));
        dest->Name_00.Pointer = block;
        reimpl::call<void*>(0x14076bd80, block, data, size * 2 + 2);
        dest->Name_00.Size = size;
        dest->Name_00.Capacity = capacity;
    }
    dest->Value_20 = source->Value_20;
    dest->Value_28 = source->Value_28;
    Copy_Float4(reinterpret_cast<float*>(dest->Block_2c), reinterpret_cast<const float*>(source->Block_2c));
    Copy_Float4(reinterpret_cast<float*>(dest->Block_3c), reinterpret_cast<const float*>(source->Block_3c));
    dest->Flag_4c = source->Flag_4c;
    dest->Flag_4d = source->Flag_4d;
    dest->Value_50 = source->Value_50;
    dest->Value_54 = source->Value_54;
    return dest;
}

// ---- 0x14016ef40 -----------------------------------------------------------------
// Copy constructor of the double-vector record. The vector is copied with a fresh block of
// count doubles (the allocator 0x140022650 is called with the element count); an empty source
// leaves all three pointers null. The scalar fields and the 0x80-byte block follow.
void* Copy_Double_Vector_Record(void* dest_bytes, const void* source_bytes) {
    auto* dest = static_cast<Double_Vector_Record*>(dest_bytes);
    const auto* source = static_cast<const Double_Vector_Record*>(source_bytes);
    dest->Values_00.First = nullptr;
    dest->Values_00.Last = nullptr;
    dest->Values_00.End = nullptr;
    const std::uint64_t count = source->Values_00.size();
    if (count != 0) {
        auto* storage = static_cast<double*>(Allocate_Count_Qwords_IY(nullptr, count));
        dest->Values_00.First = storage;
        dest->Values_00.Last = storage;
        dest->Values_00.End = storage + count;
        for (std::uint64_t i = 0; i < count; ++i) {
            storage[i] = source->Values_00.First[i];
        }
        dest->Values_00.Last = storage + count;
    }
    dest->Value_18 = source->Value_18;
    dest->Value_20 = source->Value_20;
    dest->Value_28 = source->Value_28;
    std::memcpy(dest->Block_2c, source->Block_2c, sizeof dest->Block_2c);
    return dest;
}

// ---- 0x14013bbd0 -----------------------------------------------------------------
// Writes chunk 0x900 of the owner: a 0x900 chunk holding a text (chunk 0 with the string),
// chunk 1 with a dword, the 0x800 chunk handled by Check_All_Items_With_Arg, chunk 2 with a
// byte. Every Begin/End result is ANDed into the return value; the results of the writes and
// of the 0x800 check are not used (the original overwrites them).
bool Save_Chunk_900(void* owner_bytes, void* writer_bytes) {
    auto* owner = static_cast<Chunk900_Owner*>(owner_bytes);
    auto* writer = static_cast<ChunkWriterClass*>(writer_bytes);
    bool acc = writer->Begin_Chunk(0x900);
    acc = And_Results(acc, writer->Begin_Chunk(0));
    writer->Write_String(owner->Text_D8, nullptr);
    acc = And_Results(acc, writer->End_Chunk());
    acc = And_Results(acc, writer->Begin_Chunk(1));
    writer->Write(&owner->Value_2DC, 4, nullptr);
    acc = And_Results(acc, writer->End_Chunk());
    acc = And_Results(acc, writer->Begin_Chunk(0x800));
    Check_All_Items_With_Arg_Entry(owner->Items_D0, writer);
    acc = And_Results(acc, writer->End_Chunk());
    acc = And_Results(acc, writer->Begin_Chunk(2));
    writer->Write(&owner->Byte_2ED, 1, nullptr);
    acc = And_Results(acc, writer->End_Chunk());
    const bool closed = writer->End_Chunk();
    return And_Results(closed, acc);
}

// ---- 0x1401a4ed0 -----------------------------------------------------------------
// Writes chunk 0x1100 of the source: the source fields are staged into a 0x40-byte payload
// (a dword, eight floats, a byte, a float, a byte, three floats and one more float), then
// written inside chunk 0x1101 of the 0x1100 chunk. The Begin/End results are ANDed as in the
// original; the write result is not used.
bool Save_Payload_1100(const void* source_bytes, void* writer_bytes) {
    const auto* source = static_cast<const Source1100*>(source_bytes);
    auto* writer = static_cast<ChunkWriterClass*>(writer_bytes);
    Payload1100 payload;
    payload.Value_00 = source->Value_00;
    payload.Float_04 = source->Float_04;
    payload.Float_08 = source->Float_08;
    payload.Float_0c = source->Float_0c;
    payload.Float_10 = source->Float_10;
    payload.Float_14 = source->Float_14;
    payload.Float_18 = source->Float_18;
    payload.Float_1c = source->Float_1c;
    payload.Float_20 = source->Float_20;
    payload.Byte_24 = source->Byte_24;
    payload.Float_28 = source->Float_28;
    payload.Byte_2c = source->Byte_2c;
    payload.Float_30 = source->Float_30;
    payload.Float_34 = source->Float_38;
    payload.Float_38 = source->Float_3c;
    payload.Float_3c = source->Float_40;
    bool acc = writer->Begin_Chunk(0x1100);
    acc = And_Results(acc, writer->Begin_Chunk(0x1101));
    writer->Write(&payload, 0x40, nullptr);
    acc = And_Results(acc, writer->End_Chunk());
    const bool closed = writer->End_Chunk();
    return And_Results(closed, acc);
}

}  // namespace leaf


REIMPL_REPLACE(0x1400583d0, leaf::Destroy_Record70_Vector);
REIMPL_REPLACE(0x14007bdf0, leaf::Destroy_GameEntry_Vector);
REIMPL_REPLACE(0x1400ccf10, leaf::Destroy_Object_120);
REIMPL_REPLACE(0x1400f4ea0, leaf::Copy_Record58);
REIMPL_REPLACE(0x14016ef40, leaf::Copy_Double_Vector_Record);
REIMPL_REPLACE(0x14013bbd0, leaf::Save_Chunk_900);
REIMPL_REPLACE(0x1401a4ed0, leaf::Save_Payload_1100);
