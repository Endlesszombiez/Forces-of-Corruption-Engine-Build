#include "scratch.hpp"
#include "core/hook.hpp"
namespace {
struct ScratchOwner {
    engine::visibility::Indices Cells{};
    void Release(){if(Cells.First)game_stl::Free_Storage(&Cells);}
    ~ScratchOwner(){Release();}
};
ScratchOwner& Owner(){static ScratchOwner value;return value;}
}
namespace engine::visibility {
Indices& Cell_Scratch(){return Owner().Cells;}
void Release_Cell_Scratch(){Owner().Release();}
}
REIMPL_REPLACE(0x1407f0ab0,engine::visibility::Release_Cell_Scratch);
