#pragma once
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace engine::gameobject {
// Preserve survivor order and the bytes left in spare capacity. In the
// old erase loop every shift propagated the original last record to the
// next vacated slot. Only the object-key fields were cleared there.
template<class Record, class Clear>
Record* Compact_Expired(Record* first, Record* end, std::uint32_t cutoff, Clear clear) {
    static_assert(std::is_trivially_copyable_v<Record>);
    auto* write=first;
    while (write!=end && write->Expiry>=cutoff) ++write;
    if (write==end) return end;
    for (auto* read=write+1;read!=end;++read) {
        if (read->Expiry<cutoff) continue;
        std::memcpy(write++,read,sizeof(Record));
    }
    auto* last=end-1;
    clear(last->ObjectKey);
    for (auto* slot=write;slot!=last;++slot)
        std::memcpy(slot,last,sizeof(Record));
    return write;
}
}
