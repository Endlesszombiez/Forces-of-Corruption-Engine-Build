#include "game/gameobject/spawn_squadron_data.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
namespace gameobject {
void Install_Spawn_Squadron_Data_Table(void* self) {
    static void* const table[] = {
        reinterpret_cast<void*>(leaf::SpawnSquadronDataPackClass_Save),
        reinterpret_cast<void*>(leaf::Load_Saved_State_XU)
    };
    *static_cast<void***>(self) = const_cast<void**>(table);
}
}
