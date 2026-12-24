#include "formatting.hpp"
#include "core/hook.hpp"
namespace leaf {
// ---- formatting wrappers ----------------------------------------------------

// 0x140022b30. Wide buffer of `count` characters, common stdio options as read
// from the option word, returns -1 on a negative result.
std::int32_t Format_Wide_Counted_IY(wchar_t* buffer, std::uint64_t count, const wchar_t* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const std::uint64_t options = foundation::formatting::Printf_Options();
    const std::int32_t result = foundation::formatting::Wide( options, buffer, count, format,
                                                           static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    return result < 0 ? -1 : result;
}

// 0x140048ec0. Narrow buffer without a size limit (count -1), options | 1.
std::int32_t Format_Narrow_Unbounded_Flagged_IY(char* buffer, const char* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const std::uint64_t options = foundation::formatting::Printf_Options();
    const std::int32_t result = foundation::formatting::Narrow( options | 1, buffer,
                                                           ~std::uint64_t{0}, format,
                                                           static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    return result < 0 ? -1 : result;
}

// 0x140087710. Wide buffer of `count` characters, options | 1.
std::int32_t Format_Wide_Counted_Flagged_IY(wchar_t* buffer, std::uint64_t count, const wchar_t* format, ...) {
    va_list arguments;
    va_start(arguments, format);
    const std::uint64_t options = foundation::formatting::Printf_Options();
    const std::int32_t result = foundation::formatting::Wide( options | 1, buffer, count, format,
                                                           static_cast<void*>(nullptr), arguments);
    va_end(arguments);
    return result < 0 ? -1 : result;
}


std::int32_t Vsprintf_Unbounded_14032f990_Entry(char* buffer, const char* format, void* arguments) {
    const std::uint64_t options = foundation::formatting::Printf_Options() | 1;
    const std::int32_t result = foundation::formatting::Narrow( options, buffer, std::uint64_t{0xffffffffffffffffULL}, format,
        static_cast<void*>(nullptr), static_cast<char*>(arguments));
    return result < 0 ? -1 : result;
}

}
namespace {void* Printf_Options_Address(){return &foundation::formatting::Printf_Options();}}
REIMPL_REPLACE(0x140022b20,Printf_Options_Address);
REIMPL_REPLACE(0x140022b30, leaf::Format_Wide_Counted_IY);
REIMPL_REPLACE(0x140048ec0, leaf::Format_Narrow_Unbounded_Flagged_IY);
REIMPL_REPLACE(0x140087710, leaf::Format_Wide_Counted_Flagged_IY);
REIMPL_REPLACE(0x14032f990, leaf::Vsprintf_Unbounded_14032f990_Entry);
