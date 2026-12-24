#include "random_state.hpp"
namespace engine::simulation {
namespace {std::uint32_t state=0xf0f0f0f0u;}
std::uint32_t& Random_State() noexcept {
 if(random_observer)random_observer(state,updating_object);
 return state;
}
void Seed_From_Mode_Manager(const void* manager) noexcept {
 auto* bytes=static_cast<const unsigned char*>(manager);
 state=*reinterpret_cast<const std::uint32_t*>(bytes+(bytes[0xe8]?0xe4:0xe0));
}
}
