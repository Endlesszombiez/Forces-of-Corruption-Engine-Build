#include "game/gameobject/movement_layer.hpp"
#include "game/application/startup_settings.hpp"
#include <new>
#include <bit>
#include "game/gameobject/game_object.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
// Differential self-test for DataPack Save/Load (not reached by the skirmish
// test, which never saves or loads a game). reimpl.ini "selftest=datapacks"
// writes reimpl_selftest_datapacks.txt beside the executable; run it with and
// without the replacements (selftest_datapacks.ps1) and compare.
//
// Each DataPack class with a registered default constructor is built through
// its original constructor, saved through its original vtable into a chunk
// writer on an original RAMFileClass, and loaded back into a second pack.
// Round 0 uses the constructor's defaults; rounds 1-2 fill the saved pack's
// fields with deterministic small values first (faults inside Save are caught
// and reported, identically in both runs). The pack that is loaded into has
// every field except embedded vtables zeroed: Load may free container
// storage, and a filled "pointer" there would corrupt the heap.
#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>

#include "core/hook.hpp"
#include "game/datapack/datapack_selftest_table.hpp"
#include "game/ramfile/ram_file_class.hpp"

namespace {

constexpr std::uintptr_t kRAMFileConstructor = 0x1402227e0;
constexpr std::uintptr_t kRAMFileDestructor = 0x1402228d0;
constexpr std::uintptr_t kChunkWriterConstructor = 0x14021fcc0;
constexpr std::uintptr_t kChunkReaderConstructor = 0x140220280;

struct PackClass {
    const char* name;
    std::uintptr_t constructor;
    std::size_t size;
};

#define REIMPL_DATAPACK_ENTRY(Class, address) {#Class, address, sizeof(Class)},
const PackClass kPackClasses[] = {REIMPL_DATAPACK_SELFTEST_CLASSES(REIMPL_DATAPACK_ENTRY)};
#undef REIMPL_DATAPACK_ENTRY

std::uint32_t next(std::uint32_t& state) {
    state = state * 1664525u + 1013904223u;
    return (state >> 16) & 0x3f;
}

bool is_image_pointer(std::uint64_t value) {
    const std::uint64_t base = reimpl::image_base();
    return value >= base && value < base + 0x2000000;
}

bool is_heap_pointer(std::uint64_t value) { return value >= 0x10000000000ull && value < 0x800000000000ull; }

// Fields from +8 (after the vtable); embedded vtables are kept.
void fill_fields(std::uint8_t* pack, std::size_t size, std::uint32_t seed) {
    for (std::size_t offset = 8; offset + 4 <= size; offset += 4) {
        std::uint64_t qword = 0;
        if ((offset & ~std::size_t{7}) + 8 <= size) std::memcpy(&qword, pack + (offset & ~std::size_t{7}), 8);
        if (is_image_pointer(qword)) continue;
        const std::uint32_t value = next(seed);
        std::memcpy(pack + offset, &value, 4);
    }
}

void zero_fields(std::uint8_t* pack, std::size_t size) {
    for (std::size_t offset = 8; offset + 4 <= size; offset += 4) {
        std::uint64_t qword = 0;
        if ((offset & ~std::size_t{7}) + 8 <= size) std::memcpy(&qword, pack + (offset & ~std::size_t{7}), 8);
        if (is_image_pointer(qword)) continue;
        std::memset(pack + offset, 0, 4);
    }
}

void dump_fields(FILE* out, const std::uint8_t* pack, std::size_t size) {
    for (std::size_t offset = 8; offset + 4 <= size; offset += 4) {
        std::uint64_t qword = 0;
        if ((offset & ~std::size_t{7}) + 8 <= size) std::memcpy(&qword, pack + (offset & ~std::size_t{7}), 8);
        if (is_image_pointer(qword)) {
            std::fprintf(out, " img+%llx", static_cast<unsigned long long>(qword - reimpl::image_base()));
        } else if (is_heap_pointer(qword)) {
            std::fprintf(out, " ptr");
        } else {
            std::uint32_t value;
            std::memcpy(&value, pack + offset, 4);
            std::fprintf(out, " %x", value);
        }
    }
}

void* new_pack(const PackClass& entry);

// Class-specific setup after the constructor (and the fill of rounds 1-2):
// fields the generic fill cannot make valid (container pointers) or that
// differ between runs.
void prepare_pack(const PackClass& entry, std::uint8_t* pack, std::uint32_t round) {
    if (std::strcmp(entry.name, "AIDataPackClass") == 0) {
        auto* ai = reinterpret_cast<AIDataPackClass*>(pack);
        // The constructor draws both timers from the shared random state and
        // the current frame; both differ between runs.
        ai->Timer_20 = 0x1234;
        ai->Timer_34 = 0x5678;
        if (round == 0) return;
        // A real bool vector (operator new storage) and two entries built by
        // the original PerceptionGridEntryClass constructor.
        const int bools = static_cast<int>(round * 7);
        ai->Bools.Vector = static_cast<bool*>(reimpl::call<void*>(0x140769c58, std::uint64_t(bools)));
        for (int i = 0; i < bools; ++i) ai->Bools.Vector[i] = ((i + round) % 3) == 0;
        ai->Bools.ActiveCount = bools;
        ai->Bools.VectorMax = bools;
        ai->Bools.IsAllocated = 0;
        ai->Entries.Vector = static_cast<PerceptionGridEntryClass**>(reimpl::call<void*>(0x140769c58, std::uint64_t{16}));
        for (int i = 0; i < 2; ++i) {
            void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{0xb8});
            std::memset(memory, 0, 0xb8);
            ai->Entries.Vector[i] = reimpl::call<PerceptionGridEntryClass*>(0x140653100, memory);
            // The menu may have zero or eight players when the fixture starts.
            // Give both runs the same nonempty per-player serialization data.
            auto* perception = ai->Entries.Vector[i];
            perception->Values_40.assign(8, -1.0f);
            perception->Values_58.assign(8, 0);
            perception->Values_70.assign(8, {});
            perception->Values_88.assign(8, 1.0f);
            perception->Values_a0.assign(8, -1);
        }
        ai->Entries.ActiveCount = 2;
        ai->Entries.VectorMax = 2;
        ai->Entries.IsAllocated = 0;
    } else if (std::strcmp(entry.name, "DamageTrackingDataPackClass") == 0) {
        if (round == 0) return;
        // A valid map from a second constructed pack (leaked), then entries
        // through the original operator[] (0x140551f30).
        auto* dt = reinterpret_cast<DamageTrackingDataPackClass*>(pack);
        auto* fresh = static_cast<DamageTrackingDataPackClass*>(new_pack(entry));
        std::memcpy(&dt->Damage, &fresh->Damage, sizeof(dt->Damage));
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(round * 5); ++i) {
            std::int32_t key = i * 37 - 20;
            void* result[2];
            auto** position = reimpl::call<DamageTrackingDataPackClass::MapNode**>(0x140551f30, &dt->Damage, result, &key);
            (*position)->Value = static_cast<float>(i) * 1.5f;
        }
    } else if (std::strcmp(entry.name, "FlagshipDataPackClass") == 0) {
        auto* flagship = reinterpret_cast<FlagshipDataPackClass*>(pack);
        flagship->Listener.Chain = nullptr;
        flagship->Objects.Vector = nullptr;
        flagship->Objects.ActiveCount = 0;
        flagship->Objects.VectorMax = 0;
        flagship->Objects.IsAllocated = -1;
        flagship->Flag_30 = static_cast<std::uint8_t>(round * 71);
        flagship->Flag_31 = static_cast<std::uint8_t>(round * 43);
        if (round != 0) {
            const int count = round == 1 ? 5 : 23;
            flagship->Objects.Vector = static_cast<void**>(reimpl::call<void*>(0x140769c58, std::size_t(count) * 8));
            std::memset(flagship->Objects.Vector, 0, std::size_t(count) * 8);
            flagship->Objects.ActiveCount = flagship->Objects.VectorMax = count;
            flagship->Objects.IsAllocated = 0;
        }
    } else if (std::strcmp(entry.name, "ProximityMineDataPackClass") == 0) {
        auto* mine = reinterpret_cast<ProximityMineDataPackClass*>(pack);
        mine->SfxResolved = 0;
        mine->SfxName = nullptr;
    } else if (std::strcmp(entry.name, "FleetDataPackClass") == 0) {
        auto* fleet = reinterpret_cast<FleetDataPackClass*>(pack);
        if (round == 0) return;
        fleet->Name = round == 1 ? L"Fleet" : L"A fleet name that exceeds the inline string capacity";
        fleet->Saved_40 = 0; // Serialized object reference; no live object fixup fixture.
        fleet->Saved_48 = -17 * static_cast<int>(round);
        fleet->Saved_4c = 43 * static_cast<int>(round);
        fleet->Saved_50 = 0;
        fleet->Saved_60 = 123 * round;
        fleet->Saved_64 = 456 * round;
        fleet->Saved_68 = 789 * round;
        fleet->Saved_78 = 901 * round;
        fleet->Flag_7c = round == 1;
        fleet->Flag_7d = round == 2;
        fleet->Saved_80 = 0;
        fleet->Flag_94 = round == 1;
        fleet->Flag_95 = round == 2;
        fleet->Flag_96 = 1;
        const int count = round == 1 ? 5 : 23;
        fleet->Objects.Vector = static_cast<GameObjectClass**>(
            reimpl::call<void*>(0x140769c58, std::size_t(count) * sizeof(void*)));
        std::memset(fleet->Objects.Vector, 0, std::size_t(count) * sizeof(void*));
        fleet->Objects.ActiveCount = count;
        fleet->Objects.VectorMax = count;
        fleet->Objects.IsAllocated = 0;
    } else if (std::strcmp(entry.name, "SquadLeaderDataPackClass") == 0) {
        if (round == 0) return;
        auto* squad = reinterpret_cast<SquadLeaderDataPackClass*>(pack);
        using Entry = SquadLeaderDataPackClass::LeaderTrailStruct;
        const int count = round == 1 ? 5 : 11;
        squad->Trail.Vector = static_cast<Entry*>(reimpl::call<void*>(0x140769c58, std::size_t(count) * sizeof(Entry)));
        squad->Trail.ActiveCount = count;
        squad->Trail.VectorMax = count;
        squad->Trail.IsAllocated = 0;
        squad->Value20 = count - 1;
        squad->Flag24 = round == 2;
        for (int i = 0; i < count; ++i) {
            for (unsigned j = 0; j < 3; ++j) {
                squad->Trail.Vector[i].Position[j] = static_cast<float>(i * 7 + j) * -0.25f;
                squad->Trail.Vector[i].Unknown_0c[j] = 0x12340000u + static_cast<unsigned>(i * 3) + j;
            }
        }
    } else if (std::strcmp(entry.name, "IdleDataPackClass") == 0) {
        if (round == 0) return;
        // As above; Idle's map is unordered_map<int, int> (operator[] 0x1404d1510).
        auto* idle = reinterpret_cast<IdleDataPackClass*>(pack);
        auto* fresh = static_cast<IdleDataPackClass*>(new_pack(entry));
        std::memcpy(&idle->Map, &fresh->Map, sizeof(idle->Map));
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(round * 6); ++i) {
            std::int32_t key = 1000 - i * 13;
            void* result[2];
            auto** position = reimpl::call<decltype(idle->Map)::Node**>(0x1404d1510, &idle->Map, result, &key);
            (*position)->Value = i * 3 + 1;
        }
    }
}

