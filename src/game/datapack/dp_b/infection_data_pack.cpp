#include "game/foundation/type_directory.hpp"
#include "game/datapack/dp_b/infection_data_pack.hpp"

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

InfectionDataPackClass::InfectionDataPackClass()
    : Field_08(0),
      Field_10(0),
      Field_18(0),
      Field_1C(0),
      Field_20(0),
      Target_28(nullptr),
      Field_30(0),
      Field_34(0x3fffff) {
}
REIMPL_CONSTRUCTOR(0x140563ea0, InfectionDataPackClass);

InfectionDataPackClass::~InfectionDataPackClass() {
}
REIMPL_DESTRUCTOR(0x140563ed0, InfectionDataPackClass);

bool InfectionDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    bool ok = writer->Begin_Chunk(0);
    // Micro 5 saves the id stored in the target object (dword +0x11c). The
    // original reads it here, right after the chunk begins, without a null
    // check, so a missing target crashes before any micro chunk is written.
    const std::int32_t target_id = *reinterpret_cast<const std::int32_t*>(
        static_cast<const std::uint8_t*>(Target_28) + 0x11c);

    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Field_10, sizeof(Field_10), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Field_18, sizeof(Field_18), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Field_1C, sizeof(Field_1C), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Field_20, sizeof(Field_20), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&target_id, sizeof(target_id), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&Field_30, sizeof(Field_30), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Field_34, sizeof(Field_34), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140564060, InfectionDataPackClass, Save);

bool InfectionDataPackClass::Load(ChunkReaderClass* reader) {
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
                        reader->Read(&Field_10, sizeof(Field_10), nullptr);
                        break;
                    case 2:
                        reader->Read(&Field_18, sizeof(Field_18), nullptr);
                        break;
                    case 3:
                        reader->Read(&Field_1C, sizeof(Field_1C), nullptr);
                        break;
                    case 4:
                        reader->Read(&Field_20, sizeof(Field_20), nullptr);
                        break;
                    case 5:
                        // Reads the saved id and looks up its target. A failed
                        // read or lookup stops the rest of this chunk's reads.
                        if (ok) {
                            std::int32_t target_id = 0;
                            reader->Read(&target_id, sizeof(target_id), nullptr);
                            void* target = static_cast<void*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), target_id));
                            if (target == nullptr) {
                                ok = false;
                                break;
                            }
                            Target_28 = target;
                        }
                        break;
                    case 6:
                        reader->Read(&Field_30, sizeof(Field_30), nullptr);
                        break;
                    case 7:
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
REIMPL_METHOD(0x140563ee0, InfectionDataPackClass, Load);
