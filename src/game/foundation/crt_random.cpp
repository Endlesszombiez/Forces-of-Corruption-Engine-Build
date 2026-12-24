#include "crt_random.hpp"
#include "core/hook.hpp"
#include <cstdlib>
namespace foundation {
static_assert(sizeof(int)==4 && sizeof(unsigned int)==4 && RAND_MAX==0x7fff);
std::int32_t Crt_Random() noexcept {return std::rand();}
void Seed_Crt_Random(std::uint32_t seed) noexcept {std::srand(seed);}
}
// Keep both public entry points on the same native CRT instance when hooked.
REIMPL_REPLACE(0x1407825f4,foundation::Crt_Random);
REIMPL_REPLACE(0x140782620,foundation::Seed_Crt_Random);
