#pragma once
#include "core/hook.hpp"
#include "core/import_table.hpp"
#include "game/lua/script/debugger_query.hpp"
#include <stdexcept>
namespace engine::application {
// Independent entry only. A proxy host must keep its original call routing.
class Native_Debugger_Query_Scope {
 reimpl::native_entry::Debugger_Activity_Query Previous=nullptr;
public:
 Native_Debugger_Query_Scope(){
  auto** native=reimpl::try_native_import_slot(reimpl::Import::KERNEL32_GetCurrentProcess,nullptr);
  if(!native||native!=reimpl::import_slot(reimpl::Import::KERNEL32_GetCurrentProcess))
   throw std::logic_error("Native debugger query scope requires native import ownership");
  Previous=reimpl::native_entry::Debugger_Activity_Binding();
  reimpl::native_entry::Debugger_Activity_Binding()=&engine::lua::Network_Debugger_Has_Active_Entries;
 }
 ~Native_Debugger_Query_Scope(){reimpl::native_entry::Debugger_Activity_Binding()=Previous;}
 Native_Debugger_Query_Scope(const Native_Debugger_Query_Scope&)=delete;
 Native_Debugger_Query_Scope& operator=(const Native_Debugger_Query_Scope&)=delete;
};
}
