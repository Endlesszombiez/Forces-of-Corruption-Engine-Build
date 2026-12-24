#include "game/datapack/dp_a/base_shield_data_pack.hpp"

BaseShieldDataPackClass::BaseShieldDataPackClass() : Field_08(0), Field_0C(0), Field_10(0) {
    // Keep compiler-owned native Save/Load entries.
}
REIMPL_CONSTRUCTOR(0x140563580, BaseShieldDataPackClass);

// The destructor only restores the vtable; the fields are left as they are.
BaseShieldDataPackClass::~BaseShieldDataPackClass() {
    // Keep compiler-owned native Save/Load entries.
}
REIMPL_DESTRUCTOR(0x1405635a0, BaseShieldDataPackClass);

// Unlike most Save bodies, this one has no null check on the writer.
bool BaseShieldDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Field_0C, sizeof(Field_0C), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Field_10, sizeof(Field_10), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140563660, BaseShieldDataPackClass, Save);

// Always returns true; unknown chunk and micro ids are skipped, and read
// results are ignored. No null check on the reader, as in the original.
bool BaseShieldDataPackClass::Load(ChunkReaderClass* reader) {
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0) {
            while (reader->Open_Micro_Chunk()) {
                std::uint32_t id = reader->Cur_Micro_Chunk_Id();
                if (id == 1) {
                    reader->Read(&Field_08, sizeof(Field_08), nullptr);
                } else if (id == 2) {
                    reader->Read(&Field_0C, sizeof(Field_0C), nullptr);
                } else if (id == 3) {
                    reader->Read(&Field_10, sizeof(Field_10), nullptr);
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x1405635b0, BaseShieldDataPackClass, Load);
