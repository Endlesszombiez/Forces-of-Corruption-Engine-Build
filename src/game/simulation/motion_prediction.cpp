#include "motion_prediction.hpp"
#include <cstddef>

namespace engine::simulation {
namespace {
std::int32_t rotation_flag = 0;
// Original results b2ec18 and b2ec28 are 16 bytes apart and zero-filled.
struct alignas(8) Prediction_Results {
    Prediction_Vector Linear;
    std::uint32_t Reserved0c;
    Prediction_Vector Angular;
    std::uint32_t Reserved1c;
};
static_assert(offsetof(Prediction_Results, Angular) == 0x10);
static_assert(sizeof(Prediction_Results) == 0x20);
Prediction_Results results{};
}
std::int32_t& Prediction_Rotation_Flag() noexcept { return rotation_flag; }
Prediction_Vector& Linear_Prediction_Result() noexcept { return results.Linear; }
Prediction_Vector& Angular_Prediction_Result() noexcept { return results.Angular; }
}
