#include "game/leaf/leaf_fx/leaf_api_fx.hpp"
#include "game/config/game_constants.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group fx: searches over global tables. Original names are unknown for
// every routine; the names describe what each one does.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"

namespace leaf_fx {
namespace {

// Object field used by 0x1402f58d0.
struct Owner_F0 {
    std::uint8_t Pad_0[0xf0];
    std::int32_t Value_f0;
};
static_assert(offsetof(Owner_F0, Value_f0) == 0xf0);

// Record of the table at 0x830 (begin) and 0x838 (end) of 0x1403733f0's object:
// a game string key followed by a dword value, 0x28 bytes each.
struct Named_Int_Record {
    statics::GameString Name_0;
    std::int32_t Value_20;
    std::uint8_t Gap_24[4];
};
static_assert(offsetof(Named_Int_Record, Value_20) == 0x20);
static_assert(sizeof(Named_Int_Record) == 0x28);

struct Named_Int_Table {
    std::uint8_t Pad_0[0x830];
    Named_Int_Record* Begin_830;
    Named_Int_Record* End_838;
};
static_assert(offsetof(Named_Int_Table, Begin_830) == 0x830);
static_assert(offsetof(Named_Int_Table, End_838) == 0x838);

// ---- 0x1402e6770 -----------------------------------------------------------
// Original name unknown. Returns true when the gate 0x140447140(arg3) is false,
// the byte at 0x140b305ea is set and 0x1403a0910(arg3) is true, and some entry of
// the 0x20-byte table at 0x140b16810 (count 0x140b16818) is accepted by
// 0x1402e6fe0(self, arg2, arg3, entry) (its result must be exactly 1).
bool Any_Global_Entry_Accepts(void* self, void* arg2, void* arg3) {
    if (!statics::Contains_Pointer<0x2f0, 0x2f8>(engine::tutorial::Field<void>(0x0), arg3) &&
        *engine::tutorial::Field<std::uint8_t>(0x29a) != 0 &&
        leaf::Target_Field_2f4_Not_Minus_One(arg3)) {
        for (std::int32_t index = 0; index < *engine::config::Game_Constants_Field<std::int32_t,0x1018>(); ++index) {
            std::uint8_t* base = *engine::config::Game_Constants_Field<std::uint8_t*,0x1010>();
            void* entry = base + static_cast<std::int64_t>(index) * 0x20;
            if (static_cast<std::uint8_t>(leaf::Dispatch_Child_Event_VO(self, arg2, arg3, entry)) == 1) {
                return true;
            }
        }
    }
    return false;
}

// Shared scan of 0x1402f58d0 and 0x1402f5990. Walks the 72-byte global table
// (0x140347b50) from index first while index <= *limit_global + limit_bias. An
// entry is taken when it is non-null, 0x14034ce60 says it has no flag-2 in its
// chain, and 0x14034c770(entry, 0) equals key. The first such entry is flashed
// through 0x1402f50c0 (arrow = 1, duration = 0.5, style = 3, text passed on) and
// that callee's rax is returned. When nothing matches, the result is the
// zero-extended eax the original leaves: limit_global + limit_bias.
std::uintptr_t Flash_First_Command_Matching_Root(void* self, std::uint64_t key, std::int32_t first,
                                                 std::uintptr_t limit_global, std::int32_t limit_bias,
                                                 std::uintptr_t text) {
    std::int32_t index = first;
    std::int32_t limit = *engine::config::Game_Constants_Offset<std::int32_t>(limit_global) + limit_bias;
    while (index <= limit) {
        const auto component = static_cast<std::uintptr_t>(leaf_c::Global_Table72_Value(index));
        auto* object = reinterpret_cast<leaf_c::FlagNode*>(component);
        if (component != 0 && !leaf_c::Has_Flag2_In_Chain(object) &&
            leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(component), 0) == key) {
            // 0x1402f50c0 is void (rax is a leftover on every path): return 0 here.
            leaf::Flash_Command_Component_ZE(self, reinterpret_cast<void*>(component), std::uint8_t{1}, 0.5f,
                                                std::uint32_t{3}, reinterpret_cast<const char*>(text));
            return 0;
        }
        ++index;
        limit = *engine::config::Game_Constants_Offset<std::int32_t>(limit_global) + limit_bias;
    }
    return static_cast<std::uint32_t>(limit);
}

// ---- 0x1402f58d0 -----------------------------------------------------------
// Original name unknown. Flashes the first table-72 command whose root slot
// equals the signed dword at +0xf0 of the second argument (scan starts at 10,
// limit 0x140b279f4 + 9). Returns the flash callee's rax, or the limit value
// when nothing matched.
std::uintptr_t Flash_First_Command_By_Owner_F0(void* self, const Owner_F0* owner, std::uintptr_t text) {
    const auto key = static_cast<std::uint64_t>(static_cast<std::int64_t>(owner->Value_f0));
    return Flash_First_Command_Matching_Root(self, key, 10, 0x121f4, 9, text);
}

// ---- 0x1402f5990 -----------------------------------------------------------
// Original name unknown. Same scan as 0x1402f58d0 with the key given as a dword
// argument (sign-extended) and the scan running from 0x1a5 to 0x140b279f0 + 0x1a4.
std::uintptr_t Flash_First_Command_By_Id(void* self, std::int32_t id, std::uintptr_t text) {
    const auto key = static_cast<std::uint64_t>(static_cast<std::int64_t>(id));
    return Flash_First_Command_Matching_Root(self, key, 0x1a5, 0x121f0, 0x1a4, text);
}

// ---- 0x1403733f0 -----------------------------------------------------------
// Original name unknown. With a null key returns 0. Otherwise returns the value
// of the first record (0x28 bytes, value at +0x20) whose game-string name equals
// the key under _stricmp (0x140775fec), or 5 when no record matches (the
// .rdata float 5.0 at 0x140875fe0 converted by cvttss2si).
std::int32_t Find_Named_Int_Or_Five(void* self, const statics::GameString* key) {
    if (key == nullptr) {
        return 0;
    }
    auto* table = static_cast<Named_Int_Table*>(self);
    for (Named_Int_Record* record = table->Begin_830; record != table->End_838; ++record) {
        if (foundation::Compare_Case_Insensitive(record->Name_0.c_str(), key->c_str()) == 0) {
            return record->Value_20;
        }
    }
    return static_cast<std::int32_t>(5.0f);
}

}  // namespace
}  // namespace leaf_fx

REIMPL_REPLACE(0x1402e6770, leaf_fx::Any_Global_Entry_Accepts);
REIMPL_REPLACE(0x1402f58d0, leaf_fx::Flash_First_Command_By_Owner_F0);
REIMPL_REPLACE(0x1402f5990, leaf_fx::Flash_First_Command_By_Id);
REIMPL_REPLACE(0x1403733f0, leaf_fx::Find_Named_Int_Or_Five);

std::int32_t leaf_fx::Find_Named_Int_Or_Five_Entry(void* owner,const statics::GameString* key) {
    return Find_Named_Int_Or_Five(owner,key);
}
