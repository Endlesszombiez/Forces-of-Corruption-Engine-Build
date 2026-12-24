#include "quaternion_axis_table.hpp"
namespace foundation {
namespace {
// Original writable .data a155d8..a155e3; signed axis indices, no owned lifetime.
alignas(8) constinit std::int32_t next_axes[3]{1,2,0};
}
const std::int32_t* Quaternion_Next_Axes() noexcept {return next_axes;}
}
