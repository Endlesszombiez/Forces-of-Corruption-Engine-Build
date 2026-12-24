#include "game/datapack/dp_a/demolition_data_pack.hpp"

namespace {

void Reset_Demolition_Fields(DemolitionDataPackClass* self) {
    self->Field_08 = 0;
    self->Field_10 = 0x3fffff;
    self->Field_18 = 0;
    self->Field_20 = 0;
    self->Field_28 = 0;
    self->Field_30 = 0;
    self->Field_38 = 1;
    self->Field_3C = -1;
    self->Field_40 = 0;
    self->Field_48 = 0;
}

}  // namespace

DemolitionDataPackClass::DemolitionDataPackClass() {
    Reset_Demolition_Fields(this);
}
REIMPL_CONSTRUCTOR(0x140552830, DemolitionDataPackClass);

DemolitionDataPackClass::~DemolitionDataPackClass() {
    Reset_Demolition_Fields(this);
}
REIMPL_DESTRUCTOR(0x140552870, DemolitionDataPackClass);

// Same body as BombDataPackClass::Save (0x140551d60), not registered here.
bool DemolitionDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->End_Chunk();
    return ok;
}

// Same body as BombDataPackClass::Load (0x140551cd0), not registered here.
bool DemolitionDataPackClass::Load(ChunkReaderClass* reader) {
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
