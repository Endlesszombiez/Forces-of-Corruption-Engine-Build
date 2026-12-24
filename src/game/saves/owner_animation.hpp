#pragma once

namespace engine::saves {
// Only the deferred owner refresh during a full space load may resume a
// loop. Normal animation requests (including explicit restarts) stay intact.
class Space_Owner_Fixups {
    inline static thread_local bool active = false;
    inline static thread_local const void* owner_model = nullptr;
    bool previous = active;
public:
    explicit Space_Owner_Fixups(bool space) noexcept { active = space; }
    ~Space_Owner_Fixups() { active = previous; }

    class Refresh {
        const void* previous_model = owner_model;
    public:
        explicit Refresh(const void* model) noexcept { owner_model = model; }
        ~Refresh() { owner_model = previous_model; }
    };

    static bool Resuming(const void* model) noexcept {
        return active && model && model == owner_model;
    }
};
}
