#pragma once
namespace engine::ability {
// One-shot manual map destruction. The caller releases containing raw storage;
// it must not subsequently run the compiler member destructor on this map.
void Destroy_Key_List_Map(void* map);     // 0x14055d950, outer nodes 0x30.
void Destroy_Nested_List_Map(void* map);  // 0x14055d9d0, outer nodes 0x28.
}
