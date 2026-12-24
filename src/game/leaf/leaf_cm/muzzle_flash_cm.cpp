#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <string>
namespace {
struct FlashOwnerCM { std::uint8_t Pad0[0x2a0]; void* Render; };
static_assert(offsetof(FlashOwnerCM, Render)==0x2a0);
struct FlashStateCM {
    std::uint8_t Pad0[0xa0];
    FlashOwnerCM* Owner;
    std::uint8_t Pada8[0xf0-0xa8];
    std::string BoneName;
};
static_assert(offsetof(FlashStateCM, Owner)==0xa0);
static_assert(offsetof(FlashStateCM, BoneName)==0xf0);
struct FlashSubobjectCM { std::uint8_t Pad0[0x30]; std::uint8_t Flags; };
static_assert(offsetof(FlashSubobjectCM, Flags)==0x30);
}
namespace leaf {
// Original name unknown. Preserve the whole byte XOR/OR, including non-bool inputs.
void Set_Muzzle_Flash_Visibility_CM(void* object, std::uint8_t visible) {
    auto* self=static_cast<FlashStateCM*>(object);
    std::string name=self->BoneName;
    name.append("_FLASH",6);
    if (!self->Owner->Render) return;
    auto* model=game::Get_Hierarchy_Model(self->Owner->Render);
    if (!model) return;
    const auto index=Find_Resource_Name_Index_BS(model,name.c_str());
    if (static_cast<std::int32_t>(index)<0) return;
    auto* subobject=static_cast<FlashSubobjectCM*>(Pair16_Value_At(model,static_cast<std::int32_t>(index)));
    if (subobject) {
        subobject->Flags&=0xfeu;
        subobject->Flags|=visible^1u;
    }
}
REIMPL_REPLACE(0x14071f050, Set_Muzzle_Flash_Visibility_CM);
}
