// Standalone test of the live proximity scan decision and native queue.
// Use the x64 developer shell command in GALACTIC_PERFORMANCE_PLAN.md.
#include "game/story/queued_events.hpp"
#include "game/application/runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/foundation/reference_fixups.hpp"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace engine::application {
Runtime& Current() { static Runtime app; return app; }
Runtime::~Runtime() = default;
}
namespace events {
void* Scheduled_Storage() { alignas(8) static unsigned char data[kScheduledQueueBytes]{}; return data; }
}
bool leaf_c::Kind_Is_1_2_Or_4(Kind18Object* self) {
    return self->Kind == 1 || self->Kind == 2 || self->Kind == 4;
}
void foundation::retire_reference_fixup_destinations(std::uint64_t, std::uint64_t) noexcept {}
void* leaf::Assign_String_TA(void*, const char*, std::uint64_t) {
    throw std::logic_error("Unexpected string payload");
}

namespace {
using namespace engine::story;
void require(bool value) {
    if (!value) throw std::runtime_error("Unexpected story dispatch");
}

struct List { void* table; void** items; int count; int capacity; };
struct Plot {
    std::byte pad[0x58];
    List categories[61];
    std::byte gap[0x50];
    bool enabled;
};
struct Link { Link* next; std::byte gap[16]; Plot* plot; };
struct Story {
    std::byte pad[0x40]; void* mode;
    std::byte gap[0x20]; Link* head;
    std::byte gap2[0x30]; Queue queue;
};
static_assert(offsetof(Plot, enabled) == 0x660 && offsetof(Story, queue) == 0xa0);
std::vector<void*> delivered;
int delayed, executed;
Story* posting;
void* nested;
bool fail_listener, fail_log;
}

std::uintptr_t leaf::Dispatch_Story_Event_MT(void* plot, std::int32_t kind, void*, void* first, void*) {
    auto& list = static_cast<Plot*>(plot)->categories[kind];
    if (!list.count) return 0;
    delivered.push_back(first);
    if (nested) {
        require(Needs_Unit_Proximity_Scan(posting));
        auto* item = nested;
        nested = nullptr;
        Post(posting, Unit_Proximity, nullptr, item, nullptr);
    }
    if (fail_listener) throw std::runtime_error("listener");
    return 0;
}
std::uintptr_t leaf::Story_Log_Printf_NL(const char* format, ...) {
    if (std::strstr(format, "Executing")) ++executed;
    else ++delayed;
    if (fail_log) throw std::runtime_error("log");
    return 0;
}

