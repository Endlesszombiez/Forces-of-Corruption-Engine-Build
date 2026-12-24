#pragma once
#include <array>
#include <cstdint>
namespace behaviors {
// Exact shipped slot layout; custom planetary signatures use native registered bodies.
struct Planetary_Dispatch {
    std::array<void*,26> Primary;
    std::array<void*,4> Reference;
    std::array<void*,3> Listener;
};
// Listener slot1 uses the void signal ABI;signal0x10 binds the existing native detach member.
void Receive_Planetary_Signal(void* listener,void* generator,std::int32_t signal,void* data);
const Planetary_Dispatch& Native_Planetary_Dispatch();
void Install_Planetary_Dispatch(void* object);
void* Delete_Planetary_Behavior(void* object,std::uint32_t flags);
}
