#pragma once
#include <cstdint>
namespace engine::graphics {
struct List_Type { const void* Name; const List_Type* Next; std::uint64_t Id; };
}
