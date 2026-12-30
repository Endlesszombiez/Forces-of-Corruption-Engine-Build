#pragma once
#include <unordered_map>
#include <unordered_set>
#include <deque>

namespace engine::ai {
// Only active while restoring the player list, before any reference fixup.
// A failed player and its earlier siblings can be destroyed in either order.
// Index allocations by the actual owner, never by a file-supplied identity.
// Successful loads keep normal map ownership once references are resolved.
class Player_Restore {
    inline static thread_local Player_Restore* current=nullptr;

    std::unordered_set<void*> plans;
    std::unordered_set<void*> globals;
    std::unordered_map<void*,std::deque<void*>> systems;
public:
    Player_Restore()=default;
    class Scope {
        Player_Restore* previous=current;
    public:
        explicit Scope(Player_Restore& owner) noexcept { current=&owner; }
        ~Scope() { current=previous; }
        Scope(const Scope&)=delete;
    };
    Player_Restore(const Player_Restore&)=delete;
    // A named global can appear in many nested evaluator maps. During
    // rollback none of the target listeners have run to detach these links.
    static void Borrow_Global(void* value) {
        if (current) current->globals.insert(value);
    }
    static bool Borrowed(void* value) {
        return current && current->globals.contains(value);
    }
    static void Loading_Plan(void* p) {
        if (current) current->plans.insert(p);
    }
    static bool Retire_Plan(void* p) {
        return current && current->plans.erase(p)!=0;
    }
    static void Loading_System(void* s) {
        if (current) current->systems.try_emplace(s);
    }
    static bool Pending(void* s) {
        return current && current->systems.contains(s);
    }
    static void** Reserve_Evaluator(void* s) {
        if (!current) return nullptr;
        return &current->systems[s].emplace_back(nullptr);
    }
    template<typename Delete>
    static bool Retire_System(void* s, Delete destroy) {
        if (!current) return false;
        auto owned=current->systems.extract(s);
        if (!owned) return false;
        for (void* value:owned.mapped()) if (value) destroy(value);
        return true;
    }
    bool Drained() const { return plans.empty() && systems.empty(); }
};
}
