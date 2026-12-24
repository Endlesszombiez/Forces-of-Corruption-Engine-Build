#include "game/datapack/dp_b/idle_data_pack.hpp"

#include "core/hook.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"

IdleDataPackClass::IdleDataPackClass() {
    // Retain compiler-owned two-slot Save/Load table.
    Field_0C = 0;
    try {
        Map.Construct();
    } catch (...) {
        // The sentinel can be published before bucket allocation throws.
        foundation::Deallocate_Sized(Map.Head, sizeof(decltype(Map)::Node));
        throw;
    }
    Pair_50[0] = 0;
    Pair_50[1] = 0;
    Field_58 = 0;
    Field_5C = -1;
    Field_08 = 0;
}
REIMPL_CONSTRUCTOR(0x140553220, IdleDataPackClass);

IdleDataPackClass::~IdleDataPackClass() {
    // The original clears +0x08, then tail-calls the destructor of the
    // unordered_map at +0x10 (0x1402da8d0, 0x18-byte nodes).
    // Retain compiler-owned two-slot Save/Load table.
    Field_08 = 0;
    statics::Destroy_Hash_Map_Trivial<0x18>(reinterpret_cast<std::uint8_t*>(&Map));
}
REIMPL_DESTRUCTOR(0x1405532b0, IdleDataPackClass);

bool IdleDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&Field_08, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Field_0C, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= foundation::save_dword_pair(Pair_50, writer, 8);
    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&Field_58, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Field_5C, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    // Inlined map save helper: fails without writing for a null writer.
    if (writer == nullptr) return false;
    bool map_ok = writer->Begin_Chunk(3);
    for (auto* node = Map.Head->Next; node != Map.Head; node = node->Next) {
        bool entry_ok = writer->Begin_Chunk(0);
        entry_ok &= writer->Begin_Micro_Chunk(1);
        entry_ok &= writer->Write(&node->Key, 4, nullptr);
        entry_ok &= writer->End_Micro_Chunk();
        entry_ok &= writer->Begin_Micro_Chunk(2);
        entry_ok &= writer->Write(&node->Value, 4, nullptr);
        entry_ok &= writer->End_Micro_Chunk();
        entry_ok &= writer->End_Chunk();
        map_ok &= entry_ok;
    }
    return writer->End_Chunk() & map_ok & ok;
}
REIMPL_METHOD(0x1405534b0, IdleDataPackClass, Save);

bool IdleDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        const std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 1) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&Field_08, 4, nullptr); break;
                case 4: reader->Read(&Field_0C, 4, nullptr); break;
                case 6: reader->Read(&Field_58, 4, nullptr); break;
                case 7: reader->Read(&Field_5C, 4, nullptr); break;
                case 8: ok &= foundation::load_dword_pair(Pair_50, reader); break;
                default: break;  // unknown ids are skipped without failing
                }
                reader->Close_Micro_Chunk();
            }
        } else if (id == 3) {
            // Inlined map load helper: fails for a null reader.
            bool map_ok = false;
            if (reader != nullptr) {
                leaf::Clear_Identity_Map_Node18(&Map);  // clear()
                map_ok = true;
                // Every sub-chunk is an entry, whatever its id.
                while (reader->Open_Chunk()) {
                    struct {
                        std::int32_t Key;
                        std::int32_t Value;
                    } entry = {0, 0};
                    while (reader->Open_Micro_Chunk()) {
                        const std::uint32_t micro = reader->Cur_Micro_Chunk_Id();
                        if (micro == 1) {
                            reader->Read(&entry.Key, 4, nullptr);
                        } else if (micro == 2) {
                            reader->Read(&entry.Value, 4, nullptr);
                        }
                        reader->Close_Micro_Chunk();
                    }
                    if (map_ok) {
                        // operator[](key) (0x1404d1510) returns the node's iterator.
                        void* result[2];
                        auto** position = static_cast<decltype(Map)::Node**>(leaf::Insert_Integer_Value_QL(&Map, result, reinterpret_cast<const std::uint32_t*>(&entry.Key)));
                        (*position)->Value = entry.Value;
                    }
                    map_ok &= reader->Close_Chunk();
                }
            }
            ok &= map_ok;
        } else {
            ok = false;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1405532d0, IdleDataPackClass, Load);
