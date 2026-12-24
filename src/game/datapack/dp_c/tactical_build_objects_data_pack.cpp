#include "tactical_build_objects_data_pack.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
namespace gameobject {
namespace {
void* const table[]={reinterpret_cast<void*>(leaf::TacticalBuildObjectsDataPackClass_Save),
                    reinterpret_cast<void*>(leaf::TacticalBuildObjectsDataPackClass_Load_MU)};
}
void Reset_Tactical_Build_Data(void* self) {
    auto& data=*static_cast<Tactical_Build_Data*>(self);
    data.Table=const_cast<void**>(table);
    data.Object_Reference=0;data.Build_Reference=0;data.Type=nullptr;
    data.State=-1;data.Remaining=0;data.Count=0;
}
void* Construct_Tactical_Build_Data(void* self) {
    Reset_Tactical_Build_Data(self);
    static_cast<Tactical_Build_Data*>(self)->Flag=0;
    return self;
}
}
