#include "bounds.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "core/hook.hpp"
namespace {
struct ScratchOwner {
    DynamicVectorClass<engine::visibility::Bounds_Point> Points{};
    ScratchOwner(){Points.IsAllocated=-1;}
    void Release(){foundation::resize_trivial_vector(&Points,0,false,false);}
    ~ScratchOwner(){Release();}
};
ScratchOwner& Owner(){static ScratchOwner owner;return owner;}
}
namespace engine::visibility {
DynamicVectorClass<Bounds_Point>& Bounds_Scratch(){return Owner().Points;}
void Release_Bounds_Scratch(){Owner().Release();}
}
REIMPL_REPLACE(0x1407f0090,engine::visibility::Release_Bounds_Scratch);
