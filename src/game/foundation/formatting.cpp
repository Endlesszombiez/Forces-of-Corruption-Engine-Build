#include "formatting.hpp"
#include <cstdio>
#include <cwchar>
#include <locale.h>
namespace foundation::formatting {
#ifdef REIMPL_FORMATTING_OBSERVER_TESTING
namespace {thread_local testing::Narrow_Observer narrow_observer=nullptr;}
void testing::Set_Narrow_Observer(Narrow_Observer observer) noexcept {narrow_observer=observer;}
#endif
std::uint64_t& Printf_Options() noexcept {static std::uint64_t options=0x24;return options;}
int Narrow(std::uint64_t options,char* buffer,std::size_t count,const char* format,void* locale,std::va_list arguments){const int result=__stdio_common_vsprintf(options,buffer,count,format,static_cast<_locale_t>(locale),arguments);
#ifdef REIMPL_FORMATTING_OBSERVER_TESTING
if(narrow_observer)narrow_observer(buffer,result>0?(static_cast<std::size_t>(result)<count?static_cast<std::size_t>(result):count):0,format,result);
#endif
return result;}
int Wide(std::uint64_t options,wchar_t* buffer,std::size_t count,const wchar_t* format,void* locale,std::va_list arguments){return __stdio_common_vswprintf(options,buffer,count,format,static_cast<_locale_t>(locale),arguments);}
int Narrow_Secure(std::uint64_t options,char* buffer,std::size_t count,const char* format,void* locale,std::va_list arguments){return __stdio_common_vsprintf_s(options,buffer,count,format,static_cast<_locale_t>(locale),arguments);}
int Wide_Stream(std::uint64_t options,void* stream,const wchar_t* format,void* locale,std::va_list arguments){return __stdio_common_vfwprintf(options,static_cast<FILE*>(stream),format,static_cast<_locale_t>(locale),arguments);}
}
