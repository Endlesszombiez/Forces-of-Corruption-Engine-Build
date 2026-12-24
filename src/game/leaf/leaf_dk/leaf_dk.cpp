#include "game/ai/perception_lifetime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group leaf_dk: small original routines. Original names unknown unless
// noted. Each one is a free function; the object is the first parameter.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"

namespace {

// Pointer vector (begin at +0x00, end at +0x08, 8-byte elements) with an
// index field at +0x18. Original name unknown.
struct PointerVectorIndexed {
    void** Begin;                 // +0x00
    void** End;                   // +0x08
    std::uint8_t Pad0[0x08];      // +0x10
    std::uint32_t Index;          // +0x18
};
static_assert(sizeof(PointerVectorIndexed) == 0x20);
static_assert(offsetof(PointerVectorIndexed, End) == 0x08);
static_assert(offsetof(PointerVectorIndexed, Index) == 0x18);

// Object with a flag byte at +0xa0, a float at +0xa4 and a pointer at +0xe8.
// Original name unknown.
struct FloatFlagRecord {
    std::uint8_t Pad0[0xa0];      // +0x00
    std::uint8_t Flag;            // +0xa0
    std::uint8_t Pad1[3];         // +0xa1
    float Value;                  // +0xa4
    std::uint8_t Pad2[0xe8 - 0xa8];
    void* Pending;                // +0xe8
};
static_assert(offsetof(FloatFlagRecord, Flag) == 0xa0);
static_assert(offsetof(FloatFlagRecord, Value) == 0xa4);
static_assert(offsetof(FloatFlagRecord, Pending) == 0xe8);

// Record initialized by 0x1405ee0e0 (0x30 bytes used). Original name unknown.
struct InitRecord {
    std::uint64_t Field00;        // +0x00, cleared
    std::int64_t Field08;         // +0x08, set to -1
    std::uintptr_t Field10;       // +0x10, set from the second argument
    std::uint64_t Field18;        // +0x18, cleared
    std::uint64_t Field20;        // +0x20, cleared
    std::uint16_t Field28;        // +0x28, cleared
    std::uint8_t Pad0[2];         // +0x2a
    std::int32_t Field2C;         // +0x2c, set to -1
};
static_assert(offsetof(InitRecord, Field08) == 0x08);
static_assert(offsetof(InitRecord, Field10) == 0x10);
static_assert(offsetof(InitRecord, Field20) == 0x20);
static_assert(offsetof(InitRecord, Field28) == 0x28);
static_assert(offsetof(InitRecord, Field2C) == 0x2c);

// Owner link inside the 0x70-byte TacticalAIManagerClass object.
struct ManagerOwnerLink {
    std::uint8_t Pad0[0x28];      // +0x00
    void* Owner;                  // +0x28
};
static_assert(offsetof(ManagerOwnerLink, Owner) == 0x28);

constexpr std::uint64_t kTacticalAIManagerSize = 0x70;

}  // namespace

// Returns element `Index` (field +0x18) of a pointer vector. When the index is
// not below the element count it is clamped to the last element, and an empty
// vector gives nullptr. The index is a 32-bit field, zero-extended before the
// unsigned 64-bit comparison.
void* Pointer_Vector_Indexed_Or_Last(void* self) {
    auto* vec = static_cast<PointerVectorIndexed*>(self);
    const std::uint64_t count = static_cast<std::uint64_t>(vec->End - vec->Begin);
    if (count == 0) return nullptr;
    std::uint64_t index = vec->Index;
    if (index >= count) {
        // Original: lea edx, [rax - 1], a 32-bit value zero-extended.
        index = static_cast<std::uint32_t>(count - 1);
    }
    return vec->Begin[index];
}
REIMPL_REPLACE(0x1405d7ee0, Pointer_Vector_Indexed_Or_Last);

// Resets the record's float value and flag. When the pending pointer at +0xe8
// is set, the original first calls 0x1405dafa0 with rcx = this. The entry rdx is
// not touched by this function, so it is passed through to the callee unchanged.
// The float constant at 0x140b153bc is writable data and is read at run time.
void Reset_Float_Flag_Record(void* self, std::uintptr_t /*rdx: not read*/) {
    auto* rec = static_cast<FloatFlagRecord*>(self);
    if (rec->Pending != nullptr) {
        leaf::Build_Hero_Model_ACY(self);  // 0x1405dafa0 does not read rdx
    }
    rec->Value = *engine::simulation::Synchronizer_Field<float,0xb09c>();
    rec->Flag = 0;
}
REIMPL_REPLACE(0x1405db390, Reset_Float_Flag_Record);

// Initializes a record: clears the pointer-sized fields, sets +0x08 and +0x2c to
// -1, stores the second argument at +0x10 with full width, and returns self.
void* Init_Record_With_Value(void* self, std::uintptr_t value) {
    auto* rec = static_cast<InitRecord*>(self);
    rec->Field00 = 0;
    rec->Field08 = -1;
    rec->Field10 = value;
    rec->Field18 = 0;
    rec->Field20 = 0;
    rec->Field28 = 0;
    rec->Field2C = -1;
    return self;
}
REIMPL_REPLACE(0x1405ee0e0, Init_Record_With_Value);

// Creates a TacticalAIManagerClass object (0x70 bytes) for an owner. A null owner
// returns nullptr without allocating. The owner pointer is stored at +0x28 of the
// object returned by the constructor. The original stores through a null result
// if operator new fails; that path is not reproduced (operator new does not
// return null here).
void* Create_Tactical_AI_Manager_For_Owner(void* owner) {return engine::ai::New_Tactical_Manager(owner);}
REIMPL_REPLACE(0x1405f5110, Create_Tactical_AI_Manager_For_Owner);

namespace leaf { void* Init_Record_With_Value(void* self, std::uintptr_t value) { return ::Init_Record_With_Value(self, value); } }  // 0x1405ee0e0
