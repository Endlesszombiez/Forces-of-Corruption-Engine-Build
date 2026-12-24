#pragma once
#include "core/hook.hpp"
#include "core/import_table.hpp"
#include "game/ui/dialog_input_activity.hpp"
#include "game/ui/main_options.hpp"
#include <stdexcept>
namespace engine::application {
class Native_UI_Activity_Scope {
 reimpl::native_entry::UI_Activity_Byte_Bindings Previous;
public:
 Native_UI_Activity_Scope(){
  auto** native=reimpl::try_native_import_slot(reimpl::Import::KERNEL32_GetCurrentProcess,nullptr);
  if(!native||native!=reimpl::import_slot(reimpl::Import::KERNEL32_GetCurrentProcess))
   throw std::logic_error("Native UI activity scope requires native import ownership");
  Previous=reimpl::native_entry::UI_Activity_Bytes();
  auto& state=engine::ui::Dialog_Input_Activity();
  reimpl::native_entry::UI_Activity_Bytes()={&state.Game_Options,&state.Story_Summary,&engine::ui::Main_Options().Active};
 }
 ~Native_UI_Activity_Scope(){reimpl::native_entry::UI_Activity_Bytes()=Previous;}
 Native_UI_Activity_Scope(const Native_UI_Activity_Scope&)=delete;
 Native_UI_Activity_Scope& operator=(const Native_UI_Activity_Scope&)=delete;
};
}
