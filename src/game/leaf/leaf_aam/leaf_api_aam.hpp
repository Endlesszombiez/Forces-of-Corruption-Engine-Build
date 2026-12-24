#pragma once
#include <cstdint>
namespace game_stl { template<class T> struct Vector; }
namespace leaf {
struct Fleet_Route_AAM { void* Origin; void* Next; void* Destination; };
void* Resolve_Fleet_Planet_AAM(void* registry, std::uint32_t id);
bool Can_Follow_Fleet_Route_AAM(void* object, const Fleet_Route_AAM& route);
Fleet_Route_AAM Resolve_Fleet_Route_AAM(void* registry, const game_stl::Vector<std::uint32_t>& path);
bool Send_Fleet_Along_Path_AAM(void* self, void* ids); // 0x14039f380
void Evacuate_Owner_Fleets_AAM(void* registry, void* planet, std::int32_t owner); // 0x1402ba6c0
void Obliterate_Player_Planet_Assets_AAM(void* self, void* planet, void* player); // 0x1403faa10
void Select_Battle_Object_AAM(void* self, void* object, std::uint8_t selected); // 0x1403ca480
void Announce_Battle_Selection_AAM(void* self); // 0x140291330
void Begin_Pending_Battle_AAM(void* self, std::uint32_t id, std::uint8_t ground); // 0x14028d7f0
}