#include "game/players/registry_access.hpp"
#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
namespace {
struct SelectionType { std::uint8_t Unknown00[0x13]; std::uint8_t First; std::uint8_t Second; std::uint8_t Third; };
static_assert(offsetof(SelectionType,First)==0x13);
static_assert(offsetof(SelectionType,Second)==0x14);
static_assert(offsetof(SelectionType,Third)==0x15);
}
namespace leaf {
// Original name unknown. Each branch rechecks object state after callbacks.
bool Object_Matches_Type_Selection_CV(void*,void* object,void* type,std::uint8_t allow_unblocked,std::uint8_t first,std::uint8_t second,std::uint8_t third) {
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(static_cast<std::uint8_t>(leaf::Relate_Flag_Owner_Pair_Entry(object,player,std::int32_t{0}))) return true;
    auto* flags=static_cast<SelectionType*>(type);
    if(flags->First) {
        if(first) return true;
        if(allow_unblocked && std::uint8_t(Get_Object_Gate(object))==0) return true;
    }
    if(flags->Second) {
        if(second) return true;
        if(allow_unblocked && std::uint8_t(Get_Object_Gate(object))==0) return true;
    }
    if(flags->Third) {
        if(third) return true;
        if(allow_unblocked && std::uint8_t(Get_Object_Gate(object))==0) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1402e6810,Object_Matches_Type_Selection_CV);
}
