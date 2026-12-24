#include "game/datapack/dp_b/garrison_data_pack.hpp"

#include "core/hook.hpp"

GarrisonDataPackClass::GarrisonDataPackClass()
    : Field_08(0),
      Field_0C(0x3fffff),
      Values_10{0, 0, 0},
      Values_1C{1.0f, 1.0f, 0.0f, 1.0f, 1.0f},
      Field_30(-1),
      Field_34(0) {
}
REIMPL_CONSTRUCTOR(0x140563b30, GarrisonDataPackClass);

GarrisonDataPackClass::~GarrisonDataPackClass() {
    // The original rewrites a subset of the constructor's values: the
    // destructor leaves Values_1C[3] and [4] and Field_30 alone.
    Field_08 = 0;
    Field_0C = 0x3fffff;
    Values_10[0] = 0;
    Values_10[1] = 0;
    Values_10[2] = 0;
    Values_1C[0] = 1.0f;
    Values_1C[1] = 1.0f;
    Values_1C[2] = 0.0f;
    Field_34 = 0;
}
REIMPL_DESTRUCTOR(0x140563b80, GarrisonDataPackClass);

bool GarrisonDataPackClass::Save(ChunkWriterClass* writer) {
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
    ok &= writer->Write(Values_10, sizeof(Values_10), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(Values_1C, sizeof(Values_1C), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Field_30, sizeof(Field_30), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Field_34, sizeof(Field_34), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140563d30, GarrisonDataPackClass, Save);

bool GarrisonDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    bool ok = true;
    bool chunk_open = reader->Open_Chunk();
    while (chunk_open) {
        if (reader->Cur_Chunk_Id() == 0) {
            bool micro_open = reader->Open_Micro_Chunk();
            while (micro_open) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                    case 0:
                        reader->Read(&Field_08, sizeof(Field_08), nullptr);
                        break;
                    case 1:
                        reader->Read(&Field_0C, sizeof(Field_0C), nullptr);
                        break;
                    case 2:
                        reader->Read(Values_10, sizeof(Values_10), nullptr);
                        break;
                    case 3:
                        reader->Read(Values_1C, sizeof(Values_1C), nullptr);
                        break;
                    case 4:
                        reader->Read(&Field_30, sizeof(Field_30), nullptr);
                        break;
                    case 5:
                        reader->Read(&Field_34, sizeof(Field_34), nullptr);
                        break;
                    default:
                        ok = false;
                        break;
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
REIMPL_METHOD(0x140563bb0, GarrisonDataPackClass, Load);
