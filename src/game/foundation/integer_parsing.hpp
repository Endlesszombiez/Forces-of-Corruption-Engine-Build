#pragma once
#include <cstdint>
namespace foundation {
// Signed base-10 parsing using the engine-linked CRT locale and error state.
std::int32_t Parse_Integer(const char* text);
// Floating parsing uses the same engine-linked CRT locale and error state.
double Parse_Double(const char* text);
}
