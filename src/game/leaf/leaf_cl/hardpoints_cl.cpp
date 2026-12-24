#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <bit>
namespace {
struct HardpointInfoCL {
    std::uint8_t Unknown00[0x4c];
    std::uint8_t Active;
    std::uint8_t AffectsLevel;
};
static_assert(offsetof(HardpointInfoCL, Active)==0x4c);
static_assert(offsetof(HardpointInfoCL, AffectsLevel)==0x4d);
struct HardpointCL {
    std::uint8_t Unknown00[0x20];
    HardpointInfoCL* Info;
    float Health;
};
static_assert(offsetof(HardpointCL, Info)==0x20);
static_assert(offsetof(HardpointCL, Health)==0x28);
struct StationTypeCL {
    std::uint8_t Unknown00[0xf8];
    std::string Name;
    std::uint8_t Unknown118[0x8a0-0x118];
    std::int32_t Level;
    std::uint8_t Unknown8a4[0xc];
    StationTypeCL* LowerType;
};
static_assert(offsetof(StationTypeCL, Name)==0xf8);
static_assert(offsetof(StationTypeCL, Level)==0x8a0);
static_assert(offsetof(StationTypeCL, LowerType)==0x8b0);
struct HardpointObjectCL {
    std::uint8_t Unknown00[0x5c];
    float Health;
    std::uint8_t Unknown60[0x298-0x60];
    StationTypeCL* Type;
    std::uint8_t Unknown2a0[0x2d0-0x2a0];
    DynamicVectorClass<HardpointCL*>* Hardpoints;
    std::uint8_t Unknown2d8[0x38e-0x2d8];
    std::int8_t StationTag;
    std::uint8_t Unknown38f[0x3a0-0x38f];
    std::uint8_t Flags;
};
static_assert(offsetof(HardpointObjectCL, Health)==0x5c);
static_assert(offsetof(HardpointObjectCL, Type)==0x298);
static_assert(offsetof(HardpointObjectCL, Hardpoints)==0x2d0);
static_assert(offsetof(HardpointObjectCL, StationTag)==0x38e);
static_assert(offsetof(HardpointObjectCL, Flags)==0x3a0);
}
namespace leaf {
// Original names unknown. The level-affecting flag is compared to exactly 1.
std::uint32_t Count_Destroyed_Level_Hardpoints_CL(void* object) {
    auto* self=static_cast<HardpointObjectCL*>(object);
    if (!self->Hardpoints) return 0;
    const auto count=self->Hardpoints->ActiveCount;
    std::uint32_t destroyed=0;
    for (std::int64_t i=0;i<count;++i) {
        auto* point=self->Hardpoints->Vector[i];
        if (point && point->Info->AffectsLevel==1 &&
            Clamp_Field_28_By_Value(point)<=0.0f) ++destroyed;
    }
    return destroyed;
}
REIMPL_REPLACE(0x14038e030, Count_Destroyed_Level_Hardpoints_CL);

void* Nearest_Hardpoint_CL(void* object,const float* position,std::uint8_t include_destroyed,std::uint8_t include_inactive) {
    auto* self=static_cast<HardpointObjectCL*>(object);
    if (!self->Hardpoints) return nullptr;
    const auto count=self->Hardpoints->ActiveCount;
    HardpointCL* nearest=nullptr;
    float best=-1.0f;
    for (std::int64_t i=0;i<count;++i) {
        auto* point=self->Hardpoints->Vector[i];
        if (!point || !point->Info) continue;
        if (!include_destroyed && point->Info->AffectsLevel==1 && point->Health<=0.0f) continue;
        if (!include_inactive && !point->Info->Active) continue;
        float sampled[16];
        const auto* at=static_cast<const float*>(Sample_Vec3_By_Index(point,sampled));
        const float dx=position[0]-at[0];
        const float dy=position[1]-at[1];
        const float dz=position[2]-at[2];
        const float distance=(dx*dx+dy*dy)+dz*dz;
        // An initial NaN remains the winner: COMISS/JBE rejects unordered.
        if (best==-1.0f || best>distance) { nearest=point;best=distance; }
    }
    return nearest;
}
REIMPL_REPLACE(0x140394a80, Nearest_Hardpoint_CL);

void* Station_Type_For_Remaining_Level_CL(void* object,std::int32_t* level) {
    auto* self=static_cast<HardpointObjectCL*>(object);
    *level=0;
    if (self->StationTag==-1 || (self->Flags&2) || self->Health<=0.0f) return nullptr;
    auto* type=self->Type;
    const auto maximum=type->Level;
    const auto count=gameobject::Count_Hard_Points_With_Flag_4D(static_cast<GameObjectClass*>(object));
    if (count<1) {
        Debug_Printf("ERROR: Base %s found without any hard points encoded for it!\n",type->Name.c_str());
        *level=maximum;
        return type;
    }
    if (count<maximum) { *level=maximum;return type; }
    const auto destroyed=static_cast<std::int32_t>(Count_Destroyed_Level_Hardpoints_CL(object));
    if (destroyed>=count) return nullptr;
    const auto product=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(destroyed)*static_cast<std::uint32_t>(maximum));
    const auto remaining=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(maximum)-static_cast<std::uint32_t>(product/count));
    const auto positive=remaining>0?remaining:0;
    *level=positive<maximum?positive:maximum;
    if (!*level) return nullptr;
    while (type->Level!=*level) {
        type=type->LowerType;
        if (!type) { *level=0;return nullptr; }
    }
    return type;
}
REIMPL_REPLACE(0x140397540, Station_Type_For_Remaining_Level_CL);
}
