#include "game/audio/sfx_event_reference.hpp"
#include "game/datapack/dp_g/proximity_mine_data_pack.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include <string>
#include <new>
#include "game/statics/msvc_stl.hpp"

ProximityMineDataPackClass::ProximityMineDataPackClass() : Value08(0), Value0c(0) {
    // Compiler installs the concrete native Save/Load table. Final scalar writes
    // follow successful registration of the embedded SFX reference.
    new (&SfxResolved) SFXEventReferenceClass();
    Value20 = 0;
}
ProximityMineDataPackClass::~ProximityMineDataPackClass() {
    reinterpret_cast<SFXEventReferenceClass*>(&SfxResolved)->~SFXEventReferenceClass();
}
REIMPL_DESTRUCTOR(0x140564270, ProximityMineDataPackClass);

bool ProximityMineDataPackClass::Save(ChunkWriterClass* writer) {
    if (!writer) return false;
    bool ok = writer->Begin_Chunk(0);
    std::string name = SfxResolved ? SfxName : "none";
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value08, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value0c, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write_String(name.c_str(), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value20, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x1405643f0, ProximityMineDataPackClass, Save);

bool ProximityMineDataPackClass::Load(ChunkReaderClass* reader) {
    if (!reader) return false;
    bool ok = true;
    struct Name_Owner {
        game_stl::String Value{};
        Name_Owner() { game_stl::Construct_Empty(&Value); }
        ~Name_Owner() { game_stl::Tidy(&Value); }
    } name;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&Value08, 4, nullptr); break;
                case 1: reader->Read(&Value0c, 4, nullptr); break;
                case 2: reader->Read_Engine_String(&name.Value, nullptr); break;
                case 3: reader->Read(&Value20, 4, nullptr); break;
                default: ok = false; break;
                }
                reader->Close_Micro_Chunk();
            }
        } else ok = false;
        reader->Close_Chunk();
    }
    audio::Set_SFX_Reference_Name(&SfxResolved, name.Value.c_str());
    leaf::Lookup_Named_Handle_Unless_None(&SfxResolved);
    return ok;
}
REIMPL_METHOD(0x140564290, ProximityMineDataPackClass, Load);
