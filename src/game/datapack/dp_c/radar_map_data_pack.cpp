#include "game/render/radar_database.hpp"
#include "game/datapack/dp_c/radar_map_data_pack.hpp"

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"

RadarMapDataPackClass::RadarMapDataPackClass() : Flag08(false), Target(nullptr), Value18(0) {
}
REIMPL_CONSTRUCTOR(0x140532990, RadarMapDataPackClass);

RadarMapDataPackClass::~RadarMapDataPackClass() {
    if (Target != nullptr) {
        // The original passes the address of a global object (0x140b2bcb0) to
        // 0x140358630 (not recovered).
        leaf::Remove_Radar_Entry_OE(engine::graphics::Radar_Field<void,0x0>(), Target);  // rdx = +0x10 at 0x1405329b6
    }
    Target = nullptr;
    Value18 = 0;
}
REIMPL_DESTRUCTOR(0x1405329b0, RadarMapDataPackClass);

bool RadarMapDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(0);
    if (Target != nullptr) {
        ok &= writer->Begin_Micro_Chunk(0);
        // Quirk: writes the dword at the target's +0x18, not this object's
        // +0x18. Load reads it back into this object's +0x18.
        ok &= writer->Write(Target + 0x18, 4, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140532ac0, RadarMapDataPackClass, Save);

bool RadarMapDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    // Only chunk 0, micro 0 is read. Read results are not checked, and the
    // function returns true whenever a reader is given.
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0) {
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0) {
                    reader->Read(&Value18, 4, nullptr);
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return true;
}
REIMPL_METHOD(0x140532a00, RadarMapDataPackClass, Load);
