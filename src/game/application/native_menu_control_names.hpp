#pragma once
#include "core/hook.hpp"
#include "core/import_table.hpp"
#include "game/ui/menu_control_names.hpp"
#include <stdexcept>
namespace engine::application {
class Native_Menu_Control_Name_Scope {
 reimpl::native_entry::Menu_Control_Name_Bindings Previous;
public:
 Native_Menu_Control_Name_Scope(){
  auto** native=reimpl::try_native_import_slot(reimpl::Import::KERNEL32_GetCurrentProcess,nullptr);
  if(!native||native!=reimpl::import_slot(reimpl::Import::KERNEL32_GetCurrentProcess))
   throw std::logic_error("Native menu control names require native import ownership");
  Previous=reimpl::native_entry::Menu_Control_Names();
  reimpl::native_entry::Menu_Control_Names()={
   engine::ui::main_menu::Resume,
   engine::ui::main_menu::Single_Player,
   engine::ui::main_menu::Multiplayer,
   engine::ui::main_menu::Tutorial,
   engine::ui::main_menu::Petroglyph_Logo,
   engine::ui::main_menu::Exit};
 }
 ~Native_Menu_Control_Name_Scope(){reimpl::native_entry::Menu_Control_Names()=Previous;}
 Native_Menu_Control_Name_Scope(const Native_Menu_Control_Name_Scope&)=delete;
 Native_Menu_Control_Name_Scope& operator=(const Native_Menu_Control_Name_Scope&)=delete;
};
}
