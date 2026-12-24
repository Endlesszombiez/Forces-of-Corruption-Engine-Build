#include "game/datapack/dp_d/vehicle_thief_data_pack.hpp"

VehicleThiefDataPackClass::VehicleThiefDataPackClass()
    : Value_08(0), Value_0c(0), Value_10(0x3fffff), Value_14(-1) {
}
REIMPL_CONSTRUCTOR(0x140562010, VehicleThiefDataPackClass);

VehicleThiefDataPackClass::~VehicleThiefDataPackClass() {
    // The original does not touch Value_14 here.
    Value_08 = 0;
    Value_0c = 0;
    Value_10 = 0x3fffff;
}
REIMPL_DESTRUCTOR(0x140562040, VehicleThiefDataPackClass);

bool VehicleThiefDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    // Every call runs; the results are combined without short circuit.
    bool ok = writer->Begin_Chunk(1);

    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value_08, sizeof(Value_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value_0c, sizeof(Value_0c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_10, sizeof(Value_10), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value_14, sizeof(Value_14), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140562160, VehicleThiefDataPackClass, Save);

bool VehicleThiefDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    // Read results are discarded. The result is false only for an unknown
    // chunk id or an unknown micro chunk id, and the loop keeps going.
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0:
                    reader->Read(&Value_08, sizeof(Value_08), nullptr);
                    break;
                case 1:
                    reader->Read(&Value_0c, sizeof(Value_0c), nullptr);
                    break;
                case 2:
                    reader->Read(&Value_10, sizeof(Value_10), nullptr);
                    break;
                case 3:
                    reader->Read(&Value_14, sizeof(Value_14), nullptr);
                    break;
                default:
                    ok = false;
                    break;
                }
                reader->Close_Micro_Chunk();
            }
        } else {
            ok = false;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140562070, VehicleThiefDataPackClass, Load);
