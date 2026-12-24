#pragma once
// BehaviorClass (RTTI name): abstract base of the ~150 game object behaviors
// (IdleBehaviorClass, HintBehaviorClass, locomotors, ...). 0x40 bytes:
//   +0x00 primary vptr (IRootClass slots, then behavior slots), 26 slots
//   +0x08 RefCountClass subobject (vtable 0x140878cb0, thunks to slots 0/1)
//   +0x18 SignalListenerClass subobject (vtable 0x140878cd8)
//   +0x28 owning game object
// A behavior has no reference count of its own: AddRef, Release and
// Get_Interface forward to the owner.
//
// Ctor 0x1404c32d0, dtor 0x1404c3310, deleting dtor 0x1404c3360 (secondary
// thunks 0x1404c3070 / 0x1404c307c). Slot names marked "unknown" have no
// recovered meaning yet; their argument lists are not yet recovered either,
// so do not call them from recovered code until they are.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/foundation/root_class.hpp"
#include "game/foundation/signal_listener.hpp"

class GameObjectClass;

class BehaviorClass : public RootClass, public SignalListenerClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140878bd8;

    // Original vtables at +0x08 / +0x18 of the BehaviorClass vtable set.
    static constexpr std::uintptr_t kRefCountVTable = 0x140878cb0;
    static constexpr std::uintptr_t kListenerVTable = 0x140878cd8;

    // 0x1404c32d0. Native base lifetime; unmigrated derived constructors
    // still install their recovered tables with Use_Original_VTables.
    BehaviorClass();
    ~BehaviorClass() override;

    // Declaration order is vtable order (primary vtable).
    // Slots 0-2 (IRootClass): forward to the owner, or return 0 without one.
    std::uint32_t AddRef() override;
    std::uint32_t Release() override;
    void* Get_Interface(std::int32_t id) override;
    // Slot 3 (pure in the original): returns `this` when `id` is this
    // behavior's type id, else null. Get_Interface asks here before asking
    // the owner. Not pure here so that the base constructor can be
    // registered; the body is the original's _purecall.
    virtual void* Get_Behavior_Interface(std::int32_t id);
    // Slot 4: folded "return false" in the base. Unknown.
    virtual bool Unknown_Slot_4() { return false; }
    // Slot 5: update period in frames; 0 or 1 means every frame (base 0).
    virtual std::int32_t Get_Update_Period() { return 0; }
    // Slot 6: the periodic update, called with the owning object and the
    // current frame. Overrides call the base first, which schedules the next
    // update (NextUpdateFrame = UpdateDelay + frame). Every implementation
    // seen returns kUpdateResult (0x650000).
    virtual std::uint32_t Update(GameObjectClass* object, std::int32_t frame);
    // Slot 7: called with the owning object; empty in the base. Original
    // name unknown (Idle uses it to arm a random idle timer on the object).
    virtual void Initialize_Object(GameObjectClass* object) { (void)object; }
    // Slot 8 (pure in the original): the RTTI-style class name string.
    virtual const char* Get_Name();
    // Slot 9: attaches to `object` and picks a random first update frame.
    virtual void Attach_To_Object(GameObjectClass* object);
    // Slot 10: like slot 9 but keeps an already scheduled frame and the counter.
    virtual void Reattach_To_Object(GameObjectClass* object);
    // Slot 11: empty in the base. Takes an object (HideWhenFogged reads it
    // in rdx); meaning unknown.
    virtual void Unknown_Slot_11(GameObjectClass* /*object*/) {}
    // Slot 12: stores the owner only (0x14018cfa0, a "store at +0x28" body
    // linker-folded with 124 slots of unrelated classes; not registered).
    virtual void Set_Owner(GameObjectClass* object) { Owner = object; }
    // Slots 13-15: empty in the base. Unknown.
    virtual void Unknown_Slot_13() {}
    virtual void Unknown_Slot_14() {}
    virtual void Unknown_Slot_15() {}
    // Slot 16: signal 0x28 from a generator; `sender` is the sending object.
    virtual void On_Signal_40(GameObjectClass* owner, void* sender) {
        (void)owner;
        (void)sender;
    }
    // Slot 17: signal 1 from a generator; `sender` is the sending object.
    virtual void On_Signal_1(void* sender, void* data) {
        (void)sender;
        (void)data;
    }
    // Slot 18: empty in the base. Unknown.
    virtual void Unknown_Slot_18() {}
    // Slot 19: returns a static 8-byte record describing the owner
    // (0x1403956c0, not recovered).
    virtual const void* Get_Owner_Record();
    // Slot 20: folded "return true". Unknown.
    virtual bool Unknown_Slot_20() { return true; }
    // Slot 21: empty in the base. Unknown.
    virtual void Unknown_Slot_21() {}
    // Slot 22: folded "return false". Unknown.
    virtual bool Unknown_Slot_22() { return false; }
    // Slots 23/24: Counter - 1 / Counter + 1, floored at 0 (behavior_base.cpp).
    virtual void Count_Down();
    virtual void Count_Up();
    // Slot 25: folded "return 0". Unknown.
    virtual std::int32_t Unknown_Slot_25() { return 0; }

    // Installs the three original vtables of a BehaviorClass-derived class
    // (primary, RefCountClass at +0x08, SignalListenerClass at +0x18).
    void Use_Original_VTables(std::uintptr_t primary, std::uintptr_t ref_count,
                              std::uintptr_t listener);

    static constexpr std::uint32_t kUpdateResult = 0x650000;

    // SignalListenerClass slot 1 (vtable at +0x18): 1404c30c0.
    void Receive_Signal(void* generator, std::int32_t signal, void* data) override;

    GameObjectClass* Owner;         // +0x28
    std::int32_t NextUpdateFrame;   // +0x30 0 = not scheduled
    std::int32_t UpdateDelay;       // +0x34 constructor sets 1
    std::int32_t Unknown38;         // +0x38 not set by the base constructor
    std::int32_t Counter;           // +0x3c
};

static_assert(sizeof(BehaviorClass) == 0x40);
static_assert(offsetof(BehaviorClass, Owner) == 0x28);
static_assert(offsetof(BehaviorClass, NextUpdateFrame) == 0x30);
static_assert(offsetof(BehaviorClass, UpdateDelay) == 0x34);
static_assert(offsetof(BehaviorClass, Counter) == 0x3c);
