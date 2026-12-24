#pragma once
#include <cstdint>

namespace engine::simulation {
struct Prediction_Vector { float X, Y, Z; };
static_assert(sizeof(Prediction_Vector) == 12);

// Writable process state, initially zero in the original image (b2c37c).
// Predict_Position_RM snapshots this once at entry; this is not a constant policy.
std::int32_t& Prediction_Rotation_Flag() noexcept;

// Borrowed process-lifetime results, overwritten by subsequent predictions.
// Keep the two buffers distinct; neither is per-object or per-thread storage.
Prediction_Vector& Linear_Prediction_Result() noexcept;
Prediction_Vector& Angular_Prediction_Result() noexcept;
}
