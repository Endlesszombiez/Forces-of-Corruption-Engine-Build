#include "game/behaviors/combatant_behavior.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_mr/leaf_api_mr.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_mx/leaf_api_mx.hpp"
#include "game/leaf/leaf_np/leaf_api_np.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include <new>
namespace leaf_dm {
std::uint32_t CombatantBehaviorClass_Owner_Int_654_Nonzero(void*);
float CombatantBehaviorClass_Owner_Float_Dec(void*);
bool CombatantBehaviorClass_Owner_Bit1_Clear(void*);
bool CombatantBehaviorClass_Owner_Flag_B8(void*);
bool CombatantBehaviorClass_Owner_Gate_Clear(void*);
}
namespace { template<class T> T& field(void* p,std::size_t offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset);} }
bool CombatantBehaviorClass::Owner_Bit1_Clear(){return leaf_dm::CombatantBehaviorClass_Owner_Bit1_Clear(this);}
std::uint32_t CombatantBehaviorClass::Owner_Index(){return field<std::uint32_t>(Owner,0x58);}
void* CombatantBehaviorClass::Set_Owner_Byte(std::uint8_t value){return leaf::Set_Owned_Byte_SC(this,value);}
void* CombatantBehaviorClass::Owner_Type(){return leaf::Combatant_Get_Object_Link_SF(this);}
float CombatantBehaviorClass::Owner_Speed_Fraction(){return leaf::Get_Owned_Speed_Fraction_SA(this);}
std::int32_t CombatantBehaviorClass::Type_Value_650(){return field<std::int32_t>(Owner->Type,0x650);}
bool CombatantBehaviorClass::Type_Flag_B8(){return leaf_dm::CombatantBehaviorClass_Owner_Flag_B8(this);}
std::uint32_t CombatantBehaviorClass::Type_Value_654_Nonzero(){return leaf_dm::CombatantBehaviorClass_Owner_Int_654_Nonzero(this);}
std::uint32_t CombatantBehaviorClass::Select_Candidate(void* input,void** output){return leaf::CombatantBehaviorClass_Select_Candidate_NP(this,input,output);}
std::uint32_t CombatantBehaviorClass::Apply_Rate(void* target,float duration){return leaf::CombatantBehaviorClass_Apply_Rate_MX(this,target,duration);}
void CombatantBehaviorClass::Apply_Damage(std::uint32_t cause,float amount,void* source){leaf::Apply_Owner_Damage_AAE(this,cause,amount,source);}
void CombatantBehaviorClass::Kill_Owner(){leaf::Kill_Behavior_Owner_ZZ(this);}
float CombatantBehaviorClass::Type_Value_DEC(){return leaf_dm::CombatantBehaviorClass_Owner_Float_Dec(this);}
bool CombatantBehaviorClass::Has_Active_Member(){return leaf::CombatantBehaviorClass_Has_Active_Member_MW(this);}
bool CombatantBehaviorClass::Owner_Dispatch(){return Owner?leaf::Dispatch_By_Flags_Or_Vcall(Owner)!=0:false;}
bool CombatantBehaviorClass::Owner_Gate_Clear(){return leaf_dm::CombatantBehaviorClass_Owner_Gate_Clear(this);}
float CombatantBehaviorClass::Max_Ability_Value(){return leaf::CombatantBehaviorClass_Max_Ability_Value_MR(this);}
float CombatantBehaviorClass::Maximum_Ability(){return leaf::CombatantBehaviorClass_Maximum_Ability_OH(this);}
bool CombatantBehaviorClass::Any_Ability_Flag(){return leaf::CombatantBehaviorClass_Any_Ability_Flag_MR(this);}
bool CombatantBehaviorClass::Check_State(){return Any_Ability_Flag();}
GameObjectClass* CombatantBehaviorClass::Get_Owner_46(){return Owner;}
GameObjectClass* CombatantBehaviorClass::Get_Owner_47(){return Owner;}
void CombatantBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}
namespace behaviors {
CombatantBehaviorClass* Create_Combatant(){
    void* memory=foundation::Allocate(sizeof(CombatantBehaviorClass));
    try{return ::new(memory)CombatantBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}
REIMPL_REPLACE(0x1404c3160,behaviors::Create_Combatant);
REIMPL_CONSTRUCTOR(0x1406383e0,CombatantBehaviorClass);
REIMPL_DELETING_DESTRUCTOR(0x140637e90,CombatantBehaviorClass);
