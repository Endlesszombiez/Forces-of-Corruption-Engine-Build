#pragma once
#include "game/visibility/grid.hpp"
#include "game/lua/script/lua_script.hpp"
namespace engine::lua {
struct Fog_Cells : luascript::LuaUserVar {
 visibility::Indices Cells;
 std::int32_t Player;
};
static_assert(offsetof(Fog_Cells,Cells)==0x28 && offsetof(Fog_Cells,Player)==0x40 && sizeof(Fog_Cells)==0x48);
void Bind_Fog_Members(void*);
const void* Fog_Cells_Type() noexcept;
void* New_Fog_Cells(std::int32_t);
void* Delete_Fog_Cells(void*,std::uint32_t);
}
