#include "game/datapack/dp_a/debris_data_pack.hpp"

#include "game/foundation/reference_fixups.hpp"

DebrisDataPackClass::DebrisDataPackClass() : Field_08(0), Target(0) {}
REIMPL_CONSTRUCTOR(0x140552650, DebrisDataPackClass);

DebrisDataPackClass::~DebrisDataPackClass() {
    Field_08 = 0;
    Target = 0;
}
REIMPL_DESTRUCTOR(0x140552670, DebrisDataPackClass);

// No null check on the writer, as in the original.
bool DebrisDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Target, sizeof(Target), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140552780, DebrisDataPackClass, Save);

// Chunk 1 only. The micro chunk 0 read result is ignored; the micro chunk 1
// read result is ANDed into the return value. No null check on the reader.
bool DebrisDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                std::uint32_t id = reader->Cur_Micro_Chunk_Id();
                if (id == 0) {
                    reader->Read(&Field_08, sizeof(Field_08), nullptr);
                } else if (id == 1) {
                    ok &= reader->Read(&Target, sizeof(Target), nullptr);
                    if (Target != 0) {
                        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&Target),
                                                            Target, 0, 0);
                    }
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140552690, DebrisDataPackClass, Load);
