#pragma once
#include "game/behaviors/combatant_behavior.hpp"
namespace engine::simulation {
class Base_Combatant final:public CombatantBehaviorClass {
public:
    ~Base_Combatant() override=default;
    static void operator delete(void*) noexcept;
    std::uint32_t AddRef() override{return RefCountClass::AddRef();}
    std::uint32_t Release() override{return RefCountClass::Release();}
    bool Owner_Bit1_Clear() override{return Count!=0;}
    std::uint32_t Owner_Index() override{return Index;}
    void* Set_Owner_Byte(std::uint8_t) override{return nullptr;}
    void* Owner_Type() override{return Definition;}
    float Owner_Speed_Fraction() override{return Count>0?1.f:0.f;}
    std::int32_t Type_Value_650() override{return 6;}
    bool Type_Flag_B8() override{return false;}
    std::uint32_t Type_Value_654_Nonzero() override{return 10;}
    void Apply_Damage(std::uint32_t,float,void*) override;
    void Kill_Owner() override{Count=0;}
    float Type_Value_DEC() override{return Scale;}
    bool Has_Active_Member() override{return Mode!=0;}
    bool Owner_Dispatch() override{return Mode==0;}
    bool Owner_Gate_Clear() override{return Mode==0;}
    float Max_Ability_Value() override{return 0.f;}
    float Maximum_Ability() override{return 0.f;}
    bool Any_Ability_Flag() override{return false;}
    bool Check_State() override{return false;}
    std::uint8_t Mode=0;
    std::uint8_t Padding41[3];
    std::uint32_t Index=0xffffffff;
    std::int32_t Count=0;
    std::uint32_t Padding4c;
    void* Definition=nullptr;
    float Scale=0,Remaining=0,Total=0;
    std::uint32_t Padding64;
};
static_assert(sizeof(Base_Combatant)==0x68&&offsetof(Base_Combatant,Mode)==0x40&&offsetof(Base_Combatant,Index)==0x44&&offsetof(Base_Combatant,Count)==0x48&&offsetof(Base_Combatant,Definition)==0x50&&offsetof(Base_Combatant,Scale)==0x58&&offsetof(Base_Combatant,Total)==0x60);
void* Construct_Base_Combatant_Storage(void*);
void* Delete_Base_Combatant(void*,std::uint32_t);
}
