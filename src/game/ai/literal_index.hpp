#pragma once

#include <cstdint>
#include <memory>
#include <new>

namespace engine::ai {
// Owner-only secondary index for permanent native type predicates. Neither
// the program nor the evaluator is retained. Address bits are identity keys,
// never dereferenced. Collisions only invalidate or evict existing entries.
class Literal_Index {
    using Id=std::uintptr_t;
    static constexpr unsigned capacity=32768, versions=4096;
    struct Entry {
        Id program, evaluator;
        std::uint64_t version;
        double value;
    };
    Entry entries[capacity]{};
    std::uint64_t generation[versions]{};
    unsigned writing=0;
    inline static thread_local Literal_Index* active=nullptr;

    static unsigned Slot(Id id) noexcept {
        return static_cast<unsigned>(((id>>4)*0x9e3779b97f4a7c15ULL)>>52);
    }
    Entry& Entry_For(Id program,Id evaluator) noexcept {
        const auto bits=((program>>4)*0x9e3779b97f4a7c15ULL)^((evaluator>>4)*0xd6e8feb86659fd93ULL);
        return entries[bits>>49];
    }
public:
    // Invalidate on deletion, replacement and before the first evaluation
    // of a new cache at a potentially reused address. On counter wrap clear
    // the entire bounded table before reusing a version.
    void Invalidate(Id id) noexcept {
        if (++generation[Slot(id)]==0) Clear();
    }
    void Clear() noexcept {
        for (auto& item:entries) item.program=0;
    }
    bool Find(Id program,Id evaluator,double& out) noexcept {
        if (writing || !program) return false;
        const auto& item=Entry_For(program,evaluator);
        if (item.program!=program || item.evaluator!=evaluator ||
            item.version!=generation[Slot(evaluator)]) return false;
        out=item.value;
        return true;
    }
    void Remember(Id program,Id evaluator,double value) noexcept {
        if (!writing) Entry_For(program,evaluator)={program,evaluator,generation[Slot(evaluator)],value};
    }
    static Literal_Index* Current() noexcept { return active; }
    // A compiled program owns every literal and path. The caller clears
    // before freeing nodes, including failed recompilation and teardown.
    static void Retire_Programs() noexcept { if (active) active->Clear(); }
    static void Retire(const void* owner) noexcept {
        if (active) active->Invalidate(reinterpret_cast<Id>(owner));
    }
    class Write {
        Literal_Index* index=active;
    public:
        explicit Write(const void* owner) noexcept {
            if (index) {
                index->Invalidate(reinterpret_cast<Id>(owner));
                ++index->writing;
            }
        }
        Write(const Write&)=delete;
        ~Write() { if (index) --index->writing; }
    };
    class Session;
};

class Literal_Index::Session {
    Literal_Index* previous=active;
    std::unique_ptr<Literal_Index> storage;
public:
    explicit Session(bool enabled) noexcept {
        if (enabled) storage.reset(new(std::nothrow) Literal_Index);
        active=storage.get();
    }
    Session(const Session&)=delete;
    ~Session() {
        active=previous;
        Retire_Programs();
    }
};
}
