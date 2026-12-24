#include "random_seed.hpp"
#include "game/camera/random.hpp"
#include "game/foundation/random_state.hpp"
namespace engine::application {
void Seed_Random_Streams(engine::timing::Performance_Counter& counter) {
    foundation::Free_Random_State()=counter.Low();
    engine::camera::Random_State()=counter.Low();
}
}
