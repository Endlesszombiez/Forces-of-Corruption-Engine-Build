#include "game/ability/ability_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <string>
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
struct RespawnTypeCS {std::uint8_t Pad0[0x18];std::string Name;};
struct RespawnValuesCS {void* Vtable;float* Values;std::int32_t Count;};
struct HeightManagerCS {void** Vtable;std::uint8_t Pad8[0x338-8];void* Terrain;};
struct ReferenceCS {virtual std::uintptr_t AddRef()=0;virtual std::uintptr_t Release()=0;};
struct ReferenceOwnerCS {
    std::uint8_t Pad0[0x10];ReferenceCS* First;
    std::uint8_t Pad18[8];ReferenceCS* Second;
    std::uint8_t Pad28[0x88-0x28];ReferenceCS* Slots[6];
};
static_assert(offsetof(RespawnTypeCS,Name)==0x18);
static_assert(offsetof(RespawnValuesCS,Values)==8);
static_assert(offsetof(RespawnValuesCS,Count)==0x10);
static_assert(offsetof(HeightManagerCS,Terrain)==0x338);
static_assert(offsetof(ReferenceOwnerCS,First)==0x10);
static_assert(offsetof(ReferenceOwnerCS,Second)==0x20);
static_assert(offsetof(ReferenceOwnerCS,Slots)==0x88);
}
namespace leaf {
bool Validate_Respawn_Times_CS(void* object,void* data,const char* tag) {
    auto* self=static_cast<RespawnTypeCS*>(object);
    auto* values=static_cast<RespawnValuesCS*>(data);
    const char* error=nullptr;
    if (values->Count!=5) {
        const auto text=std::string("Error: (%s) ")+tag+" must have one entry per tech level. Expected 5 values.\nThey can all be zero if you don't want the respawn feature.";
        engine::abilities::Warn(text.c_str(),self->Name.c_str());
        return false;
    }
    bool allZero=false;
    auto* value=values->Values;
    for (int index=0;index<5;++index,++value) {
        if (*value<0.0f) {error="Error: (%s) All respawn times must be >= 0.0 for %s.";break;}
        if (*value==0.0f) {
            if (index==0) allZero=true;
            else if (!allZero) {error="Error: (%s) Zero is only a valid respawn time for %s\nif all other values are zero as well.";break;}
        } else if (allZero) {error="Error: (%s) Zero is only a valid respawn time for %s\nif all other values are zero as well.";break;}
    }
    if (!error) return true;
    std::string text(error);const auto marker=text.find("%s",text.find("%s")+2);text.replace(marker,2,tag);
    engine::abilities::Warn(text.c_str(),self->Name.c_str());
    return false;
}
REIMPL_REPLACE(0x140619d00,Validate_Respawn_Times_CS);
bool Set_Terrain_Position_Height_CS(void*,float* position) {
    auto* manager=*engine::modes::Manager_Field<HeightManagerCS*,0x38>();
    std::int32_t mode;
    if (manager) {
        using Query=std::int32_t(*)(void*);
        mode=reinterpret_cast<Query>(manager->Vtable[28])(manager);
        manager=*engine::modes::Manager_Field<HeightManagerCS*,0x38>();
    } else mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if (mode!=1 || !manager) return false;
    auto* terrain=manager->Terrain;
    if (!terrain) return false;
    using RefCall=void(*)(void*);
    reinterpret_cast<RefCall>((*static_cast<void***>(terrain))[0])(terrain);
    const float height=Terrain_Bilinear_Height_CE(terrain,position[0],position[1]);
    // Native loads the post-query vtable before writing the output height.
    auto** vtable=*static_cast<void***>(terrain);
    position[2]=height;
    reinterpret_cast<RefCall>(vtable[1])(terrain);
    return true;
}
REIMPL_REPLACE(0x1405e9c30,Set_Terrain_Position_Height_CS);
std::uintptr_t Release_Matching_References_CS(void* object,void** reference) {
    std::uintptr_t result=0; // Null input has unspecified RAX in the original.
    auto* self=static_cast<ReferenceOwnerCS*>(object);
    auto* target=static_cast<ReferenceCS*>(*reference);
    if (target) {
        if (target==self->First && self->First) {result=self->First->Release();self->First=nullptr;target=static_cast<ReferenceCS*>(*reference);result=reinterpret_cast<std::uintptr_t>(target);}
        if (target==self->Second && self->Second) {result=self->Second->Release();self->Second=nullptr;target=static_cast<ReferenceCS*>(*reference);}
        for (auto& slot:self->Slots) {
            if (target==slot && slot) {result=slot->Release();slot=nullptr;target=static_cast<ReferenceCS*>(*reference);}
        }
        if (target) result=target->Release();
    }
    *reference=nullptr;return result;
}
REIMPL_REPLACE(0x14060d140,Release_Matching_References_CS);
}
