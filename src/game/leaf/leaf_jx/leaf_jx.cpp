#include "game/leaf/leaf_acm/leaf_api_acm.hpp"
#include "game/config/game_constants.hpp"
// Leaf group jx: never-assigned routines whose direct callees are all recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists the addresses that were skipped and why.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_jx/leaf_api_jx.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// ---- Chunk record writers ----------------------------------------------------------
// A micro field is Begin_Micro_Chunk(id), the payload write, then End_Micro_Chunk.
// Every call is made even after a failure; the results are ANDed, as in the original.

bool Write_Micro_Bytes(ChunkWriterClass* writer, std::uint8_t id, const void* bytes, std::int32_t count) {
    bool ok = writer->Begin_Micro_Chunk(id);
    ok = writer->Write(bytes, count, nullptr) && ok;
    ok = writer->End_Micro_Chunk() && ok;
    return ok;
}

// A micro field holding a game string: its characters are written with the terminator.
bool Write_Micro_String(ChunkWriterClass* writer, std::uint8_t id, const game_stl::String* text) {
    bool ok = writer->Begin_Micro_Chunk(id);
    ok = writer->Write_String(text->c_str(), nullptr) && ok;
    ok = writer->End_Micro_Chunk() && ok;
    return ok;
}

// Record written as a chunk (id 10) of five dwords, two bytes and a list of names
// (micro id 0x13 per name, in a chunk 0xb). Original name unknown.
struct Chunk_Record_Names {
    std::int32_t Value_00;
    std::int32_t Value_04;
    std::int32_t Value_08;
    std::int32_t Value_0c;
    std::int32_t Value_10;
    std::uint8_t Flag_14;
    std::uint8_t Flag_15;
    game_stl::Vector<game_stl::String> Names_18;
};
static_assert(offsetof(Chunk_Record_Names, Value_10) == 0x10);
static_assert(offsetof(Chunk_Record_Names, Flag_14) == 0x14);
static_assert(offsetof(Chunk_Record_Names, Flag_15) == 0x15);
static_assert(offsetof(Chunk_Record_Names, Names_18) == 0x18);

bool Write_Chunk_Record_Names(Chunk_Record_Names* self, ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0xa);
    ok = Write_Micro_Bytes(writer, 0xd, &self->Value_00, 4) && ok;
    ok = Write_Micro_Bytes(writer, 0xe, &self->Value_04, 4) && ok;
    ok = Write_Micro_Bytes(writer, 0xf, &self->Value_08, 4) && ok;
    ok = Write_Micro_Bytes(writer, 0x10, &self->Value_0c, 4) && ok;
    ok = Write_Micro_Bytes(writer, 0x11, &self->Value_10, 4) && ok;
    ok = Write_Micro_Bytes(writer, 0x12, &self->Flag_14, 1) && ok;
    ok = Write_Micro_Bytes(writer, 0x14, &self->Flag_15, 1) && ok;
    ok = writer->End_Chunk() && ok;
    ok = writer->Begin_Chunk(0xb) && ok;
    // The count is re-read from the vector on every pass; the vector is not changed here.
    for (std::uint64_t index = 0; index < self->Names_18.size(); ++index) {
        ok = Write_Micro_String(writer, 0x13, &self->Names_18.First[index]) && ok;
    }
    ok = writer->End_Chunk() && ok;
    return ok;
}

// ---- Colour table entries ------------------------------------------------------------
// Four RGBA float4 globals are packed into 32-bit colours: each channel is multiplied by
// 255, truncated and taken as its low byte; the packed value is W, X, Y, Z from the high
// byte down. Each colour goes to a forward on the object at +0x1a0 (own fields at +0x790,
// +0x390, +0xb90 and +0xf90 of that object) with a key: -1 for the first and third, 0 for
// the second and fourth. The four destructor calls (0x1401f9440) are empty and are omitted.
struct Float4 {
    float X;
    float Y;
    float Z;
    float W;
};
static_assert(sizeof(Float4) == 0x10);

std::uint32_t Pack_Colour_Channel_Byte(float value) {
    // cvttss2si followed by the low byte; the scale is the constant 255.0 from 0x1408054e8.
    const auto truncated = static_cast<std::int32_t>(value * 255.0f);
    return static_cast<std::uint8_t>(truncated);
}

std::uint32_t Pack_Colour(const Float4& colour) {
    std::uint32_t packed = Pack_Colour_Channel_Byte(colour.W);
    packed = (packed << 8) | Pack_Colour_Channel_Byte(colour.X);
    packed = (packed << 8) | Pack_Colour_Channel_Byte(colour.Y);
    packed = (packed << 8) | Pack_Colour_Channel_Byte(colour.Z);
    return packed;
}

