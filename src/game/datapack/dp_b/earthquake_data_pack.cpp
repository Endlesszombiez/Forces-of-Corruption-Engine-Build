#include "game/datapack/dp_b/earthquake_data_pack.hpp"

#include "core/hook.hpp"

namespace {

// Shared body of the constructor (0x140563740) and destructor (0x140563790):
// the original writes the same values for both, the constructor only also
// returns this.
void Reset_Earthquake_Data(EarthquakeDataPackClass* self) {
    self->Field_08 = 0;
    for (std::uint8_t& byte : self->Unused_0C) {
        byte = 0;
    }
    self->Values_10[0] = 0.0f;
    self->Values_10[1] = 0.0f;
    self->Values_10[2] = 0.0f;
    self->Field_1C = 0;
    for (std::uint8_t& byte : self->Unused_20) {
        byte = 0;
    }
    self->Field_40 = 0;
    self->Field_44 = 0;
    self->Field_48 = 0;
    self->Field_4C = 0x3fffff;
    self->Field_50 = 0x3fffff;
}

}  // namespace

EarthquakeDataPackClass::EarthquakeDataPackClass() {
    Reset_Earthquake_Data(this);
}
REIMPL_CONSTRUCTOR(0x140563740, EarthquakeDataPackClass);

EarthquakeDataPackClass::~EarthquakeDataPackClass() {
    Reset_Earthquake_Data(this);
}
REIMPL_DESTRUCTOR(0x140563790, EarthquakeDataPackClass);

bool EarthquakeDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    // One chunk 1 holds every micro chunk; the results are ANDed.
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Values_10[0], sizeof(float), nullptr);
    ok &= writer->Write(&Values_10[1], sizeof(float), nullptr);
    ok &= writer->Write(&Values_10[2], sizeof(float), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Field_1C, sizeof(Field_1C), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Field_40, sizeof(Field_40), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Field_44, sizeof(Field_44), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&Field_48, sizeof(Field_48), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Field_4C, sizeof(Field_4C), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(8);
    ok &= writer->Write(&Field_50, sizeof(Field_50), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140563940, EarthquakeDataPackClass, Save);

bool EarthquakeDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    bool ok = true;
    bool chunk_open = reader->Open_Chunk();
    while (chunk_open) {
        // Only chunk 1 is read; other chunk ids are skipped without failing.
        if (reader->Cur_Chunk_Id() == 1) {
            bool micro_open = reader->Open_Micro_Chunk();
            while (micro_open) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                    case 0:
                        reader->Read(&Field_08, sizeof(Field_08), nullptr);
                        break;
                    case 1:
                        // Three values; their reads are the only ones that
                        // feed the result.
                        ok &= reader->Read(&Values_10[0], sizeof(float), nullptr);
                        ok &= reader->Read(&Values_10[1], sizeof(float), nullptr);
                        ok &= reader->Read(&Values_10[2], sizeof(float), nullptr);
                        break;
                    case 3:
                        reader->Read(&Field_1C, sizeof(Field_1C), nullptr);
                        break;
                    case 4:
                        reader->Read(&Field_40, sizeof(Field_40), nullptr);
                        break;
                    case 5:
                        reader->Read(&Field_44, sizeof(Field_44), nullptr);
                        break;
                    case 6:
                        reader->Read(&Field_48, sizeof(Field_48), nullptr);
                        break;
                    case 7:
                        reader->Read(&Field_4C, sizeof(Field_4C), nullptr);
                        break;
                    case 8:
                        reader->Read(&Field_50, sizeof(Field_50), nullptr);
                        break;
                    default:
                        // Unknown micro ids are skipped.
                        break;
                }
                reader->Close_Micro_Chunk();
                micro_open = reader->Open_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
        chunk_open = reader->Open_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1405637d0, EarthquakeDataPackClass, Load);
