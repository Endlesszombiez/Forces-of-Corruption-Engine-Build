#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
namespace {
struct AnimationObjectCL {
    std::uint8_t Unknown00[0x2a0];void* RenderLink;
    std::uint8_t Unknown2a8[0x3a0-0x2a8];std::uint32_t Flags;
};
static_assert(offsetof(AnimationObjectCL, RenderLink)==0x2a0);
static_assert(offsetof(AnimationObjectCL, Flags)==0x3a0);
struct CorruptionStateCL {
    std::uint8_t Unknown00[0x2e0];std::uint8_t Active;
    std::uint8_t Unknown2e1;std::uint8_t Starting;std::uint8_t Ending;
};
static_assert(offsetof(CorruptionStateCL, Active)==0x2e0);
static_assert(offsetof(CorruptionStateCL, Starting)==0x2e2);
static_assert(offsetof(CorruptionStateCL, Ending)==0x2e3);
struct CorruptionObjectCL {
    std::uint8_t Unknown00[0x58];std::int32_t Owner;
    std::uint8_t Unknown5c[0xb8-0x5c];CorruptionStateCL* Planetary;
};
static_assert(offsetof(CorruptionObjectCL, Owner)==0x58);
static_assert(offsetof(CorruptionObjectCL, Planetary)==0xb8);
struct CorruptionOwnerCL { std::uint8_t Unknown00[0x62];std::uint8_t Eligible; };
static_assert(offsetof(CorruptionOwnerCL, Eligible)==0x62);
struct CorruptionModeCL { std::uint8_t Unknown00[0xa0];std::uint8_t Events; };
static_assert(offsetof(CorruptionModeCL, Events)==0xa0);
}
namespace leaf {
// Original name unknown. The frame is unsigned but the tick divisor is signed.
bool Set_Object_Animation_CL(void* object,std::int32_t animation,std::uint32_t variation,float blend) {
    auto* self=static_cast<AnimationObjectCL*>(object);
    if (!self->RenderLink || (self->Flags&8)) return false;
    if (variation==0xffff) {
        const auto count=static_cast<std::int32_t>(Pointer_Range_Count_Of_Field_B0(self->RenderLink,animation));
        variation=count>0?static_cast<std::uint32_t>(foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1)):0;
    }
    // 0x140265be0 never reads the stack argument the original passes (frame time).
    return static_cast<bool>(leaf::Select_Animation_PB(self->RenderLink,animation,variation,blend));
}
REIMPL_REPLACE(0x1403a8ed0, Set_Object_Animation_CL);

// Original name unknown. Argument three is unused; scale occupies XMM3.
bool Begin_Planet_Corruption_CL(void* context,void* planet,void*,float scale,std::int32_t owner) {
    if (!planet) return false;
    auto* state=static_cast<CorruptionObjectCL*>(planet)->Planetary;
    if (!state || state->Starting || state->Ending || owner==-1) return false;
    if (!Try_Begin_Scaled_Counter(state,scale,static_cast<std::uint32_t>(owner))) return false;
    leaf::Update_Planet_Corruption_Links_AAH(context,planet,state);
    auto* mode=*engine::modes::Manager_Field<CorruptionModeCL*,0x38>();
    leaf::Post_Generic_Story_Trigger_UR(&mode->Events,"increase_corruption");
    return true;
}
REIMPL_REPLACE(0x1403f6810, Begin_Planet_Corruption_CL);

// Original name unknown. A null target accepts an already corrupted planet.
bool Planet_Corruption_Allows_Target_CL(void*,void* planet,void* target) {
    if (!planet) return false;
    auto* state=static_cast<CorruptionObjectCL*>(planet)->Planetary;
    if (!state || !state->Active) return false;
    if (!target) return true;
    auto* owner=static_cast<CorruptionOwnerCL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<CorruptionObjectCL*>(target)->Owner));
    if (!owner || !owner->Eligible) return false;
    auto* mode=*engine::modes::Manager_Field<CorruptionModeCL*,0x38>();
    return !static_cast<bool>(leaf::Any_Eligible_Target_TD(&mode->Events,target,planet));
}
REIMPL_REPLACE(0x1403fa270, Planet_Corruption_Allows_Target_CL);
}
