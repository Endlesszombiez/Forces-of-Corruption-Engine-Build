#include "game/audio/sfx_event_reference.hpp"
#include "game/datapack/dp_a/buzz_droids_data_pack.hpp"

#include <string>
#include "game/leaf/leaf_api.hpp"

BuzzDroidsDataPackClass::BuzzDroidsDataPackClass()
    : Field_08(0), Field_0C(0), Field_10(0), SfxResolved(0), SfxName(nullptr), Field_28(0),
      Field_2C(0), Field_30{0, 0, 0} {
    // The original registers the embedded SFX reference after writing the
    // fields above. 0x1404c3ee0 zeroes SfxResolved and SfxName itself.
    new (&SfxResolved) SFXEventReferenceClass();
}
REIMPL_CONSTRUCTOR(0x1405645a0, BuzzDroidsDataPackClass);

BuzzDroidsDataPackClass::~BuzzDroidsDataPackClass() {
    reinterpret_cast<SFXEventReferenceClass*>(&SfxResolved)->~SFXEventReferenceClass();
}
REIMPL_DESTRUCTOR(0x1405645f0, BuzzDroidsDataPackClass);

// A new effect can be saved before its optional sound has been assigned.
bool BuzzDroidsDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(0);
    const std::string name(SfxName ? SfxName : "None");
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Field_0C, sizeof(Field_0C), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Field_10, sizeof(Field_10), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write_String(name.c_str(), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Field_28, sizeof(Field_28), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Field_2C, sizeof(Field_2C), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(Field_30, sizeof(Field_30), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x1405647d0, BuzzDroidsDataPackClass, Save);

// The name is read into a local string. After the chunks, the original
// hands it to 0x1404c5490, which copies it into the SFX name at +0x20 (the
// object at +0x18), then resolves the SFX through 0x1404c4f10 (a "None" name
// resolves to 0). Both run after the loop, even when a chunk was rejected.
// An unknown chunk or micro id only clears ok and does not stop the loop.
bool BuzzDroidsDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    bool ok = true;
    std::string name;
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
                        reader->Read(&Field_10, sizeof(Field_10), nullptr);
                        break;
                    case 3:
                        reader->Read_String(&name, nullptr);
                        break;
                    case 4:
                        reader->Read(&Field_28, sizeof(Field_28), nullptr);
                        break;
                    case 5:
                        reader->Read(&Field_2C, sizeof(Field_2C), nullptr);
                        break;
                    case 6:
                        reader->Read(Field_30, sizeof(Field_30), nullptr);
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
    leaf::Assign_Owned_Cstr_From_String(static_cast<void*>(&SfxResolved), &name);
    leaf::Lookup_Named_Handle_Unless_None(static_cast<void*>(&SfxResolved));
    return ok;
}
REIMPL_METHOD(0x140564610, BuzzDroidsDataPackClass, Load);
