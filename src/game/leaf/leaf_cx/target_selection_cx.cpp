#include "game/simulation/random_state.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct TargetTypeCX {std::uint8_t Gap0[0x13];std::uint8_t First,Second;};
struct TargetObjectCX {std::uint8_t Gap0[0x298];TargetTypeCX* Type;std::uint8_t Gap2a0[0x97];std::uint8_t State;};
struct TargetAbilityCX {std::uint8_t Gap0[0x178];std::uint8_t AllowSecond,AllowFirst;};
struct TargetVectorCX {TargetObjectCX** Begin;TargetObjectCX** End;TargetObjectCX** Capacity;};
static_assert(offsetof(TargetObjectCX,Type)==0x298 && offsetof(TargetObjectCX,State)==0x337);
static_assert(offsetof(TargetAbilityCX,AllowFirst)==0x179 && sizeof(TargetVectorCX)==0x18);
}
namespace leaf {
// Native HeroAssassin candidate selection preserves source order, then draws
// one inclusive random index using the ability-selection global RNG state.
void* Choose_Random_Eligible_Target_CX(void* self,void* candidates) {
    auto* ability=static_cast<TargetAbilityCX*>(self);auto* input=static_cast<TargetVectorCX*>(candidates);
    TargetVectorCX selected{nullptr,nullptr,nullptr};TargetObjectCX* result=nullptr;
    auto** current=input->Begin;
    while(current!=input->End) {
        auto* object=*current;
        if(object)if(auto* type=object->Type) {
            if(gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(object)) && object->State==255 && (!type->Second || ability->AllowSecond) && (!type->First || ability->AllowFirst)) {
                if(selected.End==selected.Capacity)leaf::Insert_Qword_Vector_TB(&selected,selected.End,reinterpret_cast<const std::uint64_t *>(&object));
                else {*selected.End=object;++selected.End;}
            }
        }
        ++current;
    }
    if(selected.Begin!=selected.End) {
        const auto bytes=std::uintptr_t(selected.End)-std::uintptr_t(selected.Begin);
        const auto count=std::bit_cast<std::int64_t>(bytes)>>3;
        const auto maximum=std::bit_cast<std::int32_t>(std::uint32_t(count)-1U);
        const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,maximum);
        result=selected.Begin[std::int64_t(index)];
    }
    if(selected.Begin) {
        auto* allocation=selected.Begin;
        auto bytes=(std::uintptr_t(selected.Capacity)-std::uintptr_t(allocation))&~std::uintptr_t{7};
        if(bytes>=0x1000) {
            auto* raw=reinterpret_cast<void**>(allocation)[-1];bytes+=0x27;
            if(std::uintptr_t(allocation)-std::uintptr_t(raw)-8U>0x1f)reimpl::call<void>(0x1407711cc);
            allocation=static_cast<TargetObjectCX**>(raw);
        }
        reimpl::call<void>(0x140769c94,allocation,bytes);
    }
    return result;
}
REIMPL_REPLACE(0x1407025d0,Choose_Random_Eligible_Target_CX);
}
