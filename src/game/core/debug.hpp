#pragma once
// Debug output. The retail build's Debug_Printf (0x140025760, 509 callers)
// is an empty function; calls remain in recovered code for fidelity.
inline void Debug_Printf(const char*, ...) {}
