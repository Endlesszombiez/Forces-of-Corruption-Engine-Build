#pragma once
#include "game/model/vertex_types.hpp"
#include "game/threading/range_jobs.hpp"

namespace model { void upgrade_legacy_vertex(void*, const void*) noexcept; }

namespace engine::graphics {
// Immutable descriptor from the built-in table. Each method is a CPU-only
// converter. No registry lookup, allocation, file access or D3D calls here.
struct Vertex_Batch {
    model::Vertex_Type type;
    const std::uint8_t* input;
    std::uint8_t* output;
    unsigned record_size, stride;

    void operator()(unsigned begin, unsigned end) const noexcept {
        auto* src = input + std::size_t(begin) * record_size;
        auto* dst = output + std::size_t(begin) * stride;
        for (unsigned i = begin; i < end; ++i, src += record_size, dst += stride) {
            if (record_size == 128) {
                std::uint8_t general[144];
                model::upgrade_legacy_vertex(general, src);
                type.Methods->Pack(&type, dst, general);
            } else {
                type.Methods->Pack(&type, dst, src);
            }
        }
    }
};
}
