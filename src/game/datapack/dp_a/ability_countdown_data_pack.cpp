#include "game/datapack/dp_a/ability_countdown_data_pack.hpp"

#include <cstring>

namespace {

constexpr std::int32_t kTableCount = 77;
constexpr std::size_t kClearedBytes = 0x2b5;  // from +0x08 up to +0x2bd (exclusive)

void Clear_Tables(AbilityCountdownDataPackClass* self) {
    std::memset(reinterpret_cast<std::uint8_t*>(self) + 8, 0, kClearedBytes);
}

// Writes each table entry as its own micro chunk (id 0).
template <typename T>
void Write_Table(ChunkWriterClass* writer, const T* table) {
    for (std::int32_t i = 0; i < kTableCount; ++i) {
        writer->Begin_Micro_Chunk(0);
        writer->Write(&table[i], sizeof(T), nullptr);
        writer->End_Micro_Chunk();
    }
}

// Reads micro chunks with id 0 into table[*index] until the table is full.
// Every micro chunk is opened and closed, and the index is shared by the
// successive groups inside one chunk, so a group continues where the
// previous one stopped (the original uses the same counter).
template <typename T>
void Read_Table_Micro_Chunks(ChunkReaderClass* reader, T* table, std::int32_t* index) {
    while (reader->Open_Micro_Chunk()) {
        std::uint32_t id = reader->Cur_Micro_Chunk_Id();
        if (id == 0 && *index < kTableCount) {
            reader->Read(&table[*index], sizeof(T), nullptr);
            ++*index;
        }
        reader->Close_Micro_Chunk();
    }
}

// 0x140562ab0, the chunk 1 body of the original Load. Not registered; it is
// reimplemented here and called from Load.
void Load_Tables(AbilityCountdownDataPackClass* self, ChunkReaderClass* reader) {
    while (reader->Open_Chunk()) {
        std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 2) {
            std::int32_t index = 0;
            Read_Table_Micro_Chunks(reader, self->Table_08, &index);
            Read_Table_Micro_Chunks(reader, self->Table_13C, &index);
            Read_Table_Micro_Chunks(reader, self->Table_270, &index);
        } else if (id == 3) {
            std::int32_t index = 0;
            Read_Table_Micro_Chunks(reader, self->Table_13C, &index);
            Read_Table_Micro_Chunks(reader, self->Table_270, &index);
        } else if (id == 4) {
            std::int32_t index = 0;
            Read_Table_Micro_Chunks(reader, self->Table_270, &index);
        }
        reader->Close_Chunk();
    }
}

}  // namespace

AbilityCountdownDataPackClass::AbilityCountdownDataPackClass() {
    // C++ installs the owned concrete table.
    Clear_Tables(this);
    Value = 0;
}
REIMPL_CONSTRUCTOR(0x140562970, AbilityCountdownDataPackClass);

AbilityCountdownDataPackClass::~AbilityCountdownDataPackClass() {
    // C++ installs the owned concrete table.
    Clear_Tables(this);
    Value = 0;
}
REIMPL_DESTRUCTOR(0x1405629b0, AbilityCountdownDataPackClass);

// Unlike most Save bodies, the results of this one are ignored and it always
// returns true. There is no null check on the writer.
bool AbilityCountdownDataPackClass::Save(ChunkWriterClass* writer) {
    writer->Begin_Chunk(0);
    writer->Begin_Micro_Chunk(1);
    writer->Write(&Value, sizeof(Value), nullptr);
    writer->End_Micro_Chunk();
    writer->End_Chunk();

    writer->Begin_Chunk(1);
    writer->Begin_Chunk(2);
    Write_Table(writer, Table_08);
    writer->End_Chunk();
    writer->Begin_Chunk(3);
    Write_Table(writer, Table_13C);
    writer->End_Chunk();
    writer->Begin_Chunk(4);
    Write_Table(writer, Table_270);
    writer->End_Chunk();
    writer->End_Chunk();
    return true;
}
REIMPL_METHOD(0x140562d30, AbilityCountdownDataPackClass, Save);

// Chunk 0 holds Value; chunk 1 is handed to Load_Tables. Unknown chunk ids are
// skipped. Always returns true, and there is no null check on the reader.
bool AbilityCountdownDataPackClass::Load(ChunkReaderClass* reader) {
    while (reader->Open_Chunk()) {
        std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 0) {
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 1) {
                    reader->Read(&Value, sizeof(Value), nullptr);
                }
                reader->Close_Micro_Chunk();
            }
        } else if (id == 1) {
            Load_Tables(this, reader);
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x1405629f0, AbilityCountdownDataPackClass, Load);
