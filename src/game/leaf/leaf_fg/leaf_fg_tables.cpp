// Leaf group fg: name, string and id-range lookups. Original names are unknown
// for all of them; the names describe what each routine does.

#include "game/foundation/byte_compare.hpp"
#include "game/leaf/leaf_fg/leaf_api_fg.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"

namespace game {
// Recovered in game/crc32.cpp (0x140215a30) and called directly.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace leaf_fg {
namespace {

// ---- 0x1402d8d40 ----------------------------------------------------------
// Original name unknown. The first argument is a C string, the second a game
// string. Returns true when the C string length equals the game string's size
// and 0x14076c5d0 (memcmp) over the string's bytes (inline buffer when the
// capacity is below 16, heap pointer otherwise) returns 0.
bool Game_String_Equals_CString(const char* text, const statics::GameString* str) {
    std::size_t length = 0;
    while (text[length] != '\0') {
        ++length;
    }
    if (str->Size != length) {
        return false;
    }
    return foundation::Compare_Byte_Spans( str->c_str(), text, length) == 0;
}
REIMPL_REPLACE(0x1402d8d40, leaf_fg::Game_String_Equals_CString);

// ---- 0x1402f4dd0 ----------------------------------------------------------
// Original name unknown. Hashes the C string with game::crc32_bytes (seed 0,
// length = its strlen), then returns the qword that 0x1402dc560 finds for that
// 32-bit key in the map inline at +0x640 (the lookup's address is dereferenced
// without a null check, as in the original).
struct NameMapOwner {
    std::uint8_t Unknown00[0x640];
    std::uint8_t Map_640[1];  // The map object starts here; its size is not needed.
};
static_assert(offsetof(NameMapOwner, Map_640) == 0x640);

std::uint64_t Find_Value_By_Name_Crc(void* self, const char* name) {
    auto* owner = static_cast<NameMapOwner*>(self);
    std::size_t length = 0;
    while (name[length] != '\0') {
        ++length;
    }
    std::uint32_t key = game::crc32_bytes(name, static_cast<std::uint32_t>(length), 0U);
    auto* value = static_cast<std::uint64_t*>(leaf::Tree_Qword_Value_TB(static_cast<void*>(owner->Map_640),
                                               reinterpret_cast<const std::uint32_t*>(&key)));
    return *value;
}
REIMPL_REPLACE(0x1402f4dd0, leaf_fg::Find_Value_By_Name_Crc);

// ---- 0x1402f4e20 ----------------------------------------------------------
// Original name unknown; rcx is not read. For each id from lo to hi (nothing when
// lo > hi) the object Global_Table72_Value(id) is taken. When it is non-null, its
// Root_Slot(object, 0) is non-null and 0x1403973b0 of that slot equals target,
// the object is returned. Otherwise the routine returns null.
void* Find_Id_Range_Object_Linked_To(void* /*rcx: not read by the original*/, std::int32_t lo, std::int32_t hi,
                                     void* target) {
    if (lo > hi) {
        return nullptr;
    }
    for (std::int32_t id = lo; id <= hi; ++id) {
        const std::uint64_t raw = leaf_c::Global_Table72_Value(id);
        if (raw == 0) {
            continue;
        }
        const std::uint64_t slot = leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(raw), 0);
        if (slot == 0) {
            continue;
        }
        if (static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(reinterpret_cast<void*>(slot))) == target) {
            return reinterpret_cast<void*>(raw);
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402f4e20, leaf_fg::Find_Id_Range_Object_Linked_To);

}  // namespace
}  // namespace leaf_fg

namespace leaf_fg {
std::uint64_t Find_Value_By_Name_Crc_Entry(void* owner,const char* name){
    return Find_Value_By_Name_Crc(owner,name);
}
}

namespace leaf_fg {
bool Game_String_Equals_CString_Entry(const char* text,const void* value){
    return Game_String_Equals_CString(text,static_cast<const statics::GameString*>(value));
}
}