// Containers in the pack that is loaded into, after its fields are zeroed:
// a zeroed std::unordered_map has no sentinel, so Load could not clear it.
void prepare_copy(const PackClass& entry, std::uint8_t* copy, std::uint32_t round) {
    if (std::strcmp(entry.name, "FlagshipDataPackClass") == 0) {
        auto* flagship = reinterpret_cast<FlagshipDataPackClass*>(copy);
        flagship->Listener.Chain = nullptr;
        flagship->Objects.IsAllocated = -1;
        if (round != 0) {
            const int capacity = round == 1 ? 3 : 7;
            const auto bytes = std::size_t(capacity) * 8;
            flagship->Objects.Vector = static_cast<void**>(round == 1
                ? reimpl::call<void*>(0x140769c58, bytes) : HeapAlloc(GetProcessHeap(), 0, bytes));
            std::memset(flagship->Objects.Vector, 0, bytes);
            flagship->Objects.ActiveCount = round;
            flagship->Objects.VectorMax = capacity;
            flagship->Objects.IsAllocated = round == 1 ? 0 : -1;
        }
    } else if (std::strcmp(entry.name, "FleetDataPackClass") == 0) {
        // Restore a valid empty string and vector after the generic zeroing.
        auto* fresh = static_cast<FleetDataPackClass*>(new_pack(entry));
        std::memcpy(copy, fresh, sizeof(*fresh));
        if (round != 0) {
            auto* fleet = reinterpret_cast<FleetDataPackClass*>(copy);
            const int capacity = round == 1 ? 3 : 7;
            const auto bytes = std::size_t(capacity) * sizeof(void*);
            fleet->Objects.Vector = static_cast<GameObjectClass**>(round == 1
                ? reimpl::call<void*>(0x140769c58, bytes) : HeapAlloc(GetProcessHeap(), 0, bytes));
            std::memset(fleet->Objects.Vector, 0, bytes);
            fleet->Objects.VectorMax = capacity;
            fleet->Objects.ActiveCount = round == 1 ? 1 : 2;
            fleet->Objects.IsAllocated = round == 1 ? 0 : -1;
        }
    } else if (std::strcmp(entry.name, "DamageTrackingDataPackClass") == 0) {
        auto* fresh = static_cast<DamageTrackingDataPackClass*>(new_pack(entry));
        std::memcpy(&reinterpret_cast<DamageTrackingDataPackClass*>(copy)->Damage, &fresh->Damage,
                    sizeof(fresh->Damage));
    } else if (std::strcmp(entry.name, "SquadLeaderDataPackClass") == 0) {
        auto* squad = reinterpret_cast<SquadLeaderDataPackClass*>(copy);
        using Entry = SquadLeaderDataPackClass::LeaderTrailStruct;
        if (round == 0) { squad->Trail.IsAllocated = -1; return; }
        const int capacity = round == 1 ? 3 : 16;
        const auto bytes = std::size_t(capacity) * sizeof(Entry);
        squad->Trail.Vector = static_cast<Entry*>(round == 1
            ? reimpl::call<void*>(0x140769c58, bytes)
            : HeapAlloc(GetProcessHeap(), 0, bytes));
        std::memset(squad->Trail.Vector, 0xa5, bytes);
        squad->Trail.VectorMax = capacity;
        squad->Trail.ActiveCount = round == 1 ? 2 : 9;
        squad->Trail.IsAllocated = round == 1 ? 0 : -1;
    } else if (std::strcmp(entry.name, "IdleDataPackClass") == 0) {
        auto* fresh = static_cast<IdleDataPackClass*>(new_pack(entry));
        std::memcpy(&reinterpret_cast<IdleDataPackClass*>(copy)->Map, &fresh->Map, sizeof(fresh->Map));
    }
}

void* new_pack(const PackClass& entry) {
    void* memory = reimpl::call<void*>(0x140769c58, std::uint64_t{entry.size});
    // Fields the constructor leaves alone would otherwise hold leftover heap
    // bytes, which differ between runs.
    std::memset(memory, 0, entry.size);
    return reimpl::call<void*>(entry.constructor, memory);
}

int guarded_save(BaseDataPackClass* pack, ChunkWriterClass* writer, bool* ok) {
    __try {
        *ok = pack->Save(writer);  // slot 0 of the original vtable
        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return static_cast<int>(GetExceptionCode());
    }
}

int guarded_load(BaseDataPackClass* pack, ChunkReaderClass* reader, bool* ok) {
    __try {
        *ok = pack->Load(reader);  // slot 1 of the original vtable
        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return static_cast<int>(GetExceptionCode());
    }
}

void dump_stream(FILE* out, const PackClass& entry, const std::uint8_t* pack,
                 const std::uint8_t* data, int length) {
    const bool flagship = std::strcmp(entry.name, "FlagshipDataPackClass") == 0;
    const auto identity = reinterpret_cast<std::uint64_t>(pack + 8);
    for (int i = 0; i < length && i < 0x4000; ++i) {
        if (flagship && i >= 2 && i + 8 <= length && data[i-2] == 5 && data[i-1] == 8) {
            std::uint64_t saved;
            std::memcpy(&saved, data + i, 8);
            if (saved == identity) { std::fprintf(out, " SELF_LISTENER"); i += 7; continue; }
        }
        std::fprintf(out, " %02x", data[i]);
    }
}

