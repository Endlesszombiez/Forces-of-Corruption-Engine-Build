#pragma once
#include "task_sort.hpp"
#include <cstddef>
#include <cstring>

namespace engine::graphics::effect_order {
struct SortKey { std::uint8_t Pad0[0x5c]; std::uint32_t Key; };
struct SortObject { std::uint8_t Pad0[0x18]; SortKey* Type; };
static_assert(offsetof(SortKey,Key)==0x5c);
static_assert(offsetof(SortObject,Type)==0x18);

// The native comparator uses only Type->Key. Sorting one scratch descriptor
// per input ordinal gives the native tie permutation even for repeated tasks.
// The tape retains numbers only. A translated view still collects all groups
// and runs all state, material and draw callbacks against its own tasks.
class Page {
public:
    static constexpr unsigned limit=256, capacity=4096, groups=128;
    enum class Result { Miss, Identity, Changed };
private:
    struct Group { unsigned start,previous; Result result; };
    Group entries[groups];
    unsigned head[limit+1]{},used=0,count=0;
    std::uint32_t keys[capacity];
    std::uint8_t ordinals[capacity];
    static_assert(limit<=256);

    void Apply(void** first,unsigned n,const Group& g) const noexcept {
        if (g.result==Result::Identity) return;
        void* ordered[limit];
        for (unsigned i=0;i<n;++i) ordered[i]=first[ordinals[g.start+i]];
        std::memcpy(first,ordered,n*sizeof(void*));
    }
public:
    // On failure the caller must sort the untouched range normally.
    bool Save_And_Sort(void** first,unsigned n,const std::uint8_t* prepared=nullptr) {
        if (n<2 || n>limit || count==groups || n>capacity-used) return false;
        SortObject nodes[limit];
        void* order[limit];
        for (unsigned i=0;i<n;++i) {
            auto* type=static_cast<SortObject*>(first[i])->Type;
            keys[used+i]=type->Key;
            if (!prepared) {
                nodes[i].Type=type;
                order[i]=&nodes[i];
            }
        }
        if (!prepared) Sort_Object_Keys(order,order+n,n,0);
        bool changed=false;
        for (unsigned i=0;i<n;++i) {
            const auto ordinal=prepared ? prepared[i] : static_cast<SortObject*>(order[i])-nodes;
            if (ordinal<0 || ordinal>=n) return false;
            ordinals[used+i]=static_cast<std::uint8_t>(ordinal);
            changed|=ordinal!=i;
        }
        auto& g=entries[count];
        g={used,head[n],changed ? Result::Changed : Result::Identity};
        head[n]=++count;
        used+=n;
        Apply(first,n,g);
        return true;
    }

    // The preparation worker already compiled the exact permutation,
    // including ties. The caller has revalidated every key immediately
    // before this call. Leave the range untouched on a bad ordinal.
    static Result Apply_Prepared(void** first,unsigned n,const std::uint8_t* permutation) noexcept {
        if (!first || !permutation || n<2 || n>limit) return Result::Miss;
        void* ordered[limit];
        bool changed=false;
        for (unsigned i=0;i<n;++i) {
            const auto from=permutation[i];
            if (from>=n) return Result::Miss;
            ordered[i]=first[from];
            changed|=from!=i;
        }
        if (!changed) return Result::Identity;
        std::memcpy(first,ordered,n*sizeof(void*));
        return Result::Changed;
    }

    Result Reuse(void** first,unsigned n) const noexcept {
        if (n<2 || n>limit || !head[n]) return Result::Miss;
        std::uint32_t current[limit];
        for (unsigned i=0;i<n;++i) current[i]=static_cast<SortObject*>(first[i])->Type->Key;
        // Compare the entire unsorted key sequence. Equal sets, sorted
        // outputs or hash matches would not establish the same permutation.
        for (auto slot=head[n];slot;slot=entries[slot-1].previous) {
            const auto& g=entries[slot-1];
            if (std::memcmp(current,keys+g.start,n*sizeof(*current))) continue;
            Apply(first,n,g);
            return g.result;
        }
        return Result::Miss;
    }
};
}
