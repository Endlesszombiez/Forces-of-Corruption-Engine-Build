#pragma once

namespace foundation {
// Original a289c0: one shared writable 104-byte movement-order fallback.
// The record retains mutations for the lifetime of this process.
void* Movement_Order_Fallback() noexcept;
}

#include <cstdint>
namespace foundation {
// Original41af60;indexed borrowed0x68 record at owner+e8/f0,otherwise same fallback.
void* Movement_Order_At(void*,std::uint32_t);
}

namespace foundation {
// Original41a580: borrowed first f8/100 record iff signed wrapped count!=0;
// otherwise the existing writable Movement_Order_Fallback.
void* First_Movement_Order(void*) noexcept;
}
