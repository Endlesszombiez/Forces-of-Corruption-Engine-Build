#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/render/ref_count.hpp"
#include <cstddef>
#include <cstdint>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
namespace {
struct BehaviorCW {std::uint8_t Unknown00[0x10];RefCountClass References;};
struct BehaviorContextCW {std::uint8_t Unknown00[0x28];void* Context;};
struct BehaviorOwnerLinkCW {std::uint8_t Unknown00[0x28];BehaviorContextCW* Context;};
struct BehaviorOwnerCW {std::uint8_t Unknown00[0x28];BehaviorOwnerLinkCW* Context;std::uint8_t Unknown30[8];void* Behaviors;};
struct BehaviorProposalCW {std::uint8_t Unknown00[0x68];void* Plan;};
static_assert(offsetof(BehaviorCW,References)==0x10);
static_assert(offsetof(BehaviorOwnerCW,Context)==0x28 && offsetof(BehaviorOwnerCW,Behaviors)==0x38);
static_assert(offsetof(BehaviorOwnerLinkCW,Context)==0x28 && offsetof(BehaviorContextCW,Context)==0x28);
static_assert(offsetof(BehaviorProposalCW,Plan)==0x68);
}
namespace leaf {
// Original name unknown. Construct PlanBehaviorClass only for an unbound proposal.
void Attach_Proposal_Plan_Behavior_CW(void* self,void* proposalPointer) {
    auto* owner=static_cast<BehaviorOwnerCW*>(self);
    auto* proposal=static_cast<BehaviorProposalCW*>(proposalPointer);
    if(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(proposal)))return;
    auto* storage=reimpl::call<void*>(0x140769c58,std::size_t{0xb0});
    auto* behavior=storage?static_cast<BehaviorCW*>(leaf::Construct_Plan_Behavior_QF(storage)):nullptr;
    if(behavior)behavior->References.AddRef();
    leaf::Replace_Ref_58_With_Lookup(behavior,owner->Context->Context->Context);
    if(static_cast<std::uint8_t>(leaf::Initialize_AI_Plan_ZV(behavior,proposal->Plan))) {
        leaf::Set_Plan_Behavior_OP(proposal,behavior);
        leaf::Add_Plan_Behavior_MF(owner->Behaviors,behavior);
    }
    if(behavior)behavior->References.Release();
}
REIMPL_REPLACE(0x1406bad60,Attach_Proposal_Plan_Behavior_CW);
}
