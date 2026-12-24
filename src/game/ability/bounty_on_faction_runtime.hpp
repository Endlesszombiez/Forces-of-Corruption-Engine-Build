#pragma once
namespace engine::abilities {
void Install_Bounty_On_Faction_Table(void*) noexcept;
void* New_Bounty_On_Faction();
void* Delete_Bounty_On_Faction_Adjusted(void*,unsigned);
const char* Bounty_On_Faction_Name(void*);
bool Bounty_On_Faction_Property(void*,void*,void*,void*);
}
