#pragma once
// Helpers shared by the dp_c data packs. Original names are unknown.
#include <cstdint>

// Object held through a data pack's pointer slot. The original releases it with
// a virtual call to vtable slot 1 passing only `this` (a tail jmp in the
// destructor and in Load, which then nulls the slot).
class ReferencedObjectClass {
public:
    virtual void Slot0() = 0;    // slot 0, unused by these data packs
    virtual void Release() = 0;  // slot 1
};
