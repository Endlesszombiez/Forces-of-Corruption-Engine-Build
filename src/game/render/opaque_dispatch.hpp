#pragma once
#include "game/statics/msvc_stl.hpp"
#include "opaque_groups.hpp"

namespace engine::graphics::opaque {
// Main thread only. A section of the numeric packet addresses this
// directory by ordinal. No pointer in the directory goes to a worker.
class Dispatch {
    friend class Range;
    using Vector=game_stl::Vector<void*>;
    struct Span { Vector* owner; void** first; void** last; bool visited; };
    inline static thread_local Dispatch* active=nullptr;
    Span entries[Packet::group_limit];
    void* storage[Packet::capacity];
    unsigned count=0,used=0,registered=0;
    bool finished=false;
    Span* Find(Vector& vector) noexcept {
        for (unsigned i=0;i<count;++i)
            if (entries[i].owner==&vector) return entries+i;
        return nullptr;
    }
public:
    Dispatch()=default;
    Dispatch(const Dispatch&)=delete;
    ~Dispatch() { Discard(); }
    void** Reserve(Vector& vector,unsigned n) noexcept {
        if (!n || n>Packet::capacity-used || count==Packet::group_limit || finished ||
            active==this || !vector.First || vector.First!=vector.Last ||
            vector.capacity()<n || Find(vector)) return nullptr;
        auto** begin=storage+used;
        entries[count++]={&vector,begin,begin+n,false};
        used+=n;
        return begin;
    }
    bool Visit(Vector& vector) noexcept {
        if (vector.First!=vector.Last) return false;
        if (auto* span=Find(vector)) {
            if (span->visited) return false;
            span->visited=true;
            ++registered;
        }
        return true;
    }
    bool Activate() noexcept {
        if (!count || active || finished || registered!=count) return false;
        active=this;
        return true;
    }
    void Discard() noexcept {
        if (active==this) active=nullptr;
        finished=true;
    }
    // No native entry point sees borrowed scratch as vector storage.
    // Ranges were preflighted empty with enough native capacity. Restore
    // sorted current and insertion-order pending spans before any reentry.
    void Materialize() noexcept {
        if (finished) return;
        Discard();
        for (unsigned i=0;i<count;++i) {
            auto& span=entries[i];
            const auto n=span.last-span.first;
            if (!n) continue;
            std::memcpy(span.owner->First,span.first,n*sizeof(void*));
            span.owner->Last=span.owner->First+n;
        }
    }
    static void Restore() noexcept { if (active) active->Materialize(); }
};

class Range {
    game_stl::Vector<void*>& native;
    Dispatch* owner;
    Dispatch::Span* span;
public:
    explicit Range(game_stl::Vector<void*>& v) noexcept
        : native(v),owner(Dispatch::active),span(owner ? owner->Find(v) : nullptr) {}
    bool Local() const noexcept { return span && owner==Dispatch::active; }
    void** First() const noexcept { return Local() ? span->first : native.First; }
    void** Last() const noexcept { return Local() ? span->last : native.Last; }
    void Clear() noexcept {
        if (Local()) span->last=span->first;
        else native.Last=native.First;
    }
};
}