struct Colour_Table_Owner {
    std::uint8_t Unknown_00[0x1a0];
    std::uint8_t* Table_1a0;
};
static_assert(offsetof(Colour_Table_Owner, Table_1a0) == 0x1a0);

void Set_Colour_Table_Entries(Colour_Table_Owner* self) {
    if (self->Table_1a0 == nullptr) return;
    const Float4 first = *engine::config::Game_Constants_Field<Float4,0x110c>();
    const Float4 second = *engine::config::Game_Constants_Field<Float4,0x111c>();
    const Float4 third = *engine::config::Game_Constants_Field<Float4,0x113c>();
    const Float4 fourth = *engine::config::Game_Constants_Field<Float4,0x112c>();

    std::int32_t key = -1;
    std::uint32_t colour = Pack_Colour(first);
    leaf::Build_Color_Blend_Table_ACM(reinterpret_cast<const std::uint32_t*>(&key), &colour,
                                      reinterpret_cast<std::uint32_t*>(self->Table_1a0 + 0x790));
    key = 0;
    colour = Pack_Colour(second);
    leaf::Build_Color_Blend_Table_ACM(reinterpret_cast<const std::uint32_t*>(&key), &colour,
                                      reinterpret_cast<std::uint32_t*>(self->Table_1a0 + 0x390));
    key = -1;
    colour = Pack_Colour(third);
    leaf::Build_Color_Blend_Table_ACM(reinterpret_cast<const std::uint32_t*>(&key), &colour,
                                      reinterpret_cast<std::uint32_t*>(self->Table_1a0 + 0xb90));
    key = 0;
    colour = Pack_Colour(fourth);
    leaf::Build_Color_Blend_Table_ACM(reinterpret_cast<const std::uint32_t*>(&key), &colour,
                                      reinterpret_cast<std::uint32_t*>(self->Table_1a0 + 0xf90));
}

REIMPL_REPLACE(0x140365810, Set_Colour_Table_Entries);

// ---- Game object reference lists of the chunk reader -------------------------------
// The owner keeps five DynamicVectorClass<GameObjectClass*> lists. Chunk ids 5, 6, 0x13,
// 0x2b and 0x2c each load one list (0x14033f6e0). When the load succeeds, every element
// is queued for reference fix-up in order, with the count and base re-read each pass.
// Every chunk is closed after its id is handled, whether or not it was a list id.
struct Reference_List_Owner {
    std::uint8_t Unknown_00[0xc0];
    GameObjectVectorClass List_c0;
    GameObjectVectorClass List_d8;
    GameObjectVectorClass List_f0;
    std::uint8_t Unknown_108[0x150 - 0x108];
    GameObjectVectorClass List_150;
    GameObjectVectorClass List_168;
};
static_assert(offsetof(Reference_List_Owner, List_c0) == 0xc0);
static_assert(offsetof(Reference_List_Owner, List_d8) == 0xd8);
static_assert(offsetof(Reference_List_Owner, List_f0) == 0xf0);
static_assert(offsetof(Reference_List_Owner, List_150) == 0x150);
static_assert(offsetof(Reference_List_Owner, List_168) == 0x168);

// Loads one list and, when the load succeeded, queues each element for fix-up.
bool Load_Reference_List(ChunkReaderClass* reader, GameObjectVectorClass* list) {
    const bool loaded = Load_Game_Object_References(reader, list);
    if (loaded && list->Count() > 0) {
        for (int index = 0; index < list->Count(); ++index) {
            void** slot = &(*list)[index];
            foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(slot),
                                                reinterpret_cast<std::uint64_t>(*slot), 0, 0);
        }
    }
    return loaded;
}

bool Read_Game_Object_Reference_Lists(Reference_List_Owner* self, ChunkReaderClass* reader) {
    bool result = true;
    bool open = reader->Open_Chunk();
    while (open) {
        const std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 5) {
            result = Load_Reference_List(reader, &self->List_c0) && result;
        } else if (id == 6) {
            result = Load_Reference_List(reader, &self->List_d8) && result;
        } else if (id == 0x13) {
            result = Load_Reference_List(reader, &self->List_f0) && result;
        } else if (id == 0x2b) {
            result = Load_Reference_List(reader, &self->List_168) && result;
        } else if (id == 0x2c) {
            result = Load_Reference_List(reader, &self->List_150) && result;
        }
        reader->Close_Chunk();
        open = reader->Open_Chunk();
    }
    return result;
}

REIMPL_REPLACE(0x1404ba740, Read_Game_Object_Reference_Lists);

}  // namespace

REIMPL_REPLACE(0x1403441f0, Write_Chunk_Record_Names);

