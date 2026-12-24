#include "game/lua/script/debugger_state.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/diagnostics.hpp"
// Leaf group eg: vector, string-pair, global reset and cleanup routines.
// Original names are unknown for all of them; the names describe what each
// routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"

namespace leaf_eg {
namespace {

// Object whose vtable slot 1 is called by the cleanup routine. The class is
// not identified; the call passes only `this` and ignores the result.
struct UnidentifiedSlotObject {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
};

// 28-byte element (0x1c stride): three qwords and a dword, packed to 4 bytes.
#pragma pack(push, 4)
struct Record28 {
    std::uint64_t Qword00;
    std::uint64_t Qword08;
    std::uint64_t Qword10;
    std::uint32_t Dword18;
};
#pragma pack(pop)
static_assert(sizeof(Record28) == 0x1c);
static_assert(offsetof(Record28, Qword10) == 0x10);
static_assert(offsetof(Record28, Dword18) == 0x18);

// 0x140499bc0. Original name unknown. Appends a copy of the 0x1c-byte record to
// the DynamicVectorClass at self. When the count has reached the capacity, the
// vector grows through 0x1404aa560 to capacity + max(capacity / 10, 10) first.
// Always returns true.
bool Append_Record28(DynamicVectorClass<Record28>* self, const Record28* value) {
    if (self->ActiveCount >= self->VectorMax) {
        const std::int32_t capacity = self->VectorMax;
        std::int32_t grow_by = capacity / 10;
        if (grow_by < 10) {
            grow_by = 10;
        }
        leaf::Resize_Style28_Vector_NP(self, capacity + grow_by, std::int32_t{0},
                           std::int32_t{1});
    }
    Record28* slot = &(*self)[self->ActiveCount];
    *slot = *value;
    ++self->ActiveCount;
    return true;
}

// Table of 0x20-byte game strings at +0x360 (begin) and +0x368 (end).
struct StringTableOwner {
    std::uint8_t Unknown00[0x360];
    statics::GameString* Begin360;
    statics::GameString* End368;
};
static_assert(offsetof(StringTableOwner, Begin360) == 0x360);
static_assert(offsetof(StringTableOwner, End368) == 0x368);

// Shared range test of 0x1404af1a0 and 0x1404af1f0: the pair index 2 * index
// (32-bit) must be below the element count ((end - begin) >> 5, 64-bit).
bool Pair_Index_In_Range(const StringTableOwner* owner, std::uint32_t pair) {
    const std::int64_t bytes = reinterpret_cast<std::intptr_t>(owner->End368) -
                               reinterpret_cast<std::intptr_t>(owner->Begin360);
    const auto count = static_cast<std::uint64_t>(bytes >> 5);
    return static_cast<std::uint64_t>(pair) < count;
}

// 0x1404af1a0. Original name unknown. For index i, with pair = 2 * i, returns
// the text of string `pair` when it and string pair+1 are both non-empty
// (string pair+1 is not range checked, as in the original). Otherwise null.
const char* Pair_First_Text_If_Both_Set(void* self, std::int32_t index) {
    auto* owner = static_cast<StringTableOwner*>(self);
    const auto pair = static_cast<std::uint32_t>(index) * 2u;
    if (!Pair_Index_In_Range(owner, pair)) {
        return nullptr;
    }
    const statics::GameString* first = owner->Begin360 + pair;
    if (first->Size == 0) {
        return nullptr;
    }
    const statics::GameString* second = owner->Begin360 + (pair + 1u);
    if (second->Size == 0) {
        return nullptr;
    }
    return first->c_str();
}

// 0x1404af1f0. Original name unknown. Same test as 0x1404af1a0 (pair = 2 * i,
// both strings non-empty), but returns the text of string pair+1.
const char* Pair_Second_Text_If_Both_Set(void* self, std::int32_t index) {
    auto* owner = static_cast<StringTableOwner*>(self);
    const auto pair = static_cast<std::uint32_t>(index) * 2u;
    if (!Pair_Index_In_Range(owner, pair)) {
        return nullptr;
    }
    const statics::GameString* first = owner->Begin360 + pair;
    if (first->Size == 0) {
        return nullptr;
    }
    const statics::GameString* second = owner->Begin360 + (pair + 1u);
    if (second->Size == 0) {
        return nullptr;
    }
    return second->c_str();
}

// 0x140499340. Original name unknown; no arguments. Runs the global at-exit
// cleanups of the statics table (0x14060ea30, 0x1405812c0, 0x140606690,
// 0x1406049d0), clears five global pointers at 0x140b09d38..0x140b09d58, then
// the remaining calls in order. The last call is a tail call (no result).
void Reset_Subsystem_Globals() {engine::lua::Reset_Script_Subsystems();}

// Object-relative dynamic vector (the layout of game/io/dynamic_vector.hpp).
foundation::AnyDynamicVector* Vector_At(void* self, std::uintptr_t offset) {
    return reinterpret_cast<foundation::AnyDynamicVector*>(static_cast<std::uint8_t*>(self) +
                                                           offset);
}

// 0x140499940. Original name unknown. Releases the members of the object in
// order: 0x1404a7a90(self), 0x140261530(+0x2c8), virtual slot 1 of the object
// at +0x2a0 when non-null, 0x1407d90e0(+0x278), the DynamicVectorClass
// destructors at +0x258 and +0x240 (vtable 0x1407ff8f0), +0x228, +0x210, +0x1f8
// and +0x1e0 (vtable 0x14081bde0), +0x78 (0x140875b18), +0x60 (0x140875b38),
// +0x48 and +0x30 (0x140875b28), +0x18 (0x140875b18), and finally the
// destructor of the vector at offset 0 of self (tail call in the original).
void Release_Object_Members(void* self) {
    engine::camera::Destroy_Motion_Curve(self);
}

}  // namespace
}  // namespace leaf_eg

REIMPL_REPLACE(0x140499340, leaf_eg::Reset_Subsystem_Globals);
REIMPL_REPLACE(0x140499bc0, leaf_eg::Append_Record28);
REIMPL_REPLACE(0x1404af1a0, leaf_eg::Pair_First_Text_If_Both_Set);
REIMPL_REPLACE(0x1404af1f0, leaf_eg::Pair_Second_Text_If_Both_Set);

namespace leaf {
const char* Pair_First_Text_EG(void* self,std::int32_t index){return leaf_eg::Pair_First_Text_If_Both_Set(self,index);}
const char* Pair_Second_Text_EG(void* self,std::int32_t index){return leaf_eg::Pair_Second_Text_If_Both_Set(self,index);}
}
namespace leaf {bool Append_Record28_EG(void* self,const void* value){return leaf_eg::Append_Record28(static_cast<DynamicVectorClass<leaf_eg::Record28>*>(self),static_cast<const leaf_eg::Record28*>(value));}}
