#include "game/datapack/dp_a/bomb_data_pack.hpp"

BombDataPackClass::BombDataPackClass() : Field_08(0x3fffff), Field_10(1) {}
REIMPL_CONSTRUCTOR(0x140551c90, BombDataPackClass);

BombDataPackClass::~BombDataPackClass() {
    Field_08 = 0x3fffff;
    Field_10 = 1;
}
REIMPL_DESTRUCTOR(0x140551cb0, BombDataPackClass);

// Writes an empty chunk 1 (no micro chunks). Shared body: also the Save of
// DemolitionDataPackClass at 0x140551d60.
bool BombDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140551d60, BombDataPackClass, Save);

// Skips every chunk and micro chunk; returns 1 for a reader, 0 for null.
bool BombDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x140551cd0, BombDataPackClass, Load);
