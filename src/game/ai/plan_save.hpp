#pragma once
#include <cstdint>

namespace engine::ai::plan_save {
// Optional leaf chunk in a PotentialPlan. Earlier readers skip unknown
// chunks. Keep type IDs in evaluation order, including repeated entries.
inline constexpr std::uint32_t Chunk = 0x4e4c5046; // FPLN
inline constexpr std::uint32_t Version = 1;
struct Header {
    std::uint32_t version;
    std::int32_t environment;
    std::uint32_t count;
};
struct Contribution {
    std::uint32_t type;
    std::int32_t category;
};
static_assert(sizeof(Header) == 12 && sizeof(Contribution) == 8);
}
