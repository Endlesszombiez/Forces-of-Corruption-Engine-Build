#include "game/foundation/ansi_buffer.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace foundation {
std::int32_t Copy_Ansi(char* buffer,const char* text,std::int32_t size) noexcept {
    if(!buffer || !text || size<1)return static_cast<std::int32_t>(0x80070057u);
    std::strncpy(buffer,text,static_cast<std::size_t>(size));buffer[size-1]=0;return 0;
}
REIMPL_REPLACE(0x1401a77f0,foundation::Copy_Ansi);
REIMPL_REPLACE(0x1401a78b0,foundation::Copy_Ansi);
REIMPL_REPLACE(0x1401a7a80,foundation::Copy_Ansi);
REIMPL_REPLACE(0x1401a7b50,foundation::Copy_Ansi);
}
