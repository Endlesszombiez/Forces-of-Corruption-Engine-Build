#include "potential_plan.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/foundation/memory.hpp"
#include <cstring>

namespace engine::ai {
namespace {
std::uint32_t Add(void* p) { return static_cast<RefCountClass*>(p)->RefCountClass::AddRef(); }
std::uint32_t Release(void* p) { return static_cast<RefCountClass*>(p)->RefCountClass::Release(); }
void Destroy(void* p) { if (p) static_cast<RefCountClass*>(p)->RefCountClass::Destroy(); }
bool Enabled(void*) { return true; }
struct Primary_Table {
    void* (*Delete)(void*, std::uint32_t);
    void (*Receive)(void*, void*, std::int32_t);
    bool (*Enabled)(void*);
};
struct Reference_Table {
    std::uint32_t (*AddRef)(void*);
    std::uint32_t (*Release)(void*);
    void* (*Delete)(void*, std::uint32_t);
    void (*Destroy)(void*);
};
static_assert(sizeof(Primary_Table) == 3 * sizeof(void*));
static_assert(sizeof(Reference_Table) == 4 * sizeof(void*));
const Primary_Table primary{Delete_Potential_Plan, leaf::PotentialPlanClass_Receive_Signal, Enabled};
const Reference_Table reference{Add, Release, Delete_Potential_Plan_Reference, Destroy};
}
const void* Potential_Plan_Primary_Table() noexcept { return &primary; }
const void* Potential_Plan_Reference_Table() noexcept { return &reference; }
void Install_Potential_Plan_Tables(void* p) noexcept {
    auto* bytes = static_cast<unsigned char*>(p);
    *reinterpret_cast<const void**>(bytes) = &primary;
    *reinterpret_cast<const void**>(bytes + 0x10) = &reference;
}
void Install_Potential_Plan_Bases(void* p) noexcept {
    RefCountClass reference_base;
    SignalListenerClass listener_base;
    auto* bytes = static_cast<unsigned char*>(p);
    std::memcpy(bytes + 0x10, &reference_base, sizeof(void*));
    std::memcpy(bytes, &listener_base, sizeof(void*));
}
void* Delete_Potential_Plan(void* p, std::uint32_t flags) {
    leaf::Destroy_Potential_Plan_YO(p);
    if (flags & 1) foundation::Deallocate_Sized(p, 0x210);
    return p;
}
void* Delete_Potential_Plan_Reference(void* p, std::uint32_t flags) {
    return Delete_Potential_Plan(static_cast<unsigned char*>(p) - 0x10, flags);
}
}
REIMPL_REPLACE(0x1406bf390, engine::ai::Delete_Potential_Plan);
REIMPL_REPLACE(0x1406bf37c, engine::ai::Delete_Potential_Plan_Reference);
