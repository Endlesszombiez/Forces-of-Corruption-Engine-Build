#include "game/ui/preview_lists.hpp"
#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace {
class EffectTarget {
public:
    virtual void Slot0()=0; virtual void Slot1()=0; virtual void Slot2()=0; virtual void Slot3()=0;
    virtual void Slot4()=0; virtual void Slot5()=0; virtual void Slot6()=0; virtual void Set_Value(float)=0;
};
struct EffectEntry { EffectTarget* Target; std::uint8_t Unknown08[0x15]; std::uint8_t Disabled; };
static_assert(offsetof(EffectEntry,Disabled)==0x1d);
struct EffectNode { EffectNode* Next; EffectNode* Previous; EffectEntry* Value; };
static_assert(offsetof(EffectNode,Value)==0x10);
void Broadcast(EffectNode** global,float value) {
    auto* sentinel=*global;
    auto* node=sentinel->Next;
    while(node!=sentinel) {
        auto* entry=node->Value;
        if(entry->Disabled==0 && entry->Target) {
            entry->Target->Set_Value(value);
            sentinel=*global;
        }
        node=node->Next;
    }
}
}
namespace leaf {
// Original name unknown. Native argument is XMM0, and callback argument XMM1.
void Broadcast_Effect_Value_CV(float value) {
    engine::ui::Preview_List(false);engine::ui::Preview_List(true);engine::ui::Preview_Traversal traversal;
    Broadcast(engine::ui::Preview_Head<EffectNode>(true),value);
    Broadcast(engine::ui::Preview_Head<EffectNode>(false),value);
}
REIMPL_REPLACE(0x140271840,Broadcast_Effect_Value_CV);
}
