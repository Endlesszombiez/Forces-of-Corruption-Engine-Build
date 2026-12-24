#pragma once
namespace engine::abilities {
void* Construct_Hack_Super_Weapon(void*);
void* New_Hack_Super_Weapon();
void* Delete_Hack_Super_Weapon(void*,unsigned);
void* Delete_Hack_Super_Weapon_Adjusted(void*,unsigned);
const char* Hack_Super_Weapon_Name(void*);
bool Hack_Super_Weapon_Property(void*,void*,void*,void*);
}
