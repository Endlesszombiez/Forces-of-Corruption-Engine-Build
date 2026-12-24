#include "scanning.hpp"
#include <cstdio>
#include <cwchar>
#include <locale.h>
namespace foundation::scanning {
std::uint64_t& Options() noexcept {static std::uint64_t options=2;return options;}
int Narrow_V(std::uint64_t options,const char* input,std::size_t count,const char* format,void* locale,std::va_list arguments){return __stdio_common_vsscanf(options,input,count,format,static_cast<_locale_t>(locale),arguments);}
int Wide_V(std::uint64_t options,const wchar_t* input,std::size_t count,const wchar_t* format,void* locale,std::va_list arguments){return __stdio_common_vswscanf(options,input,count,format,static_cast<_locale_t>(locale),arguments);}
int Narrow(const char* input,const char* format,...){std::va_list args;va_start(args,format);const auto result=Narrow_V(Options(),input,~std::size_t{0},format,nullptr,args);va_end(args);return result;}
int Narrow_Secure(const char* input,const char* format,...){std::va_list args;va_start(args,format);const auto result=Narrow_V(Options()|1,input,~std::size_t{0},format,nullptr,args);va_end(args);return result;}
int Wide(const wchar_t* input,const wchar_t* format,...){std::va_list args;va_start(args,format);const auto result=Wide_V(Options(),input,~std::size_t{0},format,nullptr,args);va_end(args);return result;}
int Wide_Secure(const wchar_t* input,const wchar_t* format,...){std::va_list args;va_start(args,format);const auto result=Wide_V(Options()|1,input,~std::size_t{0},format,nullptr,args);va_end(args);return result;}
}
