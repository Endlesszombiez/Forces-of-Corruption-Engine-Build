#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
std::array<const char*,28>& Color_Name_Table() noexcept;
const char* Color_Name(std::int32_t index) noexcept;
std::int32_t Color_Name_Index(const char* text,std::size_t size) noexcept;
}
