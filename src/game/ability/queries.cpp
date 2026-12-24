#include "game/ability/registry.hpp"
#include "game/collision/collision_common.hpp"
#include "game/modes/manager.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
namespace {
template<class Fn> Fn Slot_VU(void* object,std::size_t slot){return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);}
template<class Fn> Fn Slot(void* object,std::size_t slot){return Slot_VU<Fn>(object,slot);}
void* Interface_VU(void* p,std::uint32_t id){return Slot_VU<void*(*)(void*,std::uint32_t)>(p,2)(p,id);}
struct Ability_VU { void* Data; std::uint8_t Enabled; std::uint8_t Padding[7]; };
static_assert(sizeof(Ability_VU)==0x10);
static_assert(offsetof(Ability_VU,Data)==0);
static_assert(offsetof(Ability_VU,Enabled)==8);
struct Unit_VU {
    std::uint8_t Padding_0[0x58];
    std::int32_t Owner;
    std::uint8_t Padding_5c[0x54];
    void* Selection;
    std::uint8_t Padding_b8[0x38];
    void* Combatant;
    std::uint8_t Padding_f8[0x8];
    void* SpecialAbility;
    std::uint8_t Padding_108[0x8];
    void* Team;
    std::uint8_t Padding_118[0x60];
    void* Barrage;
    std::uint8_t Padding_180[0x118];
    void* Type;
    void* Parent;
    std::uint8_t Padding_2a8[0x8];
    void* Linked;
    std::uint8_t Padding_2b8[0x7b];
    std::int8_t LocomotorIndex;
    std::uint8_t Padding_334[0x2];
    std::int8_t TransportIndex;
    std::int8_t FleetIndex;
    std::uint8_t Padding_338[0xa];
    std::int8_t Interface16Index;
    std::uint8_t Padding_343[0x5];
    std::int8_t TeamIndex;
    std::uint8_t Padding_349[0x57];
    std::uint8_t Flags;
    std::uint8_t Flags2;
    std::uint8_t Padding_3a2[0x12];
    std::uint8_t Clash;
    std::uint8_t Padding_3b5[0x15];
    std::uint8_t Special3;
    std::uint8_t Padding_3cb[0x5];
    Ability_VU Abilities[77];
};
static_assert(offsetof(Unit_VU, Owner) == 0x58);
static_assert(offsetof(Unit_VU, Selection) == 0xb0);
static_assert(offsetof(Unit_VU, Combatant) == 0xf0);
static_assert(offsetof(Unit_VU, SpecialAbility) == 0x100);
static_assert(offsetof(Unit_VU, Team) == 0x110);
static_assert(offsetof(Unit_VU, Barrage) == 0x178);
static_assert(offsetof(Unit_VU, Type) == 0x298);
static_assert(offsetof(Unit_VU, Parent) == 0x2a0);
static_assert(offsetof(Unit_VU, Linked) == 0x2b0);
static_assert(offsetof(Unit_VU, LocomotorIndex) == 0x333);
static_assert(offsetof(Unit_VU, TransportIndex) == 0x336);
static_assert(offsetof(Unit_VU, FleetIndex) == 0x337);
static_assert(offsetof(Unit_VU, Interface16Index) == 0x342);
static_assert(offsetof(Unit_VU, TeamIndex) == 0x348);
static_assert(offsetof(Unit_VU, Flags) == 0x3a0);
static_assert(offsetof(Unit_VU, Flags2) == 0x3a1);
static_assert(offsetof(Unit_VU, Clash) == 0x3b4);
static_assert(offsetof(Unit_VU, Special3) == 0x3ca);
static_assert(offsetof(Unit_VU, Abilities) == 0x3d0);
struct Unit_Type_VU {
    std::uint8_t Padding_0[0x13];
    std::uint8_t Flag13;
    std::uint8_t Flag14;
    std::uint8_t Padding_15[0xbc];
    std::uint8_t CanMove;
    std::uint8_t Padding_d2[0x158e];
    std::int32_t Priority;
    std::uint8_t Padding_1664[0x1bc];
    game_stl::String Name;
};
static_assert(offsetof(Unit_Type_VU, Flag13) == 0x13);
static_assert(offsetof(Unit_Type_VU, Flag14) == 0x14);
static_assert(offsetof(Unit_Type_VU, CanMove) == 0xd1);
static_assert(offsetof(Unit_Type_VU, Priority) == 0x1660);
static_assert(offsetof(Unit_Type_VU, Name) == 0x1820);
struct Barrage_VU {
    std::uint8_t Padding_0[0xc];
    std::uint8_t Active;
};
static_assert(offsetof(Barrage_VU, Active) == 0xc);
std::int32_t Member_Count_VU(void* p) { return collision::Interface_Member_Count(p); }
void* Member_At_VU(void* p, std::int32_t i) { return collision::Interface_Member_At(p,i); }
std::int32_t Registry_Interface_VU(std::int32_t i) {
    return engine::ability::Command(engine::ability::Table_As<void>(),i);
}
bool Inactive_VU(void* p) { return tiny::Dword_Field_Equals<0x3c,0>(p); }
struct ChildObject { void* Vtable; std::uint8_t Pad08[0x50]; std::uint32_t Id; std::uint8_t Pad5c[0xa4]; struct EventObject* Events; std::uint8_t Pad108[0x22e]; std::uint8_t Container; std::uint8_t Transport; std::uint8_t Pad338[0xa]; std::uint8_t Special; std::uint8_t Pad343[5]; std::uint8_t Team; };
static_assert(offsetof(ChildObject,Id)==0x58); static_assert(offsetof(ChildObject,Events)==0x100); static_assert(offsetof(ChildObject,Container)==0x336); static_assert(offsetof(ChildObject,Transport)==0x337); static_assert(offsetof(ChildObject,Special)==0x342); static_assert(offsetof(ChildObject,Team)==0x348);
struct EventObject { std::uint8_t Pad[8]; std::uint8_t Dispatcher; };
static_assert(offsetof(EventObject,Dispatcher)==8);
struct AbilityEntry { void* Value; std::uintptr_t Other; };
struct AbilityObject { std::uint8_t Pad[0x3d0]; AbilityEntry Abilities[0x4d]; };
static_assert(offsetof(AbilityObject,Abilities)==0x3d0);
struct Record_Scan_Object {
    std::uint8_t Pad_00[0x110];
    void* Link_110;
    std::uint8_t Pad_118[0x348 - 0x118];
    std::uint8_t Byte_348;
};
static_assert(offsetof(Record_Scan_Object, Link_110) == 0x110);
static_assert(offsetof(Record_Scan_Object, Byte_348) == 0x348);

