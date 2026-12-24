#include "perception_grid_storage.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "core/hook.hpp"
namespace {
void Receive(void* self,void* generator,std::int32_t,void*) {
    (void)leaf::TacticalPerceptionGridClass_Remove_Object_NK(self,generator);
}
bool Accept(void*) {return true;}
// Every slot is native. Removal still queries the sending object's interface
// provider; whole-object rating may query the active mode's slot 28.
constinit const engine::modes::Perception_Grid_Table table{
    leaf::Delete_Tactical_Perception_Grid_UJ,Receive,Accept,
    leaf::TacticalPerceptionGridClass_Refresh_Cell};
}
namespace leaf {
void* Construct_Tactical_Perception_Grid(void* self) {
    return engine::modes::Construct_Perception_Grid_Storage(self,&table);
}
REIMPL_REPLACE(0x140653340,Construct_Tactical_Perception_Grid);
void* Delete_Tactical_Perception_Grid_UJ(void* self,std::uint32_t flags) {
    return engine::modes::Delete_Perception_Grid_Storage(self,flags,&table);
}
REIMPL_REPLACE(0x1406536a0,Delete_Tactical_Perception_Grid_UJ);
void Clear_Managed_Vector_Groups_UE(void* self) {
    engine::modes::Clear_Perception_Grid_Storage(self);
}
REIMPL_REPLACE(0x140653cd0,Clear_Managed_Vector_Groups_UE);
}

