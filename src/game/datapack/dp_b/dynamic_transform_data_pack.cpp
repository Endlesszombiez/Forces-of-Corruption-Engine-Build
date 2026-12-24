#include "game/datapack/dp_b/dynamic_transform_data_pack.hpp"

#include "core/hook.hpp"

// The original copies an unwritten stack word into the first eight floats.
// Start them at zero so a pre-attachment save cannot contain stack bytes.
DynamicTransformDataPackClass::DynamicTransformDataPackClass()
    : Values_08{}, Values_40{1.f,1.f,0.f,1.f,1.f}, Field_54(0), Field_58(0) {
    Values_08[12] = Values_08[13] = 1.f;
}

DynamicTransformDataPackClass::~DynamicTransformDataPackClass() {
}
REIMPL_DESTRUCTOR(0x140564cb0, DynamicTransformDataPackClass);

bool DynamicTransformDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(Values_08, sizeof(Values_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(Values_40, sizeof(Values_40), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Field_54, sizeof(Field_54), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Field_58, sizeof(Field_58), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140564dc0, DynamicTransformDataPackClass, Save);

bool DynamicTransformDataPackClass::Load(ChunkReaderClass* reader) {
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
                        reader->Read(Values_08, sizeof(Values_08), nullptr);
                        break;
                    case 1:
                        reader->Read(Values_40, sizeof(Values_40), nullptr);
                        break;
                    case 2:
                        reader->Read(&Field_54, sizeof(Field_54), nullptr);
                        break;
                    case 3:
                        reader->Read(&Field_58, sizeof(Field_58), nullptr);
                        break;
                    default:
                        // Unknown micro chunk ids fail the load.
                        ok = false;
                        break;
                }
                reader->Close_Micro_Chunk();
                micro_open = reader->Open_Micro_Chunk();
            }
        } else {
            // Unknown chunk ids fail the load.
            ok = false;
        }
        reader->Close_Chunk();
        chunk_open = reader->Open_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140564cc0, DynamicTransformDataPackClass, Load);
