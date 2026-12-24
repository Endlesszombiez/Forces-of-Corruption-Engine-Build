#pragma once
#include "game/behaviors/behavior.hpp"
// CombatantBehaviorClass: native0x40 owner facade;48 primary slots.
// The appended combat queries reuse recovered bodies;their deeper gameplay
// dependencies are separate from construction/attachment/lifetime.
class CombatantBehaviorClass : public BehaviorClass {
public:
    static void operator delete(void* p) noexcept;
    void* Get_Behavior_Interface(std::int32_t id) override { return id==19?this:nullptr; }
    const char* Get_Name() override { return "CombatantBehaviorClass"; }
    virtual bool Owner_Bit1_Clear(); //26
    virtual std::uint32_t Owner_Index();
    virtual void* Set_Owner_Byte(std::uint8_t value);
    virtual void* Owner_Type();
    virtual float Owner_Speed_Fraction();
    virtual std::int32_t Type_Value_650();
    virtual bool Type_Flag_B8();
    virtual std::uint32_t Type_Value_654_Nonzero();
    virtual std::uint32_t Select_Candidate(void* input,void** output);
    virtual std::uint32_t Apply_Rate(void* target,float duration);
    virtual void Apply_Damage(std::uint32_t cause,float amount,void* source);
    virtual void Kill_Owner();
    virtual float Type_Value_DEC();
    virtual bool Has_Active_Member();
    virtual bool Owner_Dispatch();
    virtual bool Owner_Gate_Clear();
    virtual float Max_Ability_Value();
    virtual float Maximum_Ability();
    virtual bool Any_Ability_Flag();
    virtual bool Check_State();
    virtual GameObjectClass* Get_Owner_46();
    virtual GameObjectClass* Get_Owner_47();
};
static_assert(sizeof(CombatantBehaviorClass)==0x40);
namespace behaviors { CombatantBehaviorClass* Create_Combatant(); }
