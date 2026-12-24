#pragma once
#include "core/imports.hpp"
#include <cstddef>
namespace reimpl {
// Native imports own stable, writable slots for the process lifetime. Middleware
// is loaded lazily from this absolute directory (default: beside the native EXE).
// Configure before starting workers; already-loaded modules remain retained.
bool set_import_dependency_directory(const wchar_t* directory) noexcept;
void** try_native_import_slot(Import id, unsigned long* error) noexcept;
// Explicit proxy compatibility: publish a complete host-IAT slot map before hooks.
void bind_host_import_slots(void*** slots) noexcept;
void resolve_host_imports() noexcept;
}
