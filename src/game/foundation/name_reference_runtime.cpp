#include "game/foundation/type_directory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "core/hook.hpp"
namespace {
void* Find_Type(void*,const char* name){return leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);}
}
namespace foundation {
void Resolve_Primary_Name_Reference(void* entry){Resolve_Name_Reference(entry,nullptr,Find_Type);}
void Resolve_Primary_Name_Reference_Vector(void* vector){Resolve_Name_Reference_Vector(vector,nullptr,Find_Type);}
void Resolve_All_Primary_Name_References(){Resolve_Name_Reference_Registries(nullptr,Find_Type);}
}
