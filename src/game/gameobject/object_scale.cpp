#include "game/config/perception.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace {
template<class Fn> Fn Slot(void* object,std::size_t slot){return (*static_cast<Fn**>(object))[slot];}
struct ObjectType { std::uint8_t Unknown00[0xd1]; std::uint8_t Mobile; };
static_assert(offsetof(ObjectType,Mobile)==0xd1);
struct ObjectState { std::uint8_t Unknown00[0x2b3]; std::uint8_t Moving; };
static_assert(offsetof(ObjectState,Moving)==0x2b3);
struct GameObjectView {
    std::uint8_t Unknown00[0x78]; float Position[3];
    std::uint8_t Unknown84[0x24]; ObjectState* State;
    std::uint8_t Unknownb0[0x1e8]; ObjectType* Type;
    std::uint8_t Unknown2a0[0x93]; std::uint8_t LocomotorIndex;
    std::uint8_t Unknown334[7]; std::uint8_t TargetingIndex;
    std::uint8_t Unknown33c[0xc]; std::uint8_t TransportedIndex;
    std::uint8_t Unknown349[0x6b]; std::uint8_t HeroClashEnabled;
};
static_assert(offsetof(GameObjectView,Position)==0x78);
static_assert(offsetof(GameObjectView,State)==0xa8);
static_assert(offsetof(GameObjectView,Type)==0x298);
static_assert(offsetof(GameObjectView,LocomotorIndex)==0x333);
static_assert(offsetof(GameObjectView,TargetingIndex)==0x33b);
static_assert(offsetof(GameObjectView,TransportedIndex)==0x348);
static_assert(offsetof(GameObjectView,HeroClashEnabled)==0x3b4);
// Type data used by Get_Object_Scale: overrides +0x1ab0, class kind +0x1fe8.
struct Scale_Type_WI;
struct Scale_Entry_WI { std::uint64_t Key; Scale_Type_WI* Type; };
static_assert(sizeof(Scale_Entry_WI)==0x10);
struct Scale_Override_WI { std::uint8_t Pad[0x18]; std::int32_t Ability; std::uint8_t Pad1c[0xec]; float Scale; };
static_assert(offsetof(Scale_Override_WI, Ability)==0x18);
static_assert(offsetof(Scale_Override_WI, Scale)==0x108);
struct Scale_Type_WI {
    std::uint8_t Pad0[0x37c]; float Radius;
    std::uint8_t Pad380[0x180]; float Scale;
    std::uint8_t Pad504[0x73c]; Scale_Entry_WI* Types; std::int32_t Type_Count;
    std::uint8_t Padc4c[0xe64]; Scale_Override_WI** Overrides; Scale_Override_WI** Overrides_End;
    std::uint8_t Pad1ac0[0x3c0]; float Width; float Height;
    std::uint8_t Pad1e88[0x160]; std::int32_t Kind;
    std::uint8_t Pad1fec[0x40c]; float Moving_Scale;
};
static_assert(offsetof(Scale_Type_WI, Radius)==0x37c);
static_assert(offsetof(Scale_Type_WI, Scale)==0x500);
static_assert(offsetof(Scale_Type_WI, Types)==0xc40);
static_assert(offsetof(Scale_Type_WI, Type_Count)==0xc48);
static_assert(offsetof(Scale_Type_WI, Overrides)==0x1ab0);
static_assert(offsetof(Scale_Type_WI, Overrides_End)==0x1ab8);
static_assert(offsetof(Scale_Type_WI, Width)==0x1e80);
static_assert(offsetof(Scale_Type_WI, Height)==0x1e84);
static_assert(offsetof(Scale_Type_WI, Kind)==0x1fe8);
static_assert(offsetof(Scale_Type_WI, Moving_Scale)==0x23f8);
struct Scale_Object_WI { std::uint8_t Pad[0x324]; std::int32_t Type_Index; std::uint8_t Pad328[0x7f]; std::uint8_t State; };
static_assert(offsetof(Scale_Object_WI, Type_Index)==0x324);
static_assert(offsetof(Scale_Object_WI, State)==0x3a7);

}
namespace leaf {
bool GameObject_Can_Move_OT(void* object) {
    auto* self=static_cast<GameObjectView*>(object);
    if(!self->Type || !self->Type->Mobile || self->LocomotorIndex==0xff) return false;
    if(self->State && self->State->Moving) return true;
    // GameObjectClass slot 2 -> 140395ac0 (this, int behavior ID) -> pointer.
    void* locomotor=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,1);
    // LocomotorCommonClass/LocomotorBehaviorClass slot 36: 14013b7d0,
    // WalkLocomotorBehaviorClass 14061df40; both (this) -> AL boolean.
    return locomotor && Slot<bool(*)(void*)>(locomotor,36)(locomotor);
}
REIMPL_REPLACE(0x14039a390,leaf::GameObject_Can_Move_OT);
float Get_Object_Scale_WI(void* self,void* object) {
    auto* type=static_cast<Scale_Type_WI*>(self);
    auto* target=static_cast<Scale_Object_WI*>(object);
    for(std::int32_t i=0;i<2;++i) {
        const auto count=(reinterpret_cast<std::intptr_t>(type->Overrides_End)-reinterpret_cast<std::intptr_t>(type->Overrides))>>3;
        if(count!=0 && static_cast<std::int32_t>(count)>i) {
            auto* override=type->Overrides[i];
            if(override && Is_Unit_Ability_Enabled_VU(object,override->Ability,1) && override->Scale>0.0f) return override->Scale;
        }
    }
    Scale_Type_WI* selected=nullptr;
    if(type->Type_Count>0 && target->Type_Index>=0 && target->Type_Index<type->Type_Count) {
        auto* entry=type->Types[target->Type_Index].Type;
        if(entry && entry->Kind==3) selected=entry;
    }
    if(type->Kind==3) selected=type;
    if(selected) return (selected->Radius*selected->Radius)/(selected->Height*selected->Width);
    if(target->State) return engine::config::Garrisoned_Attack_Distance_Multiplier()*type->Scale;
    if(GameObject_Can_Move_OT(object)) return type->Moving_Scale*type->Scale;
    return type->Scale;
}
REIMPL_REPLACE(0x1403749d0,leaf::Get_Object_Scale_WI);
}
