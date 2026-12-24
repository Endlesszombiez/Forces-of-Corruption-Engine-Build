#pragma once
#include "reference_identity_maps.hpp"
namespace foundation {
// Engine-owned shared save/load mode. Calls intentionally do not restore prior mode.
bool reference_fixup_mode() noexcept;
void set_reference_fixup_mode(bool alternate) noexcept;
void report_reference_fixup_miss(std::uint64_t saved,std::uint64_t auxiliary,std::int32_t flags);
}
