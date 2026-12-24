#include "game/datapack/dp_b/flagship_data_pack.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/memory.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/reference_fixups.hpp"

namespace {
using Listener = FlagshipDataPackClass::ListenerStorage;
void* Delete_Flagship_Listener(Listener*,std::uint32_t);
// Listener slots at 0x140865bf8 are the adjusting delete, the shared
// empty signal callback (0x14001fa90) and true predicate (0x14017dc70).
struct Flagship_Listener_Table {
    void* (*Delete)(Listener*,std::uint32_t);
    void (*Receive)(Listener*,void*,std::uint32_t,void*);
    bool (*Enabled)(Listener*);
};
Flagship_Listener_Table listener_table{
    Delete_Flagship_Listener,
    [](Listener*,void*,std::uint32_t,void*) {},
    [](Listener*) {return true;}
};
}

FlagshipDataPackClass::FlagshipDataPackClass() {
    // Keep the compiler's primary Save/Load table and the listener at +8.
    Listener.VTable = &listener_table;
    Listener.Chain = nullptr;
    engine::modes::Install_Vector_Table(&Objects,engine::modes::Vector_Kind::Object_Pointers);
    Objects.Vector = nullptr;
    Objects.ActiveCount = 0;
    Objects.VectorMax = 0;
    Objects.IsAllocated = -1;
    Flag_30 = Flag_31 = 0;
}
REIMPL_CONSTRUCTOR(0x140379bd0, FlagshipDataPackClass);

FlagshipDataPackClass::~FlagshipDataPackClass() {
    foundation::free_dynamic_vector_storage(&Objects);
    Flag_30 = Flag_31 = 0;
    reinterpret_cast<MultiLinkedListMember*>(&Listener)->Unlink_All();
}

namespace {
void* Delete_Flagship_Data_Pack(FlagshipDataPackClass* self, std::uint32_t flags) {
    self->~FlagshipDataPackClass();
    if ((flags & 1) != 0) foundation::Deallocate_Sized(self, sizeof(FlagshipDataPackClass));
    return self;
}
void* Delete_Flagship_Listener(FlagshipDataPackClass::ListenerStorage* listener, std::uint32_t flags) {
    auto* self = reinterpret_cast<FlagshipDataPackClass*>(
        reinterpret_cast<std::uint8_t*>(listener) - offsetof(FlagshipDataPackClass, Listener));
    return Delete_Flagship_Data_Pack(self, flags);
}
}
REIMPL_REPLACE(0x140379c20, Delete_Flagship_Data_Pack);
REIMPL_REPLACE(0x140379c0c, Delete_Flagship_Listener);

bool FlagshipDataPackClass::Save(ChunkWriterClass* writer) {
    if (!writer) return false;
    bool ok = writer->Begin_Chunk(0);
    const auto count = Objects.ActiveCount;
    ok &= writer->Begin_Chunk(2);
    for (std::int32_t i = 0; i < count; ++i) {
        ok &= writer->Begin_Micro_Chunk(4);
        ok &= writer->Write(&Objects.Vector[i], 8, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(3);
    ok &= writer->Write(&Flag_30, 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Flag_31, 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    const auto identity = reinterpret_cast<std::uint64_t>(&Listener);
    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&identity, 8, nullptr);
    ok &= writer->End_Micro_Chunk();
    foundation::note_saved_identity(identity);
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x14037ac40, FlagshipDataPackClass, Save);

bool FlagshipDataPackClass::Load(ChunkReaderClass* reader) {
    if (!reader) return false;
    bool ok = true;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0: {
            bool loaded_ok = true;
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 2) {
                    const bool loaded = Load_Game_Object_References(reader, &Objects);
                    if (loaded) for (std::int32_t i = 0; i < Objects.ActiveCount; ++i) {
                        foundation::enqueue_reference_fixup(
                            reinterpret_cast<std::uint64_t>(&Objects.Vector[i]),
                            reinterpret_cast<std::uint64_t>(Objects.Vector[i]), 0, 0);
                    }
                    loaded_ok &= loaded;
                }
                reader->Close_Chunk();
            }
            ok &= loaded_ok;
            break;
        }
        case 1: {
            bool fields_ok = true;
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                // Original intentionally ignores the read result for these bytes.
                case 3: reader->Read(&Flag_30, 1, nullptr); break;
                case 4: reader->Read(&Flag_31, 1, nullptr); break;
                case 5: {
                    std::uint64_t saved = 0;
                    fields_ok &= reader->Read(&saved, 8, nullptr);
                    foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(&Listener));
                    break;
                }
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            ok &= fields_ok;
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x14037a700, FlagshipDataPackClass, Load);
