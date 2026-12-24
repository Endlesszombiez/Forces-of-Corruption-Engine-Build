#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/datapack/dp_d/special_weapon_data_pack.hpp"

#include "core/hook.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/foundation/reference_fixups.hpp"

SpecialWeaponDataPackClass::SpecialWeaponDataPackClass()
    : Value_08(0), Value_0c(0), Value_10(0), Value_14(0), Value_18(0),
      Value_1c(0x3fffff), Value_20(1), Value_24(0), Flag_28(0), Flag_48(0) {
    // Items: empty vector. The original stores 0x80000000 in the capacity word,
    // which is VectorMax 0 with the sign bit of the signed IsAllocated field set.
    gameobject::Install_Registry_Vector_Table(&Items, gameobject::Registry_Vector::Pointers);
    Items.Vector = nullptr;
    Items.ActiveCount = 0;
    Items.VectorMax = 0;
    Items.IsAllocated = -1;
}
REIMPL_CONSTRUCTOR(0x140491410, SpecialWeaponDataPackClass);

SpecialWeaponDataPackClass::~SpecialWeaponDataPackClass() {
    Value_08 = 0;
    Value_0c = 0;
    Value_10 = 0;
    Value_14 = 0;
    Value_18 = 0;
    Value_1c = 0x3fffff;
    Value_20 = 0;
    Value_24 = 0;
    Flag_28 = 0;
    Flag_48 = 0;
    // Tail call to the vector destructor (0x140046490) in the original.
    gameobject::Destroy_Registry_Vector(&Items, gameobject::Registry_Vector::Pointers);
}
REIMPL_DESTRUCTOR(0x140491460, SpecialWeaponDataPackClass);

bool SpecialWeaponDataPackClass::Save(ChunkWriterClass* writer) {
    if (writer == nullptr) {
        return false;
    }
    // Every call runs; the results are combined without short circuit.
    bool ok = writer->Begin_Chunk(1);

    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value_08, sizeof(Value_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value_0c, sizeof(Value_0c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_10, sizeof(Value_10), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value_14, sizeof(Value_14), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Value_18, sizeof(Value_18), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Value_1c, sizeof(Value_1c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(8);
    ok &= writer->Write(&Value_20, sizeof(Value_20), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(9);
    ok &= writer->Write(&Value_24, sizeof(Value_24), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Flag_48, sizeof(Flag_48), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();

    // The element list: chunk 0 holds chunk 6, which holds one micro chunk 4
    // per 8-byte element.
    ok &= writer->Begin_Chunk(0);
    ok &= writer->Begin_Chunk(6);
    for (std::int32_t i = 0; i < Items.ActiveCount; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Items.Vector[i], sizeof(std::uint64_t), nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x1404917f0, SpecialWeaponDataPackClass, Save);

bool SpecialWeaponDataPackClass::Load(ChunkReaderClass* reader) {
    if (reader == nullptr) {
        return false;
    }
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 0) {
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 6) {
                    // Reads the element list through the original helper,
                    // then queues each element for reference fixup.
                    const bool read = Load_Game_Object_References(reader, &Items);
                    ok &= read;
                    if (read && Items.ActiveCount > 0) {
                        for (std::int32_t i = 0; i < Items.ActiveCount; ++i) {
                            foundation::enqueue_reference_fixup(
                                reinterpret_cast<std::uint64_t>(&Items.Vector[i]),
                                Items.Vector[i], 0, 0);
                        }
                    }
                }
                reader->Close_Chunk();
            }
        } else if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                // Read results are discarded by the original; only the
                // element list (chunk 0) contributes to the load result.
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0:
                    reader->Read(&Value_08, sizeof(Value_08), nullptr);
                    break;
                case 1:
                    reader->Read(&Value_0c, sizeof(Value_0c), nullptr);
                    break;
                case 2:
                    reader->Read(&Value_10, sizeof(Value_10), nullptr);
                    break;
                case 3:
                    reader->Read(&Value_14, sizeof(Value_14), nullptr);
                    break;
                case 4:
                    reader->Read(&Value_18, sizeof(Value_18), nullptr);
                    break;
                case 5:
                    reader->Read(&Value_1c, sizeof(Value_1c), nullptr);
                    break;
                case 8:
                    reader->Read(&Value_20, sizeof(Value_20), nullptr);
                    break;
                case 9:
                    reader->Read(&Value_24, sizeof(Value_24), nullptr);
                    break;
                case 7:
                    reader->Read(&Flag_48, sizeof(Flag_48), nullptr);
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
REIMPL_METHOD(0x140491530, SpecialWeaponDataPackClass, Load);
