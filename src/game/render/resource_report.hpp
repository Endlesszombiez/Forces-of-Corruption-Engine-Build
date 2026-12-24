#pragma once
#include <cstdio>
#include <cstdint>
namespace engine::graphics {
// Reports the actual remaining registry in link order. Caller serializes with
// resource mutation. Null stream is an error; resources are never released here.
std::uint32_t Report_Render_Resources(std::FILE* output=stderr);
}
