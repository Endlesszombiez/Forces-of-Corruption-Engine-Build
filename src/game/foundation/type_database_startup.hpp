#pragma once
#include "type_directory_lifetime.hpp"
namespace foundation {
// Metadata publication is transactional; loaded type prefixes retain the
// existing ABS ownership and additive/retry semantics.
bool Read_Type_Database_Files(Type_Directory_Storage&,const char* manifest);
bool Track_Type_Database_Script(Type_Directory_Storage&,const char* script,void* type);
bool Load_Type_Databases(Type_Directory_Storage&,const char* manifest);
}
