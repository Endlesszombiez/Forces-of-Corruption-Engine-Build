#pragma once
#include "instance_parameters.hpp"
#include <d3d9.h>
#include <wrl/client.h>
#include <cstring>
#include <memory>
#include <new>
#include <type_traits>

namespace engine::graphics::materials {
// Only these descriptors cross views. Handles are always captured from
// the current instance and refreshed in separate, ACT-owned storage.
template<class Resource>
struct Record {
    unsigned hash;
    unsigned char kind,bytes;
    std::byte data[16];
    Microsoft::WRL::ComPtr<Resource> resource;
};
enum class Failure { None, Range, Unknown, Texture, Capacity, Miss, Mismatch };

struct Inputs {
    Instance_Parameter* const* first=nullptr;
    unsigned count=0;
    Inputs()=default;
    Inputs(const game_stl::Vector<Instance_Parameter*>& parameters) noexcept : first(parameters.First) {
        const auto begin=reinterpret_cast<std::uintptr_t>(first);
        const auto last=reinterpret_cast<std::uintptr_t>(parameters.Last);
        const auto end=reinterpret_cast<std::uintptr_t>(parameters.End);
        const auto n=(last-begin)/sizeof(void*);
        count=(!begin && end) || begin>last || last>end || (begin|last|end)%alignof(void*) || n>256
            ? UINT32_MAX : unsigned(n);
    }
};

template<class Resource>
struct Binding {
    const Record<Resource>* first;
    void** handles;
    unsigned count;
};

template<unsigned Capacity,class Resource=IDirect3DBaseTexture9>
class Values {
    Record<Resource> records[Capacity];
    unsigned used=0;
    // Both paths recognize the exact native table and resolve wrappers.
    // Verify never takes an extra texture reference or writes a descriptor.
    template<bool Verify,class Row,class Resolve>
    static Failure Transfer(Row* rows,Inputs list,Resolve resolve,void** handles) noexcept {
        constexpr unsigned char widths[]={4,8,12,16,0,4};
        static const auto* const base=Instance_Parameter_Table(Instance_Parameter_Kind::Float);
        for (unsigned i=0;i<list.count;++i) {
            const auto* p=list.first[i];
            if (!p) return Failure::Unknown;
            const auto offset=reinterpret_cast<std::uintptr_t>(p->Methods)-reinterpret_cast<std::uintptr_t>(base);
            if (offset>=6*sizeof(*base) || offset%sizeof(*base)) return Failure::Unknown;
            const auto kind=static_cast<unsigned char>(offset/sizeof(*base));
            const auto bytes=widths[kind];
            auto& v=rows[i];
            if constexpr (Verify) {
                if (v.hash!=p->Hash || v.kind!=kind || v.bytes!=bytes) return Failure::Mismatch;
            } else {
                v.hash=p->Hash;
                v.kind=kind;
                v.bytes=bytes;
            }
            if (bytes) {
                auto* data=reinterpret_cast<const std::byte*>(p)+sizeof(Instance_Parameter);
                if constexpr (Verify) {
                    if (std::memcmp(v.data,data,bytes)) return Failure::Mismatch;
                } else std::memcpy(v.data,data,bytes);
            } else {
                auto* wrapper=reinterpret_cast<const Instance_Texture_Parameter*>(p)->Texture;
                Resource* resource=nullptr;
                if (wrapper && !resolve(wrapper,resource)) return Failure::Texture;
                if constexpr (Verify) {
                    if (v.resource.Get()!=resource) return Failure::Mismatch;
                } else v.resource=resource;
            }
            handles[i]=p->Handle;
        }
        return Failure::None;
    }
public:
    Values()=default;
    Values(const Values&)=delete;
    unsigned Size() const noexcept { return used; }
    const Record<Resource>* At(unsigned start) const noexcept { return records+start; }
    void Clear() noexcept { while (used) records[--used].resource.Reset(); }

