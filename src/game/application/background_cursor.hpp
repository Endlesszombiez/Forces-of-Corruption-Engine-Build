#pragma once
#include "game/application/development_session.hpp"
#include "core/hook.hpp"
#include "core/import_table.hpp"
#include <stdexcept>
namespace engine::application {
inline bool Desktop_Cursor_Allowed() noexcept {return !engine::development::Background();}
// The native executable owns these import slots. Scope the early recovered
// startup SetCursor call without patching USER32 or a proxy host's IAT.
class Background_Startup_Cursor_Scope {
 void** Slot=nullptr;void* Previous=nullptr;
 static HCURSOR WINAPI Preserve_Desktop_Cursor(HCURSOR) noexcept {
  const auto error=GetLastError();const auto cursor=GetCursor();SetLastError(error);return cursor;
 }
public:
 Background_Startup_Cursor_Scope(){
  if(Desktop_Cursor_Allowed())return;
  auto** slot=reimpl::try_native_import_slot(reimpl::Import::USER32_SetCursor,nullptr);
  if(!slot||slot!=reimpl::import_slot(reimpl::Import::USER32_SetCursor))throw std::logic_error("Background cursor scope requires native import ownership");
  Slot=slot;Previous=*Slot;*Slot=reinterpret_cast<void*>(&Preserve_Desktop_Cursor);
 }
 ~Background_Startup_Cursor_Scope(){if(Slot)*Slot=Previous;}
 Background_Startup_Cursor_Scope(const Background_Startup_Cursor_Scope&)=delete;
 Background_Startup_Cursor_Scope& operator=(const Background_Startup_Cursor_Scope&)=delete;
};
// Background development entry must not capture, release or reposition the
// user's desktop mouse. Validate every slot before publishing any replacement.
class Background_Mouse_Input_Scope {
 void** Slots[3]{};void* Previous[3]{};
 static HWND WINAPI Preserve_Capture(HWND) noexcept {
  const auto error=GetLastError();const auto capture=GetCapture();SetLastError(error);return capture;
 }
 static BOOL WINAPI Preserve_Release() noexcept {return TRUE;}
 static BOOL WINAPI Preserve_Position(int,int) noexcept {return TRUE;}
public:
 Background_Mouse_Input_Scope(){
  if(Desktop_Cursor_Allowed())return;
  constexpr reimpl::Import ids[]={reimpl::Import::USER32_SetCapture,reimpl::Import::USER32_ReleaseCapture,reimpl::Import::USER32_SetCursorPos};
  void* targets[]={reinterpret_cast<void*>(&Preserve_Capture),reinterpret_cast<void*>(&Preserve_Release),reinterpret_cast<void*>(&Preserve_Position)};
  for(unsigned i=0;i<3;++i){
   auto** slot=reimpl::try_native_import_slot(ids[i],nullptr);
   if(!slot||slot!=reimpl::import_slot(ids[i]))throw std::logic_error("Background mouse scope requires native import ownership");
   Slots[i]=slot;Previous[i]=*slot;
  }
  for(unsigned i=0;i<3;++i)*Slots[i]=targets[i];
 }
 ~Background_Mouse_Input_Scope(){for(unsigned i=3;i>0;--i)if(Slots[i-1])*Slots[i-1]=Previous[i-1];}
 Background_Mouse_Input_Scope(const Background_Mouse_Input_Scope&)=delete;
 Background_Mouse_Input_Scope& operator=(const Background_Mouse_Input_Scope&)=delete;
};
}