void run_locomotor_load_selftest(FILE* out) {
    for (unsigned mode = 0; mode < 12; ++mode) {
        alignas(16) std::uint8_t file_bytes[sizeof(RAMFileClass)];
        auto* file = static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor, file_bytes));
        file->Open(FILE_ACCESS_WRITE, false);
        alignas(16) std::uint8_t writer_bytes[sizeof(ChunkWriterClass)];
        auto* writer = static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor, writer_bytes, file));
        const auto micro = [&](std::uint8_t id, unsigned length, std::uint32_t value) {
            writer->Begin_Micro_Chunk(id);
            writer->Write(&value, static_cast<std::int32_t>(length), nullptr);
            writer->End_Micro_Chunk();
        };
        const bool key_only = mode < 4;
        if (key_only) {
            for (std::uint8_t id = 0; id < 6; ++id) {
                writer->Begin_Micro_Chunk(id);
                const unsigned count = id == 0 || id == 1 ? 3 : id == 3 ? 4 : 1;
                for (unsigned j = 0; j < count; ++j) {
                    const std::uint32_t value = 0x3f800000 + id * 71 + j;
                    if (!(mode == 1 && id == 0 && j == 2))
                        writer->Write(&value, mode == 2 && id == 2 ? 2 : 4, nullptr);
                }
                writer->End_Micro_Chunk();
            }
            if (mode == 3) micro(99, 4, 123);
        } else {
            writer->Begin_Chunk(0);
            for (std::uint8_t id = 0; id < 5; ++id) micro(id, mode == 5 ? 2 : 4, 0x12340000 + id);
            if (mode == 6) micro(99, 4, 123);
            writer->End_Chunk();
            writer->Begin_Chunk(1);
            const unsigned count = mode == 11 ? 85 : 3;
            for (unsigned i = 0; i < count; ++i) {
                writer->Begin_Chunk(2);
                micro(2, 4, i + 71);
                if (mode == 7 && i == 1) micro(99, 4, 321);
                writer->End_Chunk();
            }
            writer->Begin_Chunk(99); writer->End_Chunk();
            writer->End_Chunk();
            writer->Begin_Chunk(3);
            for (unsigned i = 0; i < (mode == 11 ? 1040u : 5u); ++i)
                micro(3, mode == 8 && i == 1 ? 2 : 4, 0x12345600 + i);
            micro(99, 4, 456);
            writer->End_Chunk();
            if (mode == 9) {
                writer->Begin_Chunk(3); micro(3, 4, 987); writer->End_Chunk();
            }
            if (mode == 10) { writer->Begin_Chunk(99); writer->End_Chunk(); }
        }
        file->Open(FILE_ACCESS_READ, false);
        alignas(16) std::uint8_t reader_bytes[sizeof(ChunkReaderClass)];
        auto* reader = static_cast<ChunkReaderClass*>(reimpl::call<void*>(kChunkReaderConstructor, reader_bytes, file));
        LocomotorPathKey key;
        std::memset(&key, 0xa5, sizeof(key));
        LocomotorSubObject sub;
        sub.Value_30 = sub.Value_34 = sub.Value_3c = sub.Value_40 = 0xa5a5a5a5;
        sub.Value_38 = -17;
        LocomotorPathKey prior{}; prior.Value_18 = 0xface;
        sub.Keys.push_back(prior);
        sub.Words.assign(7, 0xabcdef);
        const std::uint32_t ok = key_only
            ? reimpl::call<std::uint32_t>(0x140550200, &key, reader)
            : reimpl::call<std::uint32_t>(0x1405503c0, &sub, reader);
        std::fprintf(out, "  load fixture %u ok %u:", mode, ok);
        if (key_only) {
            const auto* bytes = reinterpret_cast<const std::uint8_t*>(&key);
            for (unsigned i = 0; i < sizeof(key); ++i) std::fprintf(out, " %02x", bytes[i]);
        } else {
            std::fprintf(out, " meta %x %x %x %x %x keys %zu words %zu:", sub.Value_30,
                sub.Value_34, static_cast<std::uint32_t>(sub.Value_38), sub.Value_3c, sub.Value_40,
                sub.Keys.size(), sub.Words.size());
            for (const auto& item : sub.Keys) {
                const auto* bytes = reinterpret_cast<const std::uint8_t*>(&item);
                for (unsigned i = 0; i < sizeof(item); ++i) std::fprintf(out, " %02x", bytes[i]);
            }
            for (const auto word : sub.Words) std::fprintf(out, " %x", word);
        }
        std::fprintf(out, "\n");
        reader->~ChunkReaderClass();
        reimpl::call<void>(kRAMFileDestructor, file);
    }
}

void run_locomotor_metadata_selftest(FILE* out) {
    // Scalar failures are ignored, vector failures accumulate; unknown IDs fail
    // while later micro chunks still load. Pointer fields stay zero here.
    const std::uint8_t ids[] = {0, 3, 0xa, 0xd, 0x14, 0x18, 0x20, 0x27, 0x28, 0x39, 0x4a, 0x53, 0x56, 0xff};
    for (const auto id : ids) for (unsigned variant = 0; variant < 3; ++variant) {
        LocomotorDataPackClass destination;
        destination.Value_274 = destination.Value_275 = 0;
        destination.Value_288 = destination.Value_2ac = -17;
        destination.Sub_200.Value_38 = -17;
        alignas(16) std::uint8_t file_bytes[sizeof(RAMFileClass)];
        auto* file = static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor, file_bytes));
        file->Open(FILE_ACCESS_WRITE, false);
        alignas(16) std::uint8_t writer_bytes[sizeof(ChunkWriterClass)];
        auto* writer = static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor, writer_bytes, file));
        std::uint32_t words[12];
        for (unsigned i=0;i<12;++i) words[i] = id == 0x28 ? 0 : 0x12340000u + id * 71u + i;
        const unsigned bytes = variant == 0 ? 0 : variant == 1 ? 2 : 48;
        writer->Begin_Micro_Chunk(id); writer->Write(words, bytes, nullptr); writer->End_Micro_Chunk();
        const std::uint32_t marker = 0xfeedbeef;
        writer->Begin_Micro_Chunk(0x55); writer->Write(&marker, 4, nullptr); writer->End_Micro_Chunk();
        file->Open(FILE_ACCESS_READ, false);
        alignas(16) std::uint8_t reader_bytes[sizeof(ChunkReaderClass)];
        auto* reader = static_cast<ChunkReaderClass*>(reimpl::call<void*>(kChunkReaderConstructor, reader_bytes, file));
        const auto loaded = reimpl::call<std::uint32_t>(0x140556dc0, &destination, reader);
        std::fprintf(out, "  metadata %x variant %u status %u marker %x:", id, variant, loaded, destination.Value_2a8);
        // Save exposes every field touched by the metadata reader deterministically.
        reader->~ChunkReaderClass();
        reimpl::call<void>(kRAMFileDestructor, file);
        file = static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor, file_bytes));
        file->Open(FILE_ACCESS_WRITE, false);
        writer = static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor, writer_bytes, file));
        reimpl::call<bool>(0x140557ca0, &destination, writer);
        const auto* data=static_cast<const std::uint8_t*>(file->Buffer);
        for(int i=0;i<file->Length;++i) std::fprintf(out," %02x",data[i]);
        std::fprintf(out,"\n");
        reimpl::call<void>(kRAMFileDestructor,file);
    }
}

