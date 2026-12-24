#include "scanning.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "core/hook.hpp"
namespace {void* Scanning_Options_Address(){return &foundation::scanning::Options();}}
namespace leaf {
std::int32_t Scan_Wide_Common_Options_KI(const wchar_t* buffer,const wchar_t* format,void* argument,std::uintptr_t fourth){return foundation::scanning::Wide(buffer,format,argument,fourth);}
std::int32_t Scan_Guid_KJ_Entry(const char* buffer,const char* format,std::uint32_t* first,std::uint32_t* fields){return foundation::scanning::Narrow(buffer,format,first,&fields[0],&fields[1],&fields[2],&fields[3],&fields[4],&fields[5],&fields[6],&fields[7],&fields[8],&fields[9]);}
}
REIMPL_REPLACE(0x140058a00,Scanning_Options_Address);
REIMPL_REPLACE(0x140058a10,foundation::scanning::Wide);
REIMPL_REPLACE(0x14007d040,foundation::scanning::Narrow_Secure);
REIMPL_REPLACE(0x14007d0a0,foundation::scanning::Wide_Secure);
REIMPL_REPLACE(0x1401a8510,foundation::scanning::Narrow);
