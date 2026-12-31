#pragma once
#include "mesh_render.hpp"
#include "task_context.hpp"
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
// One ordered span per child. The caller checks the live native classes,
// attachment, phase and parent chain after all model callbacks. Slot hints
// still require full geometry and material validation during Seal.
struct Part {
    Slots slots;
    std::uint16_t mask=0;
    std::uint16_t phase=0;
    bool Matches(unsigned live) const noexcept { return mask && phase==live; }
};
struct Attachment {
    unsigned ordinal,count;
    int bone;
    bool operator==(const Attachment&) const noexcept=default;
};
class Index {
public:
    // Immutable numeric orders interned at the tick boundary. Intern by
    // contents, since one geometry entry can have several authored orders.
    // No backing pointer, skeleton, or owner token travels with the list.
    struct Orders {
        static constexpr unsigned capacity=8192,limit=65536;
        struct Order { unsigned first,count; } table[capacity]{};
        std::int32_t values[limit];
        unsigned used=0;
        static unsigned Slot(const std::int32_t* list,unsigned n) noexcept {
            unsigned key=n;
            for (unsigned i=0;i<n;++i) key=(key^unsigned(list[i]))*16777619u;
            return key&(capacity-1);
        }
        static bool Valid(const std::int32_t* list,int count,unsigned available) noexcept {
            return list && count>0 && count<=256 && unsigned(count)<=available;
        }
        const std::int32_t* Find(const std::int32_t* list,int count,unsigned available) const noexcept {
            if (!Valid(list,count,available)) return nullptr;
            const auto start=Slot(list,count);
            for (unsigned i=0;i<16;++i) {
                const auto& e=table[(start+i)&(capacity-1)];
                if (!e.count) break;
                if (e.count==unsigned(count) && !std::memcmp(list,values+e.first,e.count*sizeof(*list)))
                    return values+e.first;
            }
            return nullptr;
        }
        bool Capture(const std::int32_t* list,int count,unsigned available) noexcept {
            if (!Valid(list,count,available)) return false;
            const auto start=Slot(list,count);
            for (unsigned i=0;i<16;++i) {
                auto& e=table[(start+i)&(capacity-1)];
                if (!e.count) {
                    if (unsigned(count)>limit-used) return false;
                    std::memcpy(values+used,list,count*sizeof(*list));
                    e={used,unsigned(count)};
                    used+=count;
                    return true;
                }
                if (e.count==unsigned(count) && !std::memcmp(list,values+e.first,e.count*sizeof(*list)))
                    return true;
            }
            return false;
        }
    };
private:
    std::unique_ptr<Orders> orders;
    struct Row {
        unsigned tag,birth;
        std::uint16_t first,count,ordinal,children;
        int bone;
    };
    static constexpr unsigned capacity=8192;
    Row rows[capacity]{};
    Part parts[capacity]{};
    unsigned used=0;
    static unsigned Tag(const void* matrix) noexcept {
        return unsigned(((reinterpret_cast<std::uintptr_t>(matrix)>>3)*11400714819323198485ull)>>32);
    }
    static unsigned Birth(const void* matrix) noexcept {
        return motion::generations[motion::Index(matrix)].load(std::memory_order_relaxed);
    }
    const Row* Lookup(const void* matrix,unsigned count) const noexcept {
        if (!matrix || !count || count>512) return nullptr;
        const auto tag=Tag(matrix);
        for (unsigned i=0;i<16;++i) {
            const auto& row=rows[(tag+i)&(capacity-1)];
            if (!row.count) break;
            if (row.tag==tag && row.count==count && row.birth==Birth(matrix)) return &row;
        }
        return nullptr;
    }
public:
    bool Capture_Order(const std::int32_t* list,int count,unsigned available) noexcept {
        if (!Orders::Valid(list,count,available)) return false;
        if (!orders) orders.reset(new(std::nothrow) Orders);
        return orders && orders->Capture(list,count,available);
    }
    const std::int32_t* Find_Order(const std::int32_t* list,int count,unsigned available) const noexcept {
        return orders ? orders->Find(list,count,available) : nullptr;
    }
    Part* Reserve(const void* matrix,unsigned count,Attachment link) noexcept {
        if (!matrix || !count || count>512 || count>capacity-used ||
            link.ordinal>=link.count || link.count>512) return nullptr;
        const auto tag=Tag(matrix);
        for (unsigned i=0;i<16;++i) {
            auto& row=rows[(tag+i)&(capacity-1)];
            if (row.count) continue;
            row={tag,Birth(matrix),std::uint16_t(used),std::uint16_t(count),
                 std::uint16_t(link.ordinal),std::uint16_t(link.count),link.bone};
            used+=count;
            return parts+row.first;
        }
        return nullptr;
    }
    static void Set(Part& part,Slots slots,unsigned phase) noexcept {
        part.slots=slots;
        if (slots.geometry && phase<12) {
            part.phase=std::uint16_t(phase);
            part.mask=std::uint16_t(1u<<phase);
        } else part.mask=0;
    }
    Slots Find(const void* matrix,unsigned ordinal,unsigned count) const noexcept {
        const auto* row=ordinal<count ? Lookup(matrix,count) : nullptr;
        return row ? parts[row->first+ordinal].slots : Slots{};
    }
    const Part* Route(const void* matrix,unsigned count,Attachment link) const noexcept {
        const auto* row=Lookup(matrix,count);
        if (!row || link.bone<0 || link!=Attachment{row->ordinal,row->children,row->bone}) return nullptr;
        return parts+row->first;
    }
};

