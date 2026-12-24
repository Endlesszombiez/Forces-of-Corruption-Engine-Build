#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
namespace game {
std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;
}
namespace {
struct NamedActionCO { std::uint8_t Unknown00[0xa8];std::uint32_t Kind; };
static_assert(offsetof(NamedActionCO, Kind)==0xa8);
struct NameTreeNodeCO {
    NameTreeNodeCO* Left;NameTreeNodeCO* Parent;NameTreeNodeCO* Right;
    std::uint8_t Color,IsNil;std::uint8_t Unknown1a[6];
    std::uint32_t Key;std::uint8_t Unknown24[4];NamedActionCO* Value;
};
static_assert(offsetof(NameTreeNodeCO, IsNil)==0x19);
static_assert(offsetof(NameTreeNodeCO, Key)==0x20);
static_assert(offsetof(NameTreeNodeCO, Value)==0x28);
struct ActionRegistryCO {
    std::uint8_t Unknown00[0x640];NameTreeNodeCO* Head;
    std::uint8_t Unknown648[0x1138-0x648];NamedActionCO** Overrides;std::int32_t OverrideCount;
};
static_assert(offsetof(ActionRegistryCO, Head)==0x640);
static_assert(offsetof(ActionRegistryCO, Overrides)==0x1138);
static_assert(offsetof(ActionRegistryCO, OverrideCount)==0x1140);
}
namespace leaf {
// Original name unknown. Native lower_bound compares unsigned CRC keys.
void* Find_Named_Action_CO(void* self,const char* name) {
    if (!name) return nullptr;
    const auto key=game::crc32_bytes(name,static_cast<std::uint32_t>(std::strlen(name)),0);
    auto* head=static_cast<ActionRegistryCO*>(self)->Head;
    auto* candidate=head;
    auto* node=head->Parent;
    while (!node->IsNil) {
        if (node->Key<key) node=node->Right;
        else {candidate=node;node=node->Left;}
    }
    if (candidate->IsNil || key<candidate->Key || candidate==head) return nullptr;
    return candidate->Value;
}
REIMPL_REPLACE(0x1402f5bf0, Find_Named_Action_CO);

// Original name unknown. Missing names retain the original null dereference.
// Argument four is a float in XMM3, obscured by the exported pseudocode.
void Dispatch_Named_Action_CO(void* self,const char* name,std::uint8_t flag,float value,std::uint32_t flags,const char* text) {
    auto* registry=static_cast<ActionRegistryCO*>(self);
    auto* action=static_cast<NamedActionCO*>(Find_Named_Action_CO(self,name));
    if (action->Kind==0x232 && registry->OverrideCount>0) action=registry->Overrides[0];
    leaf::Flash_Command_Component_ZE(self,action,flag,value,flags,text);
}
REIMPL_REPLACE(0x1402f5370, Dispatch_Named_Action_CO);
}
