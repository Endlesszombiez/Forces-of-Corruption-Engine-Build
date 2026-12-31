#pragma once
#include "effect_snapshot.hpp"
#include <cstdio>
#include <cstdlib>
#include <exception>

namespace engine::graphics::effects {
// Key lookup stays on the owner. The worker sees no addresses. A collision
// replaces the identity, never transferring an existing trajectory.
struct Identity {
    static constexpr unsigned Size=Packet::Buckets;
    struct Entry {
        std::uintptr_t record,scene,system;
        Id birth,token;
    };
    Entry entries[Size]{};
    Id next=0;
    static unsigned Index(const void* address) noexcept {
        auto x=reinterpret_cast<std::uintptr_t>(address)>>4;
        return unsigned(x^(x>>16))&(Size-1);
    }
    Id Get(const void* record,std::uintptr_t scene,const void* system,Id birth) noexcept {
        auto& e=entries[Index(record)];
        const auto key=reinterpret_cast<std::uintptr_t>(record);
        const auto source=reinterpret_cast<std::uintptr_t>(system);
        if (!e.token || e.record!=key || e.scene!=scene || e.system!=source || e.birth!=birth) {
            if (next==~Id{}) return 0;
            e={key,scene,source,birth,++next};
        }
        return e.token;
    }
};
inline std::atomic<bool> tracking=false;
inline std::atomic<Id> births[Identity::Size]{};
inline void Spawn(const void* record) noexcept {
    if (tracking.load(std::memory_order_relaxed))
        births[Identity::Index(record)].fetch_add(1,std::memory_order_relaxed);
}

struct Stream {
    Identity ids;
    Timeline history;
};
inline thread_local std::unique_ptr<Stream> stream;
class Frame;
inline thread_local Frame* active=nullptr;
inline thread_local Id serial=1;
class Frame {
    Frame* outer=active;
    Id version=serial;
    Packet* input=nullptr;
    const Packet* previous=nullptr;
    unsigned tick, index_mode, hint_mode;
    unsigned hints=0,hint_hits=0,hint_checks=0,prefetched=0;
    unsigned lookups=0,skipped=0,verified=0;
    unsigned draws=0,matches=0,changed=0;
    int exceptions=std::uncaught_exceptions();
public:
    Frame(bool enabled,Id epoch,unsigned step,unsigned mode=0,unsigned hint=0) noexcept :
        tick(step),index_mode(mode),hint_mode(mode ? hint : 0) {
        active=nullptr;
        if (!enabled || outer) return;
        if (!stream) stream.reset(new(std::nothrow) Stream);
        if (!stream) return;
        tracking.store(true,std::memory_order_relaxed);
        input=stream->history.Begin(epoch,tick);
        if (input) input->hints=hint_mode!=0;
        previous=stream->history.Read();
        active=this;
    }
    Frame(const Frame&)=delete;
    bool Hints() const noexcept { return hint_mode!=0; }
    // Only touch cache lines here. Birth loads and token issuance must
    // remain in draw order, including when a later record shares a bucket.
    void Prefetch(const void* record) noexcept {
        const auto bucket=Identity::Index(record);
        _mm_prefetch(reinterpret_cast<const char*>(&births[bucket]),_MM_HINT_T0);
        _mm_prefetch(reinterpret_cast<const char*>(&stream->ids.entries[bucket]),_MM_HINT_T0);
        if (previous) previous->Prefetch_Hint(bucket);
        ++prefetched;
    }
    void Sample(std::uintptr_t scene,const void* system,const void* record,float* position,float alpha,bool cut,Quad* quad=nullptr) noexcept {
        ++draws;
        const auto bucket=Identity::Index(record);
        const auto birth=births[bucket].load(std::memory_order_relaxed);
        const auto token=stream->ids.Get(record,scene,system,birth);
        if (input) input->Append(token,{{position[0],position[1],position[2]}},bucket);
        if (quad) quad->identity=token;
        if (!cut && previous && token) {
            ++lookups;
            const Point* p;
            if (index_mode) {
                skipped+=token>previous->largest;
                if (hint_mode) {
                    bool hit=false;
                    p=previous->Find_Hinted(token,bucket,hit);
                    ++hints;
                    hint_hits+=hit;
                } else p=previous->Find<true>(token);
                // Compare the exact selected sample, including null and
                // ambiguous results, before blending or writing any quad.
                if (index_mode==2 || hint_mode==2) {
                    if (p!=previous->Find(token)) {
                        std::fprintf(stderr,"Fork effect index mismatch sync=%u ordinal=%u\n",tick,draws);
                        std::fflush(stderr);
                        std::abort();
                    }
                    verified+=index_mode==2;
                    hint_checks+=hint_mode==2;
                }
            } else p=previous->Find(token);
            if (p) {
                ++matches;
                if (quad) quad->previous=*p;
                else changed+=p->Blend(position,alpha);
            }
        }
    }
    ~Frame() {
        const bool valid=active==this;
        active=version==serial ? outer : nullptr;
        if (!valid || !stream || exceptions!=std::uncaught_exceptions()) return;
        const unsigned count=input ? input->count : 0;
        const unsigned dropped=input ? input->overflow : 0;
        const bool submitted=stream->history.Finish();
        if (!draws && !previous) return;
        const auto work=previous ? std::chrono::duration_cast<std::chrono::nanoseconds>(
            previous->end-previous->start).count() : 0;
        std::fprintf(stderr,"Fork effect history sync=%u draws=%u matched=%u changed=%u captured=%u overflow=%u submitted=%u previous=%u work=%lld lookups=%u skipped=%u verified=%u hints=%u hint_hits=%u hint_checks=%u prefetched=%u\n",
            tick,draws,matches,changed,count,dropped,unsigned(submitted),unsigned(previous!=nullptr),static_cast<long long>(work),lookups,skipped,verified,
            hints,hint_hits,hint_checks,prefetched);
    }
};
inline void Reset() noexcept {
    ++serial;
    active=nullptr;
    if (stream) stream->history.Reset();
    stream.reset();
}
}
