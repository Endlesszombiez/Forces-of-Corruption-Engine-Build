#pragma once
// IRootClass / RootClass (RTTI names): the interface-query root of the game
// object classes. IRootClass is vptr-only; its three slots are AddRef,
// Release and Get_Interface. RootClass adds the RefCountClass subobject at
// +0x08, so the primary vtable (0x14085ede8) and the RefCountClass vtable
// (0x14085ee08, thunks back to the primary slots) both exist. BehaviorClass
// and GameObjectClass derive from it.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/render/ref_count.hpp"

class IRootClass {
public:
    // Declaration order is vtable order. No virtual destructor: the
    // original's primary vtable has none (deletion goes through the
    // RefCountClass subobject).
    virtual std::uint32_t AddRef() = 0;
    virtual std::uint32_t Release() = 0;
    // Slot 2: returns the object implementing interface `id`, or null.
    virtual void* Get_Interface(std::int32_t id) = 0;
};

class RootClass : public IRootClass, public RefCountClass {
public:
    // 0x14033fb50 (add rcx, 8; jmp RefCountClass::AddRef).
    std::uint32_t AddRef() override { return RefCountClass::AddRef(); }
    // 0x140340890 (add rcx, 8; jmp RefCountClass::Release).
    std::uint32_t Release() override { return RefCountClass::Release(); }
    // 14017d070 is the linker-folded "return 0" stub.
    void* Get_Interface(std::int32_t) override { return nullptr; }
};

static_assert(sizeof(IRootClass) == 0x08);
static_assert(sizeof(RootClass) == 0x18);
