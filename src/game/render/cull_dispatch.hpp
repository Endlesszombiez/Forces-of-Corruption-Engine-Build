#pragma once
#include "cull_queries.hpp"
#include <memory>

namespace engine::graphics {
// ACT-only directory. A nested frustum/ray query is free to change Results
// and Query_Next. No live entry or callback crosses the worker boundary.
class Cull_Dispatch {
    inline static thread_local Cull_Dispatch* active=nullptr;
    inline static thread_local std::unique_ptr<Cull_Query_Entry*[]> spare;
    Cull_Dispatch* outer=nullptr;
    std::unique_ptr<Cull_Query_Entry*[]> entries;
    unsigned pending=0;
    bool removed=false;
    const void* system=nullptr;
public:
    static constexpr unsigned limit=16384;
    Cull_Dispatch()=default;
    Cull_Dispatch(const Cull_Dispatch&)=delete;
    ~Cull_Dispatch() {
        if (this==active) active=outer;
        if (!spare) spare=std::move(entries);
    }
    Cull_Query_Entry** Reserve(unsigned count) noexcept {
        if (count>limit || entries) return nullptr;
        entries=std::move(spare);
        if (!entries) entries.reset(new(std::nothrow) Cull_Query_Entry*[limit]);
        return entries.get();
    }
    void Seal(unsigned count,const void* owner=nullptr) noexcept {
        system=owner;
        pending=count;
        outer=active;
        active=this;
    }
    // Called before the exact entry is unlinked, including tree teardown.
    // Reallocating the same address cannot make a cancelled slot live.
    static void Unlink(const Cull_Query_Entry* entry) noexcept {
        for (auto* d=active;d;d=d->outer) {
            if (d->system && d->system!=entry->System) continue;
            for (unsigned i=0;i<d->pending;++i) {
                if (d->entries[i]==entry) d->entries[i]=nullptr;
            }
            d->removed=true;
        }
    }
    static bool Active() noexcept { return active!=nullptr; }
    template<class Visit>
    bool Collect(const void* owner,const Visit& visit) {
        if (!entries && !Reserve(limit)) return false;
        unsigned count=0;
        bool overflow=false;
        visit([&](Cull_Query_Entry* entry) {
            if (count==limit) overflow=true;
            else entries[count++]=entry;
        });
        if (overflow) return false;
        Seal(count,owner);
        return true;
    }
    bool Removed() const noexcept { return removed; }
private:
    template<class Emit>
    std::uintptr_t Run_To(unsigned left,const Emit& emit,std::uintptr_t result=0) {
        while (pending>left) {
            // Pop before entering user code. Never follow a returned link.
            auto* entry=entries[--pending];
            if (entry) result=emit(entry->Object);
        }
        return result;
    }
public:
    template<class Emit>
    std::uintptr_t Run(const Emit& emit) { return Run_To(0,emit); }
    // Preserve the active cancellation directory and pop order through
    // the cut, even if the remaining entries all disappear.
    template<class Emit,class Publish>
    std::uintptr_t Run_Split(const Emit& emit,const Publish& publish) {
        if (pending<8) return Run(emit);
        const auto left=pending/8;
        const auto result=Run_To(left,emit);
        if (!removed) publish(left);
        return Run_To(0,emit,result);
    }
};
}
