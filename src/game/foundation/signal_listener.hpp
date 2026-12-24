#pragma once
// SignalListenerClass (RTTI name): a MultiLinkedListMember that receives
// signals from a generator it is linked to. Vtable 0x140857a30, 0x10 bytes.
// Slot 0 is the deleting destructor (140258000: unlinks, frees 0x10 bytes),
// slot 1 Receive_Signal (empty in the base, folded `_guard_check_icall`
// stub), slot 2 the folded "return true" stub (meaning not yet known).
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/render/multi_linked_list_member.hpp"

class SignalListenerClass : public MultiLinkedListMember {
public:
    static constexpr std::uintptr_t kVTable = 0x140857a30;

    // `generator` points at the generator subobject inside the sending
    // object; `data` is signal specific.
    virtual void Receive_Signal(void* generator, std::int32_t signal, void* data) {
        (void)generator;
        (void)signal;
        (void)data;
    }
    // Meaning unknown; every class seen keeps the base "return true".
    virtual bool Unknown_Slot_2() { return true; }
};

static_assert(sizeof(SignalListenerClass) == 0x10);
