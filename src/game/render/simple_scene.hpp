#pragma once
#include "simple_scene_membership.hpp"
#include "scene_frame.hpp"
namespace engine::graphics {
using Simple_Scene_Frame=void(*)(void*,std::uint32_t);
const Renderable_Type* Simple_Scene_Type() noexcept;
// Complete recovered ABI:29 primary slots,1 membership slot,2 cull slots.
// Both construction paths keep the same0x288 object layout and owned tables.
// Policy storage belongs to the scene; explicit options never sample shared
// legacy settings. The callback overload preserves the legacy settings owner.
void* Construct_Simple_Scene(void*,const Scene_Frame_Options&);
void* Construct_Simple_Scene_With_Frame(void*,Simple_Scene_Frame);
Simple_Scene_Members* Create_Simple_Scene(const Scene_Frame_Options&);
void Set_Simple_Scene_Render_Options(void*,const Scene_Frame_Options&);
void Set_Simple_Scene_Frame(void*,Simple_Scene_Frame);
void* Destroy_Simple_Scene(void*);
void* Delete_Simple_Scene(void*,std::uint32_t);
void* Delete_Simple_Scene_Member(void*,std::uint32_t);
void* Delete_Simple_Scene_Cull(void*,std::uint32_t);
void Render_Concrete_Simple_Scene(void*,std::uint32_t);
void** Simple_Scene_Table();void** Simple_Scene_Member_Table();void** Simple_Scene_Cull_Table();
std::size_t Simple_Scene_Policy_Count() noexcept;
// All scene work, including policy changes/destruction, belongs to the engine
// render thread. Callbacks/borrowed camera must remain live through rendering.
}
