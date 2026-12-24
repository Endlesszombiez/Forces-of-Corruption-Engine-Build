#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
struct ContainedObjectCL;
struct ChildrenCL {
    std::uint8_t Unknown00[0x10];
    ContainedObjectCL** Objects;
    std::int32_t Count;
};
static_assert(offsetof(ChildrenCL, Objects)==0x10);
static_assert(offsetof(ChildrenCL, Count)==0x18);
struct ContainedObjectCL {
    std::uint8_t Unknown00[0x78];
    float Position[3];
    std::uint8_t Unknown84[0x110-0x84];
    ChildrenCL* Children;
    std::uint8_t Unknown118[0x298-0x118];
    void* Type;
    std::uint8_t Unknown2a0[0x2b0-0x2a0];
    ContainedObjectCL* Parent;
    std::uint8_t Unknown2b8[0x348-0x2b8];
    std::int8_t ChildTag;
};
static_assert(offsetof(ContainedObjectCL, Position)==0x78);
static_assert(offsetof(ContainedObjectCL, Children)==0x110);
static_assert(offsetof(ContainedObjectCL, Type)==0x298);
static_assert(offsetof(ContainedObjectCL, Parent)==0x2b0);
static_assert(offsetof(ContainedObjectCL, ChildTag)==0x348);
struct ContainerBehaviorCL { std::uint8_t Unknown00[0x28];ContainedObjectCL* Owner; };
static_assert(offsetof(ContainerBehaviorCL, Owner)==0x28);
}
namespace leaf {
// Original name unknown. The output retains the second ability even on failure.
bool Find_Active_Type_Ability_CL(void* object,std::uint32_t* output) {
    auto* target=static_cast<ContainedObjectCL*>(object);
    if (target->Parent) target=target->Parent;
    if (target->ChildTag!=-1) {
        if (!target->Children) return false;
        target=static_cast<ContainedObjectCL*>(Get_First_Node_Link(target->Children));
    }
    auto ability=collision::Type_Behavior_Index(target->Type,0);
    if (output) *output=ability;
    if (static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(target,ability,std::uint8_t{1}))) return true;
    ability=collision::Type_Behavior_Index(target->Type,1);
    if (output) *output=ability;
    return static_cast<bool>(leaf::Is_Unit_Ability_Enabled_VU(target,ability,std::uint8_t{1}));
}
REIMPL_REPLACE(0x14039af50, Find_Active_Type_Ability_CL);

// Original name unknown. Preserve float accumulation order and delayed output stores.
float* Average_Contained_Position_CL(void* behavior,float* result) {
    auto* list=static_cast<ContainerBehaviorCL*>(behavior)->Owner->Children;
    if (!list) { result[0]=0.0f;result[1]=0.0f;result[2]=0.0f;return result; }
    const auto count=list->Count;
    float x=0.0f,y=0.0f,z=0.0f;
    auto** entries=list->Objects;
    for (std::int64_t i=0;i<count;++i) {
        const auto* object=entries[i];
        x+=object->Position[0];y+=object->Position[1];z+=object->Position[2];
    }
    if (count>1) { const float reciprocal=1.0f/static_cast<float>(count);x*=reciprocal;y*=reciprocal;z*=reciprocal; }
    result[0]=x;result[1]=y;result[2]=z;
    return result;
}
REIMPL_REPLACE(0x140404aa0, Average_Contained_Position_CL);
}