// Record written as micro fields only (no chunk): three game strings at +0x00, +0x20 and
// +0x40, then a qword at +0x60, a dword at +0x68 and four flag bytes. Original name unknown.
struct Micro_Record_Text {
    game_stl::String Text_00;
    game_stl::String Text_20;
    game_stl::String Text_40;
    std::uint64_t Value_60;
    std::int32_t Value_68;
    std::uint8_t Flag_6c;
    std::uint8_t Flag_6d;
    std::uint8_t Flag_6e;
    std::uint8_t Flag_6f;
};
static_assert(offsetof(Micro_Record_Text, Text_20) == 0x20);
static_assert(offsetof(Micro_Record_Text, Text_40) == 0x40);
static_assert(offsetof(Micro_Record_Text, Value_60) == 0x60);
static_assert(offsetof(Micro_Record_Text, Value_68) == 0x68);
static_assert(offsetof(Micro_Record_Text, Flag_6c) == 0x6c);
static_assert(offsetof(Micro_Record_Text, Flag_6d) == 0x6d);
static_assert(offsetof(Micro_Record_Text, Flag_6e) == 0x6e);
static_assert(offsetof(Micro_Record_Text, Flag_6f) == 0x6f);

bool Write_Micro_Record_Text(Micro_Record_Text* self, ChunkWriterClass* writer) {
    bool ok = Write_Micro_String(writer, 0x4, &self->Text_00);
    ok = Write_Micro_String(writer, 0x5, &self->Text_20) && ok;
    ok = Write_Micro_String(writer, 0x6, &self->Text_40) && ok;
    ok = Write_Micro_Bytes(writer, 0x7, &self->Value_68, 4) && ok;
    ok = Write_Micro_Bytes(writer, 0x8, &self->Flag_6c, 1) && ok;
    ok = Write_Micro_Bytes(writer, 0x9, &self->Value_60, 8) && ok;
    ok = Write_Micro_Bytes(writer, 0xa, &self->Flag_6d, 1) && ok;
    ok = Write_Micro_Bytes(writer, 0xc, &self->Flag_6f, 1) && ok;
    ok = Write_Micro_Bytes(writer, 0xd, &self->Flag_6e, 1) && ok;
    return ok;
}

REIMPL_REPLACE(0x14047f210, Write_Micro_Record_Text);

// ---- Extent pairs widened by a diamond of offsets ------------------------------------
// Each element holds a (min, max) pair of int32. Four offsets around a centre index
// and value are applied as min/max updates; out-of-range indices are skipped.


// ---- Weapon type name classifier ------------------------------------------------------
// Upper-cases the name in place (leaf_ep, 0x140469200), then compares it with the
// known names. Returns the type code, or -1 when nothing matches.
bool Name_Equals(const game_stl::String* text, const char* word) {
    const std::size_t length = std::strlen(word);
    return text->Size == length && std::memcmp(text->c_str(), word, length) == 0;
}

std::int32_t Classify_Weapon_Type_Name(game_stl::String* text) {
    leaf::Uppercase_String_In_Place_Entry(text);
    if (Name_Equals(text, "MISSILE")) return 1;
    if (Name_Equals(text, "BOMB")) return 2;
    if (Name_Equals(text, "GRENADE")) return 3;
    if (Name_Equals(text, "ROCKET")) return 4;
    if (Name_Equals(text, "MPTL_ROCKET")) return 6;
    if (Name_Equals(text, "STATIC_BOMB")) return 5;
    if (Name_Equals(text, "DEFAULT")) return 0;
    if (Name_Equals(text, "LASER")) return 7;
    if (Name_Equals(text, "LIGHT_SABER")) return 8;
    if (Name_Equals(text, "CLUSTER_BOMB")) return 9;
    return -1;
}

REIMPL_REPLACE(0x140469280, Classify_Weapon_Type_Name);
namespace leaf {std::int32_t Classify_Weapon_Type_Name_Entry(void* name){return ::Classify_Weapon_Type_Name(static_cast<game_stl::String*>(name));}}
namespace leaf { bool Write_Chunk_Record_Names_LS_Entry(void* self, void* writer) { return Write_Chunk_Record_Names(static_cast<Chunk_Record_Names*>(self), static_cast<ChunkWriterClass*>(writer)); } } // 0x1403441f0
namespace leaf { bool Write_Micro_Record_Text_MD_Entry(void* self, void* writer) { return ::Write_Micro_Record_Text(static_cast<Micro_Record_Text*>(self), static_cast<ChunkWriterClass*>(writer)); } }  // 0x14047f210
namespace leaf { void Set_Colour_Table_Entries_Entry(void* self) { ::Set_Colour_Table_Entries(static_cast<Colour_Table_Owner*>(self)); } } // 0x140365810

namespace leaf {bool Read_Planetary_Object_References_JX(void* self,void* reader){return ::Read_Game_Object_Reference_Lists(static_cast<Reference_List_Owner*>(self),static_cast<ChunkReaderClass*>(reader));}}
