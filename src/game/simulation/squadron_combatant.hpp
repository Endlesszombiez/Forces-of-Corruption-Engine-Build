#pragma once
#include "game/behaviors/combatant_behavior.hpp"
namespace engine::simulation {
// Transient auto-resolve facade. Registry objects and squadron data are borrowed;
// unlike an attached behavior, the facade owns its reference count.
class Squadron_Combatant final:public CombatantBehaviorClass {
public:
    explicit Squadron_Combatant(void*);
    ~Squadron_Combatant() override=default;
    static void operator delete(void*) noexcept;
    std::uint32_t AddRef() override{return RefCountClass::AddRef();}
    std::uint32_t Release() override{return RefCountClass::Release();}
    bool Owner_Bit1_Clear() override;
    std::uint32_t Owner_Index() override;
    void* Set_Owner_Byte(std::uint8_t) override;
    void* Owner_Type() override{return Definition;}
    float Owner_Speed_Fraction() override{return 0.f;}
    std::int32_t Type_Value_650() override;
    bool Type_Flag_B8() override;
    std::uint32_t Type_Value_654_Nonzero() override;
    void Apply_Damage(std::uint32_t,float,void*) override;
    void Kill_Owner() override;
    float Type_Value_DEC() override;
    bool Has_Active_Member() override{return false;}
    bool Owner_Dispatch() override{return true;}
    bool Owner_Gate_Clear() override{return true;}
    float Max_Ability_Value() override{return 0.f;}
    float Maximum_Ability() override{return 0.f;}
    bool Any_Ability_Flag() override{return false;}
    bool Check_State() override{return false;}
    void* Object;
    void* Group;
    void* Definition;
    float Health=0;
    std::uint8_t Disabled=0;
};
static_assert(sizeof(Squadron_Combatant)==0x60);
static_assert(offsetof(Squadron_Combatant,Object)==0x40&&offsetof(Squadron_Combatant,Group)==0x48&&offsetof(Squadron_Combatant,Definition)==0x50&&offsetof(Squadron_Combatant,Health)==0x58&&offsetof(Squadron_Combatant,Disabled)==0x5c);
void* Construct_Squadron_Combatant(void*,void*);
void* Delete_Squadron_Combatant(void*,std::uint32_t);
}
