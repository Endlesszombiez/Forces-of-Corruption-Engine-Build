#include "company_combatant.hpp"
#include "game/foundation/memory.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include <new>
namespace leaf_el {void CompanyCombatantClass_Set_Flag_60_And_Sub_3a5(void*,std::uintptr_t);}
namespace engine::simulation {
namespace {template<class T>T& Field(void* p,std::size_t offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset);}}
Company_Combatant::Company_Combatant(void* object):Object(object) {
    Owner=static_cast<GameObjectClass*>(object);
    Group=Field<void*>(object,0xc8);Definition=Field<void*>(Group,0x48);
}
void Company_Combatant::operator delete(void* p) noexcept{foundation::Deallocate(p);}
bool Company_Combatant::Owner_Bit1_Clear(){return Health>0.f;}
std::uint32_t Company_Combatant::Owner_Index(){return Field<std::uint32_t>(Object,0x58);}
void* Company_Combatant::Set_Owner_Byte(std::uint8_t value){leaf_el::CompanyCombatantClass_Set_Flag_60_And_Sub_3a5(this,value);return nullptr;}
float Company_Combatant::Owner_Speed_Fraction(){return Health/MaximumHealth;}
std::int32_t Company_Combatant::Type_Value_650(){return Field<std::int32_t>(Definition,0x650);}
bool Company_Combatant::Type_Flag_B8(){return leaf::Get_Record_Byte_SE(this)!=0;}
std::uint32_t Company_Combatant::Type_Value_654_Nonzero(){return Field<std::uint32_t>(Definition,0x654);}
void Company_Combatant::Apply_Damage(std::uint32_t cause,float amount,void* source){leaf::Damage_Team_And_Owner_AAC(this,cause,amount,source);}
void Company_Combatant::Kill_Owner(){leaf::CompanyCombatantClass_Clear_Member_PE(this);}
float Company_Combatant::Type_Value_DEC(){return leaf::Get_Record_Float_SB(this);}
bool Company_Combatant::Has_Active_Member(){return leaf::CompanyCombatant_Is_Active_PS(this);}
void* Construct_Company_Combatant(void* self,void* object){return ::new(self)Company_Combatant(object);}
void* Delete_Company_Combatant(void* self,std::uint32_t flags){auto* value=static_cast<Company_Combatant*>(self);value->~Company_Combatant();if(flags&1)foundation::Deallocate_Sized(self,0x68);return self;}
}
