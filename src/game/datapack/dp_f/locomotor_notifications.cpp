#include "game/gameobject/movement_layer.hpp"
#include "game/modes/manager.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
namespace {
struct ObjectLayerType {
    std::uint8_t Prefix[0x74];std::uint8_t Has_Special_Layer;
    std::uint8_t Gap75[0x1667];std::int32_t Default_Layer,Idle_Layer;
};
static_assert(offsetof(ObjectLayerType,Default_Layer)==0x16dc);
static_assert(offsetof(ObjectLayerType,Idle_Layer)==0x16e0);
template<class R> R Interface_Query(void* object,std::size_t offset) {
    auto** table=*static_cast<void***>(object);
    return reinterpret_cast<R(*)(void*)>(table[offset/sizeof(void*)])(object);
}
}
// Original names unknown. The optional flag requests the moving/default layer.
std::int32_t Get_Object_Movement_Layer(GameObjectClass* object,std::uint8_t moving) {
    auto* type=static_cast<ObjectLayerType*>(object->Type);
    if(!type) return 0;
    void* interface=object->Get_Interface(1);
    const auto active=interface?Interface_Query<std::uint8_t>(interface,0x1a8):0;
    const auto idle=type->Idle_Layer;
    if(type->Has_Special_Layer && interface && Interface_Query<std::uint8_t>(interface,0x240) &&
       Interface_Query<std::int32_t>(interface,0x238)==2) return 4;
    return active || moving || idle==0?type->Default_Layer:idle;
}
REIMPL_REPLACE(0x140397900, Get_Object_Movement_Layer);
void LocomotorDataPackClass::Notify_Queued_Path_Changed(void* raw_object) {
    Value_1e8=0;
    if(!raw_object) return;
    auto* object=static_cast<GameObjectClass*>(raw_object);
    auto* last=Elements_138.empty()?nullptr:&Elements_138.back();
    if((static_cast<std::uint32_t>(Get_Object_Movement_Layer(object,last!=nullptr))&0xffffffefU)==0) return;
    auto* manager=*engine::modes::Manager_Field<void*,0x38>();
    auto* record=Interface_Query<void*>(manager,0x238);
    if(!record) return;
    if(last) leaf::Create_Predicted_Path_WE(record,object,&last->Sub);
    else if(Value_260) leaf::Collect_Movement_Trace_TJ(record,object);
    else leaf::Update_Object_Movement_Mask_US(record,object,std::uint8_t{1});
}
REIMPL_METHOD(0x140559260, LocomotorDataPackClass, Notify_Queued_Path_Changed);
