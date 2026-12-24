#include "game/simulation/base_combatant.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include <new>
namespace engine::simulation {
void Base_Combatant::operator delete(void* p) noexcept{foundation::Deallocate(p);}
void Base_Combatant::Apply_Damage(std::uint32_t cause,float amount,void*){leaf::BaseCombatantClass_Update_Level_AAU(this,cause,amount);}
void* Construct_Base_Combatant_Storage(void* self){return ::new(self)Base_Combatant;}
void* Delete_Base_Combatant(void* self,std::uint32_t flags){auto* value=static_cast<Base_Combatant*>(self);value->~Base_Combatant();if(flags&1)foundation::Deallocate_Sized(self,0x68);return self;}
}
