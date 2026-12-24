#pragma once
#include "hash_map_layout.hpp"
#include "game/statics/msvc_stl.hpp"
namespace foundation {
using Converter_Names=HashMapLayout<game_stl::String,std::uint64_t>;
Converter_Names* Conversion_Names();
void Initialize_Conversion_Names();
void Destroy_Conversion_Names() noexcept;
bool Erase_Conversion_Owner(std::uint64_t owner);
void Install_Conversion_Base_Table(void* self) noexcept;
}
