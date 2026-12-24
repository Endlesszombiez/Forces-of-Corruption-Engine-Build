// Bucket hash of a std::string. Original name unknown.
#include <cstdint>
#include <string>

#include "core/hook.hpp"

// The original hashes with 64-bit FNV-1a (offset 0xcbf29ce484222325, prime
// 0x100000001b3). Only the low 32 bits are kept, and those depend only on the
// low 32 bits of each operand, so the arithmetic is done in 32 bits here. Bit 31
// is cleared, then the value is reduced with Schrage's method for the Park-Miller
// multiplier 16807 modulo 0x7fffffff (q = 127773, r = 2836). A negative result
// gets 0x7fffffff added back. The first argument is not read by the original.
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string* name) {
    std::uint32_t hash = 0x84222325u;
    for (char ch : *name) {
        hash = (hash ^ static_cast<std::uint8_t>(ch)) * 0x1b3u;
    }
    const std::uint32_t x = hash & 0x7fffffffu;
    const std::int32_t quotient = static_cast<std::int32_t>(x / 127773u);
    const std::int32_t remainder = static_cast<std::int32_t>(x % 127773u);
    std::int32_t result = remainder * 16807 - quotient * 2836;
    if (result < 0) result += 0x7fffffff;
    return result;
}
REIMPL_REPLACE(0x14011f9c0, Name_Hash_Schrage);
