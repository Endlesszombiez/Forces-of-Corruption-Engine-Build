#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>

namespace engine::graphics {
// ACT-only proof for one ordinary draw followed by its real deferred drain.
// Never pass a token or a pending list to a tape. Native groups with any
// queued task, including shadow or special tasks, keep their final draw
// and prohibit replay of the whole range.
class Scene_Retirement {
    static constexpr unsigned limit=512;
    std::uintptr_t order[limit],sorted[limit];
    std::uint64_t revision=0;
    unsigned size=0,drained=0,objects=0;
    const char* failure=nullptr;
public:
    bool Add(const void* item) noexcept {
        if (!item || size==limit || objects) return false;
        order[size++]=reinterpret_cast<std::uintptr_t>(item);
        return true;
    }
    bool Start(unsigned pending,unsigned total,std::uint64_t version) noexcept {
        if (!size || size!=pending || size>total || objects ||
            version>std::numeric_limits<std::uint64_t>::max()-size) return false;
        std::copy_n(order,size,sorted);
        std::sort(sorted,sorted+size);
        if (std::adjacent_find(sorted,sorted+size)!=sorted+size) return false;
        objects=total;
        revision=version;
        return true;
    }
    bool Active() const noexcept { return objects!=0; }
    unsigned Count() const noexcept { return size; }
    const char* Error() const noexcept { return failure; }
    void Reject(const char* reason) noexcept { if (!failure) failure=reason; }
    void Task(const void* item) noexcept {
        if (std::binary_search(sorted,sorted+size,reinterpret_cast<std::uintptr_t>(item)))
            Reject("retiring_draw");
    }
    void Check(unsigned pending,unsigned total,std::uint64_t version) noexcept {
        if (!Active() || pending!=size-drained || total!=objects-drained || version!=revision+drained)
            Reject("retirement_mutation");
    }
    void Take(const void* item,unsigned total,std::uint64_t version) noexcept {
        if (drained>=size || order[drained]!=reinterpret_cast<std::uintptr_t>(item)) {
            Reject("retirement_order");
            return;
        }
        Check(size-drained,total,version);
        ++drained;
    }
    bool Finish(unsigned pending,unsigned total,std::uint64_t version) noexcept {
        Check(pending,total,version);
        if (drained!=size) Reject("retirement_incomplete");
        return !failure;
    }
};

// Callbacks can queue particle tasks after the ordinary task list scan.
// Observe construction on the collecting thread until the drain returns.
class Retirement_Watch {
    static inline thread_local Scene_Retirement* current=nullptr;
    Scene_Retirement* previous=current;
public:
    explicit Retirement_Watch(Scene_Retirement& proof) noexcept {
        if (proof.Active()) current=&proof;
    }
    Retirement_Watch(const Retirement_Watch&)=delete;
    Retirement_Watch& operator=(const Retirement_Watch&)=delete;
    ~Retirement_Watch() { current=previous; }
    static void Task(const void* group) noexcept {
        if (current && !current->Error()) current->Task(group);
    }
};
}
