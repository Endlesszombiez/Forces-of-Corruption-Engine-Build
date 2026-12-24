#include "game/anim/animation_records.hpp"

#include <windows.h>

#include <new>

#include "core/hook.hpp"
#include "game/anim/clip_storage.hpp"
#include "game/foundation/memory.hpp"

void clear_raw_animation_records(RawRecordVector* self) {
    if (self->Data == nullptr) return;
    if ((self->Flags & 0x80000000u) == 0) {
        // operator new[] block: the element count is stored as a 64-bit cookie before the data.
        auto* block = reinterpret_cast<std::uint8_t*>(self->Data) - 8;
        const auto count = *reinterpret_cast<std::int64_t*>(block);
        // Destroy from the last element to the first, as the original does.
        for (std::int64_t i = count; i != 0; --i) {
            engine::animation::Destroy_Raw_Record(self->Data + (i - 1));
        }
        foundation::Deallocate(block);
    } else {
        // HeapAlloc block: freed without destroying the records.
        HeapFree(GetProcessHeap(), 0, self->Data);
    }
    self->Flags &= 0x80000000u;
    self->Data = nullptr;
    self->Count = 0;
}
REIMPL_REPLACE(0x14019f2f0, clear_raw_animation_records);
