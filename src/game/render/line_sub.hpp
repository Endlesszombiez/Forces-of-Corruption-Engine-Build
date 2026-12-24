#pragma once
#include "game/render/renderable.hpp"
namespace engine::graphics {
void** Line_Sub_Table();
void** Line_Sub_Member_Table();
void** Line_Sub_Cull_Table();
const Renderable_Type* Line_Sub_Type() noexcept;
const char* Line_Sub_Name() noexcept;
void Install_Line_Sub_Tables(void*) noexcept;
void Install_Waypoint_Line_Tables(void*) noexcept;
void* Delete_Line_Sub_Member(void*,std::uint32_t);
void* Delete_Line_Sub_Cull(void*,std::uint32_t);
// Failed unpublished clones stay owned until this drain succeeds.
void Drain_Pending_Line_Clones();
std::size_t Pending_Line_Clones() noexcept;
void* Clone_Line_Sub(void*);
}
