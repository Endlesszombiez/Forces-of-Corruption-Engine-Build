#pragma once
#include <cstdint>
#include <memory>
#include <cstdio>
#include <cstdlib>

namespace engine::simulation {
// A view of the registry's full list (+0x38), never the update list.
// Each handle names one occurrence, so duplicate members keep their order.
// Handle resolution and all address access are confined to the owner.
template<unsigned Capacity=65536, unsigned Buckets=16384>
class Type_Index {
    static_assert(Buckets && !(Buckets&(Buckets-1)));
    struct Row {void* object; const void* type; unsigned next;};
    struct Bucket {std::uint64_t generation; unsigned head,tail;};
    Row rows[Capacity];
    Bucket buckets[Buckets]{};
    unsigned size=0;
    std::uint64_t generation=0;
    const void* list=nullptr;
    bool open=false;
    static unsigned Hash(const void* type) noexcept {
        auto x=reinterpret_cast<std::uintptr_t>(type)>>4;
        return unsigned(x^(x>>13)^(x>>29))&(Buckets-1);
    }
public:
    struct Handle {std::uint64_t generation;unsigned slot;};
    bool Valid(const void* key) const noexcept {return list==key && key && !open;}
    void Invalidate() noexcept {list=nullptr;open=false;size=0;}
    void Invalidate(const void* key) noexcept {if (list==key) Invalidate();}
    bool Start(const void* key) noexcept {
        Invalidate();
        if (!key || generation==~std::uint64_t{}) return false;
        ++generation;
        list=key;
        size=0;
        open=true;
        return true;
    }
    bool Append(void* object,const void* type) noexcept {
        if (!open || size==Capacity) {Invalidate();return false;}
        const auto index=size++;
        rows[index]={object,type,Capacity};
        auto& bucket=buckets[Hash(type)];
        if (bucket.generation!=generation) bucket={generation,index,index};
        else {rows[bucket.tail].next=index;bucket.tail=index;}
        return true;
    }
    void Publish() noexcept {open=false;}
    unsigned Size() const noexcept {return size;}
    void* Resolve(Handle id) const noexcept {
        return list && !open && id.generation==generation && id.slot<size ? rows[id.slot].object : nullptr;
    }
    template<class Append>
    bool Select(const void* key,const void* type,Append append) const {
        if (!Valid(key)) return false;
        const auto& bucket=buckets[Hash(type)];
        if (bucket.generation!=generation) return true;
        const auto stamp=generation;
        for (unsigned i=bucket.head;i<size;i=rows[i].next) {
            if (rows[i].type!=type) continue;
            append(Handle{stamp,i});
            if (stamp!=generation || !Valid(key)) return false;
        }
        return true;
    }
};

struct Registry_Work {
    Type_Index<> index;
    bool verify=false;
    unsigned queries=0, hits=0, fallback=0;
    std::uint64_t avoided=0, returned=0;
};
inline thread_local Registry_Work* current_registry=nullptr;

// Only the update owner may query or mutate this list. A nested update
// invalidates the outer view even if its own indexing policy is disabled.
class Registry_Phase {
    Registry_Work* outer=current_registry;
    unsigned sync;
public:
    Registry_Phase(Registry_Work* work,unsigned tick) noexcept : sync(tick) {
        if (outer) outer->index.Invalidate();
        current_registry=work;
    }
    Registry_Phase(const Registry_Phase&)=delete;
    ~Registry_Phase() {
        if (auto* work=current_registry) {
            work->index.Invalidate();
            if (work->queries || work->fallback) {
                std::fprintf(stderr,
                    "Fork type index sync=%u queries=%u reused=%u avoided=%llu returned=%llu checked=%u fallback=%u\n",
                    sync,work->queries,work->hits,work->avoided,work->returned,
                    work->verify ? work->queries : 0,work->fallback);
                work->queries=work->hits=work->fallback=0;
                work->avoided=work->returned=0;
            }
        }
        current_registry=outer;
    }
};
inline void Membership_Changed(const void* list) noexcept {
    if (current_registry) current_registry->index.Invalidate(list);
}
inline void Object_Type_Changed() noexcept {
    if (current_registry) current_registry->index.Invalidate();
}
}
