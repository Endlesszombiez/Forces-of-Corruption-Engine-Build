#pragma once
namespace engine::graphics {
// Recovered renderer estimate (four bytes per base-level pixel plus mesh
// estimates), not a query of physical GPU allocations. Serialized by caller.
float* Memory_Usage_Field() noexcept;
}
