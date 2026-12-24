#include "game/io/random_history.hpp"
#include "game/application/startup_settings.hpp"
#include "game/foundation/formatting.hpp"
#include "game/io/logging.hpp"
// Keyed lookups, locked member removal, successor lookups, text measurement
// and the formatted debug helpers. Original names are unknown for all of them.
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"

namespace leaf_f {

// 0x1401c8fc0. Walks the list at +0x90 (sentinel) and looks for an entry
// whose int id matches and whose flag byte at +0xe0 is zero. The first match
// is searched with leaf::Find_Entry_By_Name (0x1401e1ef0) and that result's
// float at +0x9c is returned. Returns 0.0f when the table is empty, nothing
// matches, or the lookup fails. The original reads the entry before its
// null check, so there is no separate null test on the entry.
float Find_Float_Field_By_Id_And_Key(KeyedFloatTable* self, std::int32_t id, const std::string* key) {
    if (self->Guard_98 == nullptr) {
        return 0.0f;
    }
    for (ListNode* node = self->Sentinel_90->Next_0; node != self->Sentinel_90; node = node->Next_0) {
        auto* entry = static_cast<KeyedFloatEntry*>(node->Value_10);
        if (entry->Skip_e0 == 0 && entry->Id_0 == id) {
            auto* found = static_cast<FloatResultObject*>(leaf::Find_Entry_By_Name(entry, key));
            if (found == nullptr) {
                return 0.0f;
            }
            return found->Value_9c;
        }
    }
    return 0.0f;
}
REIMPL_REPLACE(0x1401c8fc0, Find_Float_Field_By_Id_And_Key);

// 0x140209540. Under the owner's critical section (at +0xa0), removes `object`
// from the owner's member set. When the object's id at +0x70 matches the
// owner's id, the object's member is inserted through 0x14020a9b0 (the
// insert-if-absent helper, called with create = true) and, if that reports
// true, the object's vtable slot 0 is called; then the object is reset through
// 0x14023be00. Otherwise the member is erased through 0x14020abe0 and, if that
// found it, vtable slot 1 is called. A null object only takes the lock.

// 0x14021dc70. vsprintf_s wrapper: formats into `buffer` (`count` characters)
// with the common stdio options and the variadic arguments that follow
// `format`. Returns the character count, or -1 when the result is negative.
int Vsprintf_S_Checked(char* buffer, std::size_t count, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const std::uint64_t options = foundation::formatting::Printf_Options();
    const int result = foundation::formatting::Narrow_Secure( options, buffer, count, format,
                                         static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    return result < 0 ? -1 : result;
}
REIMPL_REPLACE(0x14021dc70, Vsprintf_S_Checked);

// 0x14025b900. Width of `text` measured on `font` (0x140270450) divided by the
// width of a reference string (0x14025e960). When `extra` is nonzero, a
// value from 0x14025e930 is scaled (divided by 600.0f, plus 0.5f, truncated)
// and added to the measured width first. A null font returns 0.0f.
float Measure_Text_Width_Ratio(const std::wstring* text, void* font, std::uint8_t extra) {
    if (font == nullptr) {
        return 0.0f;
    }
    std::int32_t width = static_cast<std::int32_t>(leaf::Measure_Wide_Text_MT(font, text));
    if (extra != 0) {
        const float scaled =
            static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair()) / 600.0f + 0.5f;
        width += static_cast<std::int32_t>(scaled);
    }
    const float numerator = static_cast<float>(width);
    const float denominator = static_cast<float>(leaf::Read_First_Of_Zeroed_Pair());
    return numerator / denominator;
}
REIMPL_REPLACE(0x14025b900, Measure_Text_Width_Ratio);

// 0x14027d370. Debug log: when the global enable byte at 0x140a7c080 is set
// and the mask at 0x140a13e10 shares a bit with `mask`, formats the message
// (at most 1023 characters) through 0x140774a48 and writes it to the file
// named by 0x140200080 with 0x140214a70.
void Log_Masked_Formatted(std::uint32_t mask, const char* format, ...) {
    if (engine::logging::Random_History() == 0) {
        return;
    }
    if ((*engine::application::Startup_Field<std::uint32_t >(&engine::application::Startup().Sync_Filter) & mask) == 0) {
        return;
    }
    char buffer[1024];
    va_list arguments;
    va_start(arguments, format);
    const std::uint64_t options = foundation::formatting::Printf_Options();
    foundation::formatting::Narrow( options | 1, buffer, std::size_t{0x3ff}, format,
                      static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    buffer[0x3ff] = '\0';
    const char* path = engine::logging::Random_History_Name();
    leaf::Log_To_File_TZ(path, buffer);
}
REIMPL_REPLACE(0x14027d370, Log_Masked_Formatted);

// 0x14028aa50. Scans the item array for `key` over all items but the last;
// on a match, looks up the object by id (0x1402aca60, recovered as
// collision::Find_Object_By_Id) in the matched item's successor's +0x18
// pointer with `argument` as the id, and returns the result. Null when nothing matches.
void* Find_Successor_Value_Call(PointerArrayOwner* self, void* key, std::uint32_t argument) {
    const std::int32_t last = self->Count_50 - 1;
    for (std::int32_t i = 0; i < last; ++i) {
        if (self->Items_48[i] == key) {
            auto* successor = static_cast<SuccessorEntry*>(self->Items_48[i + 1]);
            return collision::Find_Object_By_Id(static_cast<void*>(successor->Inner_18), argument);
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14028aa50, Find_Successor_Value_Call);

// 0x14028aaa0. Same scan as Find_Successor_Value_Call; on a match returns the
// address of the successor's inner object field at +0x498. Null otherwise.
void* Find_Successor_Field_498(PointerArrayOwner* self, void* key) {
    const std::int32_t last = self->Count_50 - 1;
    for (std::int32_t i = 0; i < last; ++i) {
        if (self->Items_48[i] == key) {
            auto* successor = static_cast<SuccessorEntry*>(self->Items_48[i + 1]);
            return successor->Inner_18->Field_498;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14028aaa0, Find_Successor_Field_498);

}  // namespace leaf_f

namespace leaf {
float Find_Float_Field_By_Id_And_Key(void* self, std::int32_t id, const std::string* key) {
    return leaf_f::Find_Float_Field_By_Id_And_Key(static_cast<leaf_f::KeyedFloatTable*>(self), id, key);
}
}
namespace leaf { void* Find_Successor_Field_498_Entry(void* self, void* key) { return leaf_f::Find_Successor_Field_498(static_cast<leaf_f::PointerArrayOwner*>(self), key); } }  // 0x14028aaa0