struct LayerInterfaceFixture {
    void** VTable;std::uint8_t Active,Special;std::uint16_t Padding;std::int32_t Mode;std::uint32_t Trace;
};
std::uint8_t Layer_Active_Fixture(LayerInterfaceFixture* self) {self->Trace=self->Trace*10+1;return self->Active;}
std::uint8_t Layer_Special_Fixture(LayerInterfaceFixture* self) {self->Trace=self->Trace*10+2;return self->Special;}
std::int32_t Layer_Mode_Fixture(LayerInterfaceFixture* self) {self->Trace=self->Trace*10+3;return self->Mode;}
void* Layer_Query_Fixture(GameObjectClass* self,std::int32_t id) {self->Unknown54=id;return self->Unknown2A0;}
struct LayerTypeFixture {
    std::uint8_t Prefix[0x74];std::uint8_t Special;std::uint8_t Gap75[0x1667];std::int32_t Default,Idle;
};
static_assert(offsetof(LayerTypeFixture,Default)==0x16dc);
void run_gui_state_selftest(FILE* out) {
    alignas(GameObjectClass) std::uint8_t ownerBytes[sizeof(GameObjectClass)]{};
    auto* owner = reinterpret_cast<GameObjectClass*>(ownerBytes);
    alignas(GUIDataPackClass) std::uint8_t packBytes[sizeof(GUIDataPackClass)];
    const std::uint32_t frames[] = {0, 1, 0x7fffffffu, 0x80000000u, 0xffffffffu};
    const std::int32_t rates[] = {0, -3, 30};
    const std::int32_t states[] = {-2147483647-1, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 2147483647};
    const unsigned fills[] = {0, 0xa5, 0x5a, 0xff};
    for (unsigned fill : fills) {
        std::memset(packBytes, static_cast<int>(fill), sizeof(packBytes));
        reimpl::call<void*>(0x140564ed0, packBytes);
        std::fprintf(out, "gui-ctor-%02x", fill);
        for (std::size_t i = 8; i < sizeof(packBytes); ++i) std::fprintf(out, " %02x", packBytes[i]);
        std::fprintf(out, "\n");
        for (std::uint32_t frame : frames) for (std::int32_t rate : rates) for (std::int32_t state : states) {
            std::memset(packBytes, static_cast<int>(fill), sizeof(packBytes));
            owner->GUIData = reinterpret_cast<GUIDataPackClass*>(packBytes);
            auto* frameGlobal = reimpl::at<std::uint32_t>(0x140b0a320);
            auto* rateGlobal = reimpl::at<std::int32_t>(0x140b0a340);
            const auto oldFrame = *frameGlobal; const auto oldRate = *rateGlobal;
            *frameGlobal = frame; *rateGlobal = rate;
            reimpl::call<void>(0x140392ba0, owner, state);
            *frameGlobal = oldFrame; *rateGlobal = oldRate;
            std::fprintf(out, "gui-state-%02x-%08x-%d-%d", fill, frame, rate, state);
            for (std::size_t i = 8; i < sizeof(packBytes); ++i) std::fprintf(out, " %02x", packBytes[i]);
            std::fprintf(out, "\n");
        }
    }
    owner->GUIData = nullptr;
    reimpl::call<void>(0x140392ba0, owner, std::int32_t{0});
    std::fprintf(out, "gui-empty-zero %d\n", owner->GUIData == nullptr);
    const auto oldFrame=*reimpl::at<std::uint32_t>(0x140b0a320);
    const auto oldRate=*reimpl::at<std::int32_t>(0x140b0a340);
    *reimpl::at<std::uint32_t>(0x140b0a320)=1234;*reimpl::at<std::int32_t>(0x140b0a340)=30;

    // Exercise the missing-pack allocation path for every valid and invalid state.
    for(std::int32_t state:states) {
        owner->GUIData=nullptr;
        reimpl::call<void>(0x140392ba0,owner,state);
        std::fprintf(out,"gui-allocated %d %u",state,owner->GUIData!=nullptr);
        if(auto* allocated=owner->GUIData) {
            const auto* bytes=reinterpret_cast<const std::uint8_t*>(allocated);
            for(std::size_t i=8;i<0x34;++i) {
                // Constructor leaves these three fields untouched until state4.
                const auto value=(i>=0x20 && i<0x2c && state!=4)?0:bytes[i];
                std::fprintf(out," %02x",value);
            }
            allocated->~GUIDataPackClass();
            reimpl::call<void>(0x140769c94,allocated,std::size_t{0x38});
        }
        std::fputc('\n',out);
    }
    owner->GUIData=nullptr;
    *reimpl::at<std::uint32_t>(0x140b0a320)=oldFrame;*reimpl::at<std::int32_t>(0x140b0a340)=oldRate;

}

