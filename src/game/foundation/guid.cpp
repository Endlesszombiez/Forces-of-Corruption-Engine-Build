#include "scanning.hpp"
#include "formatting.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace {
struct GuidRecord {std::uint32_t Data1;std::uint16_t Data2,Data3;std::uint8_t Data4[8];};
static_assert(sizeof(GuidRecord)==16);
int Format_Legacy(char* buffer,std::size_t count,const char* format,...){std::va_list args;va_start(args,format);const auto n=foundation::formatting::Narrow(foundation::formatting::Printf_Options()|1,buffer,count,format,nullptr,args);va_end(args);return n<0?-1:n;}
}
namespace leaf {
std::int32_t Format_Guid_Checked_KJ_Entry(char* buffer,std::size_t count,const char* format,const std::uint32_t* f){return Format_Legacy(buffer,count,format,f[0],f[1],f[2],f[3],f[4],f[5],f[6],f[7],f[8],f[9],f[10]);}
std::uint32_t Format_Guid_KJ(const void* self, char* buffer, std::int32_t count) {
    auto* guid = static_cast<const GuidRecord*>(self);
    const std::uint32_t fields[11] = {guid->Data1, guid->Data2, guid->Data3,
        guid->Data4[0], guid->Data4[1], guid->Data4[2], guid->Data4[3],
        guid->Data4[4], guid->Data4[5], guid->Data4[6], guid->Data4[7]};
    const auto result = Format_Guid_Checked_KJ_Entry(buffer,
        static_cast<std::size_t>(static_cast<std::int64_t>(count)),
        "{%0.8X-%0.4X-%0.4X-%0.2X%0.2X-%0.2X%0.2X%0.2X%0.2X%0.2X%0.2X}", fields);
    return result < 0 ? 0x80004005U : 0U;
}
REIMPL_REPLACE(0x1401a7fd0, leaf::Format_Guid_KJ);
std::uint32_t Format_Guid_Alias_KJ(const void* self, char* buffer, std::int32_t count) {
    return Format_Guid_KJ(self, buffer, count);
}
REIMPL_REPLACE(0x1401a80a0, leaf::Format_Guid_Alias_KJ);

std::uint32_t Parse_Guid_KJ(const char* text, void* destination) {
    auto* guid = static_cast<GuidRecord*>(destination);
    std::uint32_t fields[10];
    const auto result = Scan_Guid_KJ_Entry(text, "{%8X-%4X-%4X-%2X%2X-%2X%2X%2X%2X%2X%2X}",
                                         &guid->Data1, fields);
    if (result != 11) {
        std::memset(guid, 0, sizeof(*guid));
        return 0x80004005U;
    }
    guid->Data2 = static_cast<std::uint16_t>(fields[0]);
    guid->Data3 = static_cast<std::uint16_t>(fields[1]);
    for (std::size_t i = 0; i < 8; ++i) guid->Data4[i] = static_cast<std::uint8_t>(fields[i + 2]);
    return 0;
}
REIMPL_REPLACE(0x1401a8170, leaf::Parse_Guid_KJ);


}
