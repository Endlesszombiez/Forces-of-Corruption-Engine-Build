#include "era_parameter.hpp"
#include "core/hook.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>

namespace leaf_ej {
// ---- StoryEventBeginEraClass ------------------------------------------------

struct StoryEventBeginEraFields {
    std::uint8_t Pad_00[0x364];
    std::uint32_t Dword_364;
};
static_assert(offsetof(StoryEventBeginEraFields, Dword_364) == 0x364);

// 0x1404641b0: StoryEventBeginEraClass slot 2. Original name unknown.
// rdx (the flag) nonzero: returns at once (the jne lands on a bare ret). Otherwise
// r8 points at a game string pointer. Signed decimal parsing preserves the
// resulting 32-bit pattern in the dword at +0x364.
// The parsed value stays in eax at the ret; it is returned (the flag path
// leaves rax untouched in the original; 0 here).
std::uint32_t StoryEventBeginEraClass_Parse_Name_Into_364(void* self, std::uint32_t flag, void* name_ref) {
    if (flag != 0) {
        return 0;
    }
    auto* text = *static_cast<statics::GameString* const*>(name_ref);
    std::uint32_t value = static_cast<std::uint32_t>(foundation::Parse_Integer(text->c_str()));
    static_cast<StoryEventBeginEraFields*>(self)->Dword_364 = value;
    return value;
}
REIMPL_REPLACE(0x1404641b0, leaf_ej::StoryEventBeginEraClass_Parse_Name_Into_364);

}  // namespace leaf_ej