void run_object_layer_selftest(FILE* out) {
    void* object_table[3]{};object_table[2]=reinterpret_cast<void*>(&Layer_Query_Fixture);
    void* interface_table[0x248/8]{};
    interface_table[0x1a8/8]=reinterpret_cast<void*>(&Layer_Active_Fixture);
    interface_table[0x240/8]=reinterpret_cast<void*>(&Layer_Special_Fixture);
    interface_table[0x238/8]=reinterpret_cast<void*>(&Layer_Mode_Fixture);
    for(unsigned kind=0;kind<3;++kind) for(unsigned active=0;active<3;++active)
    for(unsigned special=0;special<2;++special) for(unsigned mode=0;mode<4;++mode)
    for(std::int32_t idle:{0,16,23}) for(const std::uint8_t moving:{std::uint8_t{0},std::uint8_t{1},std::uint8_t{0x80}}) {
        alignas(GameObjectClass) std::uint8_t bytes[sizeof(GameObjectClass)]{};
        auto* object=reinterpret_cast<GameObjectClass*>(bytes);
        // Store the table address, rather than the first table entry.
        void** table=object_table;std::memcpy(bytes,&table,sizeof(table));
        LayerTypeFixture type{};type.Special=static_cast<std::uint8_t>(special);type.Default=-17;type.Idle=idle;
        LayerInterfaceFixture interface{interface_table,static_cast<std::uint8_t>(active),static_cast<std::uint8_t>(mode!=0),0,std::int32_t(mode),0};
        object->Type=kind==0?nullptr:&type;object->Unknown2A0=kind==1?nullptr:&interface;object->Unknown54=-91;
        const auto layer=Get_Object_Movement_Layer(object,moving);
        std::fprintf(out,"  object layer %u %u %u %u %d %u %d %d %u\n",kind,active,special,mode,idle,moving,layer,object->Unknown54,interface.Trace);
        LocomotorDataPackClass pack;pack.Value_1e8=0x12345678;pack.Value_260=1;
        // A typeless object always bypasses the manager and still clears1e8.
        object->Type=nullptr;reimpl::call<void>(0x140559260,&pack,object);
        std::fprintf(out,"  path notify %u %x\n",kind,pack.Value_1e8);
    }
}
void run_locomotor_element_selftest(FILE* out) {
    run_object_layer_selftest(out);
    constexpr std::uint32_t path_bits[]={0,0x80000000,0x3f800000,0xbf800000,1,0x7f800000,0xff800000,0x7fc12345,0x7fc56789,0x7f812345};
    for(unsigned sample=0;sample<10;++sample) for(unsigned count=0;count<5;++count) {
        LocomotorSubObject sub;sub.Keys.resize(count);
        for(unsigned i=0;i<count;++i) {
            for(unsigned j=0;j<3;++j) sub.Keys[i].Position[j]=std::bit_cast<float>(path_bits[(sample+i+j)%10]);
            sub.Keys[i].Value_18=path_bits[(sample+i)%10];
        }
        std::fprintf(out,"  path maximum %u %u %08x\n",sample,count,
            std::bit_cast<std::uint32_t>(reimpl::call<float>(0x14054f5b0,&sub)));
        for(const std::uint32_t index:{0u,1u,2u,4u,0xffffffffu}) for(const auto fraction:path_bits)
            std::fprintf(out,"  path distance %u %u %u %x %08x\n",sample,count,index,fraction,
                std::bit_cast<std::uint32_t>(reimpl::call<float>(0x14054f9d0,&sub,index,std::bit_cast<float>(fraction))));
        for(const auto distance:path_bits) {
            auto copy=sub;reimpl::call<void>(0x14054f030,&copy,std::bit_cast<float>(distance));
            std::fprintf(out,"  path extend %u %u %x:",sample,count,distance);
            for(const auto& key:copy.Keys) for(const auto value:key.Position) std::fprintf(out," %08x",std::bit_cast<std::uint32_t>(value));
            std::fprintf(out,"\n");
        }
    }
    for(unsigned count=0;count<4;++count) {
        LocomotorSubObject sub;sub.Words.assign(count,0xffffffffu);
        for(const std::int32_t word:{-1,0,17,17,-1,0x7fffffff}) {
            const auto before=reimpl::call<bool>(0x1405501d0,&sub,word);
            reimpl::call<void>(0x14054e6d0,&sub,word);
            std::fprintf(out,"  path words %u %d %u %u:",count,word,before,reimpl::call<bool>(0x1405501d0,&sub,word));
            for(const auto value:sub.Words) std::fprintf(out," %x",value);
            std::fprintf(out,"\n");
        }
    }
    for(unsigned count=0;count<5;++count) for(const std::uint32_t index:{0u,1u,3u,0xffffffffu}) for(unsigned mode=0;mode<3;++mode) {
        LocomotorSubObject sub;sub.Keys.resize(count);sub.Keys.reserve(mode==1?20:count);
        for(unsigned i=0;i<count;++i) {
            for(unsigned j=0;j<3;++j) sub.Keys[i].Position[j]=float(i*7+j);
            sub.Keys[i].Value_18=0x12345678;sub.Keys[i].Value_2c=0xabcdef;sub.Keys[i].Value_30=0x87654321;
        }
        const float source[]={-17.0f,std::bit_cast<float>(0x7fc12345u),-0.0f};
        const float* position=mode==2 && count?sub.Keys[count-1].Position:source;
        reimpl::call<void>(0x140550130,&sub,position,index);
        std::fprintf(out,"  path insert %u %u %u:",count,index,mode);
        for(const auto& key:sub.Keys) {
            const auto* words=reinterpret_cast<const std::uint32_t*>(&key);
            for(unsigned j=0;j<13;++j) std::fprintf(out," %x",words[j]);
        }
        std::fprintf(out,"\n");
    }
    for(unsigned mode=0;mode<4;++mode) for(unsigned start=0;start<4;++start)
    for(const auto distance:path_bits) for(const auto fraction_bits:path_bits) {
        LocomotorSubObject sub;sub.Keys.resize(4);
        for(unsigned i=0;i<4;++i) for(unsigned j=0;j<3;++j)
            sub.Keys[i].Position[j]=mode==1?0.0f:float(i*3+j);
        if(mode==2) sub.Keys[1].Position[1]=std::bit_cast<float>(0x7fc12345u);
        std::uint32_t index=start;float fraction=std::bit_cast<float>(fraction_bits);
        float output[3]={-17.0f,-19.0f,-23.0f};
        float* target=mode==3?sub.Keys[2].Position:output;
        const auto result=reimpl::call<bool>(0x14054ff50,&sub,std::bit_cast<float>(distance),&index,&fraction,target);
        std::fprintf(out,"  path advance %u %u %x %x %u %u %x:",mode,start,distance,fraction_bits,result,index,std::bit_cast<std::uint32_t>(fraction));
        for(unsigned j=0;j<3;++j) std::fprintf(out," %x",std::bit_cast<std::uint32_t>(target[j]));
        for(const auto& key:sub.Keys) for(const auto value:key.Position) std::fprintf(out," %x",std::bit_cast<std::uint32_t>(value));
        std::fprintf(out,"\n");
    }
    constexpr std::uint32_t sample_distances[]={0,0x80000000,0x3f800000,0xbf800000,0x40800000,0x41200000,0x45800000,1,0x7f800000,0xff800000,0x7fc12345,0x7f812345};
    for(unsigned count=0;count<5;++count) for(unsigned mode=0;mode<5;++mode) for(const auto distance:sample_distances) {
        LocomotorSubObject sub;sub.Keys.resize(count);
        for(unsigned i=0;i<count;++i) for(unsigned j=0;j<3;++j) sub.Keys[i].Position[j]=mode==1?0.0f:float(i*3+j);
        if(count>1 && mode==2) sub.Keys[1].Position[1]=std::bit_cast<float>(0x7fc12345u);
        if(count>1 && mode==3) sub.Keys[0].Position[0]=std::bit_cast<float>(0x7fc56789u);
        std::uint32_t index=0xabcdef;float fraction=-17.0f,output[3]={-19.0f,-23.0f,-29.0f};
        float* target=mode==4 && count?sub.Keys[count-1].Position:output;
        const auto result=reimpl::call<bool>(0x14054ead0,&sub,std::bit_cast<float>(distance),&index,&fraction,target);
        std::fprintf(out,"  path sample %u %u %x %u %x %x:",count,mode,distance,result,index,std::bit_cast<std::uint32_t>(fraction));
        for(unsigned j=0;j<3;++j) std::fprintf(out," %x",std::bit_cast<std::uint32_t>(target[j]));
        std::fprintf(out,"\n");
        float position[3]={-17,-19,-23},direction[3]={-29,-31,-37};
        const auto dir_ok=reimpl::call<bool>(0x14054eee0,&sub,std::bit_cast<float>(distance),position,direction);
        std::fprintf(out,"  path direction %u %u %x %u:",count,mode,distance,dir_ok);
        for(const auto value:position) std::fprintf(out," %x",std::bit_cast<std::uint32_t>(value));
        for(const auto value:direction) std::fprintf(out," %x",std::bit_cast<std::uint32_t>(value));
        std::fprintf(out,"\n");
    }
    const auto original_motion_flag=*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Deep_Sync);
    constexpr std::uint32_t motion_bits[]={0,0x80000000,0x3f800000,0xbf800000,1,0x7f800000,0xff800000,0x7fc12345,0x7f812345};
    for(unsigned sample=0;sample<9;++sample) for(unsigned mode=0;mode<6;++mode) {
        LocomotorDataPackClass pack;
        pack.Value_08=0x12345678+sample;pack.Words_b8.assign(sample,sample*79);
        alignas(GameObjectClass) std::uint8_t bytes[sizeof(GameObjectClass)]{};
        auto* object=reinterpret_cast<GameObjectClass*>(bytes);
        object->PositionX=std::bit_cast<float>(motion_bits[sample]);
        object->PositionY=std::bit_cast<float>(motion_bits[(sample+3)%9]);
        object->PositionZ=std::bit_cast<float>(motion_bits[(sample+7)%9]);
        object->Unknown84=motion_bits[(sample+1)%9];object->Unknown88=0x1234567887654321ULL;
        object->Unknown5C=std::bit_cast<std::int32_t>(motion_bits[sample]);
        object->LocomotorData=mode<3?nullptr:&pack;
        *engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Deep_Sync)=static_cast<std::uint8_t>(mode%3);
        const auto crc=reimpl::call<std::uint32_t>(0x1404ee890,object);
        std::fprintf(out,"  motion checksum %u %u %08x %08x\n",sample,mode,crc,object->Unknown2C8);
    }
    *engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Deep_Sync)=original_motion_flag;
    struct QueueOwnerFixture { std::uint8_t Pad[0xa8]; LocomotorDataPackClass* Pack; };
    static_assert(offsetof(QueueOwnerFixture,Pack)==0xa8);
    for(unsigned mode=0;mode<12;++mode) {
        LocomotorDataPackClass first,second;
        first.Value_1f0=1;second.Value_1f0=mode==3?2:1;
        first.Value_275=71;second.Value_275=97;
        first.Parts_110={17,19};first.Parts_118={23,29};second.Parts_110={31,37};second.Parts_118={41,43};
        first.Records_f8.resize(mode==8?400:mode%4);second.Records_f8.resize(mode==9?400:(mode+1)%5);
        for(unsigned i=0;i<first.Records_f8.size();++i) first.Records_f8[i]={{i*71,i*73,i*79}};
        for(unsigned i=0;i<second.Records_f8.size();++i) second.Records_f8[i]={{i*91,i*97,i*101}};
        first.Elements_138=std::vector<LocomotorElement>(mode%3);
        second.Elements_138=std::vector<LocomotorElement>((mode+1)%3);
        for(auto& item:first.Elements_138) {item.Sub.Value_30=1;item.Value_68=0x1234;}
        for(auto& item:second.Elements_138) {item.Sub.Value_30=1;item.Value_68=0x5678;}
        QueueOwnerFixture left{},right{};left.Pack=mode==2?nullptr:&first;right.Pack=mode==10?&first:&second;
        reimpl::call<void>(0x140554660,mode==0?nullptr:&left,mode==1?&left:&right);
        std::fprintf(out,"  queue swap %u:",mode);
        for(const auto* pack:{&first,&second}) {
            std::fprintf(out," values %x %x %x %x flag %x records %zu",pack->Parts_110.First,pack->Parts_110.Second,
                pack->Parts_118.First,pack->Parts_118.Second,pack->Value_275,pack->Records_f8.size());
            for(const auto& record:pack->Records_f8) for(const auto word:record.Words) std::fprintf(out," %x",word);
            std::fprintf(out," elements");for(const auto& item:pack->Elements_138) std::fprintf(out," %x",item.Value_68);
        }
        std::fprintf(out,"\n");
    }
    // Scalar perturbations expose exactly which bytes the selective CRC visits.
    for (unsigned offset=8;offset<0x1c4;++offset) {
        if ((offset>=0x68 && offset<0x80) || (offset>=0xb8 && offset<0xd0) ||
            (offset>=0xf8 && offset<0x110) || (offset>=0x138 && offset<0x150)) continue;
        LocomotorDataPackClass pack;
        reinterpret_cast<std::uint8_t*>(&pack)[offset]^=0x5a;
        std::fprintf(out,"  checksum scalar %x %08x\n",offset,reimpl::call<std::uint32_t>(0x140554930,&pack));
    }
    for(unsigned mode=0;mode<12;++mode) {
        LocomotorDataPackClass pack;
        const unsigned count=mode==11?400:mode;
        pack.Items_68.resize(count);pack.Records_f8.resize(count);pack.Words_b8.resize(count);
        pack.Elements_138=std::vector<LocomotorElement>(mode%4);
        for(unsigned i=0;i<count;++i) {
            for(unsigned j=0;j<3;++j) {pack.Items_68[i].Words[j]=i*71+j*17+mode;pack.Records_f8[i].Words[j]=i*57+j*97+mode;}
            pack.Words_b8[i]=0xfedc0000+i*79+mode;
        }
        LocomotorSubObject sub;
        sub.Value_30=mode*71;sub.Value_34=0xaabb0000+mode;sub.Value_38=-17;
        sub.Words.assign(count,0xaabbccdd);sub.Keys.resize(count);
        for(unsigned i=0;i<count;++i) {
            auto& key=sub.Keys[i];
            for(unsigned j=0;j<3;++j) {key.Position[j]=std::bit_cast<float>(0x3f800000+i*17+j+mode);key.Direction[j]=std::bit_cast<float>(0xffc00000+i*97+j+mode);}
            key.Value_18=i*91+mode;key.Value_2c=0x1234;key.Value_30=0x5678;
            for(unsigned j=0;j<4;++j) key.Orientation[j]=float(i+j);
        }
        LocomotorElement element;
        element.Sub=sub;element.Value_60=mode*79;element.Value_64=0xaabbccdd;element.Value_68=0x12345678;
        element.Value_6c=static_cast<std::uint8_t>(mode*13);element.Value_6d=static_cast<std::uint8_t>(mode*17);
        for(unsigned i=0;i<count;++i) element.Ids.push_back({i*719+mode,i*971-mode});
        for(auto& item:pack.Elements_138) item=element;
        std::fprintf(out,"  checksum containers %u %08x %08x %08x\n",mode,
            reimpl::call<std::uint32_t>(0x14054f160,&sub),reimpl::call<std::uint32_t>(0x1405c4c10,&element),
            reimpl::call<std::uint32_t>(0x140554930,&pack));
    }
    for (unsigned mode=0;mode<8;++mode) {
        LocomotorDataPackClass pack;
        pack.Value_d0=0xabcd;pack.Pad_d2[0]=0x34;pack.Pad_d2[1]=0x12;pack.Value_d4=17;
        reimpl::call<void>(0x140554640,&pack);
        pack.Elements_138=std::vector<LocomotorElement>(mode);
        for(unsigned i=0;i<mode;++i) {
            pack.Elements_138[i].Sub.Value_34=(i%2)?0xffffffffu:17u;
            pack.Elements_138[i].Sub.Value_44=static_cast<std::uint8_t>((mode==7 && i==6)?0x80:0);
        }
        std::fprintf(out,"  queries mode %u timer %x %x %d flagged %d:",mode,pack.Value_d0,unsigned(pack.Pad_d2[0])|(unsigned(pack.Pad_d2[1])<<8),pack.Value_d4,
            reimpl::call<bool>(0x140556a70,&pack));
        for(const std::int32_t marker:{0,17,-1,99}) std::fprintf(out," %d",reimpl::call<bool>(0x1405569f0,&pack,marker));
        std::fprintf(out,"\n");
    }
    constexpr std::uint32_t offset_bits[]={0,0x80000000,0x3f800000,0xbf800000,1,0x7f800000,0xff800000,0x7fc12345,0x7fc56789,0x7f812345};
    for (const auto left:offset_bits) for(const auto right:offset_bits) for(unsigned count=0;count<3;++count) {
        LocomotorDataPackClass pack;
        pack.Records_f8.resize(count);
        for(auto& record:pack.Records_f8) { record.Words[0]=right;record.Words[1]=0x1234;record.Words[2]=0x5678; }
        reimpl::call<void>(0x140554440,&pack,std::bit_cast<float>(left));
        std::fprintf(out,"  record offset %x %x count %u:",left,right,count);
        for(const auto& record:pack.Records_f8) for(const auto word:record.Words) std::fprintf(out," %x",word);
        std::fprintf(out,"\n");
    }
    for (unsigned mode=0;mode<8;++mode) {
        LocomotorDataPackClass pack;
        pack.Value_288 = -12345;
        const unsigned count=mode==0?0:mode==7?45:7;
        pack.Elements_138 = std::vector<LocomotorElement>(count);
        for (unsigned i=0;i<count;++i) {
            auto& item=pack.Elements_138[i];
            item.Sub.Value_34=mode==1?0:mode==2?1:mode==3?(i%2):mode==4?(i==0):mode==5?(i==count-1):(i%3);
            item.Value_60=i+100;item.Sub.Words.assign(i+1,i+17);item.Ids.assign(i+1,{i,i+97});
        }
        reimpl::call<void>(0x140559410,&pack);
        std::fprintf(out,"  marked mode %u count %zu timestamp %d:",mode,pack.Elements_138.size(),
            pack.Value_288==*reimpl::at<std::int32_t>(0x140b0a320));
        for(const auto& item:pack.Elements_138)
            std::fprintf(out," %x %x %zu %zu",item.Value_60,item.Sub.Value_34,item.Ids.size(),item.Sub.Words.size());
        std::fprintf(out,"\n");
    }
    for (unsigned mode=0;mode<6;++mode) {
        LocomotorDataPackClass destination;
        destination.Value_248 = mode==0 ? 0 : mode==1 ? 10 : mode==2 ? 12 : mode==3 ? 14 : 99;
        destination.Elements_138 = std::vector<LocomotorElement>(5);
        for(unsigned i=0;i<5;++i) {
            auto& item=destination.Elements_138[i]; item.Sub.Value_34=i+10;
            item.Sub.Value_38=-17;item.Value_60=0x12340000+i;
            item.Ids.assign(i+1,{i,i+77});item.Sub.Words.assign(i+1,i+97);
        }
        alignas(16) std::uint8_t file_bytes[sizeof(RAMFileClass)];
        auto* file=static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor,file_bytes));
        file->Open(FILE_ACCESS_WRITE,false);
        alignas(16) std::uint8_t writer_bytes[sizeof(ChunkWriterClass)];
        auto* writer=static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor,writer_bytes,file));
        // Unknown children are ignored. A malformed sub-object is still appended.
        writer->Begin_Chunk(99); writer->End_Chunk();
        if(mode==5) {
            writer->Begin_Chunk(5);writer->Begin_Chunk(1);
            writer->Begin_Chunk(99);writer->End_Chunk();
            writer->End_Chunk();writer->End_Chunk();
        }
        file->Open(FILE_ACCESS_READ,false);
        alignas(16) std::uint8_t reader_bytes[sizeof(ChunkReaderClass)];
        auto* reader=static_cast<ChunkReaderClass*>(reimpl::call<void*>(kChunkReaderConstructor,reader_bytes,file));
        const auto ok=reimpl::call<std::uint32_t>(0x140557920,&destination,reader);
        std::fprintf(out,"  elements mode %u status %u count %zu:",mode,ok,destination.Elements_138.size());
        for(const auto& item:destination.Elements_138)
            std::fprintf(out," %x %x %zu %zu",item.Value_60,item.Sub.Value_34,item.Ids.size(),item.Sub.Words.size());
        std::fprintf(out,"\n");
        reader->~ChunkReaderClass();reimpl::call<void>(kRAMFileDestructor,file);
        reimpl::call<void>(0x140554480,&destination,nullptr,std::int32_t(mode==4));
        std::fprintf(out,"  elements clear %u count %zu\n",mode,destination.Elements_138.size());
        destination.Value_1e8=0x76543210;
        reimpl::call<void>(0x140557b10,&destination,nullptr);
        std::fprintf(out,"  elements pop %u count %zu notify %x\n",mode,destination.Elements_138.size(),destination.Value_1e8);
    }
    for(unsigned round=0;round<3;++round) {
        LocomotorElement source;
        source.Sub.Value_38=-17;source.Sub.Value_34=0x76543210;source.Value_60=0xabcdef;
        const unsigned count=round==0?0:round==1?3:1040;
        source.Ids.assign(count,{0x12345678,0x87654321});
        source.Sub.Words.assign(count,0x34567890);source.Sub.Keys.resize(round*7);
        alignas(LocomotorElement) std::uint8_t bytes[sizeof(LocomotorElement)];
        std::memset(bytes,0xa5,sizeof(bytes));
        auto* copy=reimpl::call<LocomotorElement*>(0x1405c45d0,bytes,&source);
        std::fprintf(out,"  element copy %u returned %d count %zu %zu %zu scalar %x %x:",round,
            copy==reinterpret_cast<LocomotorElement*>(bytes),copy->Ids.size(),copy->Sub.Keys.size(),copy->Sub.Words.size(),copy->Value_60,copy->Sub.Value_34);
        for(const auto& pair:copy->Ids) std::fprintf(out," %x %x",pair.First,pair.Second);
        for(const auto word:copy->Sub.Words) std::fprintf(out," %x",word);
        reimpl::call<void>(0x14040db50,copy);
        std::fprintf(out," destroyed:");
        std::uint8_t dead[sizeof(bytes)];std::memcpy(dead,bytes,sizeof(dead));
        for(const auto value:dead) std::fprintf(out," %02x",value);
        std::fprintf(out,"\n");
    }
}

