#pragma once
#include "core/hook.hpp"
#include "core/import_table.hpp"
#include "game/input/client_coordinates.hpp"
#include <stdexcept>
namespace engine::application {
class Native_Client_Coordinate_Scope {
 reimpl::native_entry::Client_Coordinate_Query Previous=nullptr;
public:
 Native_Client_Coordinate_Scope(){
  auto** native=reimpl::try_native_import_slot(reimpl::Import::KERNEL32_GetCurrentProcess,nullptr);
  if(!native||native!=reimpl::import_slot(reimpl::Import::KERNEL32_GetCurrentProcess))
   throw std::logic_error("Native client coordinate scope requires native import ownership");
  Previous=reimpl::native_entry::Client_Coordinate_Binding();
  reimpl::native_entry::Client_Coordinate_Binding()=&engine::input::Normalize_Client_Coordinates;
 }
 ~Native_Client_Coordinate_Scope(){reimpl::native_entry::Client_Coordinate_Binding()=Previous;}
 Native_Client_Coordinate_Scope(const Native_Client_Coordinate_Scope&)=delete;
 Native_Client_Coordinate_Scope& operator=(const Native_Client_Coordinate_Scope&)=delete;
};
}
