#pragma once
#include "mesh_batch.hpp"
#include "game/foundation/memory.hpp"

namespace engine::graphics::mesh_batch {
// Detached nodes only. Every attached node is a normal foundation allocation
// which native detach, multi-list deletion or early cleanup may consume.
// No change to generic list, particle or networking ownership.
class Free_Links {
    static constexpr unsigned limit=2048;
    unsigned count=0;
    Render_Context_Node* nodes[limit];
public:
    Free_Links()=default;
    Free_Links(const Free_Links&)=delete;
    ~Free_Links() {
        while (count) foundation::Deallocate(nodes[--count]);
    }
    unsigned Size() const noexcept { return count; }

    // Same orientation as Prepend_Intrusive_Membership_BS. Never splice a
    // second membership onto a task. The caller handles cache invalidation.
    template<class Invalidate>
    bool Attach(Render_Context_List& list,Mesh_Render_Task& task,Invalidate invalidate) noexcept {
        if (!count || task.Base.Link || list.Count==UINT32_MAX) return false;
        auto* node=nodes[--count];
        invalidate(&list);
        *node={list.Sentinel.Next,&list.Sentinel,{nullptr,&task,&list}};
        node->Next->Prev=node;
        list.Sentinel.Next=node;
        task.Base.Link=reinterpret_cast<std::uintptr_t>(node);
        ++list.Count;
        list.Tag=-999;
        return true;
    }

    // Only after a complete bucket check and with no unlink observer.
    // Each known deleting destructor would retire the row, install the base
    // table and unlink an already empty chain. No callbacks can see a prefix.
    template<class Invalidate,class Destroy>
    bool Drain(void* owner,unsigned phase,std::uintptr_t& last,Invalidate invalidate,Destroy destroy) noexcept {
        auto rows=Arena::Ordered(owner,phase,Arena::Use::Cleanup);
        if (!rows) return false;
        auto& list=static_cast<Render_Task_Context*>(owner)->Lists[phase];
        invalidate(&list);
        list.Sentinel.Next=list.Sentinel.Prev=&list.Sentinel;
        list.Count=0;
        list.Tag=-999;
        for (unsigned i=0;i<rows.size;++i) {
            auto& row=rows[i];
            auto* node=reinterpret_cast<Render_Context_Node*>(row.Base.Link);
            row.Base.Link=0;
            if (count<limit) {
                *node={};
                nodes[count++]=node;
            } else foundation::Deallocate(node);
            Arena::Retire(&row);
            destroy(&row);
        }
        last=reinterpret_cast<std::uintptr_t>(&rows[rows.size-1]);
        return true;
    }
};
inline thread_local Free_Links free_links;
}
