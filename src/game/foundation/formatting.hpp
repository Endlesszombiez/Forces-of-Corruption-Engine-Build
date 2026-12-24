#pragma once
#include <cstdarg>
#include <cstddef>
#include <cstdint>
namespace foundation::formatting {
// Recovered CRT startup enables legacy wide specifiers and standard rounding.
// Owned separately from this module's host CRT option word; legacy getter aliases it.
std::uint64_t& Printf_Options() noexcept;
int Narrow(std::uint64_t options,char* buffer,std::size_t count,const char* format,void* locale,std::va_list arguments);
int Wide(std::uint64_t options,wchar_t* buffer,std::size_t count,const wchar_t* format,void* locale,std::va_list arguments);
int Narrow_Secure(std::uint64_t options,char* buffer,std::size_t count,const char* format,void* locale,std::va_list arguments);
// Stream must belong to the engine's CRT, as do all native file streams.
int Wide_Stream(std::uint64_t options,void* stream,const wchar_t* format,void* locale,std::va_list arguments);
#ifdef REIMPL_FORMATTING_OBSERVER_TESTING
namespace testing {
// Observes bytes after the real CRT call; never supplies or replaces output.
using Narrow_Observer=void(*)(const char*,std::size_t,const char*,int);
void Set_Narrow_Observer(Narrow_Observer observer) noexcept;
}
#endif
}
