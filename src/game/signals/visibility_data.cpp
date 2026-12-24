#include "visibility_data.hpp"
#include "game/production/construction_record.hpp"
#include <cstring>
namespace engine::signals {
namespace {
struct Type_Link {std::uintptr_t Reserved;const void* Parent;};
struct Methods {const void*(*Descriptor)(void*);void*(*Delete)(void*,std::uint32_t);};
const Methods table{Visibility_Data_Descriptor,engine::production::Delete_Object_Owner_Change};
}
const void* Visibility_Data_Type() noexcept {static const Type_Link type{0,engine::production::Signal_Data_Type()};return &type;}
const void* Visibility_Data_Descriptor(void*) noexcept{return Visibility_Data_Type();}
const void* Visibility_Data_Table() noexcept{return &table;}
void Install_Visibility_Data(void* object) noexcept{const auto* methods=Visibility_Data_Table();std::memcpy(object,&methods,sizeof methods);}
}
