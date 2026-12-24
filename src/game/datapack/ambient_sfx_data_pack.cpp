#include "game/datapack/ambient_sfx_data_pack.hpp"

AmbientSFXDataPackClass::AmbientSFXDataPackClass() : Value(0) {
    // Retain the compiler-owned Save/Load table.
}
REIMPL_CONSTRUCTOR(0x140551b30, AmbientSFXDataPackClass);

AmbientSFXDataPackClass::~AmbientSFXDataPackClass() {
    // Preserve the original value reset; C++ owns the destruction tables.
    Value = 0;
}
REIMPL_DESTRUCTOR(0x140551b50, AmbientSFXDataPackClass);

bool AmbientSFXDataPackClass::Save(ChunkWriterClass* writer) {
    // Every call runs; the results are combined without short circuit.
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value, sizeof(Value), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140551c10, AmbientSFXDataPackClass, Save);

bool AmbientSFXDataPackClass::Load(ChunkReaderClass* reader) {
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0) {
                    reader->Read(&Value, sizeof(Value), nullptr);
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x140551b70, AmbientSFXDataPackClass, Load);
