#pragma once
#include <cstdint>
namespace engine::simulation {
// Updates the sender's actual history. Valid senders use the shipped101-player
// domain; invalid indices fail before accessing the pointer array.
void Register_Frame_Information(void*,std::int32_t,std::uint32_t,std::uint32_t,std::uint32_t);
}
