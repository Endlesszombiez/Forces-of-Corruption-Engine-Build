#include "game/modes/mode_vectors.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/datapack/dp_b/deploy_troopers_data_pack.hpp"

#include "core/hook.hpp"

namespace {

// Writes every element of a reference list as micro chunk 4 (8 bytes each).
bool Save_Reference_List(ChunkWriterClass* writer, GameObjectVectorClass& list) {
    bool ok = true;
    const int count = list.Count();
    for (int index = 0; index < count; ++index) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&list[index], sizeof(void*), nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    return ok;
}

}  // namespace

DeployTroopersDataPackClass::DeployTroopersDataPackClass()
    : Field_08(0), Refs_10{}, Refs_28{}, Refs_48{} {
    // The three lists get their own vtable; each starts empty.
    engine::modes::Install_Vector_Table(&Refs_10,engine::modes::Vector_Kind::Object_Pointers);
    engine::modes::Install_Vector_Table(&Refs_28,engine::modes::Vector_Kind::Object_Pointers);
    engine::modes::Install_Vector_Table(&Refs_48,engine::modes::Vector_Kind::Object_Pointers);
}
REIMPL_CONSTRUCTOR(0x140563060, DeployTroopersDataPackClass);

DeployTroopersDataPackClass::~DeployTroopersDataPackClass() {
    // The original releases the lists in the order 0x48, 0x28, 0x10.
    engine::modes::Delete_Object_Pointers(&Refs_48,0);
    engine::modes::Delete_Object_Pointers(&Refs_28,0);
    engine::modes::Delete_Object_Pointers(&Refs_10,0);
}
REIMPL_DESTRUCTOR(0x1405630a0, DeployTroopersDataPackClass);

bool DeployTroopersDataPackClass::Save(ChunkWriterClass* writer) {
    // Chunk 1 holds the two scalars; chunk 0 holds the three lists in the
    // order 0x48 (nested chunk 0), 0x28 (chunk 2), 0x10 (chunk 1).
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, sizeof(Field_08), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Field_40, sizeof(Field_40), nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();

    ok &= writer->Begin_Chunk(0);
    ok &= writer->Begin_Chunk(0);
    ok &= Save_Reference_List(writer, Refs_48);
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(2);
    ok &= Save_Reference_List(writer, Refs_28);
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(1);
    ok &= Save_Reference_List(writer, Refs_10);
    ok &= writer->End_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140563350, DeployTroopersDataPackClass, Save);

namespace {

// Reads one list (chunk 0, 1 or 2 body) and resolves each stored reference.
// Returns the chunk loader's result; the reference fix-up runs when it succeeded.
bool Load_Reference_List(ChunkReaderClass* reader, GameObjectVectorClass& list) {
    const bool ok = Load_Game_Object_References(reader, &list);
    if (ok && list.Count() > 0) {
        for (int index = 0; index < list.Count(); ++index) {
            foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&list[index]),reinterpret_cast<std::uint64_t>(list[index]),0,0);
        }
    }
    return ok;
}

}  // namespace

bool DeployTroopersDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    bool chunk_open = reader->Open_Chunk();
    while (chunk_open) {
        const std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 0) {
            // Nested chunks 0, 1, 2 hold the lists; unknown ids are skipped.
            bool lists_ok = true;
            bool sub_open = reader->Open_Chunk();
            while (sub_open) {
                const std::uint32_t sub_id = reader->Cur_Chunk_Id();
                if (sub_id == 0) {
                    lists_ok &= Load_Reference_List(reader, Refs_48);
                } else if (sub_id == 1) {
                    lists_ok &= Load_Reference_List(reader, Refs_10);
                } else if (sub_id == 2) {
                    lists_ok &= Load_Reference_List(reader, Refs_28);
                }
                reader->Close_Chunk();
                sub_open = reader->Open_Chunk();
            }
            ok &= lists_ok;
        } else if (id == 1) {
            // Chunk 1: micro 0 is Field_08, micro 1 is Field_40.
            bool micro_ok = true;
            bool micro_open = reader->Open_Micro_Chunk();
            while (micro_open) {
                const std::uint32_t micro_id = reader->Cur_Micro_Chunk_Id();
                if (micro_id == 0) {
                    reader->Read(&Field_08, sizeof(Field_08), nullptr);
                } else if (micro_id == 1) {
                    reader->Read(&Field_40, sizeof(Field_40), nullptr);
                }
                micro_ok &= reader->Close_Micro_Chunk();
                micro_open = reader->Open_Micro_Chunk();
            }
            ok &= micro_ok;
        }
        reader->Close_Chunk();
        chunk_open = reader->Open_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1405630e0, DeployTroopersDataPackClass, Load);
