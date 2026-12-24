#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Perform_Ability_ZH(void* self,std::int32_t id,std::uint8_t enable,const void* position,std::int32_t player,std::int32_t target); // 0x14038a350
void Set_Shield_Amount_ZH(void* self,void* object,float amount); // 0x140549810
float Apply_Shield_Damage_ZH(void* self,void* object,std::uint32_t kind,float damage,void* attacker); // 0x140549ac0
std::uint32_t Execute_Ability_By_Id_ZH(void* self,std::int32_t id,void* target,std::uint8_t flag,void* value); // 0x14037b8a0
void Add_Formation_Object_ZH(void* self,void* object,std::uint8_t stop); // 0x14040e0f0
void Move_Object_To_New_Formation_ZH(void* self,void* object,void* source); // 0x1404f84e0
void Remove_Object_From_Formation_ZH(void* self,void* object); // 0x140424850
std::int32_t Lock_Current_Orders_ZH(void* self,std::uint8_t lock); // 0x1403a8e50
float Set_Object_Shield_ZH(void* self,float amount); // 0x1403a91e0
std::uint32_t Execute_Ability_14_ZH(void* self); // 0x1403a1fb0
std::uint32_t Destroy_Player_Death_Objects_ZH(void* self,void* source); // 0x140280ec0
void Redirect_Away_From_Attacker_ZH(void* self,void* attacker); // 0x14058d930
void Change_Object_Owner_ZH(void* self,std::int32_t new_owner,void* table_argument); // 0x14038e5a0
}
