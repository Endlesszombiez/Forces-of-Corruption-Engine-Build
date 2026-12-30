#pragma once
#include "instance_parameters.hpp"
#include <d3d9.h>
#include <wrl/client.h>
#include <cstring>

namespace engine::graphics::materials {
// ACT-only D3DX handles. The device command stream takes its own COM
// references and numeric copies at the normal effect state manager boundary.
template<class Resource>
struct Record {
    void* handle;
    unsigned hash,bytes;
    std::byte data[16];
    Microsoft::WRL::ComPtr<Resource> resource;
};
enum class Failure { None, Range, Unknown, Texture, Capacity };

using Value=Record<IDirect3DBaseTexture9>;
template<unsigned Capacity,class Resource=IDirect3DBaseTexture9>
class Values {
    Record<Resource> records[Capacity];
    unsigned used=0;
public:
    Values()=default;
    Values(const Values&)=delete;
    ~Values() { Clear(); }
    unsigned Size() const noexcept { return used; }
    Record<Resource>* At(unsigned start) noexcept { return records+start; }
    void Clear() noexcept { while (used) records[--used].resource.Reset(); }

    template<class Resolve>
    Failure Copy(const game_stl::Vector<Instance_Parameter*>& parameters, Resolve resolve) noexcept {
        const auto first=reinterpret_cast<std::uintptr_t>(parameters.First);
        const auto last=reinterpret_cast<std::uintptr_t>(parameters.Last);
        const auto end=reinterpret_cast<std::uintptr_t>(parameters.End);
        const auto n=(last-first)/sizeof(void*);
        if ((!first && end) || first>last || last>end || (first|last|end)%alignof(void*) || n>256)
            return Failure::Range;
        if (n>Capacity-used) return Failure::Capacity;
        unsigned next=used;
        const auto reject=[&](Failure reason) {
            while (next>used) records[--next].resource.Reset();
            return reason;
        };
        constexpr unsigned widths[]={4,8,12,16,0,4};
        static const auto* const base=Instance_Parameter_Table(Instance_Parameter_Kind::Float);
        for (auto p=parameters.First;p!=parameters.Last;++p) {
            if (!*p) return reject(Failure::Unknown);
            const auto offset=reinterpret_cast<std::uintptr_t>((*p)->Methods)-reinterpret_cast<std::uintptr_t>(base);
            if (offset>=6*sizeof(*base) || offset%sizeof(*base)) return reject(Failure::Unknown);
            const unsigned bytes=widths[offset/sizeof(*base)];
            auto& v=records[next++];
            v.hash=(*p)->Hash;
            v.handle=(*p)->Handle;
            v.bytes=bytes;
            if (bytes) std::memcpy(v.data,reinterpret_cast<const std::byte*>(*p)+0x18,bytes);
            else {
                auto* wrapper=reinterpret_cast<const Instance_Texture_Parameter*>(*p)->Texture;
                Resource* resource=nullptr;
                if (wrapper && !resolve(wrapper,resource)) return reject(Failure::Texture);
                v.resource=resource;
            }
        }
        used=next;
        return Failure::None;
    }
};

// Within one open effect pass only. Compare the complete ordered write
// sequence, including duplicate handles, texture identities and float bits.
// The caller must have successfully applied it to this effect generation.
template<class Resource>
bool Same(const Record<Resource>* a,const Record<Resource>* b,unsigned count) noexcept {
    for (unsigned i=0;i<count;++i) {
        if (!a[i].handle || a[i].handle!=b[i].handle || a[i].bytes!=b[i].bytes ||
            a[i].hash!=b[i].hash) return false;
        if (a[i].bytes) {
            if (a[i].bytes>sizeof a[i].data || std::memcmp(a[i].data,b[i].data,a[i].bytes)) return false;
        } else if (a[i].resource.Get()!=b[i].resource.Get()) return false;
    }
    return true;
}

template<class Resource,class Lookup,class Numeric,class Texture>
void Apply(Record<Resource>* first,unsigned count,bool refresh,Lookup lookup,Numeric numeric,Texture texture) {
    if (refresh) for (unsigned i=0;i<count;++i) first[i].handle=lookup(first[i].hash);
    for (unsigned i=0;i<count;++i) {
        const auto& v=first[i];
        if (v.bytes) numeric(v.handle,v.data,v.bytes);
        else texture(v.handle,v.resource.Get());
    }
}
}
