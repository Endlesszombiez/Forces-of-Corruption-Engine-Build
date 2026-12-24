#include "attachment.hpp"
namespace engine::signals {
camera_signal_trace::Context Capture_Attachment(void* generator,std::uint32_t signal) noexcept{return camera_signal_trace::Capture(generator,signal);}
void Record_Attachment(const camera_signal_trace::Context& trace,const char* phase,void* listener,std::uintptr_t result) noexcept{camera_signal_trace::Write(trace,phase,listener,nullptr,result);}
}
