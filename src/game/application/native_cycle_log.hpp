#pragma once
#include "core/hook.hpp"
#include "core/import_table.hpp"
#include "game/ui/cycle_log.hpp"
#include <stdexcept>
namespace engine::application {
class Native_Cycle_Log_Clear_Scope {
 reimpl::native_entry::Cycle_Log_Clear Previous=nullptr;
public:
 Native_Cycle_Log_Clear_Scope(){
  auto** native=reimpl::try_native_import_slot(reimpl::Import::KERNEL32_GetCurrentProcess,nullptr);
  if(!native||native!=reimpl::import_slot(reimpl::Import::KERNEL32_GetCurrentProcess))
   throw std::logic_error("Native cycle-log clear requires native import ownership");
  Previous=reimpl::native_entry::Cycle_Log_Clear_Binding();
  reimpl::native_entry::Cycle_Log_Clear_Binding()=&engine::ui::Clear_Cycle_Log;
 }
 ~Native_Cycle_Log_Clear_Scope(){reimpl::native_entry::Cycle_Log_Clear_Binding()=Previous;}
 Native_Cycle_Log_Clear_Scope(const Native_Cycle_Log_Clear_Scope&)=delete;
 Native_Cycle_Log_Clear_Scope& operator=(const Native_Cycle_Log_Clear_Scope&)=delete;
};
}
