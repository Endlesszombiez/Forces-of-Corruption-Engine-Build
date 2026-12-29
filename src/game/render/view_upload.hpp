#pragma once
#include "frame_tape.hpp"
#include "quad_snapshot.hpp"

namespace engine::graphics::frames::view_upload {
// The source tape owns the payload (arena bytes or an adopted allocation)
// and its original run table. This index never owns a staging pointer or
// a device resource. The destination slot pins the source through retirement.
struct Index {
    struct Entry {
        const void* payload;
        effects::Batch batch;
        unsigned bytes,styles;
    };
    static constexpr unsigned capacity=128;
    static_assert(capacity==sizeof(Tape::Borrowed_Geometry::seen)*8);
    Entry entries[capacity];

    static unsigned Bucket(const void* payload,unsigned bytes,unsigned runs) noexcept {
        // A few unaligned samples only select a bucket. Even a collision
        // must pass full byte, run and style comparisons before sharing.
        const auto* data=static_cast<const std::byte*>(payload);
        unsigned key=bytes*16777619u+runs;
        if (bytes>=4) {
            for (unsigned offset : {0u,(bytes-4)/2,bytes-4}) {
                unsigned word;
                std::memcpy(&word,data+offset,4);
                key=(key^word)*16777619u;
            }
        }
        return (key^(key>>16))&(capacity-1);
    }
    static bool Same(const Entry& old,const void* payload,unsigned bytes,
                     effects::Batch batch,unsigned styles,unsigned& quads) noexcept {
        if (old.bytes!=bytes || old.batch.count!=batch.count || old.styles!=styles ||
            batch.count>effects::Ranges::limit || styles>effects::Ranges::capacity) return false;
        if (styles && (!old.batch.styles || !batch.styles ||
            std::memcmp(old.batch.styles,batch.styles,styles*sizeof(effects::Style)))) return false;
        if (batch.count && (!old.batch.runs || !batch.runs)) return false;
        unsigned end=0;
        for (unsigned i=0;i<batch.count;++i) {
            const auto& a=old.batch.runs[i];
            const auto& b=batch.runs[i];
            if (a.begin!=b.begin || a.end!=b.end || a.material!=b.material || a.epoch!=b.epoch ||
                !b.epoch || b.material>styles || b.begin<end || b.end<=b.begin || b.end>bytes ||
                (b.end-b.begin)%sizeof(effects::Quad) || !(a.alpha>=0 && a.alpha<=1 && b.alpha>=0 && b.alpha<=1))
                return false;
            quads+=(b.end-b.begin)/unsigned(sizeof(effects::Quad));
            end=b.end;
        }
        return !std::memcmp(old.payload,payload,bytes);
    }

    // Called only after the regular upload command has taken ownership.
    static void Offer(Tape& tape,const void* payload,unsigned bytes,effects::Batch batch,unsigned styles) noexcept {
        if (!tape.offer || tape.view_source || tape.source || !payload || !bytes) return;
        if (!tape.upload_index) tape.upload_index=tape.Optional<Index>();
        auto* index=static_cast<Index*>(tape.upload_index);
        if (!index) return;
        const auto bucket=Bucket(payload,bytes,batch.count);
        for (unsigned i=0;i<4;++i) {
            auto& entry=index->entries[(bucket+i)&(capacity-1)];
            if (!entry.payload) {
                entry={payload,batch,bytes,styles};
                return;
            }
        }
    }

    // The fresh view has already chosen its visibility, destination range,
    // lock mode and sort order. Its own run table supplies each new alpha.
    // Do not use Record's inline fallback with a borrowed source pointer.
    template<class Push>
    static bool Share(Tape& tape,const void* payload,unsigned bytes,const effects::Ranges* ranges,
                      Push&& push) noexcept {
        const auto* source=tape.view_source;
        if (!tape.view_open || !source || source==&tape || source->source || source->view_source ||
            source->frame!=tape.frame || source->generation!=tape.generation ||
            !source->upload_index || !payload || !bytes || bytes>UINT32_MAX-tape.borrowed.bytes) return false;
        const auto* index=static_cast<const Index*>(source->upload_index);
        const auto batch=ranges ? ranges->View() : effects::Batch{};
        const auto styles=ranges ? ranges->used : 0u;
        const auto bucket=Bucket(payload,bytes,batch.count);
        for (unsigned i=0;i<4;++i) {
            const auto slot=(bucket+i)&(capacity-1);
            const auto& old=index->entries[slot];
            if (!old.payload) break;
            unsigned quads=0;
            if (!Same(old,payload,bytes,batch,styles,quads)) continue;
            const auto before=tape.used;
            effects::Batch fresh{};
            if (batch.count) {
                auto* storage=tape.Space(ranges->Bytes());
                if (!storage) return false;
                fresh=ranges->Freeze(storage);
            }
            if (push(old.payload,fresh)) {
                tape.borrowed.Record(slot,bytes,quads);
                return true;
            }
            tape.used=before; // Push reserves before moving the closure.
            return false;
        }
        return false;
    }
};
static_assert(sizeof(Index)<=6144);

template<class Buffer>
HRESULT Replay(Buffer* buffer,UINT offset,UINT bytes,DWORD flags,const void* source,
               effects::Batch batch,Tape::Result* result,bool shared=false) noexcept {
    void* target=nullptr;
    const auto status=buffer->Lock(offset,bytes,&target,flags);
    if (FAILED(status)) return status;
    effects::Expanded expanded;
    if (target) {
        if (batch.count) expanded=effects::Expand(target,source,bytes,batch,sample_alpha);
        else std::memcpy(target,source,bytes);
    }
    const auto unlocked=buffer->Unlock();
    if (!target) return D3DERR_INVALIDCALL;
    if (result && SUCCEEDED(unlocked)) {
        auto& stats=Results(*result);
        stats.quads+=expanded.quads;
        stats.interpolated+=expanded.moved;
        stats.billboards+=expanded.billboards;
        stats.retimed_quads+=expanded.retimed;
        if (shared) {
            ++stats.shared_uploads;
            stats.shared_bytes+=bytes;
            stats.shared_quads+=expanded.quads;
        }
    }
    return unlocked;
}
}
