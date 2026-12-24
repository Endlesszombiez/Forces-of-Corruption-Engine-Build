#include "game/datapack/dp_a/cash_point_data_pack.hpp"

CashPointDataPackClass::CashPointDataPackClass() : Field_08(-1), Field_0C(0) {
    // C++ installs the owned concrete table.
}
REIMPL_CONSTRUCTOR(0x140551db0, CashPointDataPackClass);

// The destructor only restores the vtable; the fields are left as they are.
CashPointDataPackClass::~CashPointDataPackClass() {
    // C++ installs the owned concrete table.
}
REIMPL_DESTRUCTOR(0x140551dd0, CashPointDataPackClass);

// Same body as CapturePointDataPackClass::Save (0x140551e80), not registered here.
bool CashPointDataPackClass::Save(ChunkWriterClass* writer) {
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

// Same body as CapturePointDataPackClass::Load (0x140551de0), not registered here.
bool CashPointDataPackClass::Load(ChunkReaderClass* reader) {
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
