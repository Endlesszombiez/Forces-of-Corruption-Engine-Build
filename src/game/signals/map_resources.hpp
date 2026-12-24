#pragma once
#include "game/foundation/uint32_pointer_map.hpp"
namespace engine::signals {
using Signal_Map=foundation::UInt32PointerMap;
struct Generator_Layout {void* VTable;std::uint8_t Modified,Padding[3];std::int32_t Depth;Signal_Map* Map;};
static_assert(sizeof(Generator_Layout)==0x18 && offsetof(Generator_Layout,Map)==0x10);
Signal_Map* Create_Signal_Map();
void Delete_Signal_Map(void* map) noexcept;
void* Insert_Signal_List(void* map,void* result,const void* pair);
// Register is called once for a newly prepared map, before publication. It must
// register only after all its own allocations succeed; it must not call listeners
// or reenter attach/clear. Signal operations require serialized ownership.
using Register_Generator_Callback=void(*)(void* generator);
bool Attach_Listener(void* generator,std::int32_t signal,void* listener,Register_Generator_Callback registration);
}
