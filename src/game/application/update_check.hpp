#pragma once
#include <cstdint>

namespace engine::updates {
void Start_Check() noexcept;
std::uint64_t Available() noexcept;
void Open_Release() noexcept;
}
