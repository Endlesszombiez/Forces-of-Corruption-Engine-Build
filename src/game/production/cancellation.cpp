#include "game/production/cancellation.hpp"
#include "game/production/construction_record.hpp"
#include "game/application/development_session.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/signals/runtime.hpp"

namespace engine::production {
namespace {
using Queue = DynamicVectorClass<Construction_Record*>;
struct Lists { void* Table; Queue Orders[2]; };
struct Owner { std::uint8_t Pad[0x38], Signals[0x98]; Lists* Production; };
static_assert(offsetof(Owner, Production) == 0xd0 && offsetof(Lists, Orders) == 8);

// Story and signal callbacks can issue more production commands. Keep the
// original order visible during notification without refunding it recursively.
struct Pending {
    Construction_Record* Order;
    Pending* Previous;
    static inline thread_local Pending* Current = nullptr;
    explicit Pending(Construction_Record* order) : Order(order), Previous(Current) { Current = this; }
    ~Pending() { Current = Previous; }
};

int Locate(const Queue& queue, Construction_Record* order) {
    for (int i = 0; i < queue.Count(); ++i)
        if (queue[i] == order) return i;
    return -1;
}
}

void* Cancel_Order(void* behavior, void* planet, std::int32_t category, void* player,
                   bool refund, Cancel_Target target, void* type, std::int32_t slot) {
    auto* owner = static_cast<Owner*>(planet);
    if (!owner || !owner->Production || category < 0 || category >= 2 ||
        (refund && (!behavior || !player))) return nullptr;
    auto* lists = owner->Production;
    auto& queue = lists->Orders[category];
    if (!queue.Vector || queue.Count() <= 0) return nullptr;
    if (target == Cancel_Target::First) slot = 0;
    if (target == Cancel_Target::Last_Of_Type) {
        for (slot = queue.Count() - 1; slot >= 0; --slot)
            if (queue[slot] && queue[slot]->Type == type) break;
    }
    if (slot < 0 || slot >= queue.Count()) return nullptr;
    auto* order = queue[slot];
    if (!order || !order->Type || (target != Cancel_Target::First && order->Type != type)) return nullptr;
    for (auto* active = Pending::Current; active; active = active->Previous)
        if (active->Order == order) return nullptr;
    Pending pending(order);
    type = order->Type;
    const bool observe = development::Background() &&
        development::Environment("EAW_FORK_BOTHAWUI_LAND_REPLAY") == "1";
    const float returned = refund ? leaf::Refund_Remaining_Credits_SY(behavior, order, player) : 0.f;
    if (owner->Production != lists || Locate(queue, order) < 0) return nullptr;
    leaf::Dispatch_Optional_Signal_UB(signals::Get_Dispatcher(), owner->Signals, 3,
                                     reinterpret_cast<std::uintptr_t>(order));

    // The vector owns pointers only. A callback may have cleared the queue
    // or shifted this entry, so detach the same record before releasing it.
    if (owner->Production != lists) return nullptr;
    slot = Locate(queue, order);
    if (slot < 0 || !leaf::Erase_Pointer_Vector_BP(&queue, slot)) return nullptr;
    // An AI order missing from a postbattle save need not have completed.
    // Only report a cancellation after callback-safe removal of this record.
    if (observe) {
        std::uint32_t id;
        std::memcpy(&id, static_cast<const std::uint8_t*>(planet) + 0x50, sizeof id);
        std::fprintf(stderr, "Fork production cancellation: planet=%u player=%u request=%u category=%d "
                     "selection=%d slot=%d remaining=%.9g time=%.9g cost=%.9g refund=%u amount=%.9g\n",
                     id, order->Player, order->Flags, category, static_cast<int>(target), slot,
                     order->Remaining, order->Time, order->Cost, unsigned(refund), returned);
        std::fflush(stderr);
    }
    Delete_Construction_Record(order, 1);
    if (slot == 0 && queue.Count()) leaf::Reset_First_Task_SZ(behavior, planet, category);
    return type;
}
}
