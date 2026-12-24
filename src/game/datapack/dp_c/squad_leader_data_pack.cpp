#include "game/datapack/dp_c/squad_leader_data_pack.hpp"

#include <windows.h>
#include <new>
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"

#include "core/hook.hpp"

#include "game/foundation/dynamic_vector_destructors.hpp"
namespace {
void Destroy_Leader_Trail(void* vector);
void* Delete_Leader_Trail(void* vector,std::uint32_t flags);
using LeaderTrailDelete=void*(*)(void*,std::uint32_t);
const LeaderTrailDelete LeaderTrailTable[]{Delete_Leader_Trail};
void Install_Leader_Trail_Table(void* vector) { *static_cast<const LeaderTrailDelete**>(vector)=LeaderTrailTable; }
void Destroy_Leader_Trail(void* vector) {
    Install_Leader_Trail_Table(vector);
    foundation::Free_Dynamic_Vector_Storage(static_cast<foundation::AnyDynamicVector*>(vector),nullptr);
}
REIMPL_REPLACE(0x1405608f0, Destroy_Leader_Trail);
void* Delete_Leader_Trail(void* vector,std::uint32_t flags) {
    Destroy_Leader_Trail(vector);
    if(flags&1)foundation::Deallocate_Sized(vector,0x18);
    return vector;
}
REIMPL_REPLACE(0x140560980, Delete_Leader_Trail);
}

SquadLeaderDataPackClass::SquadLeaderDataPackClass() : Value20(0), Flag24(false) {
    // Retain compiler-owned two-slot Save/Load table.
    // The trail vector: its own vtable, empty, with the allocated bit set
    // (0x80000000 at +0x1c) and no buffer.
    Install_Leader_Trail_Table(&Trail);
    Trail.Vector = nullptr;
    Trail.ActiveCount = 0;
    Trail.VectorMax = 0;
    Trail.IsAllocated = -1;   // the 1-bit signed field holds bit 31 as -1
}
REIMPL_CONSTRUCTOR(0x1405608c0, SquadLeaderDataPackClass);

SquadLeaderDataPackClass::~SquadLeaderDataPackClass() {
    // Preserve storage-only cleanup and the null-buffer skip contract.
    Destroy_Leader_Trail(&Trail);
}
REIMPL_DESTRUCTOR(0x140560960, SquadLeaderDataPackClass);

bool SquadLeaderDataPackClass::Save(ChunkWriterClass* writer) {
    // The count is read once, before any write. Chunk 0 is opened twice (the
    // original nests a second chunk 0 inside the first) and closed twice.
    const std::int32_t count = Trail.ActiveCount;
    bool ok = writer->Begin_Chunk(1);
    ok &= writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(&count, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Value20, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Flag24, 1, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->End_Chunk();

    ok &= writer->Begin_Chunk(0);
    ok &= writer->Begin_Chunk(0);
    ok &= writer->Write(Trail.Vector, count * 0x18, nullptr);
    ok &= writer->End_Chunk();
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140561140, SquadLeaderDataPackClass, Save);

namespace {
// The inlined DynamicVector resize in Load differs from Add: capacity is the
// serialized count, and only the trailing three words are default initialized.
void Resize_Leader_Trail(DynamicVectorClass<SquadLeaderDataPackClass::LeaderTrailStruct>& trail,
                         std::int32_t requested, bool copy_old = true) {
    using Entry = SquadLeaderDataPackClass::LeaderTrailStruct;
    const auto count = static_cast<std::size_t>(static_cast<std::int64_t>(requested));
    const auto bytes = count * sizeof(Entry);
    const auto checked = count > SIZE_MAX / sizeof(Entry) ? SIZE_MAX : bytes;
    const bool had_storage = trail.Vector != nullptr;
    Entry* data;
    if (trail.IsAllocated) {
        const HANDLE heap = GetProcessHeap();
        data = static_cast<Entry*>(had_storage
            ? HeapReAlloc(heap, 0, trail.Vector, bytes)
            : HeapAlloc(heap, 0, bytes));
        if (!data) throw std::bad_alloc();
    } else {
        data = static_cast<Entry*>(foundation::Allocate(checked));
        if (data) {
            for (std::size_t i = 0; i < count; ++i) {
                // Position remains uninitialized, as in the original default ctor.
                for (auto& word : data[i].Unknown_0c) word = 0;
            }
        }
        if (had_storage) {
            if (copy_old) {
                const auto copy = requested < trail.VectorMax ? requested : trail.VectorMax;
                for (std::int32_t i = 0; i < copy; ++i) data[i] = trail.Vector[i];
            }
            foundation::Deallocate(trail.Vector);
        }
    }
    trail.Vector = data;
    trail.VectorMax = static_cast<std::uint32_t>(requested) & 0x7fffffff;
    if (!had_storage) trail.ActiveCount = 0;
    else if (trail.ActiveCount >= requested) trail.ActiveCount = requested;
}
}

bool SquadLeaderDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    std::int32_t count = 0;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 1:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&count, 4, nullptr); break;
                case 1: reader->Read(&Value20, 4, nullptr); break;
                case 2: reader->Read(&Flag24, 1, nullptr); break;
                }
                // Micro reads and closes deliberately do not change ok.
                reader->Close_Micro_Chunk();
            }
            break;
        case 0:
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 0 && count != 0) {
                    Resize_Leader_Trail(Trail, count);
                    Trail.ActiveCount = Trail.VectorMax;
                    const auto bytes = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) * 24u);
                    ok &= reader->Read(Trail.Vector, bytes, nullptr);
                }
                reader->Close_Chunk();
            }
            break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1405609c0, SquadLeaderDataPackClass, Load);

void Resize_Squad_Leader_Trail(void* vector, std::uint32_t capacity,
                              std::uint8_t set_count, std::uint8_t copy_old) {
    auto* trail = static_cast<DynamicVectorClass<SquadLeaderDataPackClass::LeaderTrailStruct>*>(vector);
    if (capacity == 0) foundation::free_dynamic_vector_storage(trail);
    else Resize_Leader_Trail(*trail, static_cast<std::int32_t>(capacity), copy_old != 0);
    if (set_count) trail->ActiveCount = trail->VectorMax;
}
REIMPL_REPLACE(0x140560e00, Resize_Squad_Leader_Trail);
