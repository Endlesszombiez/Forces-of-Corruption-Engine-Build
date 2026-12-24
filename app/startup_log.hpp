#pragma once
#include <Windows.h>
namespace engine::standalone {
void Startup_Log(const char*) noexcept;
void Capture_Crash(EXCEPTION_POINTERS* =nullptr) noexcept;
}
