#pragma once
// EventClass / ScheduledEventClass (RTTI names): network command events. An
// event is created by its EventFactoryClass<T, N> (N is the event type),
// packed into a BitStreamClass on the sending machine, unpacked on every
// machine and executed. ScheduledEventClass events execute on a given frame.
//
// EventClass layout (0x28 bytes): RefCountClass (+0x00 vptr, +0x08 count),
// LinkedListEntryClass<EventClass> (+0x10 next, +0x18 previous), +0x20 event
// type, +0x24 sending player id. ScheduledEventClass adds +0x28 execution
// frame and a DynamicVectorClass<int> at +0x30 (0x48 bytes).
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/events/event_wire.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/render/ref_count.hpp"

class BitStreamClass;

// LinkedListEntryClass<T> (RTTI name): intrusive list links, no vtable.
template <class T>
class LinkedListEntryClass {
public:
    T* Next;       // +0x00
    T* Previous;   // +0x08
};

class EventClass : public RefCountClass, public LinkedListEntryClass<EventClass> {
public:
    static constexpr std::uintptr_t kVTable = 0x14087bd58;

    // 0x1405126c0: type -1, links cleared, sender = local player id.
    EventClass();
    // Slot 2 (scalar deleting destructor 0x140512700).
    ~EventClass() override;

    // Declaration order is vtable order, after RefCountClass's four slots.
    // Slot 4 (pure in the original): performs the event.
    virtual void Execute();
    // Slot 5: writes the event into the stream; false if it does not fit.
    virtual bool Pack(BitStreamClass* stream);
    // Slot 6: reads the event back; false on a short or missing stream.
    virtual bool Unpack(BitStreamClass* stream);
    // Slots 7/8: folded "return false" in the base; meaning unknown.
    virtual bool Unknown_Slot_7() { return false; }
    virtual bool Unknown_Slot_8() { return false; }

    std::int32_t Type;       // +0x20 the factory's N; -1 until set
    std::int32_t PlayerID;   // +0x24
};

class ScheduledEventClass : public EventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14087c750;
    static constexpr std::uintptr_t kIntVectorVTable = 0x1407ff900;
    // Width of ExecuteFrame in a packed event.
    static constexpr std::int32_t kExecuteFrameBits = 0x1a;

    // 0x140512c50.
    ScheduledEventClass();
    // Scalar deleting destructor 0x140427140.
    ~ScheduledEventClass() override;

    bool Pack(BitStreamClass* stream) override;     // 0x140512d00
    bool Unpack(BitStreamClass* stream) override;   // 0x140512ca0
    // Slot 7: folded "return true" in ScheduledEventClass.
    bool Unknown_Slot_7() override { return true; }
    // Slot 9: folded "return true"; meaning unknown.
    virtual bool Unknown_Slot_9() { return true; }

    std::int32_t ExecuteFrame;                  // +0x28 -1 until scheduled
    foundation::OwnedTrivialVector<std::int32_t> Targets;   // +0x30 original name unknown
};

static_assert(sizeof(EventClass) == 0x28);
static_assert(offsetof(EventClass, Type) == 0x20);
static_assert(offsetof(EventClass, PlayerID) == 0x24);
static_assert(sizeof(ScheduledEventClass) == 0x48);
static_assert(offsetof(ScheduledEventClass, ExecuteFrame) == 0x28);
static_assert(offsetof(ScheduledEventClass, Targets) == 0x30);
