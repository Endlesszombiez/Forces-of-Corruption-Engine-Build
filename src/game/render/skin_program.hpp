#pragma once
#include <cstdint>
#include <cstring>

namespace engine::graphics::skin_program {
// One 3x4 matrix occupies three float4 registers. Only slot numbers survive
// capture. The tape owns the packed matrices and the untouched register tail.
struct Program {
    unsigned count=0,unique=0,roots=0;
    std::uint8_t order[85]{};

    bool Pack(const float (*rows)[12],unsigned n,const int* indices,unsigned size,
              const float* effective,unsigned low,float* storage) noexcept {
        count=unique=roots=0;
        if (!rows || !indices || !effective || !storage || !n || n>256 ||
            !size || size>85 || low<3*size || low>255) return false;

        // Validate every occurrence, including duplicates, before compacting
        // in place. Compare bytes so signed zero and NaN payloads are preserved.
        std::uint8_t slots[256]{};
        unsigned used=0;
        for (unsigned i=0;i<size;++i) {
            const auto index=static_cast<unsigned>(indices[i]);
            if (index>=n || std::memcmp(rows[index],effective+12*i,sizeof *rows)) return false;
            if (!slots[index]) ++used;
            slots[index]=1;
        }

        if (effective!=storage) {
            const auto src=reinterpret_cast<std::uintptr_t>(effective);
            const auto dst=reinterpret_cast<std::uintptr_t>(storage);
            if (dst>src ? dst-src<size*sizeof *rows : src-dst<used*sizeof *rows) return false;
        }
        // Source the program from the sealed pose. The effective upload
        // is only a parity check. The palette is separate from the tape.
        // Preserve skeleton order and let graphics assemble the mesh order.
        for (unsigned i=0;i<n;++i) if (slots[i]) {
            std::memcpy(storage+12*unique,rows[i],sizeof *rows);
            slots[i]=static_cast<std::uint8_t>(unique++);
        }
        for (unsigned i=0;i<size;++i) {
            roots+=indices[i]==0;
            order[i]=slots[indices[i]];
        }
        count=size;
        return true;
    }

    bool Expand(const float* storage,unsigned low,float* output) const noexcept {
        if (!storage || !output || !count || count>85 || !unique || unique>count ||
            low<3*count || low>255) return false;
        const auto src=reinterpret_cast<std::uintptr_t>(storage);
        const auto dst=reinterpret_cast<std::uintptr_t>(output);
        constexpr auto bytes=12*sizeof(float);
        if (dst>=src ? dst-src<bytes*unique : src-dst<bytes*count) return false;

        bool seen[85]{};
        unsigned distinct=0;
        for (unsigned i=0;i<count;++i) {
            if (order[i]>=unique) return false;
            if (!seen[order[i]]) ++distinct;
            seen[order[i]]=true;
        }
        if (distinct!=unique || roots>count) return false;
        for (unsigned i=0;i<count;++i)
            std::memcpy(output+12*i,storage+12*order[i],bytes);
        return true;
    }
};
}
