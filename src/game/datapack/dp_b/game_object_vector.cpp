// Shared GameObject reference-vector loader; original name unknown.
#include "game/datapack/dp_b/game_object_vector.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <bit>
#include <cstddef>
#include <limits>

namespace {
void Grow_Reference_Vector(GameObjectVectorClass& vector, std::int32_t capacity) {
    const auto old_capacity = vector.VectorMax;
    void** old = vector.Vector;
    if (capacity == 0) {
        foundation::free_dynamic_vector_storage(&vector);
        return;
    }
    const auto count = static_cast<std::size_t>(static_cast<std::int64_t>(capacity));
    const auto bytes = count * sizeof(void*);
    const auto checked = count > SIZE_MAX / sizeof(void*) ? SIZE_MAX : bytes;
    void** data;
    if (vector.IsAllocated) {
        using GetHeap = HANDLE (WINAPI*)();
        using Alloc = void* (WINAPI*)(HANDLE, DWORD, SIZE_T);
        using Realloc = void* (WINAPI*)(HANDLE, DWORD, void*, SIZE_T);
        const auto heap = (*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        data = static_cast<void**>(old
            ? (*reimpl::at<Realloc>(reimpl::Import::KERNEL32_HeapReAlloc))(heap, 0, old, bytes)
            : (*reimpl::at<Alloc>(reimpl::Import::KERNEL32_HeapAlloc))(heap, 0, bytes));
    } else {
        data = static_cast<void**>(reimpl::call<void*>(0x140769c9c, checked));
        if (old) {
            const auto overlap = (std::min)(old_capacity, capacity);
            for (std::int32_t i = 0; i < overlap; ++i) data[i] = vector.Vector[i];
            reimpl::call<void>(0x140769c94, vector.Vector);
        }
    }
    vector.Vector = data;
    vector.VectorMax = capacity;
    vector.ActiveCount = old ? (std::min)(vector.ActiveCount, capacity) : 0;
}
}

bool Load_Game_Object_References(ChunkReaderClass* reader, void* storage) {
    auto& vector = *static_cast<GameObjectVectorClass*>(storage);
    bool ok = true;
    while (reader->Open_Micro_Chunk()) {
        if (reader->Cur_Micro_Chunk_Id() == 4) {
            void* value = nullptr;
            ok &= reader->Read(&value, 8, nullptr);
            if (ok) {
                if (vector.ActiveCount >= vector.VectorMax) {
                    const auto increment = (std::max)(vector.VectorMax / 10, 10);
                    const auto capacity = std::bit_cast<std::int32_t>(
                        static_cast<std::uint32_t>(vector.VectorMax) + static_cast<std::uint32_t>(increment));
                    Grow_Reference_Vector(vector, capacity);
                }
                vector.Vector[vector.ActiveCount++] = value;
            }
        }
        reader->Close_Micro_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14033f6e0, Load_Game_Object_References);
