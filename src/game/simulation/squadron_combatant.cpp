#include "game/simulation/squadron_combatant.hpp"
#include "game/foundation/memory.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include <new>
namespace leaf_dp {
std::uint32_t SquadronCombatantClass_Chain_Dword_58(void*);
std::uint32_t SquadronCombatantClass_Chain_Deep_Dword_650(void*);
}
namespace engine::simulation {
namespace {template<class T>T& Field(void* p,std::size_t offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset);}}
Squadron_Combatant::Squadron_Combatant(void* object):Object(object) {
    Owner=static_cast<GameObjectClass*>(object);
    Group=Field<void*>(object,0xc0);Definition=Field<void*>(Group,0x70);
}
void Squadron_Combatant::operator delete(void* p) noexcept{foundation::Deallocate(p);}
bool Squadron_Combatant::Owner_Bit1_Clear(){return Health>0.f;}
std::uint32_t Squadron_Combatant::Owner_Index(){return leaf_dp::SquadronCombatantClass_Chain_Dword_58(this);}
void* Squadron_Combatant::Set_Owner_Byte(std::uint8_t value){return reinterpret_cast<void*>(leaf::SquadronCombatantClass_Set_Disabled_OP(this,value));}
std::int32_t Squadron_Combatant::Type_Value_650(){return static_cast<std::int32_t>(leaf_dp::SquadronCombatantClass_Chain_Deep_Dword_650(this));}
bool Squadron_Combatant::Type_Flag_B8(){return leaf::Get_Record_Byte_SE(this)!=0;}
std::uint32_t Squadron_Combatant::Type_Value_654_Nonzero(){return Field<std::uint32_t>(Definition,0x654);}
void Squadron_Combatant::Apply_Damage(std::uint32_t cause,float amount,void* source){leaf::Damage_Contained_And_Owner_AAD(this,cause,amount,source);}
void Squadron_Combatant::Kill_Owner(){leaf::Destroy_Fleet_Members_AAJ(this);}
float Squadron_Combatant::Type_Value_DEC(){return leaf::Get_Record_Float_SB(this);}
void* Construct_Squadron_Combatant(void* self,void* object){return ::new(self)Squadron_Combatant(object);}
void* Delete_Squadron_Combatant(void* self,std::uint32_t flags){auto* value=static_cast<Squadron_Combatant*>(self);value->~Squadron_Combatant();if(flags&1)foundation::Deallocate_Sized(self,0x60);return self;}
}
