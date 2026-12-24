#include "singleton_registry.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "core/hook.hpp"
namespace leaf {
bool Onexit_Table_Remove(void* record){return foundation::Remove_Singleton_Holder(record);}
REIMPL_REPLACE(0x140022470,Onexit_Table_Remove);
}
