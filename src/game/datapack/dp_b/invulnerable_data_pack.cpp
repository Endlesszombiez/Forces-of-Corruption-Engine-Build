#include "game/datapack/dp_b/invulnerable_data_pack.hpp"

#include "core/hook.hpp"

InvulnerableDataPackClass::InvulnerableDataPackClass() : Field_08(0) {
    // C++ installs the owned concrete table.
}
REIMPL_CONSTRUCTOR(0x140565c90, InvulnerableDataPackClass);

InvulnerableDataPackClass::~InvulnerableDataPackClass() {
    Field_08 = 0;
    // C++ installs the owned concrete table.
}
REIMPL_DESTRUCTOR(0x140565cb0, InvulnerableDataPackClass);

bool InvulnerableDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140565d70, InvulnerableDataPackClass, Save);

bool InvulnerableDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    bool chunk_open = reader->Open_Chunk();
    while (chunk_open) {
        if (reader->Cur_Chunk_Id() == 1) {
            bool micro_open = reader->Open_Micro_Chunk();
            while (micro_open) {
                // Unknown micro ids are skipped without failing the load.
                if (reader->Cur_Micro_Chunk_Id() == 0) {
                    reader->Read(&Field_08, sizeof(Field_08), nullptr);
                }
                reader->Close_Micro_Chunk();
                micro_open = reader->Open_Micro_Chunk();
            }
        } else {
            ok = false;
        }
        reader->Close_Chunk();
        chunk_open = reader->Open_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140565cd0, InvulnerableDataPackClass, Load);