    template<class Resolve>
    Failure Copy(Inputs list,Resolve resolve,void** handles) noexcept {
        if (list.count>256) return Failure::Range;
        if (list.count>Capacity-used) return Failure::Capacity;
        const auto result=Transfer<false>(records+used,list,resolve,handles);
        if (result==Failure::None) used+=list.count;
        else for (unsigned i=0;i<list.count;++i) records[used+i].resource.Reset();
        return result;
    }
    template<class Resolve>
    Failure Match(unsigned start,Inputs list,Resolve resolve,void** handles) const noexcept {
        if (list.count>256 || start>used || list.count>used-start) return Failure::Range;
        return Transfer<true>(records+start,list,resolve,handles);
    }
};

// The tag is a lookup hint only. A collision or recycled object address
// cannot substitute old handles, old shaders or a different write sequence.
template<unsigned Capacity,unsigned Slots,class Resource=IDirect3DBaseTexture9>
class Page {
    static_assert(Slots && !(Slots&(Slots-1)));
    struct Entry { unsigned tag,generation,start,count; };
    Entry entries[Slots]{};
    Values<Capacity,Resource> values;
public:
    // Default-initialize records (the ComPtr members start null), avoiding
    // zero-filling the full numeric payload on every offered view.
    Page() noexcept {}
    unsigned Size() const noexcept { return values.Size(); }
    // Different interface addresses can still name one texture. Hold the
    // canonical identity through the scan and fail closed on ambiguous QI.
    bool Excludes_Texture(IUnknown* target) const noexcept {
        Microsoft::WRL::ComPtr<IUnknown> identity;
        if (!target || target->QueryInterface(IID_PPV_ARGS(&identity))!=S_OK || !identity) return false;
        for (unsigned i=0;i<values.Size();++i) {
            const auto& row=*values.At(i);
            if (row.bytes || !row.resource) continue;
            Microsoft::WRL::ComPtr<IUnknown> bound;
            if (row.resource->QueryInterface(IID_PPV_ARGS(&bound))!=S_OK || !bound ||
                identity.Get()==bound.Get()) return false;
        }
        return true;
    }
    template<class Resolve>
    Failure Add(unsigned tag,unsigned generation,Inputs list,Resolve resolve,Binding<Resource>& out,
                unsigned* slot=nullptr) noexcept {
        if (slot) *slot=0;
        if (!list.count || list.count>256) return Failure::Range;
        for (unsigned i=0;i<8;++i) {
            auto& e=entries[(tag+i)&(Slots-1)];
            if (e.count) continue;
            const auto start=values.Size();
            const auto result=values.Copy(list,resolve,out.handles);
            if (result!=Failure::None) return result;
            e={tag,generation,start,list.count};
            if (slot) *slot=unsigned(&e-entries)+1;
            out.first=values.At(start);
            out.count=list.count;
            return Failure::None;
        }
        return Failure::Capacity;
    }
    template<class Resolve>
    Failure At(unsigned slot,unsigned tag,unsigned generation,Inputs list,Resolve resolve,Binding<Resource>& out) const noexcept {
        if (!slot || slot>Slots || !list.count || list.count>256) return Failure::Range;
        const auto& e=entries[slot-1];
        if (e.tag!=tag || e.generation!=generation || e.count!=list.count) return Failure::Mismatch;
        const auto result=values.Match(e.start,list,resolve,out.handles);
        if (result!=Failure::None) return result;
        out.first=values.At(e.start);
        out.count=e.count;
        return Failure::None;
    }
    template<class Resolve>
    Failure Find(unsigned tag,unsigned generation,Inputs list,Resolve resolve,Binding<Resource>& out,
                 unsigned* slot=nullptr) const noexcept {
        if (slot) *slot=0;
        if (!list.count || list.count>256) return Failure::Range;
        for (unsigned i=0;i<8;++i) {
            const auto& e=entries[(tag+i)&(Slots-1)];
            if (!e.count) break;
            if (e.tag!=tag) continue;
            const auto index=unsigned(&e-entries)+1;
            const auto result=At(index,tag,generation,list,resolve,out);
            if (slot && result==Failure::None) *slot=index;
            return result;
        }
        return Failure::Miss;
    }
};

// The tape keeps a type-erased shared owner. Store the shape with the
// allocation itself: a translated camera may lack the paid catalogue that
// was attached to the source. No growth can invalidate a prior binding.
template<class Resource=IDirect3DBaseTexture9>
class Supplement {
    using Small=Page<64,32,Resource>;
    using Large=Page<8192,2048,Resource>;
    struct Header { const bool compact_shape; };
    template<class T> struct Block : Header {
        T page;
        Block() noexcept : Header{std::is_same_v<T,Small>} {}
    };
    struct Compact final : Block<Small> {
        std::unique_ptr<Large> extra;
    };
    std::shared_ptr<Header> owner;
    bool writable=false;
public:
    explicit operator bool() const noexcept { return bool(owner); }
    const void* Identity() const noexcept { return owner.get(); }
    void Reset() noexcept { writable=false; owner.reset(); }
    void Create(std::shared_ptr<void>& destination,bool paid) {
        if (paid) owner=std::make_shared<Compact>();
        else owner=std::make_shared<Block<Large>>();
        writable=true;
        destination=owner;
    }
    void Read(const std::shared_ptr<void>& source) noexcept {
        writable=false;
        owner=std::static_pointer_cast<Header>(source);
    }
    std::size_t Bytes() const noexcept {
        if (!owner) return 0;
        if (!owner->compact_shape) return sizeof(Block<Large>);
        const auto& compact=static_cast<const Compact&>(*owner);
        return sizeof(Compact)+(compact.extra ? sizeof(Large) : 0u);
    }
    unsigned Size() const noexcept {
        if (!owner) return 0;
        if (!owner->compact_shape) return static_cast<const Block<Large>&>(*owner).page.Size();
        const auto& compact=static_cast<const Compact&>(*owner);
        return compact.page.Size()+(compact.extra ? compact.extra->Size() : 0u);
    }
    template<class Resolve>
    Failure Add(unsigned tag,unsigned generation,Inputs list,Resolve resolve,Binding<Resource>& out,
                unsigned& allocation) noexcept {
        if (!owner || !writable) return Failure::Capacity;
        if (!owner->compact_shape) return static_cast<Block<Large>&>(*owner).page.Add(tag,generation,list,resolve,out);
        auto& compact=static_cast<Compact&>(*owner);
        if (!compact.extra) {
            const auto status=compact.page.Add(tag,generation,list,resolve,out);
            if (status!=Failure::Capacity || allocation) return status;
            // Bindings already point into the first block. Never move its
            // records or reacquire their textures when a list spills.
            compact.extra.reset(new(std::nothrow) Large);
            if (!compact.extra) { ++allocation; return Failure::Capacity; }
        }
        return compact.extra->Add(tag,generation,list,resolve,out);
    }
    template<class Resolve>
    Failure Find(unsigned tag,unsigned generation,Inputs list,Resolve resolve,Binding<Resource>& out) const noexcept {
        if (!owner) return Failure::Miss;
        if (!owner->compact_shape) return static_cast<const Block<Large>&>(*owner).page.Find(tag,generation,list,resolve,out);
        const auto& compact=static_cast<const Compact&>(*owner);
        const auto first=compact.page.Find(tag,generation,list,resolve,out);
        if (first==Failure::None || !compact.extra) return first;
        const auto second=compact.extra->Find(tag,generation,list,resolve,out);
        return second==Failure::Miss ? first : second;
    }
};

// Within one open effect pass only. Compare the complete ordered write
// sequence, including duplicate handles, texture identities and float bits.
// The caller must have successfully applied it to this effect generation.
template<class Resource>
bool Same(const Binding<Resource>& left,const Binding<Resource>& right) noexcept {
    if (left.count!=right.count) return false;
    const auto* a=left.first;
    const auto* b=right.first;
    const auto count=left.count;
    for (unsigned i=0;i<count;++i) {
        if (!left.handles[i] || left.handles[i]!=right.handles[i] || a[i].kind!=b[i].kind ||
            a[i].bytes!=b[i].bytes ||
            a[i].hash!=b[i].hash) return false;
        if (a[i].bytes) {
            if (a[i].bytes>sizeof a[i].data || std::memcmp(a[i].data,b[i].data,a[i].bytes)) return false;
        } else if (a[i].resource.Get()!=b[i].resource.Get()) return false;
    }
    return true;
}

template<class Resource,class Lookup,class Numeric,class Texture>
void Apply(const Binding<Resource>& binding,bool refresh,Lookup lookup,Numeric numeric,Texture texture) {
    const auto [first,handles,count]=binding;
    if (refresh) for (unsigned i=0;i<count;++i) handles[i]=lookup(first[i].hash);
    for (unsigned i=0;i<count;++i) {
        const auto& v=first[i];
        if (v.bytes) numeric(handles[i],v.data,v.bytes);
        else texture(handles[i],v.resource.Get());
    }
}
}
