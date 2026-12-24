#pragma once
#include <cstdint>
class GameObjectClass;
namespace gameobject {
void Initialize_Base_Tables(GameObjectClass* object);
void Install_Tables(GameObjectClass* object);
void Install_Destructed_Base_Tables(GameObjectClass* object);
void* Delete_Object(void* object,std::uint32_t flags);
void Destroy_Owner_Signals(GameObjectClass* object);
}
