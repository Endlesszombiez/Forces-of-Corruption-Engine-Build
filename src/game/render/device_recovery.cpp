#include "game/render/frame_handoff.hpp"
#include "game/application/development_session.hpp"
#include "device_recovery.hpp"
#include "game/application/background_cursor.hpp"
#include "device.hpp"
#include "render_thread.hpp"
#include "window_state.hpp"
#include "window_collection.hpp"
#include "window_platform.hpp"
#include "display_enumeration.hpp"
#include "device_cursor.hpp"
#include "render_references.hpp"
#include "resource_registry.hpp"
#include "game/timing/application_timer.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "effect_object.hpp"
#include "effect_lifecycle.hpp"
#include "primitive_effects.hpp"
#include "primitive_buffers.hpp"
#include "texture_cache.hpp"
#include "asset_manager_state.hpp"
#include <new>
namespace engine::graphics {
HRESULT Reset_Render_Device(Effect_Reset_Policy policy) {
 if(!policy||!Device()||!Is_Render_Thread()||!Windows().Current)return D3DERR_INVALIDCALL;
 // Device reset may send synchronous WM_SIZE messages on this thread.
 // A nested reset cannot start another teardown of the same registry.
 static thread_local bool resetting=false;
 if(resetting)return D3DERR_INVALIDCALL;
 struct Reset_Scope {
  bool& flag;
  ~Reset_Scope(){flag=false;}
 } scope{resetting};
 resetting=true;
 if(!frames::Drain("reset_resources"))return D3DERR_DEVICELOST;
 auto device=[] {return *engine::graphics::Device_Field<IDirect3DDevice9*>();};
 auto window=[] {return *engine::graphics::Window_Main_Field<HWND,0x0>();};
 if((*engine::graphics::Display_Field<std::uint8_t,0x97>())){(*engine::graphics::Display_Field<std::uint8_t,0x97>())=0;leaf::Destroy_Primitive_Renderer_Resources_OX();leaf::Check_All_D3d_Resources_MM();engine::graphics::Clear_Render_References();}
 auto window_status=engine::graphics::Prepare_Window_Reset();if(window_status<0)return window_status;
 // IDirect3DDevice9 slots 16 Reset, 3 TestCooperativeLevel.
 auto result=engine::graphics::Reset_Device(engine::graphics::Presentation_Field<D3DPRESENT_PARAMETERS,0x0>());
 if(result<0){device()->TestCooperativeLevel();return result;}
 window_status=engine::graphics::Restore_Window_Chains();if(window_status<0)return window_status;
 if(!*engine::graphics::Windowed_Field()) {
  engine::graphics::Refresh_Monitor_Bounds();
  SetWindowPos(window(),HWND_TOPMOST,engine::graphics::Window_Platform().Monitor_Bounds.left,engine::graphics::Window_Platform().Monitor_Bounds.top,engine::graphics::Window_Platform().Monitor_Bounds.right-engine::graphics::Window_Platform().Monitor_Bounds.left,engine::graphics::Window_Platform().Monitor_Bounds.bottom-engine::graphics::Window_Platform().Monitor_Bounds.top,engine::development::Window_Position_Flags(0x448));
 }
 IDirect3DSurface9* surface=nullptr;
 // Device slot 18 GetBackBuffer, surface slot 12 GetDesc and slot 2 Release.
 auto info_status=engine::graphics::Refresh_Device_Information(device());if(info_status<0)return info_status;
 if(engine::application::Desktop_Cursor_Allowed()&&(*engine::graphics::Display_Field<std::uint8_t,0x9a>())&&!(*engine::graphics::Windowed_Field()!=0)){
  auto icon=GetClassLongPtrA(window(),GCLP_HICON);engine::graphics::Set_Device_Icon_Cursor(device(),reinterpret_cast<HICON>(icon),1);
  // Device slot 12 ShowCursor.
  device()->ShowCursor(1);
 }
 if(engine::application::Desktop_Cursor_Allowed()&&(*engine::graphics::Display_Field<std::uint8_t,0x9b>())){RECT rect;RECT* p=nullptr;if(!(*engine::graphics::Windowed_Field()!=0)){GetWindowRect(window(),&rect);p=&rect;}ClipCursor(p);}
 auto rollback=[](HRESULT failure) {
  // A partially recreated default-pool resource must be released before retry.
  leaf::Destroy_Primitive_Renderer_Resources_OX();
  leaf::Check_All_D3d_Resources_MM();Clear_Render_References();
  Prepare_Window_Reset();return failure;
 };
 try {
 // Restore real registered resources. Effects use the caller's current policy;
 // other resource classes retain their registered restore callback.
 for(auto* node=*Resource_Head_Storage();node;node=node->Next) {
  if(node->Methods==&Effect_Resource_Methods) {
   const auto options=policy();
   const auto status=Restore_Effect_Device(reinterpret_cast<std::byte*>(node)-offsetof(alD3dEffect,Resource),options.Maximum,options.Water_Level);
   if(FAILED(status))return rollback(status);
  } else if(!node->Methods->Restore(node))return rollback(E_FAIL);
 }
 Initialize_Primitive_Buffers();
 auto* manager=*Asset_Manager_Storage();
 const auto initialized=Initialize_Primitive_Effects(policy(),true,manager?&Driver_Texture_Cache(manager):nullptr);
 if(FAILED(initialized))return rollback(initialized);
 }catch(const std::bad_alloc&){return rollback(E_OUTOFMEMORY);}
 (*engine::graphics::Display_Field<std::uint8_t,0x97>())=1;
 if(!(*engine::graphics::Display_Field<std::uint8_t,0x98>())){(*engine::graphics::Display_Field<std::uint8_t,0x99>())=1;engine::timing::Application_Timer_Command(1);engine::timing::Application_Timer_Command(2);}
 if((*engine::graphics::Current_Window_Field<Window_Record*>())->Window!=reinterpret_cast<std::uintptr_t>(window())){
  // Device slot 37 SetRenderTarget, swap chain slot 5 GetBackBuffer.
  device()->SetRenderTarget(0,*engine::graphics::Default_Surface_Field<IDirect3DSurface9*>());surface=nullptr;
  static_cast<IDirect3DSwapChain9*>((*engine::graphics::Current_Window_Field<Window_Record*>())->Chain)->GetBackBuffer(0,D3DBACKBUFFER_TYPE_MONO,&surface);
  device()->SetRenderTarget(0,surface);if(surface)surface->Release();
 }
 frames::Resources_Restored();
 return 0;
}
}
