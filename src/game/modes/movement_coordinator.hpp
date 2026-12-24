#pragma once
#include <cstdint>
#include <cstddef>
namespace engine::modes {
enum class Coordinator_Kind {Base,Land,Space};
// Native thirteen-slot families, shared by all construction and teardown paths.
const void* Movement_Coordinator_Table(Coordinator_Kind) noexcept;
void Install_Movement_Coordinator_Table(void*,Coordinator_Kind) noexcept;
void* Construct_Base_Movement_Coordinator(void*,std::int32_t);
void* Construct_Land_Movement_Coordinator(void*,std::uint32_t);
void* Construct_Space_Movement_Coordinator(void*,std::uint32_t);
void* Delete_Land_Movement_Coordinator(void*,std::uint32_t);
void* Delete_Space_Movement_Coordinator(void*,std::uint32_t);
const void* Formation_Table() noexcept;
void Install_Formation_Table(void*) noexcept;
std::uint32_t& Next_Formation_Id() noexcept;
}

namespace engine::modes {
// Original b39628..b39647: process-wide borrowed sort scratch, initially zero.
struct alignas(16) Formation_Sort_Storage {
    float Origin[3]{};float Reserved{};float Direction[3]{};float Tail{};
};
static_assert(sizeof(Formation_Sort_Storage)==0x20&&offsetof(Formation_Sort_Storage,Direction)==0x10);
inline Formation_Sort_Storage& Formation_Sort_State() noexcept {static constinit Formation_Sort_Storage state{};return state;}
bool Compare_Formation_Projection(const void* first,const void* second);
bool Compare_Formation_Turn_Projection(const void* first,const void* second);
}

namespace game_stl {template<typename T> struct Vector;}
namespace engine::modes {
// Process-wide removal scratch; logical clears retain capacity between formations.
game_stl::Vector<std::uint32_t>& Formation_Retirement_Indices() noexcept;
void Shutdown_Formation_Retirement_Indices() noexcept;
}

namespace engine::modes {
// Compare first objects in borrowed spans by 3D distance from Formation_Sort_State origin.
bool Compare_Formation_Span_Distance(const void* first,const void* second);
}

namespace engine::modes {
// Process-wide borrowed candidate scratch for nearest moving target selection.
game_stl::Vector<std::uint64_t>& Moving_Target_Candidates() noexcept;
void Shutdown_Moving_Target_Candidates() noexcept;
}

namespace engine::modes {
// Existing team-interface minimum of member type turn rates (original404f30).
float Minimum_Formation_Member_Turn_Rate(void* team);
}
