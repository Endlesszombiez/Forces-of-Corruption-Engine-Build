#include "tactical_data.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
namespace gameobject {
namespace {
struct Table {
    decltype(&leaf::TacticalCombatantDataPackClass_Save_RM) Save;
    decltype(&leaf::Load_Saved_Property_Chunks_VE) Load;
};
constinit const Table table{leaf::TacticalCombatantDataPackClass_Save_RM,leaf::Load_Saved_Property_Chunks_VE};
}
void Install_Tactical_Data_Table(void* p) noexcept{*static_cast<const Table**>(p)=&table;}
}
