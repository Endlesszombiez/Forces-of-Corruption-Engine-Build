#pragma once
#include <cstdint>
namespace net {
// ConnectionClass event ABI. Owner serializes state changes with service and
// packet dispatch; this callback alone does not make legacy connection code safe
// for concurrent service/destruction.
std::uint8_t Connection_Event(std::uint32_t event,void* connection) noexcept;
}
namespace leaf {
bool Connection_Error_Callback_SQ(std::int32_t error,void* connection);
}
