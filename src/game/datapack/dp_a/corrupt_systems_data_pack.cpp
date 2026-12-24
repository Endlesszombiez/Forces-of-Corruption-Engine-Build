#include "game/datapack/dp_a/corrupt_systems_data_pack.hpp"

CorruptSystemsDataPackClass::CorruptSystemsDataPackClass()
    : Field_08(0), Field_0C(0x3fffff), Field_10(0), Field_14(0) {
}
REIMPL_CONSTRUCTOR(0x1405649f0, CorruptSystemsDataPackClass);

// The destructor only restores the vtable; the fields are left as they are.
CorruptSystemsDataPackClass::~CorruptSystemsDataPackClass() {
}
REIMPL_DESTRUCTOR(0x140564a10, CorruptSystemsDataPackClass);

bool CorruptSystemsDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Field_0C, sizeof(Field_0C), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Field_10, sizeof(Field_10), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Field_14, sizeof(Field_14), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140564b10, CorruptSystemsDataPackClass, Save);

// Quirks kept from the original: a chunk id other than 0, or a micro id other
// than 0..3, clears the result (the chunk or micro chunk is still closed). Read
// results are ignored, so a failed read does not clear the result.
bool CorruptSystemsDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0) {
            while (reader->Open_Micro_Chunk()) {
                std::uint32_t id = reader->Cur_Micro_Chunk_Id();
                if (id == 0) {
                    reader->Read(&Field_08, sizeof(Field_08), nullptr);
                } else if (id == 1) {
                    reader->Read(&Field_0C, sizeof(Field_0C), nullptr);
                } else if (id == 2) {
                    reader->Read(&Field_10, sizeof(Field_10), nullptr);
                } else if (id == 3) {
                    reader->Read(&Field_14, sizeof(Field_14), nullptr);
                } else {
                    ok = false;
                }
                reader->Close_Micro_Chunk();
            }
        } else {
            ok = false;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140564a20, CorruptSystemsDataPackClass, Load);
