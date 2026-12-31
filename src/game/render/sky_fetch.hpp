#pragma once
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace engine::graphics::frames::sky_fetch {
// A write is indexed only while its command owns both the buffer and
// the source allocation. Order is the tape's logical command position.
// A later DISCARD shadows the entire prior allocation, not just its bytes.
struct Managed {
    const void *quad=nullptr,*screen=nullptr,*layout=nullptr;
    bool operator==(const Managed&) const noexcept=default;
};
struct Upload {
    const void* buffer;
    const std::byte* source;
    unsigned order,begin,end;
    bool discard,index;
};
struct Catalogue {
    static constexpr unsigned limit=32;
    Managed managed{};
    Upload writes[limit]{};
    unsigned count=0;
    bool invalid=false;

    unsigned Add(const void* buffer,const void* source,unsigned order,unsigned offset,
                 unsigned bytes,DWORD flags,bool index) noexcept {
        const bool discard=flags==D3DLOCK_DISCARD;
        if (invalid || count==limit || !buffer || !source || !bytes || bytes>UINT32_MAX-offset ||
            !order || (count && order<=writes[count-1].order) ||
            buffer==managed.quad || buffer==managed.screen ||
            (!discard && flags!=D3DLOCK_NOOVERWRITE) || (index && ((offset|bytes)&1))) {
            invalid=true;
            return 0;
        }
        for (unsigned j=count;j;--j) {
            const auto& old=writes[j-1];
            if (old.buffer!=buffer) continue;
            if (old.index!=index || (!discard && offset<old.end)) {
                invalid=true;
                return 0;
            }
            break;
        }
        writes[count]={buffer,static_cast<const std::byte*>(source),order,offset,offset+bytes,discard,index};
        return ++count;
    }
    const std::byte* Find(unsigned visible,const void* buffer,bool index,
                          std::uint64_t offset,std::uint64_t bytes) const noexcept {
        if (invalid || visible>count || !bytes) return nullptr;
        while (visible) {
            const auto& w=writes[--visible];
            if (buffer!=w.buffer) continue;
            if (index!=w.index) return nullptr;
            if (offset>=w.begin && offset<w.end && bytes<=w.end-offset)
                return w.source+(offset-w.begin);
            if (w.discard) break;
        }
        return nullptr;
    }
};

// Numeric worker output. A draw can issue only after the exact prefix of
// owned uploads has successfully unlocked. No callbacks or engine handles.
struct Draw {
    D3DPRIMITIVETYPE type;
    int base;
    unsigned low,vertices,start,count,uploads;
    bool indexed;
    HRESULT Submit(IDirect3DDevice9* d,unsigned completed) const noexcept {
        if (completed!=uploads) return D3DERR_INVALIDCALL;
        return indexed ? d->DrawIndexedPrimitive(type,base,low,vertices,start,count)
                       : d->DrawPrimitive(type,start,count);
    }
};

struct Cursor {
    enum Error : unsigned { None, Uploads, Binding, Topology, VertexRange, IndexRange, IndexValue, Layout };
    const Catalogue& page;
    unsigned visible=0,meshes=0,order=0;
    const void *stream=nullptr,*indices=nullptr,*layout=nullptr;
    unsigned offset=0,stride=0,format=0;
    unsigned dynamic=0,screen=0,quads=0,indexed=0;
    Error error=None;
    void Begin(unsigned mesh_count) noexcept {
        if (mesh_count!=meshes) {
            stream=indices=layout=nullptr;
            offset=stride=format=0;
            meshes=mesh_count;
        }
    }
    static std::uint64_t Elements(D3DPRIMITIVETYPE type,std::uint64_t n) noexcept {
        if (!n) return 0;
        switch (type) {
        case D3DPT_POINTLIST: return n;
        case D3DPT_LINELIST: return n*2;
        case D3DPT_LINESTRIP: return n+1;
        case D3DPT_TRIANGLELIST: return n*3;
        case D3DPT_TRIANGLESTRIP: case D3DPT_TRIANGLEFAN: return n+2;
        default: return 0;
        }
    }
    Error Check(Draw& call,unsigned position) noexcept {
        if (page.invalid || position<=order) return Uploads;
        order=position;
        while (visible<page.count && page.writes[visible].order<order) ++visible;
        if (visible<page.count && page.writes[visible].order==order) return Uploads;
        call.uploads=visible;
        const auto n=Elements(call.type,call.count);
        if (!n || n>UINT32_MAX || (call.indexed && call.type==D3DPT_POINTLIST)) return Topology;
        if (!stream || (call.indexed && !indices)) return Binding;
        if (stream==page.managed.screen) {
            if (call.indexed || offset || stride!=8 || !layout || layout!=page.managed.layout ||
                call.type!=D3DPT_TRIANGLESTRIP || call.start || call.count!=2) return Layout;
            ++screen;
            return None;
        }
        if (!((stride==24 && format==0x142) || (stride==36 && format==0x152))) return Layout;
        const auto first=call.indexed ? std::int64_t(call.base)+call.low : std::int64_t(call.start);
        const auto vertices=call.indexed ? call.vertices : n;
        if (first<0 || !vertices || !page.Find(visible,stream,false,offset+std::uint64_t(first)*stride,
                                               vertices*stride)) return VertexRange;
        if (call.indexed) {
            if (indices==page.managed.quad) {
                if (call.type!=D3DPT_TRIANGLELIST || call.start || call.low || (call.count&1) ||
                    call.count>32768 || vertices<2ull*call.count) return IndexRange;
                ++quads;
            } else {
                const auto* src=page.Find(visible,indices,true,2ull*call.start,2*n);
                if (!src || n>65535 || call.low>65535 || vertices>65536-call.low) return IndexRange;
                for (unsigned j=0;j<n;++j) {
                    std::uint16_t value;
                    std::memcpy(&value,src+j*2,sizeof value);
                    if (value<call.low || value-call.low>=vertices) return IndexValue;
                }
                ++indexed;
            }
        }
        ++dynamic;
        return None;
    }
};
}
