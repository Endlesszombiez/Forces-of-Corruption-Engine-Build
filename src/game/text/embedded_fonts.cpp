#include "embedded_fonts.hpp"
#include "font_manager.hpp"
#include <windows.h>
#include <limits>
#include <stdexcept>
namespace engine::text {
namespace {
constexpr const char* names[]={"EmpireAtWar-Bold","EmpireAtWar-Light","EmpireAtWar-Medium","EmpireAtWar-Stencil"};
constexpr unsigned lengths[]={65684,67148,66580,67632};
unsigned Index(Embedded_Font font){auto i=static_cast<unsigned>(font);if(i>=4)throw std::out_of_range("Embedded font kind");return i;}
struct Owner {
 std::array<HANDLE,4> Handles{};std::array<DWORD,4> Counts{};
 ~Owner(){for(auto handle:Handles)if(handle)RemoveFontMemResourceEx(handle);}
};
Owner& Fonts(){// Construct the registry first so its catalog outlives this owner.
 Font_Manager();static Owner fonts;return fonts;
}
struct Pending {
 std::array<HANDLE,4> Handles{};std::array<DWORD,4> Counts{};
 ~Pending(){for(auto handle:Handles)if(handle)RemoveFontMemResourceEx(handle);}
};
}
const char* Embedded_Font_Name(Embedded_Font font){return names[Index(font)];}
std::span<const std::byte> Embedded_Font_Bytes(Embedded_Font font){
 const auto i=Index(font);HMODULE module=nullptr;
 if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&Embedded_Font_Bytes),&module))return {};
 auto resource=FindResourceW(module,MAKEINTRESOURCEW(40120+i),RT_RCDATA);if(!resource)return {};
 const auto size=SizeofResource(module,resource);if(size!=lengths[i])return {};
 auto loaded=LoadResource(module,resource);auto* data=loaded?static_cast<const std::byte*>(LockResource(loaded)):nullptr;
 return data?std::span<const std::byte>(data,size):std::span<const std::byte>{};
}
bool Initialize_Embedded_Fonts(){
#ifdef FOC_SYSTEM_FONTS
 // The release package uses the enumerated Windows fallback in Load_Windows_Font.
 return Contains_Font(Font_Manager(),Font_Selection().Default_Name.c_str());
#else
 Embedded_Font_Data data;for(unsigned i=0;i<4;++i)data[i]=Embedded_Font_Bytes(static_cast<Embedded_Font>(i));return Initialize_Embedded_Fonts(data);
#endif
}
bool Initialize_Embedded_Fonts(const Embedded_Font_Data& data){
 auto& fonts=Fonts();Pending pending;std::array<const char*,4> newlyRegistered{};std::size_t count=0;
 for(unsigned i=0;i<4;++i)if(!fonts.Handles[i]){
  if(data[i].empty() || data[i].size()>MAXDWORD)return false;
  pending.Handles[i]=AddFontMemResourceEx(const_cast<std::byte*>(data[i].data()),static_cast<DWORD>(data[i].size()),nullptr,&pending.Counts[i]);
  if(!pending.Handles[i] || !pending.Counts[i])return false;newlyRegistered[count++]=names[i];
 }
 if(!count)return true;
 Pin_Private_Fonts(Font_Manager(),newlyRegistered.data(),count);
 for(unsigned i=0;i<4;++i)if(pending.Handles[i]){fonts.Handles[i]=pending.Handles[i];fonts.Counts[i]=pending.Counts[i];pending.Handles[i]=nullptr;}
 return true;
}
bool Shutdown_Embedded_Fonts(){
 auto& fonts=Fonts();if(Cached_Font_Count(Font_Manager()))return false;bool complete=true;
 for(unsigned i=0;i<4;++i)if(fonts.Handles[i]){
  if(RemoveFontMemResourceEx(fonts.Handles[i])){Unpin_Private_Fonts(Font_Manager(),&names[i],1);fonts.Handles[i]=nullptr;fonts.Counts[i]=0;}
  else complete=false;
 }
 return complete;
}
std::uintptr_t Embedded_Font_Handle(Embedded_Font font){return reinterpret_cast<std::uintptr_t>(Fonts().Handles[Index(font)]);}
std::uint32_t Embedded_Font_Face_Count(Embedded_Font font){return Fonts().Counts[Index(font)];}
}
