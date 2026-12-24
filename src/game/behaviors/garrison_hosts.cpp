#include "game/behaviors/behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"

namespace leaf_ec {void GarrisonStructureBehaviorClass_Copy_Record_Or_Zero(void*,void*,void*);}
namespace leaf_dp {
struct GarrisonTripleDp;
std::uint64_t GarrisonVehicleBehaviorClass_Copy_Owner_Triple(void*,void*,GarrisonTripleDp*);
}

namespace {
enum class Host : int { Vehicle=79, Structure=80, Hover=86 };
template<Host kind>
class Garrison_Host final : public BehaviorClass {
public:
    void* Get_Behavior_Interface(std::int32_t id) override {
        return id==static_cast<int>(kind)?this:nullptr;
    }
    bool Unknown_Slot_4() override {return true;}
    std::int32_t Get_Update_Period() override {return 1;}
    std::uint32_t Update(GameObjectClass*,std::int32_t) override {return kUpdateResult;}
    void Initialize_Object(GameObjectClass* object) override {
        if(object)gameobject::Create_Garrison_Data(object);
    }
    const char* Get_Name() override {
        if constexpr(kind==Host::Vehicle)return "GarrisonVehicleBehaviorClass";
        if constexpr(kind==Host::Hover)return "GarrisonHoverTransportBehaviorClass";
        return "GarrisonStructureBehaviorClass";
    }
    // Host-specific slots 26 through 31 follow the common BehaviorClass methods.
    virtual void Copy_Position(void* object,void* out) {
        if constexpr(kind==Host::Structure)
            leaf_ec::GarrisonStructureBehaviorClass_Copy_Record_Or_Zero(this,object,out);
        else leaf_dp::GarrisonVehicleBehaviorClass_Copy_Owner_Triple(
            this,object,static_cast<leaf_dp::GarrisonTripleDp*>(out));
    }
    virtual bool Is_Structure() {return kind==Host::Structure;}
    virtual void Enter() {
        if constexpr(kind==Host::Vehicle)leaf::Garrison_Vehicle_UU(this);
        else if constexpr(kind==Host::Hover)leaf::Garrison_Infantry_UU(this);
        else leaf::Increment_Owned_Garrison_SC(this);
    }
    virtual void Stop() {
        if constexpr(kind==Host::Vehicle)leaf::Stop_Garrison_Vehicle_UT(this);
        else if constexpr(kind==Host::Hover)leaf::Stop_Child_Movement_UQ(this);
    }
    virtual void Stop_Vehicle() {
        if constexpr(kind!=Host::Structure)leaf::GarrisonVehicleBehaviorClass_Stop_QW(this);
    }
    virtual void Clear_Threshold() {
        if constexpr(kind!=Host::Structure)leaf::Clear_Movement_Threshold_SF(this);
    }
};
template<Host kind> BehaviorClass* Create_Host() {
    static_assert(sizeof(Garrison_Host<kind>)==0x40);
    return new Garrison_Host<kind>();
}
REIMPL_REPLACE(0x140635db0,Create_Host<Host::Hover>);
REIMPL_REPLACE(0x140635e00,Create_Host<Host::Vehicle>);
REIMPL_REPLACE(0x1406360c0,Create_Host<Host::Structure>);
}
