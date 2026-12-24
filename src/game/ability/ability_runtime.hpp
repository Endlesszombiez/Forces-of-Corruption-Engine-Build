#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::abilities {
void Install_Base_Table(void*) noexcept;
void Install_Healing_Table(void*) noexcept;
void Install_Sensor_Table(void*) noexcept;
void Install_Drain_Table(void*) noexcept;
void Install_Unit_Table(void*) noexcept;
void Install_Destroyed_Table(void*) noexcept;
void* New_Force_Healing();
void* New_Sensor_Jamming();
void* New_Drain_Life();
void* New_Unit_Ability();
void* Delete_Unit_Ability(void*,std::uint32_t);
void Parse_Unit(void*,void* cursor);
void Warn(const char* format,const char* name);
void Parse(void*,void* cursor);
bool Append_Children(void* cursor,game_stl::Vector<void*>&,bool first);
}
