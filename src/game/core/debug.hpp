#pragma once
#include "game/io/verbose_log.hpp"
#include <source_location>

// Retail's empty Debug_Printf never consumed its varargs. Some recovered
// arguments are opaque pointers. Record the call site and message template
// without interpreting those arguments as strings or format directives.
struct Debug_Site {
    const char* Pattern;
    std::source_location Location;
    constexpr Debug_Site(const char* pattern, std::source_location site = std::source_location::current())
        : Pattern(pattern), Location(site) {}
};
inline void Debug_Printf(Debug_Site site, ...) {
    if (engine::verbose::Enabled() && site.Pattern)
        engine::verbose::Debug_Event(site.Location.function_name(), site.Location.line(), site.Pattern);
}
