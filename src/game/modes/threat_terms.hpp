#pragma once
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

namespace engine::modes {
// One influence record may be linked into hundreds of adjacent cells.
// Cache a single multiplication term, never a partial sum. A query owns
// the player, mask, adjustment, grid dimensions and eligibility decisions.
// Changes between queries are visible even if records reuse an address.
template<unsigned Capacity=4096>
class Threat_Terms {
    static_assert(Capacity && !(Capacity&(Capacity-1)));
    struct Term {
        std::uint64_t stamp;
        const void* key;
        float value;
    };
    Term slots[Capacity]{};
    std::uint64_t sequence=0;
public:
    std::uint64_t Next() noexcept {
        if (sequence==~std::uint64_t{}) return 0;
        return ++sequence;
    }
    template<class Compute>
    float Read(std::uint64_t stamp,const void* key,Compute compute,bool verify,std::uint64_t& hits) {
        if (!stamp) return compute();
        const auto bits=reinterpret_cast<std::uintptr_t>(key)>>3;
        auto& slot=slots[(bits^(bits>>13))&(Capacity-1)];
        if (slot.stamp==stamp && slot.key==key) {
            ++hits;
            // A nested lookup may overwrite this slot while validating.
            const float value=slot.value;
            if (verify) {
                const float ref=compute();
                if (std::memcmp(&value,&ref,sizeof value)) {
                    std::fprintf(stderr,"Fork threat term mismatch query=%llu\n",stamp);
                    std::abort();
                }
            }
            return value;
        }
        const float value=compute();
        slot={stamp,key,value};
        return value;
    }
};

class Threat_Profile {
public:
    enum Mode { Disabled, Reference, Verify, Measure, Run };
    static inline thread_local Threat_Profile* active=nullptr;
    using Clock=std::chrono::steady_clock;
    Threat_Terms<>* table=nullptr;
    Mode mode;
    std::uint64_t queries=0,cells=0,items=0,hits=0;
    Clock::duration elapsed{};
private:
    Threat_Profile* outer=active;
    unsigned tick;
public:
    Threat_Profile(Mode option,unsigned frame) noexcept : mode(option),tick(frame) {
        active=nullptr;
        if (mode==Disabled) return;
        if (mode!=Reference) {
            static thread_local std::unique_ptr<Threat_Terms<>> storage(new(std::nothrow) Threat_Terms<>);
            table=storage.get();
            if (!table) return;
        }
        active=this;
    }
    Threat_Profile(const Threat_Profile&)=delete;
    ~Threat_Profile() {
        active=outer;
        if (queries && mode!=Run)
            std::fprintf(stderr,
                "Fork threat terms sync=%u queries=%llu cells=%llu items=%llu hits=%llu checked=%llu ns=%lld\n",
                tick,queries,cells,items,hits,mode==Verify ? hits : 0ULL,
                static_cast<long long>(std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count()));
    }
};

// A score traversal is synchronous. Expire the key space even for nested
// traversals. Leave the reference traversal's timing instrumentation on.
struct Threat_Traversal {
    Threat_Profile* profile=Threat_Profile::active;
    std::uint64_t stamp=0;
    Threat_Profile::Clock::time_point start{};
    Threat_Traversal() noexcept {
        if (!profile) return;
        if (profile->table) stamp=profile->table->Next();
        if (profile->mode!=Threat_Profile::Run) {
            ++profile->queries;
            start=Threat_Profile::Clock::now();
        }
    }
    Threat_Traversal(const Threat_Traversal&)=delete;
    ~Threat_Traversal() {
        if (profile && profile->mode!=Threat_Profile::Run)
            profile->elapsed+=Threat_Profile::Clock::now()-start;
    }
    template<class Compute>
    float Term(const void* item, Compute compute) {
        if (!profile) return compute();
        ++profile->items;
        if (!stamp) return compute();
        return profile->table->Read(stamp,item,compute,profile->mode==Threat_Profile::Verify,profile->hits);
    }
};
}