void run_locomotor_top_selftest(FILE* out) {
    for (unsigned round = 0; round < 3; ++round) {
        LocomotorDataPackClass source, destination;
        source.Value_274 = source.Value_275 = 0;
        source.Value_288 = source.Value_2ac = -17;
        source.Sub_200.Value_38 = -17;
        source.Value_08 = 0x1234567876543210ull + round;
        source.Value_10 = 0x3f000000aabbccddull + round;
        source.Value_28 = 0x1234abcd87654321ull + round;
        source.Value_1d8 = 0xabcdef0123456789ull + round;
        const unsigned count = round == 0 ? 0 : round == 1 ? 3 : 45;
        source.Items_68.resize(count);
        source.Records_f8.resize(count);
        source.Words_b8.resize(round == 2 ? 1040 : count * 7);
        source.Elements_138 = std::vector<LocomotorElement>(count);
        source.Sub_200.Keys.resize(count);
        source.Sub_200.Words.assign(count, 0x1234 + round);
        for (unsigned i = 0; i < count; ++i) {
            for (unsigned j = 0; j < 3; ++j) {
                source.Items_68[i].Words[j] = i * 71 + j;
                source.Records_f8[i].Words[j] = 0xaabb0000 + i * 97 + j;
                source.Sub_200.Keys[i].Position[j] = float(i + j) * -0.125f;
            }
            source.Sub_200.Keys[i].Value_2c = 0x3fffff;
            auto& element = source.Elements_138[i];
            element.Value_60 = i * 71; element.Value_64 = i * 97; element.Value_68 = i * 117;
            element.Value_6c = static_cast<std::uint8_t>(i); element.Value_6d = static_cast<std::uint8_t>(i * 3);
            element.Sub.Value_38 = -17;
            element.Ids.push_back({0x3f800000 + i, 0x40000000 + i});
            element.Sub.Keys.push_back(source.Sub_200.Keys[i]);
            element.Sub.Words.assign(i % 3, i + 177);
        }
        for (unsigned i = 0; i < source.Words_b8.size(); ++i) source.Words_b8[i] = 0x12340000 + i;
        destination.Items_68.resize(7); destination.Words_b8.assign(7, 0xffffffff);
        destination.Records_f8.resize(7); destination.Elements_138 = std::vector<LocomotorElement>(7);
        destination.Sub_200.Keys.resize(1); destination.Sub_200.Words.assign(7, 0xffffffff);
        alignas(16) std::uint8_t file_bytes[sizeof(RAMFileClass)];
        auto* file = static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor, file_bytes));
        file->Open(FILE_ACCESS_WRITE, false);
        alignas(16) std::uint8_t writer_bytes[sizeof(ChunkWriterClass)];
        auto* writer = static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor, writer_bytes, file));
        const bool saved = reimpl::call<bool>(0x140557ca0, &source, writer);
        file->Open(FILE_ACCESS_READ, false);
        alignas(16) std::uint8_t reader_bytes[sizeof(ChunkReaderClass)];
        auto* reader = static_cast<ChunkReaderClass*>(reimpl::call<void*>(kChunkReaderConstructor, reader_bytes, file));
        const bool loaded = reimpl::call<bool>(0x140556ad0, &destination, reader);
        std::fprintf(out, "  top round %u save %d load %d counts %zu %zu %zu %zu %zu %zu\n", round,
            saved, loaded, destination.Items_68.size(), destination.Words_b8.size(),
            destination.Records_f8.size(), destination.Elements_138.size(),
            destination.Sub_200.Keys.size(), destination.Sub_200.Words.size());
        reader->~ChunkReaderClass();
        reimpl::call<void>(kRAMFileDestructor, file);
        file = static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor, file_bytes));
        file->Open(FILE_ACCESS_WRITE, false);
        writer = static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor, writer_bytes, file));
        const bool resaved = reimpl::call<bool>(0x140557ca0, &destination, writer);
        std::fprintf(out, "  top round %u resave %d bytes %d:", round, resaved, file->Length);
        const auto* data = static_cast<const std::uint8_t*>(file->Buffer);
        for (int i = 0; i < file->Length; ++i) std::fprintf(out, " %02x", data[i]);
        std::fprintf(out, "\n");
        reimpl::call<void>(kRAMFileDestructor, file);
    }
}

