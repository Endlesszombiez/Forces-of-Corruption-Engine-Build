#pragma once
#include "game/signals/acquisition.hpp"
#include <cstdint>
namespace engine::pathfinding {
// Same two-pointer holder ABI; reset reuses the existing generic holder owner.
using Space_Holder=engine::signals::Dispatcher_Holder;
Space_Holder& Space_Pathfinder_Holder() noexcept;
void*& Space_Pathfinder_Instance() noexcept;
void* Get_Space_Pathfinder();
void* Space_Pathfinder_Table() noexcept;
std::uintptr_t Release_Space_Pathfinder_Holder(void* self);
void* Delete_Space_Pathfinder_Holder(void* self,std::uint32_t flags) noexcept;
void* Delete_Space_Pathfinder(void* self,std::uint32_t flags);
// The recovered CRT callback restores the table only; instance reset is separate.
void Restore_Space_Pathfinder_Holder_Table() noexcept;
std::int32_t Register_Space_Pathfinder_Exit();
}

namespace engine::pathfinding {
struct Space_Search_Cell {std::int32_t X{},Y{},Heading{};};
static_assert(sizeof(Space_Search_Cell)==12);
// Original a43b70 scales(default1),b393f0 origin,b393f8 andb39470 borrowed keys.
struct Space_Search_Grid_State {
    float Scale[3]{1.0f,1.0f,1.0f};float Origin[2]{};
    Space_Search_Cell Candidate{},Current{};
};
Space_Search_Grid_State& Space_Search_Grid() noexcept;
Space_Search_Cell Quantize_Space_Search_Cell(const float* point,float heading);
}

namespace engine::pathfinding {
// Original3f2340;shared one-based search heap with original NaN/tie comparison.
bool Push_Search_Queue_Node(void* heap,void* node);
}

namespace engine::pathfinding {
struct Space_Search_Direction {float X,Y;};
static_assert(sizeof(Space_Search_Direction)==8);
// Original a43b80;shared writable eight-direction table with exact initial bits.
Space_Search_Direction* Space_Search_Move_Directions() noexcept;
}

namespace engine::pathfinding {
// Originalb2f0f4 after native CRT initializer183f0:1.5f*20.0f.
float& Path_Sample_Interval() noexcept;
void Initialize_Path_Sample_Interval() noexcept;
}

namespace engine::pathfinding {
// Originalb2f0f0;zero-initialized writable byte,all nonzero values enable drawing.
std::uint8_t& Path_Widths_Debug_Flag() noexcept;
}
