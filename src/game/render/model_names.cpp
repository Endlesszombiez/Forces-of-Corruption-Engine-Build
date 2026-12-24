#include "model_names.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include <cstddef>
namespace {
// Table owner used by the string-index search: Count and a holder whose
// string array begins at +0x18.
struct StringTableHolder {
    std::uint8_t Unknown00[0x18];
    game_stl::String* Entries;
};
static_assert(sizeof(StringTableHolder) == 0x20);

struct StringTableOwner {
    StringTableHolder* Holder;
    std::int32_t Count;
};
static_assert(offsetof(StringTableOwner, Count) == 0x8);

struct String_Table_Owner_RW { std::uint8_t Pad[0xe8]; void* Table; };
static_assert(offsetof(String_Table_Owner_RW,Table)==0xe8);
}
namespace engine::graphics {
// 140145fb0. Index of the key in a table of strings: the first entry whose
// text the comparator 0x140775fec reports equal (0), or -1.
std::int32_t Find_Model_String_Index(void* self, const char* key) {
    auto* owner=static_cast<StringTableOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count; ++i) {
        game_stl::String* entry = &owner->Holder->Entries[i];
        if (foundation::Compare_Case_Insensitive(key, entry->c_str()) == 0) return i;
    }
    return -1;
}

REIMPL_REPLACE(0x140145fb0,Find_Model_String_Index);
}
namespace leaf {
// Hierarchy skeleton pointer is at +e8. Keep the actual table search connected.
std::int32_t Find_Owner_String_Index_RW(void* self, const char* key) {
    return engine::graphics::Find_Model_String_Index(static_cast<String_Table_Owner_RW*>(self)->Table,key);
}
REIMPL_REPLACE(0x14012d2a0, leaf::Find_Owner_String_Index_RW);
}
