#pragma once
#include <cstdint>
namespace engine::lua {
// Owned query entry; keep native application routing independent of Lua ABI types.
std::uint8_t Network_Debugger_Has_Active_Entries() noexcept;
}
