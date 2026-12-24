#include "game/production/opportunity_target.hpp"
#include "game/production/construction_record.hpp"
#include <cstdint>
namespace engine::production {
namespace {
struct Type_Link {std::uintptr_t Reserved;const void* Parent;};
struct Methods {const void*(*Descriptor)(void*);void*(*Delete)(void*,std::uint32_t);};
const Methods table{Opportunity_Target_Descriptor,Delete_Object_Owner_Change};
}
const void* Opportunity_Target_Type() noexcept {
    static const Type_Link type{0,Signal_Data_Type()};return &type;
}
const void* Opportunity_Target_Descriptor(void*) noexcept{return Opportunity_Target_Type();}
const void* Opportunity_Target_Table() noexcept{return &table;}
}
