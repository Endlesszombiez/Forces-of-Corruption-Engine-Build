#include "game/modes/mode_dispatch.hpp"
#include "mode_storage.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace leaf {
void* Construct_Game_Mode_SR(void* self){return engine::modes::Construct_Base_Mode_Storage(self,engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Base).data());}
REIMPL_REPLACE(0x14035a5e0,Construct_Game_Mode_SR);
void GameModeClass_Destroy_RO(void* self){engine::modes::Destroy_Base_Mode_Storage(self,engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Base).data());}
REIMPL_REPLACE(0x14035ad70,GameModeClass_Destroy_RO);
void* Construct_Land_Mode_TB(void* self){return engine::modes::Construct_Land_Mode_Storage(self,engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Base).data(),engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data());}
REIMPL_REPLACE(0x1403b5210,Construct_Land_Mode_TB);
void* Construct_Space_Mode_TA(void* self){return engine::modes::Construct_Space_Mode_Storage(self,engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Base).data(),engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data());}
REIMPL_REPLACE(0x1404d6ba0,Construct_Space_Mode_TA);
}
