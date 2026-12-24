#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation {
using Grid_Dwords=game_stl::Vector<std::uint32_t>;
using Grid_Dword_Groups=game_stl::Vector<Grid_Dwords>;
void Resize_Grid_Dwords(Grid_Dwords&,std::uint64_t);
void Resize_Grid_Pointers(game_stl::Vector<void*>&,std::uint64_t);
void Resize_Grid_Dword_Groups(Grid_Dword_Groups&,std::uint64_t);
}