void run_locomotor_path_selftest(FILE* out) {
    std::fprintf(out,"LocomotorPathState fixtures\n");
    run_locomotor_load_selftest(out);
    run_locomotor_top_selftest(out);
    run_locomotor_element_selftest(out);
    run_locomotor_metadata_selftest(out);
    for(unsigned round=0;round<3;++round) {
        const unsigned count=round==0?0:round==1?3:85;
        LocomotorElement element;
        element.Value_60=round*71;element.Value_64=round*93;element.Value_68=round*117;
        element.Value_6c=static_cast<std::uint8_t>(round*43);element.Value_6d=static_cast<std::uint8_t>(round*53);
        element.Sub.Value_30=0x1234+round;element.Sub.Value_34=0x5678+round;
        element.Sub.Value_38=-17;element.Sub.Value_3c=0x9abc+round;element.Sub.Value_40=0xdef0+round;
        element.Sub.Keys.resize(count);element.Sub.Words.resize(round==2?1040:count*7);
        element.Ids.resize(count);
        for(unsigned i=0;i<count;++i) {
            auto& key=element.Sub.Keys[i];
            for(unsigned j=0;j<3;++j) {key.Position[j]=float(int(i*3+j)-11)*-0.125f;key.Direction[j]=float(i+j)*0.25f;}
            key.Value_18=0xaabb0000+i;
            for(unsigned j=0;j<4;++j)key.Orientation[j]=float(i+j)*-0.0625f;
            key.Value_2c=i*71;key.Value_30=i*111;
            element.Ids[i].First=i*97;element.Ids[i].Second=0x12340000+i;
        }
        for(unsigned i=0;i<element.Sub.Words.size();++i)element.Sub.Words[i]=0x56780000+i*17;
        LocomotorPathKey empty_key{};
        for(unsigned target=0;target<3;++target) {
            alignas(16) std::uint8_t file_bytes[sizeof(RAMFileClass)];
            auto* file=static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor,file_bytes));
            file->Open(FILE_ACCESS_WRITE,false);
            alignas(16) std::uint8_t writer_bytes[sizeof(ChunkWriterClass)];
            auto* writer=static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor,writer_bytes,file));
            bool ok;
            if(target==0)ok=reimpl::call<bool>(0x140550760,count?&element.Sub.Keys[count-1]:&empty_key,writer);
            else if(target==1)ok=reimpl::call<bool>(0x140550960,&element.Sub,writer);
            else ok=reimpl::call<bool>(0x1405c5b40,&element,writer);
            std::fprintf(out,"  round %u target %u ok %d bytes %d:",round,target,ok,file->Length);
            const auto* data=static_cast<const std::uint8_t*>(file->Buffer);
            for(int i=0;i<file->Length;++i)std::fprintf(out," %02x",data[i]);
            std::fprintf(out,"\n");
            file->Open(FILE_ACCESS_READ, false);
            alignas(16) std::uint8_t reader_bytes[sizeof(ChunkReaderClass)];
            auto* reader = static_cast<ChunkReaderClass*>(reimpl::call<void*>(kChunkReaderConstructor, reader_bytes, file));
            LocomotorElement loaded{};
            loaded.Sub.Value_38 = -17;
            loaded.Sub.Keys.push_back(empty_key);
            loaded.Sub.Words.assign(2, 0xffffffff);
            loaded.Ids.push_back({0xfeed, 0xbeef});
            LocomotorPathKey loaded_key{};
            std::uint32_t load_ok;
            if (target == 0) load_ok = reimpl::call<std::uint32_t>(0x140550200, &loaded_key, reader);
            else if (target == 1) load_ok = reimpl::call<std::uint32_t>(0x1405503c0, &loaded.Sub, reader);
            else load_ok = reimpl::call<std::uint32_t>(0x1405c5950, &loaded, reader);
            std::fprintf(out, "  round %u target %u load %u meta %x %x %x %x %x element %x %x %x %x %x:",
                round, target, load_ok, loaded.Sub.Value_30, loaded.Sub.Value_34,
                static_cast<std::uint32_t>(loaded.Sub.Value_38), loaded.Sub.Value_3c, loaded.Sub.Value_40,
                loaded.Value_60, loaded.Value_64, loaded.Value_68, loaded.Value_6c, loaded.Value_6d);
            const auto dump_key = [&](const LocomotorPathKey& item) {
                const auto* bytes = reinterpret_cast<const std::uint8_t*>(&item);
                for (unsigned i = 0; i < sizeof(item); ++i) std::fprintf(out, " %02x", bytes[i]);
            };
            dump_key(loaded_key);
            std::fprintf(out, " keys %zu words %zu ids %zu:", loaded.Sub.Keys.size(), loaded.Sub.Words.size(), loaded.Ids.size());
            for (const auto& item : loaded.Sub.Keys) dump_key(item);
            for (const auto word : loaded.Sub.Words) std::fprintf(out, " %x", word);
            for (const auto& pair : loaded.Ids) std::fprintf(out, " %x %x", pair.First, pair.Second);
            std::fprintf(out, "\n");
            reader->~ChunkReaderClass();
            reimpl::call<void>(kRAMFileDestructor,file);
        }
        alignas(LocomotorSubObject) std::uint8_t storage[sizeof(LocomotorSubObject)];
        std::memset(storage,0xa5,sizeof(storage));
        auto* doomed=new (storage) LocomotorSubObject();
        doomed->Keys=element.Sub.Keys;doomed->Words=element.Sub.Words;
        doomed->Value_38=-17;
        reimpl::call<void>(0x14054e660,doomed);
        std::uint8_t dead[sizeof(storage)];std::memcpy(dead,storage,sizeof(dead));
        std::fprintf(out,"  round %u destroyed:",round);
        for(const auto byte:dead)std::fprintf(out," %02x",byte);
        std::fprintf(out,"\n");
    }
}

