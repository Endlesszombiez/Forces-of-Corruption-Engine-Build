#pragma once
#include "game/core/camera_signal_trace.hpp"
namespace engine::signals {
bool Attach_Registered_Listener(void* generator,std::int32_t signal,void* listener);
// Optional camera tracing retains its production context boundary. Attachment,
// registration and restoration themselves are shared native implementations.
camera_signal_trace::Context Capture_Attachment(void* generator,std::uint32_t signal) noexcept;
void Record_Attachment(const camera_signal_trace::Context& trace,const char* phase,void* listener,std::uintptr_t result=0) noexcept;
}
