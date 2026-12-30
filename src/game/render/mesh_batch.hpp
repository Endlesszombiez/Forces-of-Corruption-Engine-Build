#pragma once
#include "mesh_render.hpp"
#include "motion_samples.hpp"
#include <cstdio>
#include <memory>
#include <new>

namespace engine::graphics::mesh_batch {
// This is an ACT index into immutable payloads. No instance, effect,
// callback or shader handle is retained. A tag collision can only request
// an extra exact comparison at the seal after both collections.
struct Slots {
    std::uint16_t geometry=0,material=0;
};
class Index {
    struct Row {
        unsigned tag,birth;
        std::uint16_t ordinal,count;
        Slots slots;
    };
    static constexpr unsigned capacity=8192;
    Row rows[capacity]{};
    static unsigned Tag(const void* matrix) noexcept {
        return unsigned(((reinterpret_cast<std::uintptr_t>(matrix)>>3)*11400714819323198485ull)>>32);
    }
    static unsigned Birth(const void* matrix) noexcept {
        return motion::generations[motion::Index(matrix)].load(std::memory_order_relaxed);
    }
public:
    bool Add(const void* matrix,unsigned ordinal,unsigned count,Slots slots) noexcept {
        if (!matrix || !slots.geometry || ordinal>=count || count>512) return false;
        const auto tag=Tag(matrix);
        for (unsigned i=0;i<16;++i) {
            auto& row=rows[(tag+ordinal+i)&(capacity-1)];
            if (!row.count) {
                row={tag,Birth(matrix),std::uint16_t(ordinal),std::uint16_t(count),slots};
                return true;
            }
        }
        return false;
    }
    Slots Find(const void* matrix,unsigned ordinal,unsigned count) const noexcept {
        if (!matrix || ordinal>=count || count>512) return {};
        const auto tag=Tag(matrix);
        for (unsigned i=0;i<16;++i) {
            const auto& row=rows[(tag+ordinal+i)&(capacity-1)];
            if (!row.count) break;
            if (row.tag==tag && row.ordinal==ordinal && row.count==count && row.birth==Birth(matrix))
                return row.slots;
        }
        return {};
    }
};

// Native sorted lists retain task addresses and the native deleting
// destructor until Clear_Render_Tasks. Never put these rows in the tape,
// which may have flushed and retired before that cleanup takes place.
class Arena {
    static constexpr unsigned capacity=2048;
    struct Storage {
        alignas(16) Mesh_Render_Task tasks[capacity];
        Slots hints[capacity];
    };
    static inline thread_local std::unique_ptr<Storage> spare;
    static inline thread_local Arena* current=nullptr;
    Arena* outer=nullptr;
    const void* context=nullptr;
    unsigned long long serial=0;
    std::shared_ptr<const Index> index;
    std::unique_ptr<Storage> storage;
    unsigned issued=0,retired=0,overflow=0,unmatched=0;
    unsigned Position(const void* task) const noexcept {
        const auto offset=reinterpret_cast<std::uintptr_t>(task)-reinterpret_cast<std::uintptr_t>(storage->tasks);
        if (offset>=issued*sizeof(Mesh_Render_Task) || offset%sizeof(Mesh_Render_Task)) return capacity;
        return unsigned(offset/sizeof(Mesh_Render_Task));
    }
public:
    Arena()=default;
    Arena(const Arena&)=delete;
    void Begin(const void* owner,unsigned long long id,const std::shared_ptr<Index>& hints) noexcept {
        if (!owner || !id || !hints || context || current) return;
        storage=std::move(spare);
        if (!storage) storage.reset(new(std::nothrow) Storage);
        if (!storage) {
            std::fprintf(stderr,"Fork mesh arena unavailable serial=%llu reason=allocation\n",id);
            return;
        }
        context=owner;
        serial=id;
        index=hints;
        outer=current;
        current=this;
    }
    static void* Allocate(const void* owner,const void* matrix,unsigned ordinal,unsigned count,bool primary) noexcept {
        auto* a=current;
        if (!a || a->context!=owner) return nullptr;
        if (a->issued==capacity) { ++a->overflow; return nullptr; }
        auto slots=a->index->Find(matrix,ordinal,count);
        if (!slots.geometry) { ++a->unmatched; return nullptr; }
        if (!primary) slots.material=0;
        const auto i=a->issued++;
        a->storage->hints[i]=slots;
        auto& task=a->storage->tasks[i];
        task={};
        return &task;
    }
    static Slots Lookup(const void* owner,const void* task,unsigned long long id,const Index* expected) noexcept {
        auto* a=current;
        if (!a || a->context!=owner || a->serial!=id || a->index.get()!=expected) return {};
        const auto i=a->Position(task);
        return i==capacity ? Slots{} : a->storage->hints[i];
    }
    static bool Retire(const void* task) noexcept {
        auto* a=current;
        if (!a) return false;
        const auto i=a->Position(task);
        if (i==capacity) return false;
        auto& slots=a->storage->hints[i];
        if (slots.geometry) {
            slots={};
            ++a->retired;
        }
        return true;
    }
    ~Arena() {
        if (!context) return;
        current=outer;
        std::fprintf(stderr,"Fork mesh arena serial=%llu issued=%u retired=%u unmatched=%u overflow=%u\n",
                     serial,issued,retired,unmatched,overflow);
        if (retired==issued) spare=std::move(storage);
    }
};
}
