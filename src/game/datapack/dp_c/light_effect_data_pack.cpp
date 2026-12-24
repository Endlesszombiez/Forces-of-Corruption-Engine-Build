#include "game/datapack/dp_c/light_effect_data_pack.hpp"

#include "core/hook.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_api.hpp"

LightEffectDataPackClass::LightEffectDataPackClass()
    : Value08(0), Value0C(0), Value10(0), Value14(0), Value18(0), Value1C(0),
      Value20(0), Value24(0), Value28(0), Value2C(0), Value30(0), Object(nullptr) {
    // The compiler installs this class's native two-slot Save/Load table.
}
REIMPL_CONSTRUCTOR(0x1404ee420, LightEffectDataPackClass);

LightEffectDataPackClass::~LightEffectDataPackClass() {
    // Native destructor entry restores the class table, then releases the pointer slot if set.
    // It does not null the slot.
    // The compiler installs this class's native two-slot Save/Load table.
    if (Object != nullptr) {
        Object->Release();
    }
}
REIMPL_DESTRUCTOR(0x1404ee450, LightEffectDataPackClass);

bool LightEffectDataPackClass::Save(ChunkWriterClass* writer) {
    // Micro chunks inside the chunk the caller has open. Every call runs and the
    // results are ANDed without short circuit. Ids are written in the original
    // order: 0, 1, 5, 2, 3, 4, 6, then 7 when the pointer slot is set.
    bool ok = writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value08, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value0C, 4, nullptr);
    ok &= writer->Write(&Value10, 4, nullptr);
    ok &= writer->Write(&Value14, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Value18, 4, nullptr);
    ok &= writer->Write(&Value1C, 4, nullptr);
    ok &= writer->Write(&Value20, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value24, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value28, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Value2C, 4, nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&Value30, 8, nullptr);
    ok &= writer->End_Micro_Chunk();

    if (Object != nullptr) {
        ok &= writer->Begin_Micro_Chunk(7);
        ok &= writer->Write(&Object, 8, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1404ee660, LightEffectDataPackClass, Save);

bool LightEffectDataPackClass::Load(ChunkReaderClass* reader) {
    // Unknown chunk ids are skipped. Only some cases AND into the result (the
    // read of chunk 0, 2, 3 and 4 values is discarded, as in the original).
    bool ok = true;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 0:
            reader->Read(&Value08, 4, nullptr);
            break;
        case 1: {
            bool a = reader->Read(&Value0C, 4, nullptr);
            bool b = reader->Read(&Value10, 4, nullptr);
            bool c = reader->Read(&Value14, 4, nullptr);
            ok &= a;
            ok &= b;
            ok &= c;
            break;
        }
        case 2:
            reader->Read(&Value24, 4, nullptr);
            break;
        case 3:
            reader->Read(&Value28, 4, nullptr);
            break;
        case 4:
            reader->Read(&Value2C, 4, nullptr);
            break;
        case 5: {
            bool a = reader->Read(&Value18, 4, nullptr);
            bool b = reader->Read(&Value1C, 4, nullptr);
            bool c = reader->Read(&Value20, 4, nullptr);
            ok &= a;
            ok &= b;
            ok &= c;
            break;
        }
        case 6: {
            bool a = reader->Read(&Value30, 8, nullptr);
            ok &= a;
            if (Value30 != 0) {
                // Original fixup helper: registers the slot for later resolution.
                foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&Value30), Value30, 0, 0);
            }
            break;
        }
        case 7: {
            // The old object is released and the slot is cleared before the read.
            if (Object != nullptr) {
                Object->Release();
                Object = nullptr;
            }
            bool a = reader->Read(&Object, 8, nullptr);
            ok &= a;
            if (Object != nullptr) {
                leaf::Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uintptr_t>(&Object), std::int64_t{0x10}, reinterpret_cast<std::uintptr_t>(Object), std::uint64_t{0},
                                   std::uint32_t{0});
            }
            break;
        }
        default:
            break;
        }
        reader->Close_Micro_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1404ee470, LightEffectDataPackClass, Load);
