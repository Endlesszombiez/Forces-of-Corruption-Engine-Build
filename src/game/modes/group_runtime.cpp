#include "group_storage.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "core/hook.hpp"
namespace leaf {
bool Register_Stacked_Object_ZJ(void* self,void* object){return engine::modes::Register_Group_Object(self,object,Destroy_Object_ZI);}
REIMPL_REPLACE(0x14035c520,Register_Stacked_Object_ZJ);
}
