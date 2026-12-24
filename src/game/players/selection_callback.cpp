#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"

void players::Install_Current_Selection_Callback() noexcept {Current_Selection_Callback()=&leaf::Remove_Current_Player_Selection_TX;}
