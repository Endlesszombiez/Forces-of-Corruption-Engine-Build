#include <cstring>
#include "game/datapack/dp_c/lure_data_pack.hpp"

#include "core/hook.hpp"
#include "game/foundation/reference_fixups.hpp"

// The second writer (0x14058c480) is the registered QQ reset owner; it
// restores this native table before resetting the recovered fields.
LureDataPackClass::LureDataPackClass() : Value08(0), Value0C(0), Value10(0), Value18(0) {
    // Retain the compiler-owned two-slot Save/Load table.
}
REIMPL_CONSTRUCTOR(0x14058c460, LureDataPackClass);

namespace datapack {
void Install_Lure_Data_Table(void* data) {
    LureDataPackClass native;
    std::memcpy(data, &native, sizeof(void*));
}
}

bool LureDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;   // the original returns 0 without touching anything
    }
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value0C, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value08, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value10, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value18, 8, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x14058c5b0, LureDataPackClass, Save);

bool LureDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    // Only micro 3 contributes to the result; the other reads are not checked.
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0:
                    reader->Read(&Value0C, 4, nullptr);
                    break;
                case 1:
                    reader->Read(&Value08, 4, nullptr);
                    break;
                case 2:
                    reader->Read(&Value10, 4, nullptr);
                    break;
                case 3:
                    ok &= reader->Read(&Value18, 8, nullptr);
                    if (Value18 != 0) {
                        // Original fixup helper, as in LightEffectDataPackClass.
                        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&Value18), Value18, 0, 0);
                    }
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
REIMPL_METHOD(0x14058c4a0, LureDataPackClass, Load);
