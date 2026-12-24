#include "game/datapack/dp_d/tactical_under_construction_data_pack.hpp"

#include "game/foundation/reference_fixups.hpp"

TacticalUnderConstructionDataPackClass::TacticalUnderConstructionDataPackClass()
    : Saved_08(0), Value_10(0), Value_14(0), Value_18(0) {
}
REIMPL_CONSTRUCTOR(0x1405617e0, TacticalUnderConstructionDataPackClass);

TacticalUnderConstructionDataPackClass::~TacticalUnderConstructionDataPackClass() {
    Saved_08 = 0;
    Value_10 = 0;
    Value_14 = 0;
    Value_18 = 0;
}
REIMPL_DESTRUCTOR(0x140561800, TacticalUnderConstructionDataPackClass);

bool TacticalUnderConstructionDataPackClass::Save(ChunkWriterClass* writer) {
    // Every call runs; the results are combined without short circuit.
    bool ok = writer->Begin_Chunk(1);

    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Saved_08, sizeof(Saved_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value_10, sizeof(Value_10), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_14, sizeof(Value_14), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value_18, sizeof(Value_18), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140561920, TacticalUnderConstructionDataPackClass, Save);

bool TacticalUnderConstructionDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0:
                    ok &= reader->Read(&Saved_08, sizeof(Saved_08), nullptr);
                    if (Saved_08 != 0) {
                        foundation::enqueue_reference_fixup(
                            reinterpret_cast<std::uint64_t>(&Saved_08), Saved_08, 0, 0);
                    }
                    break;
                // The original does not AND these results into the load result.
                case 1:
                    reader->Read(&Value_10, sizeof(Value_10), nullptr);
                    break;
                case 2:
                    reader->Read(&Value_14, sizeof(Value_14), nullptr);
                    break;
                case 3:
                    reader->Read(&Value_18, sizeof(Value_18), nullptr);
                    break;
                default:
                    break;
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140561820, TacticalUnderConstructionDataPackClass, Load);
