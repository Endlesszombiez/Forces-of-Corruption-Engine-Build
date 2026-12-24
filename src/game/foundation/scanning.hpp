#pragma once
#include <cstdarg>
#include <cstddef>
#include <cstdint>
namespace foundation::scanning {
// Both recovered CRT startup initializers OR2 (legacy wide string specifiers).
std::uint64_t& Options() noexcept;
int Narrow_V(std::uint64_t options,const char* input,std::size_t count,const char* format,void* locale,std::va_list arguments);
int Wide_V(std::uint64_t options,const wchar_t* input,std::size_t count,const wchar_t* format,void* locale,std::va_list arguments);
int Narrow(const char* input,const char* format,...);
int Narrow_Secure(const char* input,const char* format,...);
int Wide(const wchar_t* input,const wchar_t* format,...);
int Wide_Secure(const wchar_t* input,const wchar_t* format,...);
}
