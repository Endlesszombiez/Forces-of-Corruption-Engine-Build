#pragma once
#include "mesh_render.hpp"
#include "mesh_lifetime.hpp"
#include "task_context.hpp"
#include <cstdio>
#include <memory>

namespace engine::graphics::mesh_inputs {
// Main and shadow collection can both refresh a hierarchy. Freeze once,
// after the last collection and before building depth keys or entering
// any geometry/material callbacks. The native task layout is unchanged.
struct Values {
    std::uint32_t matrix[12];
    float bounds[6];
    float lighting[27];
};
struct Local {
    // Opaque identity for ACT history and verification only. Never read
    // through these addresses or publish this directory to the consumer.
    std::uintptr_t key,task;
    mesh_lifetime::Ticket ticket;
};
class Frame {
    static constexpr unsigned limit=8192;
    struct Storage {
        Values data[limit];
        Local local[limit];
    };
    inline static thread_local std::unique_ptr<Storage> spare;
    inline static thread_local Frame* current=nullptr;
    Frame* outer=nullptr;
    std::unique_ptr<Storage> storage;
    unsigned count=0,draws=0,skipped=0,lights=0;
    unsigned long long serial=0;
public:
    Frame()=default;
    Frame(const Frame&)=delete;
    ~Frame() {
        if (!storage) return;
        current=outer;
        if (serial) std::fprintf(stderr,"Fork mesh inputs serial=%llu frozen=%u lights=%u draws=%u skipped=%u\n",
                                 serial,count,lights,draws,skipped);
        if (!spare) spare=std::move(storage);
    }
    // The caller owns the complete context through Clear_Render_Tasks,
    // including unwind and nested renders. No task survives this frame.
    bool Seal(Render_Task_Context& context,const void* table,unsigned long long id) noexcept {
        if (storage || !table) return false;
        unsigned total=0;
        for (auto& list:context.Lists) {
            if (list.Count>limit-total) return false;
            total+=list.Count;
        }
        if (!total) return true;
        storage=std::move(spare);
        if (!storage) storage.reset(new(std::nothrow) Storage);
        outer=current;
        current=this;
        serial=id;
        for (auto& list:context.Lists) {
            for (auto* n=list.Sentinel.Next;n!=&list.Sentinel;n=n->Next) {
                auto* base=static_cast<Render_Task*>(n->Links[1]);
                if (!base || base->VTable!=table) continue;
                auto& task=*reinterpret_cast<Mesh_Render_Task*>(base);
                const auto owner=reinterpret_cast<std::uintptr_t>(base->Task);
                const auto key=reinterpret_cast<std::uintptr_t>(task.Matrix);
                if (!owner || key!=owner+0x38 || reinterpret_cast<std::uintptr_t>(base->Argument)!=owner+0x98 ||
                    !task.Mesh || count==limit) { ++skipped; continue; }
                // A skin has another mutable source (the bone palette).
                // Keep its original complete binding until that is owned.
                std::int32_t bones;
                std::memcpy(&bones,static_cast<Mesh_Geometry*>(task.Mesh)->Skin_Indices+0x10,4);
                if (bones) { ++skipped; continue; }
                auto& value=storage->data[count];
                auto& local=storage->local[count++];
                local={key,reinterpret_cast<std::uintptr_t>(base),
                       mesh_lifetime::active ? mesh_lifetime::active->Observe(base->Task) : mesh_lifetime::Ticket{}};
                std::memcpy(value.matrix,task.Matrix,sizeof value.matrix);
                std::memcpy(value.bounds,base->Argument,sizeof value.bounds);
                if (base->SelectedContext) {
                    std::memcpy(value.lighting,base->SelectedContext,sizeof value.lighting);
                    base->SelectedContext=value.lighting;
                    ++lights;
                }
                task.Matrix=value.matrix;
                base->Argument=value.bounds;
            }
        }
        return true;
    }
    static const Local* Resolve(const void* task,const void* matrix) noexcept {
        const auto address=reinterpret_cast<std::uintptr_t>(matrix);
        for (auto* f=current;f;f=f->outer) {
            const auto start=reinterpret_cast<std::uintptr_t>(f->storage->data);
            const auto offset=address-start;
            if (offset>=sizeof(Values)*f->count || offset%sizeof(Values)) continue;
            auto& local=f->storage->local[offset/sizeof(Values)];
            if (local.task!=reinterpret_cast<std::uintptr_t>(task)) return nullptr;
            ++f->draws;
            return &local;
        }
        return nullptr;
    }
};
void Seal(Frame&,Render_Task_Context&,unsigned long long) noexcept;
}
