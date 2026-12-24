#pragma once
#include "game/behaviors/combatant_behavior.hpp"
namespace engine::simulation {
// Transient auto-resolve facade. Registry objects and company data are borrowed;
// unlike an attached behavior, the facade owns its reference count.
class Company_Combatant final:public CombatantBehaviorClass {
public:
    explicit Company_Combatant(void*);
    ~Company_Combatant() override=default;
    static void operator delete(void*) noexcept;
    std::uint32_t AddRef() override{return RefCountClass::AddRef();}
    std::uint32_t Release() override{return RefCountClass::Release();}
    bool Owner_Bit1_Clear() override;
    std::uint32_t Owner_Index() override;
    void* Set_Owner_Byte(std::uint8_t) override;
    void* Owner_Type() override{return Definition;}
    float Owner_Speed_Fraction() override;
    std::int32_t Type_Value_650() override;
    bool Type_Flag_B8() override;
    std::uint32_t Type_Value_654_Nonzero() override;
    void Apply_Damage(std::uint32_t,float,void*) override;
    void Kill_Owner() override;
    float Type_Value_DEC() override;
    bool Has_Active_Member() override;
    bool Owner_Dispatch() override{return true;}
    bool Owner_Gate_Clear() override{return true;}
    float Max_Ability_Value() override{return 0.f;}
    float Maximum_Ability() override{return 0.f;}
    bool Any_Ability_Flag() override{return false;}
    bool Check_State() override{return false;}
    void* Object;
    void* Group;
    void* Definition;
    float MaximumHealth=0;
    float Health=0;
    std::uint8_t Disabled=0;
};
static_assert(sizeof(Company_Combatant)==0x68);
static_assert(offsetof(Company_Combatant,Object)==0x40&&offsetof(Company_Combatant,Group)==0x48&&offsetof(Company_Combatant,Definition)==0x50&&offsetof(Company_Combatant,MaximumHealth)==0x58&&offsetof(Company_Combatant,Health)==0x5c&&offsetof(Company_Combatant,Disabled)==0x60);
void* Construct_Company_Combatant(void*,void*);
void* Delete_Company_Combatant(void*,std::uint32_t);
}