void* Scan_Records_From_Index(Record_Scan_Object* self, std::int32_t index) {
    if (index > 0) {
        while (self && index < 0x4d) {
            const std::uint8_t flag = engine::ability::Flag2a(engine::ability::Records(),
                                                                          static_cast<std::uint32_t>(index));
            if (flag != 0 || self->Byte_348 == 0xff) {
                auto* qwords = reinterpret_cast<void**>(self);
                return qwords[(static_cast<std::int64_t>(index) + 0x3d) * 2];
            }
            if (self->Link_110 == nullptr) {
                return nullptr;
            }
            self = static_cast<Record_Scan_Object*>(leaf::Get_First_Node_Link(self->Link_110));
        }
    }
    return nullptr;
}


}
namespace leaf {
void* Scan_Records_From_Index_Entry(void* self, std::int32_t index) {
    return Scan_Records_From_Index(static_cast<Record_Scan_Object*>(self), index);
}
REIMPL_REPLACE(0x140397d90, leaf::Scan_Records_From_Index_Entry);
bool Has_Unit_Ability_VO(void* target,std::int32_t ability) {
    if(!target || static_cast<std::uint32_t>(ability)-1>=0x4c) return false; auto* object=static_cast<ChildObject*>(target);
    // signature from call sites 140398707/140398771: RCX object, EDX interface id; pointer RAX, slot 2.
    using Query=void*(*)(void*,std::uint32_t);
    switch(ability) {
    case 1: if(object->Special!=0xff) Slot<Query>(object,2)(object,0x10); break;
    case 10: case 0x26: case 0x27:
        if(Scan_Records_From_Index_Entry(object,ability)) engine::ability::Command(engine::ability::Table_As<void>(),static_cast<std::uint32_t>(ability)); break;
    case 0x2f: {
        void* game=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call site 140398738: RCX game, EDX object id, pointer RAX; slot 68.
        void* value=Slot<Query>(game,68)(game,object->Id); if(value) Singleton_Gate_Check_Entry(value); break;
    }
    default: break;
    }
    if(engine::ability::Flag2a(engine::ability::Table_As<void>(),ability) || object->Team==0xff) return static_cast<AbilityObject*>(target)->Abilities[ability].Value!=nullptr;
    void* team=Slot<Query>(object,2)(object,0x16);
    if (!team) return false;
    for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
        void* member=collision::Interface_Member_At(team,i);
        if(member && Has_Unit_Ability_VO(member,ability)) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1403986b0,leaf::Has_Unit_Ability_VO);
bool Is_Unit_Ability_Enabled_VU(void* object, std::int32_t ability, std::uint8_t recurse) {
    if (!object || static_cast<std::uint32_t>(ability)-1 > 0x4b) return false;
    auto* unit=static_cast<Unit_VU*>(object);
    if (!engine::ability::Flag2a(engine::ability::Records(),ability) && unit->TeamIndex != -1) {
        void* team=Interface_VU(object,0x16);
        if (!team) return false;
        bool found=false;
        for (std::int32_t i=0;i<Member_Count_VU(team);++i) {
            void* child=Member_At_VU(team,i);
            if (child && Has_Unit_Ability_VO(child,ability)) {
                found=true;
                if (!Is_Unit_Ability_Enabled_VU(child,ability,1)) return false;
            }
        }
        return found;
    }
    if (!Has_Unit_Ability_VO(object,ability) || !Scan_Records_From_Index_Entry(object,ability)) return false;
    const auto id=Registry_Interface_VU(ability);
    if (id!=-1 && !engine::ability::Flag20(engine::ability::Records(),ability)) {
        void* data=Interface_VU(object,static_cast<std::uint32_t>(id));
        return data && Inactive_VU(data);
    }
    if (ability==2) {
        if (GameObject_Can_Move_OT(object)) return true;
        if (!unit->Type || !static_cast<Unit_Type_VU*>(unit->Type)->CanMove || unit->LocomotorIndex==-1) return false;
        void* locomotor=Interface_VU(object,1);
        // Signature from call site 0x14039bb9e: rcx only, AL tested, slot 38.
        return locomotor && Slot_VU<bool(*)(void*)>(locomotor,38)(locomotor);
    }
    if (ability==3 && unit->Special3) return unit->Abilities[3].Data && unit->Abilities[3].Enabled;
    if (ability==5) {
        void* data=Interface_VU(object,0x1d);
        if (!data || !unit->Barrage) return false;
        if (recurse && (static_cast<Barrage_VU*>(unit->Barrage)->Active || Inactive_VU(data))) return true;
        return unit->Abilities[5].Data && unit->Abilities[5].Enabled;
    }
    if (ability==17) {
        void* locomotor=Interface_VU(object,1);
        // Signature from call site 0x14039bac1: rcx only, AL tested, slot 96.
        return locomotor && !Slot_VU<bool(*)(void*)>(locomotor,96)(locomotor);
    }
    return unit->Abilities[ability].Data && unit->Abilities[ability].Enabled;
}
REIMPL_REPLACE(0x14039b950, leaf::Is_Unit_Ability_Enabled_VU);
}