int main() {
    using namespace engine::story;
    using namespace foundation::testing;
    const auto baseline = Outstanding_Allocations();
    auto& app = engine::application::Current();
    app.Story_Activity = &app.Active;
    Plot a{}, b{};
    Link head{}, end{&head,{},&b}, start{&end,{},&a};
    head.next = &start;
    Story first{}, second{};
    first.head = second.head = &head;
    first.mode = second.mode = &a;
    *engine::modes::Manager_Field<void*,0x38>() = first.mode;
    a.enabled = true;
    a.categories[41].count = a.categories[43].count = 1;
    b.categories[Unit_Proximity].count = 1;
    require(!Needs_Unit_Proximity_Scan(&first));
    b.enabled = true;
    require(Needs_Unit_Proximity_Scan(&first));
    b.enabled = false;
    require(!Needs_Unit_Proximity_Scan(&first));
    first.mode = &b;
    require(Needs_Unit_Proximity_Scan(&first));
    first.mode = &a;
    {
        Cleanup_Guard cleanup(first.queue);
        require(Needs_Unit_Proximity_Scan(&first));
    }

    // Queue with no listeners, then enable one before delivery. Cross several
    // blocks and interleave two queues with ordinary, individually owned events.
    app.Active = 0;
    require(Needs_Unit_Proximity_Scan(&first));
    int ids[1100]{};
    auto send = [&](Story& owner, int i) {
        Post(&owner, Unit_Proximity, &a, &ids[i], nullptr);
    };
    auto standalone = Native_Services();
    for (int i = 0; i < 1025; ++i) {
        if (i % 17 == 0) Enqueue(first.queue, Unit_Proximity, &a, &ids[i], nullptr, standalone);
        else send(first, i);
        if (i % 3 == 0) send(second, i);
    }
    require(delayed == 1025 + 342 && first.queue.Count == 1025);
    for (int i = 0; i < first.queue.Count; ++i) {
        auto& e = *first.queue.Data[i];
        require(e.Kind == Unit_Proximity && e.Player == &a && e.First == ids+i && !e.Second);
        require(e.Owned_Level == 0 && !e.Text.Size && e.Text.Capacity == 15);
    }
    Clear(second.queue);
    Pump(&first);
    require(delivered.empty() && first.queue.Count == 1025);
    app.Active = 1;
    b.enabled = true;
    posting = &first;
    nested = ids+1025;
    Pump(&first);
    require(delivered.size() == 1025 && executed == 1025);
    for (int i = 0; i < 1025; ++i) require(delivered[i] == ids+i);
    require(first.queue.Count == 1 && first.queue.Data[0]->First == ids+1025);
    Pump(&first);
    require(delivered.size() == 1026 && delivered.back() == ids+1025 && !first.queue.Data);

    // An immediate listener's nested post still runs synchronously.
    nested = ids+1027;
    send(first, 1026);
    require(delivered.size() == 1028 && delivered.back() == ids+1027 && !first.queue.Count);
    require(Outstanding_Allocations() == baseline);

    // Fail at the block allocation and at queue growth after acquiring a slot.
    app.Active = 0;
    for (int i : {0, 1}) {
        Fail_Allocation_After(i);
        bool failed = false;
        try { send(first, 0); } catch (const std::bad_alloc&) { failed = true; }
        Disable_Allocation_Failure();
        require(failed && !first.queue.Data && Outstanding_Allocations() == baseline);
    }
    fail_log = true;
    try { send(first, 0); } catch (const std::runtime_error&) {}
    fail_log = false;
    require(first.queue.Count == 1);
    send(first, 1);
    app.Active = 1;
    fail_log = true;
    try { Pump(&first); } catch (const std::runtime_error&) {}
    fail_log = false;
    require(first.queue.Data[0] && first.queue.Data[1]);
    fail_listener = true;
    try { Pump(&first); } catch (const std::runtime_error&) {}
    fail_listener = false;
    require(!first.queue.Data[0] && first.queue.Data[1]);
    Pump(&first);
    require(delivered.back() == ids+1 && !first.queue.Count);
    require(Outstanding_Allocations() == baseline);
    // Compare a mixed backlog against one standalone allocation per event.
    // Time and era payloads must continue to point into their own event.
    app.Active = 0;
    auto append = [&](Story& owner, const Services& cb, int i) {
        int level = i;
        unsigned char pause = i & 1;
        if (i % 11 == 0) Enqueue(owner.queue, 16, nullptr, &level, &pause, cb);
        else if (i % 13 == 0) Enqueue(owner.queue, 9, nullptr, &level, nullptr, cb);
        else Enqueue(owner.queue, Unit_Proximity, &a, ids + i % 1100, nullptr, cb);
    };
    for (int i = 0; i < 10000; ++i) {
        append(first, Native_Services(), i);
        append(second, standalone, i);
    }
    for (int i = 0; i < first.queue.Count; ++i) {
        auto& x = *first.queue.Data[i];
        auto& y = *second.queue.Data[i];
        require(x.Kind == y.Kind && x.Player == y.Player && x.Owned_Level == y.Owned_Level);
        if (x.Kind == Unit_Proximity) require(x.First == y.First);
        else {
            require(x.First == &x.Owned_Level && x.Owned_Level == i);
            if (x.Kind == 16) require(x.Second == x.Text.Buffer+1 && x.Text.Buffer[1] == (i & 1));
        }
    }
    app.Active = 1;
    delivered.clear();
    Pump(&first);
    const auto expected = delivered;
    delivered.clear();
    Pump(&second, standalone);
    require(delivered == expected && !first.queue.Data && !second.queue.Data);
    require(Outstanding_Allocations() == baseline);

    // Growth during a listener must not invalidate any pointers on the stack.
    app.Active = 0;
    for (int i = 0; i < 10; ++i) send(first, i);
    require(first.queue.Count == 10 && first.queue.Capacity == 10);
    auto* initial = first.queue.Data;
    nested = ids+10;
    app.Active = 1;
    Pump(&first);
    require(first.queue.Data != initial && first.queue.Count == 1);
    require(first.queue.Data[0]->First == ids+10);
    Clear(first.queue);
    require(Outstanding_Allocations() == baseline);
    std::puts("PASS story proximity, routing, order, reentry, rollback and cleanup");
}
