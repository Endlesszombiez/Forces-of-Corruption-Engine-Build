#include "game/modes/manager.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/io/dynamic_vector.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
namespace {
struct GroupOwnerCM { std::uint8_t Pad0[0x58];std::int32_t Player; };
struct GroupPlayerCM { std::uint8_t Pad0[0x4c];std::int32_t ID; };
struct TypeGroupCM { std::uint8_t Pad0[0x30];DynamicVectorClass<void*> Types; };
struct ObjectManagerContextCM { std::uint8_t Pad0[0x18];void* ObjectManager; };
static_assert(offsetof(GroupOwnerCM, Player)==0x58);
static_assert(offsetof(GroupPlayerCM, ID)==0x4c);
static_assert(offsetof(TypeGroupCM, Types)==0x30);
static_assert(offsetof(ObjectManagerContextCM, ObjectManager)==0x18);
struct SeparationTypeCM { std::uint8_t Pad0[0xd3];std::uint8_t Disabled; };
struct SeparationObjectCM { std::uint8_t Pad0[0x298];SeparationTypeCM* Type; };
struct SeparationGroupCM { std::uint8_t Pad0[0x40];void** Begin;void** End; };
static_assert(offsetof(SeparationTypeCM, Disabled)==0xd3);
static_assert(offsetof(SeparationObjectCM, Type)==0x298);
static_assert(offsetof(SeparationGroupCM, Begin)==0x40);
static_assert(offsetof(SeparationGroupCM, End)==0x48);
}
namespace leaf {
// Original name unknown. Empty type groups accept any non-null player. An
// output vector accumulates matches without being cleared on entry.
bool Collect_Group_Player_Objects_CM(void* object, void* player, void* output) {
    auto* self=static_cast<TypeGroupCM*>(object);
    auto* destination=static_cast<DynamicVectorClass<void*>*>(output);
    if (!player) return false;
    if (self->Types.ActiveCount<1) return true;
    const auto id=static_cast<GroupPlayerCM*>(player)->ID;
    for (std::int32_t i=0; i<self->Types.ActiveCount; ++i) {
        auto* type=self->Types.Vector[i];
        if (!type) continue;
        auto* context=*engine::modes::Manager_Field<ObjectManagerContextCM*,0x38>();
        auto* matches=static_cast<DynamicVectorClass<GroupOwnerCM*>*>(Collect_Objects_Of_Type_BQ(context->ObjectManager,type,nullptr));
        if (!matches) continue;
        for (std::int32_t j=0; j<matches->ActiveCount; ++j) {
            auto* target=matches->Vector[j];
            if (!target || target->Player!=id) continue;
            if (!destination) return true;
            const auto capacity=destination->VectorMax;
            if (destination->ActiveCount>=capacity) {
                const auto growth=capacity/10<10 ? 10 : capacity/10;
                Resize_Pointer_Vector_BV(destination,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);
            }
            destination->Vector[destination->ActiveCount]=target;
            destination->ActiveCount=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(destination->ActiveCount)+1u);
        }
    }
    return destination && destination->ActiveCount>0;
}
REIMPL_REPLACE(0x140523810, Collect_Group_Player_Objects_CM);
// Original name unknown. Applies only to a two-object group; the underlying
// separation calculation still belongs to1405c6d40.
float* Two_Object_Separation_CM(void* object, float* result, void* target, std::uint64_t context, float scale) {
    auto* self=static_cast<SeparationGroupCM*>(object);
    const auto span=reinterpret_cast<std::uintptr_t>(self->End)-reinterpret_cast<std::uintptr_t>(self->Begin);
    if ((span&~std::uintptr_t{7})==16 && !static_cast<SeparationObjectCM*>(target)->Type->Disabled) {
        auto* other=collision::Collision_Select_Peer(object,target);
        if (other) {
            static_cast<float*>(leaf::Compute_Avoidance_PR(result,target,reinterpret_cast<const float*>(context),other,scale));
            return result;
        }
    }
    result[0]=0.0f;
    result[1]=0.0f;
    result[2]=0.0f;
    return result;
}
REIMPL_REPLACE(0x1405c6ca0, Two_Object_Separation_CM);
}
