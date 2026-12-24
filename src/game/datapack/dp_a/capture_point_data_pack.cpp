#include "game/datapack/dp_a/capture_point_data_pack.hpp"

CapturePointDataPackClass::CapturePointDataPackClass() : Field_08(-1), Field_0C(0) {
    // Compiler-owned Save/Load table.
}
REIMPL_CONSTRUCTOR(0x140562940, CapturePointDataPackClass);

// The destructor only restores the vtable; the fields are left as they are.
CapturePointDataPackClass::~CapturePointDataPackClass() {
    // Compiler-owned Save/Load table.
}
REIMPL_DESTRUCTOR(0x140562960, CapturePointDataPackClass);

// No null check on the writer, as in the original. Also the body of
// CashPointDataPackClass::Save (0x140551e80).
bool CapturePointDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Field_0C, sizeof(Field_0C), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140551e80, CapturePointDataPackClass, Save);

// Always returns true; reads in chunk 1 only, and read results are ignored.
// No null check on the reader, as in the original.
bool CapturePointDataPackClass::Load(ChunkReaderClass* reader) {
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                std::uint32_t id = reader->Cur_Micro_Chunk_Id();
                if (id == 0) {
                    reader->Read(&Field_08, sizeof(Field_08), nullptr);
                } else if (id == 1) {
                    reader->Read(&Field_0C, sizeof(Field_0C), nullptr);
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x140551de0, CapturePointDataPackClass, Load);
