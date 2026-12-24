#pragma once
#include <d3d9.h>
namespace engine::graphics {
// Seconds from the engine clock origin: unsigned32 millisecond subtraction,
// then float conversion and scaling, matching the recovered frame clock.
float Current_Render_Frame_Time() noexcept;
// Lazily initialized from the native clock. Like presentation/statistics, this
// state belongs to the serialized render thread and survives device resets.
float& Last_Render_Frame_Time() noexcept;
// Sample time before presentation, then complete presentation/reloads/deferred
// release, statistics, primitive range reset and finally publish the sample.
// Presentation HRESULTs still advance bookkeeping as recovered. A resource
// exception propagates before statistics/reset/time publication; completion's
// already consumed presentation/reloads retain their existing ownership.
HRESULT Advance_Render_Frame_Time();
}
