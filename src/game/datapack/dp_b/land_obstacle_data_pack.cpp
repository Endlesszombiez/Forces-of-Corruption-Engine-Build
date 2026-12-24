#include "game/datapack/dp_b/land_obstacle_data_pack.hpp"

#include "core/hook.hpp"

LandObstacleDataPackClass::LandObstacleDataPackClass() : Flag_08(0) {
}
REIMPL_CONSTRUCTOR(0x140592490, LandObstacleDataPackClass);

LandObstacleDataPackClass::~LandObstacleDataPackClass() {
    // The deleting destructor's flags are handled by the macro below.
}
REIMPL_DELETING_DESTRUCTOR(0x1405924b0, LandObstacleDataPackClass);

bool LandObstacleDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Flag_08, sizeof(Flag_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140592590, LandObstacleDataPackClass, Save);

bool LandObstacleDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    bool chunk_open = reader->Open_Chunk();
    while (chunk_open) {
        if (reader->Cur_Chunk_Id() == 0) {
            bool micro_open = reader->Open_Micro_Chunk();
            while (micro_open) {
                if (reader->Cur_Micro_Chunk_Id() == 0) {
                    reader->Read(&Flag_08, sizeof(Flag_08), nullptr);
                } else {
                    ok = false;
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
    // Quirk kept from the original: the flag is cleared after reading, so the
    // loaded value is always lost.
    Flag_08 = 0;
    return ok;
}
REIMPL_METHOD(0x1405924e0, LandObstacleDataPackClass, Load);
