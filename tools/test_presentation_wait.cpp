#include "game/timing/presentation_wait.hpp"
#include <cassert>
#include "game/render/motion_samples.hpp"
#include <initializer_list>

int main() {
    using namespace engine::graphics::motion;
    std::uint32_t source[12]{}, result[12]{};
    auto x = [&](float value) { source[3] = std::bit_cast<std::uint32_t>(value); };
    auto sample = [&](unsigned tick, unsigned age) {
        Scene scope(true, tick, age, 30);
        return Sample(source, result);
    };
    x(20.f);
    assert(!sample(1, 22));
    x(23.f);
    assert(sample(2, 11) && std::bit_cast<float>(result[3]) == 21.f);
    assert(sample(2, 22) && std::bit_cast<float>(result[3]) == 22.f);
    assert(!sample(2, 33) && std::bit_cast<float>(source[3]) == 23.f);
    assert(!Sample(source, result));
    Created(source);
    x(40.f);
    assert(!sample(3, 0));
    x(600.f);
    assert(!sample(4, 0));
    x(601.f);
    assert(!sample(6, 0));
    x(602.f);
    assert(sample(7, 0));
    { Scene paused(false, 7, 0, 30); assert(!Sample(source, result)); }
    x(603.f);
    assert(!sample(8, 1));
    x(604.f);
    assert(sample(9, 1));
    { Scene outer(true, 9, 5, 30);
      { Scene inner(true, 9, 6, 30); assert(!Sample(source, result)); }
      assert(Sample(source, result)); }
    engine::timing::Presentation_Wait wait;
    assert(!wait.Take(100));
    for (unsigned rate : {0u, 15u, 30u, 60u, 120u, 1001u}) {
        for (unsigned elapsed = 0; elapsed < 200; ++elapsed) {
            for (unsigned delay = 0; delay < 67; ++delay) {
                for (unsigned update : {0u, 1u, 15u, 100u}) {
                    const unsigned now = 0xfffffff0u;
                    const auto first = wait.Split(now, delay, now-elapsed, rate);
                    const auto rest = wait.Take(now+first+update);
                    assert(first <= delay);
                    assert(first + update + rest >= delay);
                    assert(first + rest <= delay);
                    if (first < delay) assert(elapsed + first >= 1000 / rate);
                    assert(!wait.Take(now));
                }
            }
        }
    }
}
