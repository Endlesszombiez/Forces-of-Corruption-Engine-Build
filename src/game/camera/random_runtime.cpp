#include "random.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/statics/msvc_stl.hpp"
#include <limits>

namespace engine::camera {
// Compatibility entry for the recovered vector ABI. The live camera uses
// the registry list directly and never needs an original image or RNG slot.
bool Start_Group_Cinematic_Legacy(void* self,void* mode,void* objects) {
    auto* group=static_cast<game_stl::Vector<void*>*>(objects);
    if(!group || !group->First || group->Last<=group->First) return false;
    const auto count=group->Last-group->First;
    if(count>(std::numeric_limits<std::int32_t>::max)()) return false;
    return leaf::Start_Group_Track_XM(self,mode,group->First,static_cast<std::int32_t>(count));
}
}
