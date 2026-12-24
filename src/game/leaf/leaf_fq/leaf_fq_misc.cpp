// Leaf group fq: small list, count and flag routines. Original names are
// unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/script/diagnostics.hpp"

namespace leaf_fq {
namespace {

// ---- 0x14023c420 -----------------------------------------------------------
// Original name unknown. Returns (end - begin) < n as unsigned 32-bit values,
// where begin is the dword at +0 and end the dword at +4 (the subtraction is
// done in 32 bits, so a wrapped difference compares as a large count).
struct Begin_End_Dwords {
    std::uint32_t Begin_00;
    std::uint32_t End_04;
};
static_assert(sizeof(Begin_End_Dwords) == 8);
static_assert(offsetof(Begin_End_Dwords, End_04) == 4);

bool Count_Below_Dword(void* self, std::uint32_t n) {
    auto* range = static_cast<Begin_End_Dwords*>(self);
    const std::uint32_t count = range->End_04 - range->Begin_00;
    return count < n;
}

// ---- 0x140244070 -----------------------------------------------------------
// Original name unknown. Returns false when either argument or either
// argument's +0x10 pointer is null. Otherwise calls 0x1407ba5b0 with the
// context at this+0x58 and the two +0x10 pointers, and returns its result
// != 0. The context is loaded without a null check, as in the original.
struct Compare_Context_Owner {
    std::uint8_t Unknown00[0x58];
    void* Context_58;
};
static_assert(offsetof(Compare_Context_Owner, Context_58) == 0x58);

struct Paired_Value_Node {
    std::uint8_t Unknown00[0x10];
    void* Value_10;
};
static_assert(offsetof(Paired_Value_Node, Value_10) == 0x10);

bool Compare_Paired_Values(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    void* a_value = static_cast<Paired_Value_Node*>(a)->Value_10;
    void* b_value = static_cast<Paired_Value_Node*>(b)->Value_10;
    if (a_value == nullptr || b_value == nullptr) {
        return false;
    }
    void* context = static_cast<Compare_Context_Owner*>(self)->Context_58;
    return static_cast<std::int32_t>(leaf::Petroglyph_Same_Closure_Key(static_cast<lua50::lua_State*>(context), static_cast<const lua50::Closure*>(a_value), static_cast<const lua50::Closure*>(b_value))) != 0;
}

// ---- 0x140245650 and 0x140245c70 ------------------------------------------
// Original names unknown. Both scan a std::vector-like array of 64-byte
// elements (begin at +0x40, end at +0x48). The count is (end - begin) >> 6
// as a signed 32-bit value; an empty or negative range yields 0 / false.
// Each element is tested by its first qword (null or not).
struct Entry64 {
    std::uintptr_t First_00;
    std::uint8_t Rest_08[0x38];
};
static_assert(sizeof(Entry64) == 0x40);

struct Entry64_Owner {
    std::uint8_t Unknown00[0x40];
    Entry64* Begin_40;
    Entry64* End_48;
};
static_assert(offsetof(Entry64_Owner, Begin_40) == 0x40);
static_assert(offsetof(Entry64_Owner, End_48) == 0x48);

std::int32_t Count_Non_Null_Entries(void* self) {
    auto* owner = static_cast<Entry64_Owner*>(self);
    const std::int64_t byte_span = static_cast<std::int64_t>(
        reinterpret_cast<std::uintptr_t>(owner->End_48) -
        reinterpret_cast<std::uintptr_t>(owner->Begin_40));
    const auto count = static_cast<std::int32_t>(byte_span >> 6);
    std::int32_t non_null = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        if (owner->Begin_40[i].First_00 != 0) {
            ++non_null;
        }
    }
    return non_null;
}

bool Has_Non_Null_Entry(void* self) {
    auto* owner = static_cast<Entry64_Owner*>(self);
    const std::int64_t byte_span = static_cast<std::int64_t>(
        reinterpret_cast<std::uintptr_t>(owner->End_48) -
        reinterpret_cast<std::uintptr_t>(owner->Begin_40));
    const auto count = static_cast<std::int32_t>(byte_span >> 6);
    for (std::int32_t i = 0; i < count; ++i) {
        if (owner->Begin_40[i].First_00 != 0) {
            return true;
        }
    }
    return false;
}

// ---- 0x14024cef0 -----------------------------------------------------------
// Original name unknown. Reads the global pointer at 0x140b09e40. Returns
// false when it is null or its flag byte at +0x28 is zero. Otherwise returns
// true when ((end - begin) >> 5), read as a signed 32-bit value, is positive.
// Begin is at +0x10 and end at +0x18; the elements are 32 bytes.
struct Active_Entry_List {
    std::uint8_t Unknown00[0x10];
    std::uintptr_t Begin_10;
    std::uintptr_t End_18;
    std::uint8_t Unknown20[0x08];
    std::uint8_t Flag_28;
};
static_assert(offsetof(Active_Entry_List, Begin_10) == 0x10);
static_assert(offsetof(Active_Entry_List, End_18) == 0x18);
static_assert(offsetof(Active_Entry_List, Flag_28) == 0x28);

bool Global_Has_Active_Entries() {
    auto* list = static_cast<Active_Entry_List*>(engine::lua::Network_Debugger());
    if (list == nullptr || list->Flag_28 == 0) {
        return false;
    }
    const std::int64_t byte_span = static_cast<std::int64_t>(list->End_18 - list->Begin_10);
    return static_cast<std::int32_t>(byte_span >> 5) > 0;
}

}  // namespace
}  // namespace leaf_fq

REIMPL_REPLACE(0x14023c420, leaf_fq::Count_Below_Dword);
REIMPL_REPLACE(0x140244070, leaf_fq::Compare_Paired_Values);
REIMPL_REPLACE(0x140245650, leaf_fq::Count_Non_Null_Entries);
REIMPL_REPLACE(0x140245c70, leaf_fq::Has_Non_Null_Entry);
REIMPL_REPLACE(0x14024cef0, leaf_fq::Global_Has_Active_Entries);
std::uint8_t engine::lua::Network_Debugger_Has_Active_Entries() noexcept {return static_cast<std::uint8_t>(leaf_fq::Global_Has_Active_Entries());}
namespace leaf { bool Compare_Paired_Values_Entry(void* self, void* a, void* b) { return leaf_fq::Compare_Paired_Values(self, a, b); } }  // 0x140244070
