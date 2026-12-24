#include "game/modes/manager.hpp"
#include "grid.hpp"
#include "core/hook.hpp"
namespace leaf {
std::int32_t Clamped_Count_Gap(void* self){
    const auto timestamp=static_cast<engine::visibility::Grid*>(self)->Timestamp;
    if(!timestamp)return 0;
    // Original current-mode ownership remains an explicit runtime boundary.
    struct Current_Mode_Count {std::uint8_t Padding[0x10];std::int32_t Count;};
    const auto* mode=*engine::modes::Manager_Field<Current_Mode_Count*,0x38>();
    return engine::visibility::Count_Gap(timestamp,mode?mode->Count:0);
}
REIMPL_REPLACE(0x1404c0dc0,leaf::Clamped_Count_Gap);
}
