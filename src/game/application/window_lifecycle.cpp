#include "game/application/development_session.hpp"
#include "game/audio/controls.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/music_database.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/application/demo_state.hpp"
#include "game/leaf/leaf_fg/leaf_api_fg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/modes/manager.hpp"
#include "game/timing/clock.hpp"
#include "game/video/playback.hpp"
#include "window_lifecycle.hpp"
#include "game/render/vulkan_display.hpp"
#include "menu_text.hpp"
#include "game/render/window_activity.hpp"
#include "game/profile/player_profile.hpp"
#include "core/hook.hpp"
namespace engine::application {
void Process_Application_Activation(Runtime& state,WPARAM active){
 if(!active&&!state.Never_Pause_In_Background){
  state.Active=0;state.Reload_Request_Ticks=0;
  if(!state.Focus_Paused){
   audio::Pause_For_Focus(audio::Primary_Audio_Field<void,0x0>());
   leaf::Increment_Enabled_Counter_RV(audio::Primary_Sound_Manager_Field<void,0x0>());
   leaf_fg::Increment_Enabled_Counter_Clamped(audio::Music_Field<void,0x0>());
   leaf::Increment_Enabled_Counter_RV(audio::Speech_Field<void,0x0>());
   audio::Pause_Conversation(audio::Speech_Conversation_Field<void,0x10>());
   audio::Pause_Conversation(audio::SFX_Conversation_Field<void,0x10>());
   leaf::Increment_Enabled_Counter_RV(static_cast<void*>(&audio::Weather_Audio()));
   leaf::Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),1);
   state.Focus_Paused=1;
  }
 }else{
  state.Active=1;
  if(state.Focus_Paused==1){
   audio::Resume_From_Focus(audio::Primary_Audio_Field<void,0x0>());
   leaf::Decrement_Count_Clamped(audio::Primary_Sound_Manager_Field<void,0x0>());
   leaf::Decrement_Count_Clamped(audio::Music_Field<void,0x0>());
   leaf::Decrement_Count_Clamped(audio::Speech_Field<void,0x0>());
   audio::Resume_Conversation(audio::Speech_Conversation_Field<void,0x10>());
   audio::Resume_Conversation(audio::SFX_Conversation_Field<void,0x10>());
   leaf::Decrement_Count_Clamped(static_cast<void*>(&audio::Weather_Audio()));
   leaf::Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),0);
   state.Focus_Paused=0;
  }
  if(state.Input_Enabled&&(!*engine::modes::Manager_Field<void*,0x38>()||!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())))state.Reload_Request_Ticks=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
 }
 Reset_Selection_Activity();Stamp_Demo_Activity(Demo_Field<void,0x0>());
}
void Set_Diagnostics_Activity(std::uint64_t address){Current().Diagnostics_Activity=reinterpret_cast<std::uint8_t*>(address);}
LRESULT Default_Window_Message(HWND window,UINT message,WPARAM wparam,LPARAM lparam){return DefWindowProcA(window,message,wparam,lparam);}
bool Handle_Window_Lifecycle(Runtime& state,HWND window,UINT message,WPARAM wparam,LPARAM lparam,const Window_Lifecycle_Operations& operations,LRESULT& result){
 switch(message){
 case WM_ACTIVATEAPP:Process_Application_Activation(state,wparam);result=0;return true;
 case WM_CLOSE:case WM_DESTROY:
  // A hidden development window never owns the desktop cursor clip.
  if(!engine::development::Background()){if(operations.Release_Cursor_Clip)operations.Release_Cursor_Clip();else ClipCursor(nullptr);}
  PostQuitMessage(0);result=0;return true;
 case WM_MOVE:result=0;return true;
 case WM_SIZE:{
  if(graphics::Process_Activation(wparam))operations.Resize();
  WINDOWPLACEMENT placement{};placement.length=sizeof placement;
  const bool valid=GetWindowPlacement(window,&placement)!=FALSE;
  if(state.Windowed&&valid&&!graphics::Native_4K_Active()){
   auto& profile=player_profile::Global();
   if(placement.showCmd==SW_SHOWMAXIMIZED)profile.Maximized=true;
   else{
    if(placement.showCmd!=SW_SHOWMINIMIZED){profile.WindowWidth=static_cast<std::int16_t>(LOWORD(lparam));profile.WindowHeight=static_cast<std::int16_t>(HIWORD(lparam));}
    profile.Maximized=false;
   }
   profile.PlayerProfileClass::Save();
  }
  Position_Menu_Version_Text(state);
  // Original positive signed-word / unequal unsigned-word branch is impossible.
  // No capture release or synthetic WINDOWPOSCHANGED is reachable from it.
  if(state.Active)operations.Refresh_Cursor();
  result=0;return true;
 }
 case WM_PAINT:{PAINTSTRUCT paint{};BeginPaint(window,&paint);EndPaint(window,&paint);result=0;return true;}
 case WM_ERASEBKGND:result=1;return true;
 default:return false;
 }
}
}
REIMPL_REPLACE(0x14047fd00,engine::application::Set_Diagnostics_Activity);