void run_render_parameters_selftest(FILE* out) {
    for(unsigned sample=0;sample<32;++sample) {
        alignas(16) std::uint8_t parameters[0x80];
        for(unsigned i=0;i<sizeof(parameters);++i)parameters[i]=static_cast<std::uint8_t>((i*53)^(sample*73));
        alignas(16) std::uint8_t file_bytes[sizeof(RAMFileClass)];
        auto* file=static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor,file_bytes));
        file->Open(FILE_ACCESS_WRITE,false);
        alignas(16) std::uint8_t writer_bytes[sizeof(ChunkWriterClass)];
        auto* writer=static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor,writer_bytes,file));
        const auto ok=reimpl::call<std::uint8_t>(0x140267db0,parameters,writer);
        std::fprintf(out,"render_parameters %u %u %d:",sample,ok,file->Length);
        const auto* bytes=static_cast<const std::uint8_t*>(file->Buffer);
        for(int i=0;i<file->Length;++i)std::fprintf(out," %02x",bytes[i]);
        std::fprintf(out,"\n");
        reimpl::call<void>(kRAMFileDestructor,file);
    }
}

void run_datapack_selftest() {
    FILE* out = _wfopen(reimpl::game_path(L"reimpl_selftest_datapacks.txt").c_str(), L"w");
    if (!out) return;
    run_render_parameters_selftest(out);
    run_gui_state_selftest(out);
    run_locomotor_path_selftest(out);
    for (const PackClass& entry : kPackClasses) {
        // Not comparable between runs (both still forward Save/Load to the
        // original): SpecialAbility saves heap pointers, and the Locomotor
        // constructor takes values from global game state.
        if (std::strcmp(entry.name, "SpecialAbilityDataPackClass") == 0 ||
            std::strcmp(entry.name, "LocomotorDataPackClass") == 0) {
            continue;
        }
        std::fprintf(out, "%s size %zx\n", entry.name, entry.size);
        std::fflush(out);
        for (std::uint32_t round = 0; round < 3; ++round) {
            const std::uint32_t seed = static_cast<std::uint32_t>(entry.constructor) + round * 104729u;
            auto* pack = static_cast<std::uint8_t*>(new_pack(entry));
            if (round != 0 && std::strcmp(entry.name, "FleetDataPackClass") != 0)
                fill_fields(pack, entry.size, seed);
            prepare_pack(entry, pack, round);

            alignas(16) std::uint8_t file_bytes[sizeof(RAMFileClass)];
            auto* file = static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor, file_bytes));
            file->Open(FILE_ACCESS_WRITE, false);
            // Readers of a truncated stream (after a fault in Save) can read
            // past the written length; leftover heap bytes there differ between
            // runs.
            if (file->Buffer != nullptr) std::memset(file->Buffer, 0, static_cast<std::size_t>(file->Capacity));
            alignas(16) std::uint8_t writer_bytes[sizeof(ChunkWriterClass)];
            auto* writer = static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor, writer_bytes, file));
            bool saved = false;
            const int save_fault = guarded_save(reinterpret_cast<BaseDataPackClass*>(pack), writer, &saved);
            std::fprintf(out, "  round %u save %d fault %x bytes %d:", round, saved, save_fault, file->Length);
            auto* data = static_cast<const std::uint8_t*>(file->Buffer);
            dump_stream(out, entry, pack, data, file->Length);
            std::fprintf(out, "\n");
            std::fflush(out);

            if (save_fault != 0) {
                // The stream is truncated (chunk sizes never patched); what a
                // reader makes of it depends on undefined bytes.
                reimpl::call<void>(kRAMFileDestructor, file);
                continue;
            }
            auto* copy = static_cast<std::uint8_t*>(new_pack(entry));
            zero_fields(copy, entry.size);
            prepare_copy(entry, copy, round);
            file->Open(FILE_ACCESS_READ, false);
            alignas(16) std::uint8_t reader_bytes[sizeof(ChunkReaderClass)];
            auto* reader = static_cast<ChunkReaderClass*>(reimpl::call<void*>(kChunkReaderConstructor, reader_bytes, file));
            bool loaded = false;
            const int load_fault = guarded_load(reinterpret_cast<BaseDataPackClass*>(copy), reader, &loaded);
            std::fprintf(out, "  round %u load %d fault %x:", round, loaded, load_fault);
            dump_fields(out, copy, entry.size);
            std::fprintf(out, "\n");
            reimpl::call<void>(kRAMFileDestructor, file);  // frees the buffer
            if (load_fault != 0) continue;

            // Saving the loaded pack again covers what the field dump cannot
            // show (contents behind container pointers).
            auto* again = static_cast<RAMFileClass*>(reimpl::call<void*>(kRAMFileConstructor, file_bytes));
            again->Open(FILE_ACCESS_WRITE, false);
            if (again->Buffer != nullptr) std::memset(again->Buffer, 0, static_cast<std::size_t>(again->Capacity));
            writer = static_cast<ChunkWriterClass*>(reimpl::call<void*>(kChunkWriterConstructor, writer_bytes, again));
            bool resaved = false;
            const int resave_fault = guarded_save(reinterpret_cast<BaseDataPackClass*>(copy), writer, &resaved);
            std::fprintf(out, "  round %u resave %d fault %x bytes %d:", round, resaved, resave_fault, again->Length);
            data = static_cast<const std::uint8_t*>(again->Buffer);
            dump_stream(out, entry, copy, data, again->Length);
            std::fprintf(out, "\n");
            reimpl::call<void>(kRAMFileDestructor, again);
            if (std::strcmp(entry.name, "FleetDataPackClass") == 0) {
                // Destructor fixtures exercise real name/vector ownership. Read
                // the dead object's representation with memcpy, never its members.
                reimpl::call<void>(0x140552970, pack);
                std::fprintf(out, "  round %u destroyed:", round);
                for (const std::size_t offset : {std::size_t{0x18}, std::size_t{0x1c},
                     std::size_t{0x30}, std::size_t{0x38}, std::size_t{0x40},
                     std::size_t{0x48}, std::size_t{0x4c}, std::size_t{0x50},
                     std::size_t{0x60}, std::size_t{0x64}, std::size_t{0x68},
                     std::size_t{0x70}, std::size_t{0x78}, std::size_t{0x7c},
                     std::size_t{0x80}, std::size_t{0x94}}) {
                    std::uint32_t word;
                    std::memcpy(&word, pack + offset, sizeof(word));
                    std::fprintf(out, " %x", word);
                }
                std::fprintf(out, "\n");
                reimpl::call<void>(0x140769c94, pack);
            } else if (std::strcmp(entry.name, "FlagshipDataPackClass") == 0) {
                bool null_saved = true, null_loaded = true;
                const int save_null_fault = guarded_save(reinterpret_cast<BaseDataPackClass*>(pack), nullptr, &null_saved);
                const int load_null_fault = guarded_load(reinterpret_cast<BaseDataPackClass*>(pack), nullptr, &null_loaded);
                std::fprintf(out, "  round %u null_io %d %x %d %x\n", round,
                    null_saved, save_null_fault, null_loaded, load_null_fault);
                for (unsigned which = 0; which < 2; ++which) {
                    auto* dead = which == 0 ? pack : copy;
                    void* result = which == 0
                        ? reimpl::call<void*>(0x140379c20, dead, std::uint32_t{0})
                        : reimpl::call<void*>(0x140379c0c, dead + 8, std::uint32_t{0});
                    std::fprintf(out, "  round %u destroyed %u returned %d:", round, which, result == dead);
                    dump_fields(out, dead, entry.size);
                    std::fprintf(out, "\n");
                    reimpl::call<void>(0x140769c94, dead);
                }
            } else if (std::strcmp(entry.name, "ProximityMineDataPackClass") == 0) {
                bool null_saved = true, null_loaded = true;
                const int save_null_fault = guarded_save(reinterpret_cast<BaseDataPackClass*>(pack), nullptr, &null_saved);
                const int load_null_fault = guarded_load(reinterpret_cast<BaseDataPackClass*>(pack), nullptr, &null_loaded);
                std::fprintf(out, "  round %u null_io %d %x %d %x\n", round,
                    null_saved, save_null_fault, null_loaded, load_null_fault);
                reimpl::call<void>(0x140564270, copy);
                const char* remaining_name;
                std::memcpy(&remaining_name, copy + offsetof(ProximityMineDataPackClass, SfxName), sizeof(remaining_name));
                std::fprintf(out, "  round %u destroyed %d\n", round, remaining_name == nullptr);
                reimpl::call<void>(0x140769c94, copy);
                reimpl::call<void>(0x140564270, pack);
                reimpl::call<void>(0x140769c94, pack);
            }
        }
        std::fflush(out);
    }
    std::fclose(out);
}

}  // namespace

REIMPL_SELFTEST("datapacks", run_datapack_selftest);
