#pragma once
#include <array>
#include <cstdint>
namespace behaviors {
// Exact recovered common/Fighter/SimpleSpace/Team/Fleet dispatch layout.
struct LocomotorDispatch {
    std::array<void*,97> Primary;
    std::array<void*,4> Reference;
    std::array<void*,3> Listener;
};
enum class LocomotorKind { Common, Fighter, SimpleSpace, Team, Fleet };
const LocomotorDispatch& Native_Locomotor_Dispatch(LocomotorKind kind);
void Install_Locomotor_Dispatch(void* object,LocomotorKind kind);
void* Create_Fleet_Locomotor();
void* Delete_Fleet_Locomotor(void* object,std::uint32_t flags);
void* Create_Simple_Space_Locomotor();
void* Delete_Common_Locomotor(void* object,std::uint32_t flags);
// Inverse of the recovered Hermite constraint matrix, shared by all readers.
const float* Locomotor_Curve_Basis();
}

namespace behaviors {
// Common slot42 predicate;Team adds member readiness after evaluating this base.
bool Common_Locomotor_Has_Active_Orders(void* locomotor);
}

namespace behaviors {
// Existing owner speed policy,including a qualifying formation command cap.
float Locomotor_Commanded_Speed(void* locomotor);
}

namespace behaviors {
// Existing current-index bisector and nonempty last-index cursor operations.
float* Locomotor_Path_Bisector(void* path,void* output,void* context);
void Set_Locomotor_Path_To_Last(void* path);
}
