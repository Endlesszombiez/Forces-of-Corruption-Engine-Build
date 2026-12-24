#include "game/modes/mode_vectors.hpp"
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/datapack/dp_c/spawn_indigenous_units_data_pack.hpp"

#include <windows.h>

#include "core/hook.hpp"
#include "game/foundation/reference_fixups.hpp"

SpawnIndigenousUnitsDataPackClass::SpawnIndigenousUnitsDataPackClass()
    : Value20(0), Value24(0), Value28(0), Value2C(0), Value30(0), Value34(0), Value38(-1) {
    engine::modes::Install_Vector_Table(&Units,engine::modes::Vector_Kind::Object_Pointers);
    Units.Vector = nullptr;
    Units.ActiveCount = 0;
    Units.VectorMax = 0;
    Units.IsAllocated = -1;   // bit 31 of the flags word, as the original sets 0x80000000
}
REIMPL_CONSTRUCTOR(0x14055c0d0, SpawnIndigenousUnitsDataPackClass);

SpawnIndigenousUnitsDataPackClass::~SpawnIndigenousUnitsDataPackClass() {
    // Releases the vector storage: HeapFree when the allocated bit is set,
    // operator delete otherwise. The original repeats the same release for the
    // vector after restoring its vtable; the vector is already empty then.
    if (Units.Vector != nullptr) {
        if (Units.IsAllocated) {
            HeapFree(GetProcessHeap(), 0, Units.Vector);
        } else {
            ::operator delete(Units.Vector);
        }
        Units.VectorMax = 0;
        Units.Vector = nullptr;
        Units.ActiveCount = 0;
    }
    Value20 = 0;
    engine::modes::Install_Vector_Table(&Units,engine::modes::Vector_Kind::Object_Pointers);
}
REIMPL_DESTRUCTOR(0x14055c110, SpawnIndigenousUnitsDataPackClass);

bool SpawnIndigenousUnitsDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Value20, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value24, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value28, 4, nullptr);
    ok &= writer->Write(&Value2C, 4, nullptr);
    ok &= writer->Write(&Value30, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value34, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();

    // Chunk 0 is opened twice, as in SquadLeaderDataPackClass: a nested chunk 0
    // holds one micro chunk 4 per element, each the element pointer's 8 bytes.
    ok &= writer->Begin_Chunk(0);
    ok &= writer->Begin_Chunk(0);
    for (std::int32_t i = 0; i < Units.ActiveCount; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Units.Vector[i], 8, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x14055c380, SpawnIndigenousUnitsDataPackClass, Save);

bool SpawnIndigenousUnitsDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        const std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 0) {
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 0) {
                    // Original DynamicVectorClass<GameObjectClass*> reader (micro 4).
                    bool loaded = Load_Game_Object_References(reader, &Units);
                    if (loaded) {
                        // Fixup per element, as the original registers each pointer.
                        for (std::int32_t i = 0; i < Units.ActiveCount; ++i) {
                            foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&Units.Vector[i]),
                                                                reinterpret_cast<std::uint64_t>(Units.Vector[i]), 0, 0);
                        }
                    }
                    ok &= loaded;
                }
                reader->Close_Chunk();
            }
        } else if (id == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0:
                    reader->Read(&Value20, 4, nullptr);
                    break;
                case 1:
                    reader->Read(&Value24, 4, nullptr);
                    break;
                case 2: {
                    bool a = reader->Read(&Value28, 4, nullptr);
                    bool b = reader->Read(&Value2C, 4, nullptr);
                    bool c = reader->Read(&Value30, 4, nullptr);
                    ok &= a;
                    ok &= b;
                    ok &= c;
                    break;
                }
                case 3:
                    reader->Read(&Value34, 4, nullptr);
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
REIMPL_METHOD(0x14055c1d0, SpawnIndigenousUnitsDataPackClass, Load);
