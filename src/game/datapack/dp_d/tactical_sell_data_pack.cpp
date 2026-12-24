#include "game/datapack/dp_d/tactical_sell_data_pack.hpp"

#include "game/foundation/reference_fixups.hpp"

TacticalSellDataPackClass::TacticalSellDataPackClass() : Saved(0) {
    // Keep the compiler-owned two-slot Save/Load table.
}
REIMPL_CONSTRUCTOR(0x140561650, TacticalSellDataPackClass);

TacticalSellDataPackClass::~TacticalSellDataPackClass() {
    Saved = 0;
    // Keep the compiler-owned two-slot Save/Load table.
}
REIMPL_DESTRUCTOR(0x140561670, TacticalSellDataPackClass);

bool TacticalSellDataPackClass::Save(ChunkWriterClass* writer) {
    // Every call runs; the results are combined without short circuit.
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Saved, sizeof(Saved), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140561760, TacticalSellDataPackClass, Save);

bool TacticalSellDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 0) {
                    ok &= reader->Read(&Saved, sizeof(Saved), nullptr);
                    // The original queues the field for a fix-up when the
                    // saved value is non-zero; the queue resolves it later.
                    if (Saved != 0) {
                        foundation::enqueue_reference_fixup(
                            reinterpret_cast<std::uint64_t>(&Saved), Saved, 0, 0);
                    }
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140561690, TacticalSellDataPackClass, Load);