// Native sorted lists retain task addresses and the native deleting
// destructor until Clear_Render_Tasks. Never put these rows in the tape,
// which may have flushed and retired before that cleanup takes place.
class Arena {
    // Keep native link addresses stable. Grow only on demand, up to
    // the mesh seal budget. No live row moves during a callback.
    static constexpr unsigned block=2048,capacity=4*block;
    struct Page {
        alignas(16) Mesh_Render_Task tasks[block];
        Slots hints[block];
        bool live[block];
        std::uint16_t order[12][block];
    };
    struct Storage {
        std::unique_ptr<Page> pages[capacity/block];
        Page& operator[](unsigned i) const noexcept { return *pages[i/block]; }
        Mesh_Render_Task& Row(unsigned i) const noexcept { return (*this)[i].tasks[i%block]; }
        bool Ensure(unsigned i) noexcept {
            auto& p=pages[i/block];
            if (!p) p.reset(new(std::nothrow) Page);
            return p!=nullptr;
        }
    };
    static inline thread_local std::unique_ptr<Storage> spare;
    static inline thread_local Arena* current=nullptr;
    Arena* outer=nullptr;
    const void* context=nullptr;
    unsigned long long serial=0;
    std::shared_ptr<const Index> index;
    std::unique_ptr<Storage> storage;
    unsigned issued=0,retired=0,overflow=0,unmatched=0,limit=block;
    unsigned routed=0,changed=0,dirty=0,missing=0,issued_parts=0;
    bool background=false;
    void* table=nullptr;
    unsigned sizes[12]{},tracked=0,recycled=0,consumed[4]{},missed=0;
    unsigned Position(const void* task) const noexcept {
        for (unsigned base=0;base<issued;base+=block) {
            const auto& page=(*storage)[base];
            const auto offset=reinterpret_cast<std::uintptr_t>(task)-reinterpret_cast<std::uintptr_t>(page.tasks);
            if (offset>=sizeof page.tasks) continue;
            const auto i=base+unsigned(offset/sizeof(Mesh_Render_Task));
            return i<issued && !(offset%sizeof(Mesh_Render_Task)) ? i : capacity;
        }
        return capacity;
    }
public:
    Arena()=default;
    Arena(const Arena&)=delete;
    void Begin(const void* owner,unsigned long long id,const std::shared_ptr<Index>& hints,bool paged=false,bool sky=false) noexcept {
        if (!owner || !id || !hints || context || current) return;
        storage=std::move(spare);
        if (!storage) storage.reset(new(std::nothrow) Storage);
        if (!storage || !storage->Ensure(0)) {
            std::fprintf(stderr,"Fork mesh arena unavailable serial=%llu reason=allocation\n",id);
            return;
        }
        limit=paged ? capacity : block;
        background=sky;
        context=owner;
        serial=id;
        index=hints;
        outer=current;
        current=this;
    }
    static bool Active(const void* owner) noexcept { return current && current->context==owner; }
    template<class Validate>
    static const Part* Route(const void* owner,const void* matrix,unsigned count,Attachment link,
                             bool clean,Validate valid) noexcept {
        if (!Active(owner)) return nullptr;
        if (!clean) { ++current->dirty; return nullptr; }
        auto* parts=current->index->Route(matrix,count,link);
        if (!parts) { ++current->missing; return nullptr; }
        for (unsigned i=0;i<count;++i)
            if (!parts[i].mask || !valid(i,parts[i])) { ++current->changed; return nullptr; }
        ++current->routed;
        return parts;
    }
    static void* Allocate(const void* owner,const void* matrix,unsigned ordinal,unsigned count,bool primary,
                          const Part* route=nullptr,bool allow_unindexed=false) noexcept {
        auto* a=current;
        if (!a || a->context!=owner) return nullptr;
        if (a->issued==a->limit) { ++a->overflow; return nullptr; }
        auto slots=route ? route->slots : a->index->Find(matrix,ordinal,count);
        if (!slots.geometry) {
            ++a->unmatched;
            // A native opaque task needs storage even if a new attachment
            // has no published asset. No slots or material handles inferred.
            if (!allow_unindexed) return nullptr;
            slots={};
        }
        if (!primary) slots.material=0;
        const auto i=a->issued;
        if (!(i%block) && !a->storage->Ensure(i)) {
            a->limit=i; // Do not retry under pressure in this collection.
            ++a->overflow;
            return nullptr;
        }
        ++a->issued;
        if (route) ++a->issued_parts;
        auto& page=(*a->storage)[i];
        page.hints[i%block]=slots;
        page.live[i%block]=true;
        auto& task=page.tasks[i%block];
        task={};
        return &task;
    }
    // Native links remain available to arbitrary callbacks. The contiguous
    // indices are ACT-only. Never hold a node pointer after a callback.
    struct Bucket {
        const Storage* rows=nullptr;
        unsigned phase=0;
        unsigned size=0;
        explicit operator bool() const noexcept { return size!=0; }
        unsigned Index_At(unsigned i) const noexcept { return (*rows)[i].order[phase][i%block]; }
        Mesh_Render_Task& operator[](unsigned i) const noexcept { return rows->Row(Index_At(i)); }
    };
    enum class Use { Seal, Geometry, Effect, Cleanup };
    static void Track(Render_Task_Context& owner,unsigned phase,void* task,bool reused) noexcept {
        auto* a=current;
        if (!a || a->context!=&owner || phase>=12 || phase==8 || phase==11) return;
        const auto i=a->Position(task);
        if (i==capacity || !(*a->storage)[i].live[i%block]) return;
        auto& row=a->storage->Row(i);
        if (!a->table) a->table=row.Base.VTable;
        auto& n=a->sizes[phase];
        if (n>=a->issued || row.Base.VTable!=a->table) return;
        (*a->storage)[n].order[phase][n%block]=std::uint16_t(i);
        ++n;
        ++a->tracked;
        a->recycled+=reused;
    }
    static Bucket Ordered(void* owner,unsigned phase,Use use,unsigned long long id=0,
                          const Index* expected=nullptr) noexcept {
        auto* a=current;
        if (!a || a->context!=owner || phase>=12 || !a->sizes[phase]) return {};
        if (use==Use::Seal && (a->serial!=id || a->index.get()!=expected)) return {};
        auto& list=static_cast<Render_Task_Context*>(owner)->Lists[phase];
        auto& data=*a->storage;
        const Bucket result{&data,phase,a->sizes[phase]};
        auto miss=[&]() noexcept { ++a->missed; return Bucket{}; };
        if (list.Count!=result.size) return miss();
        // The +8 direction follows insertion order. Check each live link
        // against the preceding one, including both ends of the sentinel.
        // This also rejects remove/reinsert in the middle at equal count.
        auto* prior=&list.Sentinel;
        for (unsigned j=0;j<result.size;++j) {
            const auto i=result.Index_At(j);
            auto& task=data.Row(i);
            auto* node=reinterpret_cast<Render_Context_Node*>(task.Base.Link);
            if (!data[i].live[i%block] || task.Base.VTable!=a->table || !node ||
                prior->Prev!=node || node->Next!=prior || node->Links[0] ||
                node->Links[1]!=&task || node->Links[2]!=&list ||
                (use==Use::Geometry && (task.Base.Pending || task.Base.Status))) return miss();
            prior=node;
        }
        if (prior->Prev!=&list.Sentinel || list.Sentinel.Next!=prior) return miss();
        if (use!=Use::Effect) a->consumed[unsigned(use)]+=result.size;
        return result;
    }
    static void Dispatched(unsigned n) noexcept {
        if (current) {
            current->consumed[unsigned(Use::Effect)]+=n;
            if (!n) ++current->missed;
        }
    }
    static Slots Lookup(const void* owner,const void* task,unsigned long long id,const Index* expected) noexcept {
        auto* a=current;
        if (!a || a->context!=owner || a->serial!=id || a->index.get()!=expected) return {};
        const auto i=a->Position(task);
        return i==capacity ? Slots{} : (*a->storage)[i].hints[i%block];
    }
    static bool Retire(const void* task) noexcept {
        auto* a=current;
        if (!a) return false;
        const auto i=a->Position(task);
        if (i==capacity) return false;
        auto& page=(*a->storage)[i];
        if (page.live[i%block]) {
            page.live[i%block]=false;
            page.hints[i%block]={};
            ++a->retired;
        }
        return true;
    }
    ~Arena() {
        if (!context) return;
        current=outer;
        if (background) {
            std::fprintf(stderr,"Fork sky routes serial=%llu issued=%u retired=%u accepted=%u tasks=%u dirty=%u missing=%u changed=%u unmatched=%u overflow=%u\n",
                serial,issued,retired,routed,issued_parts,dirty,missing,changed,unmatched,overflow);
            if (retired==issued) spare=std::move(storage);
            return;
        }
        std::fprintf(stderr,"Fork mesh arena serial=%llu issued=%u retired=%u unmatched=%u overflow=%u\n",
                     serial,issued,retired,unmatched,overflow);
        std::fprintf(stderr,"Fork mesh routes serial=%llu accepted=%u tasks=%u dirty=%u missing=%u changed=%u\n",
                     serial,routed,issued_parts,dirty,missing,changed);
        if (tracked) std::fprintf(stderr,
            "Fork dense buckets serial=%llu tracked=%u recycled=%u sealed=%u geometry=%u effects=%u cleanup=%u misses=%u\n",
            serial,tracked,recycled,consumed[0],consumed[1],consumed[2],consumed[3],missed);
        if (issued>block) std::fprintf(stderr,"Fork task pages serial=%llu blocks=%u limit=%u\n",
            serial,(issued+block-1)/block,limit);
        if (retired==issued) spare=std::move(storage);
    }
};
}
