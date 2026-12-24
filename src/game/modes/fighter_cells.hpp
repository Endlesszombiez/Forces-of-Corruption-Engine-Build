#pragma once
#include <cstddef>
#include <cstdint>
namespace game_stl {template<class T> struct Vector;}
namespace engine::modes::fighter_cells {
struct Grid {
 void* Cells;std::int32_t Columns,Rows;float Center[3],Extent[3],CellSize;
 std::uint32_t Mode,Mask;std::uint8_t Flag,Padding[3];
};
struct Manager {Grid Grids[2];};
static_assert(sizeof(Grid)==0x38&&offsetof(Grid,Columns)==8&&offsetof(Grid,Center)==0x10&&offsetof(Grid,Extent)==0x1c&&offsetof(Grid,CellSize)==0x28&&offsetof(Grid,Mode)==0x2c&&offsetof(Grid,Mask)==0x30&&offsetof(Grid,Flag)==0x34&&sizeof(Manager)==0x70);
void* Construct(void*);
void* Destroy(void*);
void Clear_Grid(void*);
// Failed validation/allocation preserves old contents. Pair initialization stages
// both grids before draining either. Bounds callbacks' external writes persist.
void Rebuild(void*,const float*,std::int32_t,std::uint32_t,std::uint32_t,std::uint8_t);
bool Initialize(void*,void*);
// Borrowed process-wide scratch; identities are distinct and initially zero.
// Logical candidate clears retain capacity. Shutdown frees only its owning buffer.
struct Placement_Candidate {std::uint32_t Packed;float Distance;};
static_assert(sizeof(Placement_Candidate)==8);
std::int32_t* Query_Cell() noexcept;
std::int32_t* Placement_Cell() noexcept;
std::int32_t* Requested_Cell() noexcept;
float* Cell_Center() noexcept;
float* Cell_Center_Point(void*,void*,std::int32_t,std::uint32_t);
game_stl::Vector<Placement_Candidate>& Placement_Candidates() noexcept;
void Shutdown_Placement_Candidates() noexcept;
Manager* Get();
Manager* Peek() noexcept;
void* Holder() noexcept;
void Reset_Holder() noexcept;
void Release_Holder(void*);
void* Delete_Holder(void*,std::uint32_t);
void Shutdown();
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Fail_Next_Exit_Registration() noexcept;}
#endif
}

namespace engine::modes::fighter_cells {
// Original4f9cf0; borrowed 72-byte cell or null for out-of-range signed coordinates.
void* Cell_At(void* grid,const std::int32_t* coordinates);
}
