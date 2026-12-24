#include "game/foundation/type_directory.hpp"
#include "game/datapack/dp_d/tactical_super_weapon_data_pack.hpp"

#include "core/hook.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_api.hpp"

TacticalSuperWeaponDataPackClass::TacticalSuperWeaponDataPackClass()
    : Flag_08(0),
      Saved_10(0),
      Target_18(nullptr),
      Value_20(0),
      Value_24(0),
      Value_28(0),
      Value_2c(0),
      Value_30(0),
      Float_34(1.0f),
      Float_38(1.0f),
      Float_3c(1.0f),
      Float_40(1.0f),
      Float_44(1.0f),
      Float_48(1.0f),
      Value_4c(0x3fffff),
      Value_50(10.0f),
      Flag_54(0) {
}
REIMPL_CONSTRUCTOR(0x140562270, TacticalSuperWeaponDataPackClass);

TacticalSuperWeaponDataPackClass::~TacticalSuperWeaponDataPackClass() {
    // Value_4c, Value_50 and Flag_54 are not touched by the original.
    Flag_08 = 0;
    Saved_10 = 0;
    Target_18 = nullptr;
    Value_20 = -1;
    Value_24 = 0;
    Value_28 = 0;
    Value_2c = 0;
    Value_30 = 0;
    Float_34 = 0.0f;
    Float_38 = 0.0f;
    Float_3c = 0.0f;
    Float_40 = 0.0f;
    Float_44 = 0.0f;
    Float_48 = 0.0f;
}
REIMPL_DESTRUCTOR(0x1405622e0, TacticalSuperWeaponDataPackClass);

bool TacticalSuperWeaponDataPackClass::Save(ChunkWriterClass* writer) {
    // Every call runs; the results are combined without short circuit.
    bool ok = writer->Begin_Chunk(1);

    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Flag_08, sizeof(Flag_08), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Saved_10, sizeof(Saved_10), nullptr);
    ok &= writer->End_Micro_Chunk();

    // The target is saved as its id. A null target is saved as 0.
    std::int32_t target_id = 0;
    if (Target_18 != nullptr) {
        target_id = *reinterpret_cast<std::int32_t*>(static_cast<char*>(Target_18) + 0x11c);
    }
    ok &= writer->Begin_Micro_Chunk(9);
    ok &= writer->Write(&target_id, sizeof(target_id), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_20, sizeof(Value_20), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value_24, sizeof(Value_24), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Value_28, sizeof(Value_28), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Value_2c, sizeof(Value_2c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&Value_30, sizeof(Value_30), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Float_34, sizeof(Float_34), nullptr);
    ok &= writer->Write(&Float_38, sizeof(Float_38), nullptr);
    ok &= writer->Write(&Float_3c, sizeof(Float_3c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(8);
    ok &= writer->Write(&Float_40, sizeof(Float_40), nullptr);
    ok &= writer->Write(&Float_44, sizeof(Float_44), nullptr);
    ok &= writer->Write(&Float_48, sizeof(Float_48), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(10);
    ok &= writer->Write(&Value_4c, sizeof(Value_4c), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(11);
    ok &= writer->Write(&Value_50, sizeof(Value_50), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(12);
    ok &= writer->Write(&Flag_54, sizeof(Flag_54), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x1405625a0, TacticalSuperWeaponDataPackClass, Save);

bool TacticalSuperWeaponDataPackClass::Load(ChunkReaderClass* reader) {
    // Only some reads feed the result. The original ANDs the results of micro
    // chunks 1, 7, 8 and 9 and discards the rest.
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0:
                    reader->Read(&Flag_08, sizeof(Flag_08), nullptr);
                    break;
                case 1:
                    ok &= reader->Read(&Saved_10, sizeof(Saved_10), nullptr);
                    if (Saved_10 != 0) {
                        foundation::enqueue_reference_fixup(
                            reinterpret_cast<std::uint64_t>(&Saved_10), Saved_10, 0, 0);
                    }
                    break;
                case 2:
                    reader->Read(&Value_20, sizeof(Value_20), nullptr);
                    break;
                case 3:
                    reader->Read(&Value_24, sizeof(Value_24), nullptr);
                    break;
                case 4:
                    reader->Read(&Value_28, sizeof(Value_28), nullptr);
                    break;
                case 5:
                    reader->Read(&Value_2c, sizeof(Value_2c), nullptr);
                    break;
                case 6:
                    reader->Read(&Value_30, sizeof(Value_30), nullptr);
                    break;
                case 7:
                    ok &= reader->Read(&Float_34, sizeof(Float_34), nullptr);
                    ok &= reader->Read(&Float_38, sizeof(Float_38), nullptr);
                    ok &= reader->Read(&Float_3c, sizeof(Float_3c), nullptr);
                    break;
                case 8:
                    ok &= reader->Read(&Float_40, sizeof(Float_40), nullptr);
                    ok &= reader->Read(&Float_44, sizeof(Float_44), nullptr);
                    ok &= reader->Read(&Float_48, sizeof(Float_48), nullptr);
                    break;
                case 9: {
                    std::int32_t target_id = -1;
                    ok &= reader->Read(&target_id, sizeof(target_id), nullptr);
                    // Id 0 means no target. Other ids are looked up in the id pool.
                    if (target_id == 0) {
                        Target_18 = nullptr;
                    } else {
                        Target_18 = static_cast<void*>(leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),
                                                        static_cast<std::uint32_t>(target_id)));
                    }
                    break;
                }
                case 10:
                    reader->Read(&Value_4c, sizeof(Value_4c), nullptr);
                    break;
                case 11:
                    reader->Read(&Value_50, sizeof(Value_50), nullptr);
                    break;
                case 12:
                    reader->Read(&Flag_54, sizeof(Flag_54), nullptr);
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
REIMPL_METHOD(0x140562320, TacticalSuperWeaponDataPackClass, Load);
