#include "game/datapack/dp_a/damage_tracking_data_pack.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"

DamageTrackingDataPackClass::DamageTrackingDataPackClass() {
    // Retain the compiler-owned two-slot Save/Load table.
    Value_08 = 0;
    Value_0C = 0;
    try {
        Damage.Construct();
    } catch (...) {
        // Construct initializes Head before allocating it. Bucket allocation can
        // throw after publishing the sentinel, while the vector is still empty.
        foundation::Deallocate_Sized(Damage.Head, sizeof(MapNode));
        throw;
    }
    Value_50 = -1;
}
REIMPL_CONSTRUCTOR(0x140552220, DamageTrackingDataPackClass);

DamageTrackingDataPackClass::~DamageTrackingDataPackClass() {
    // Exact storage teardown formerly inlined in Destroy_Game_Object_AAT.
    game_stl::Deallocate_Bytes(Damage.BucketsBegin,
        static_cast<std::uint64_t>(Damage.BucketsEnd - Damage.BucketsBegin) * 8);
    Damage.BucketsBegin = nullptr;
    Damage.BucketsEnd = nullptr;
    Damage.BucketsCapacity = nullptr;
    Damage.Head->Prev->Next = nullptr;
    auto* node = Damage.Head->Next;
    while (node != nullptr) {
        auto* next = node->Next;
        game_stl::Game_Delete(node, sizeof(MapNode));
        node = next;
    }
    game_stl::Game_Delete(Damage.Head, sizeof(MapNode));
}

bool DamageTrackingDataPackClass::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_0C, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value_08, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Value_50, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();
    // Inlined map save helper: fails without writing for a null writer.
    if (writer == nullptr) return false;
    bool map_ok = writer->Begin_Chunk(4);
    for (MapNode* node = Damage.Head->Next; node != Damage.Head; node = node->Next) {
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
REIMPL_METHOD(0x140552470, DamageTrackingDataPackClass, Save);

bool DamageTrackingDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        const std::uint32_t id = reader->Cur_Chunk_Id();
        if (id == 0) {
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 1: reader->Read(&Value_08, 4, nullptr); break;
                case 2: reader->Read(&Value_0C, 4, nullptr); break;
                case 3: reader->Read(&Value_50, 4, nullptr); break;
                default: ok = false; break;
                }
                reader->Close_Micro_Chunk();
            }
        } else if (id == 4) {
            // Inlined map load helper: fails for a null reader.
            bool map_ok = false;
            if (reader != nullptr) {
                leaf::Clear_Identity_Map_Node18(&Damage);  // clear()
                map_ok = true;
                // Every sub-chunk is an entry, whatever its id.
                while (reader->Open_Chunk()) {
                    struct {
                        std::int32_t Key;
                        float Value;
                    } entry = {0, 0.0f};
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
                        // operator[](key) (0x140551f30) returns the node's iterator.
                        void* result[2];
                        auto** position = static_cast<MapNode**>(leaf::Insert_Damage_Count_QQ(&Damage, result, reinterpret_cast<const std::uint32_t*>(&entry.Key)));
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
REIMPL_METHOD(0x1405522b0, DamageTrackingDataPackClass, Load);
