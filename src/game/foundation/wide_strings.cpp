#include "wide_strings.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace foundation {
namespace {
constexpr std::uint64_t maximum=0x7ffffffffffffffeULL;
wchar_t* Allocate_Wchars(std::uint64_t capacity) {
 if(capacity>maximum)throw std::bad_array_new_length();
 return static_cast<wchar_t*>(game_stl::Allocate_Bytes((capacity+1)*sizeof(wchar_t)));
}
}
void* Copy_Wide_String(game_stl::WString* dest,const game_stl::WString* src) {
 const auto size=src->Size;
 if(size>maximum)throw std::length_error("Wide string too long");
 if(src->Capacity<8 || size<8) {
  std::memcpy(dest->Buffer,src->c_str(),16);dest->Size=size;dest->Capacity=7;return nullptr;
 }
 const auto capacity=(std::min)(size|7,maximum);
 auto* block=Allocate_Wchars(capacity);
 std::memmove(block,src->Pointer,(size+1)*sizeof(wchar_t));
 dest->Pointer=block;dest->Size=size;dest->Capacity=capacity;return block;
}
void* Assign_Wide_String(game_stl::WString* text,const wchar_t* source,std::uint64_t count) {
 const auto old=text->Capacity;
 if(count>maximum)throw std::length_error("Wide string too long");
 if(count<=old) {
  auto* out=old>=8?text->Pointer:text->Buffer;
  if(count)std::memmove(out,source,count*sizeof(wchar_t));
  out[count]=0;text->Size=count;return text;
 }
 const auto rounded=count|7;
 const auto capacity=rounded>maximum || old>maximum-old/2?maximum:(std::max)(rounded,old+old/2);
 auto* out=Allocate_Wchars(capacity);
 // Read aliased input before releasing the old storage.
 std::memmove(out,source,count*sizeof(wchar_t));out[count]=0;
 if(old>=8)game_stl::Deallocate_Bytes(text->Pointer,(old+1)*sizeof(wchar_t));
 text->Pointer=out;text->Size=count;text->Capacity=capacity;return text;
}
}
