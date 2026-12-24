#include "game/datapack/dp_a/barrage_area_data_pack.hpp"

BarrageAreaDataPackClass::BarrageAreaDataPackClass() : Index(0x3fffff), Flag(0) {
    // Retain the compiler-owned two-slot Save/Load table.
}
REIMPL_CONSTRUCTOR(0x140562eb0, BarrageAreaDataPackClass);

BarrageAreaDataPackClass::~BarrageAreaDataPackClass() {
    Index = 0x3fffff;
    // Retain the compiler-owned two-slot Save/Load table.
    Flag = 0;
}
REIMPL_DESTRUCTOR(0x140562ed0, BarrageAreaDataPackClass);

bool BarrageAreaDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Index, sizeof(Index), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Flag, sizeof(Flag), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140562fb0, BarrageAreaDataPackClass, Save);

bool BarrageAreaDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    // Read results are ignored, as in the original.
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                std::uint32_t id = reader->Cur_Micro_Chunk_Id();
                if (id == 0) {
                    reader->Read(&Index, sizeof(Index), nullptr);
                } else if (id == 1) {
                    reader->Read(&Flag, sizeof(Flag), nullptr);
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x140562ef0, BarrageAreaDataPackClass, Load);
