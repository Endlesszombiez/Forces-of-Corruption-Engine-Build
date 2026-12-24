#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include <cstddef>
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
namespace {
struct SoundTypeCI {
    std::uint8_t Pad0[0xfa0];
    void* SpecialSound;
    std::uint8_t Padfa8[0xfc0-0xfa8];
    void* DefaultSound;
    std::uint8_t Padfc8[0x14d0-0xfc8];
    void* AbilitySound;
};
static_assert(offsetof(SoundTypeCI, SpecialSound)==0xfa0);
static_assert(offsetof(SoundTypeCI, DefaultSound)==0xfc0);
static_assert(offsetof(SoundTypeCI, AbilitySound)==0x14d0);
struct SoundObjectCI {
    std::uint8_t Pad0[0x110];
    void* Children;
    std::uint8_t Pad118[0x298-0x118];
    SoundTypeCI* Type;
    std::uint8_t Pad2a0[0x2b0-0x2a0];
    SoundObjectCI* Parent;
    std::uint8_t Pad2b8[0x348-0x2b8];
    std::int8_t ChildTag;
    std::uint8_t Pad349[0x35b-0x349];
    std::int8_t ParentTag;
    std::uint8_t Pad35c[0x391-0x35c];
    std::int8_t Tag391;
    std::int8_t Tag392;
    std::uint8_t Pad393[0x3a2-0x393];
    std::uint8_t Flags;
};
static_assert(offsetof(SoundObjectCI, Children)==0x110);
static_assert(offsetof(SoundObjectCI, Type)==0x298);
static_assert(offsetof(SoundObjectCI, Parent)==0x2b0);
static_assert(offsetof(SoundObjectCI, ChildTag)==0x348);
static_assert(offsetof(SoundObjectCI, ParentTag)==0x35b);
static_assert(offsetof(SoundObjectCI, Tag391)==0x391);
static_assert(offsetof(SoundObjectCI, Tag392)==0x392);
static_assert(offsetof(SoundObjectCI, Flags)==0x3a2);
}
namespace leaf {
// Original name unknown; selected pointer is passed to sound creation by 14071e290.
void* Select_Type_Sound_CI(void* type,void* object) {
    auto* self=static_cast<SoundTypeCI*>(type);
    auto* target=static_cast<SoundObjectCI*>(object);
    if (!target) return self->DefaultSound;
    if (target->Tag391!=-1 || target->Tag392!=-1) return self->DefaultSound;
    auto* parent=target->Parent;
    if (parent) {
        if (parent->ParentTag!=-1) return self->DefaultSound;
        if (parent->Flags & 8) return self->SpecialSound;
        target=parent;
    }
    if (target->ChildTag!=-1) {
        if (!target->Children) return nullptr;
        target=static_cast<SoundObjectCI*>(Get_First_Node_Link(target->Children));
    }
    std::uint32_t ability=0;
    if (static_cast<bool>(leaf::Find_Active_Type_Ability_CL(target,&ability)) && self->AbilitySound) return self->AbilitySound;
    if (target && target->Type->DefaultSound) return target->Type->DefaultSound;
    return self->DefaultSound;
}
REIMPL_REPLACE(0x140373700, Select_Type_Sound_CI);
}
