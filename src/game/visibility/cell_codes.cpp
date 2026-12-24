#include "grid.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "core/hook.hpp"
namespace engine::visibility {
std::int32_t Count_Gap(std::int32_t timestamp,std::int32_t count) noexcept{
    if(!timestamp)return 0;const auto gap=Sub(Sub(count,timestamp),1);return gap<0?0:gap>15?15:gap;
}
}
namespace leaf {
void Record_Index_Code_JM(void* self, std::int32_t index) {
    auto* table = static_cast<engine::visibility::Grid*>(self);
    if (index < 0 || index >= table->Count) return;
    const auto i = static_cast<std::size_t>(index);

    if (table->Uses[i] == 0) {
        const std::uint8_t code = table->Codes[i];
        if (code < 0xef) {
            if (code < 0x10) {
                if (code == 0) {
                    table->Codes[i] = 0xef;
                } else {
                    const float scaled = (1.0f - static_cast<float>(code) / 16.0f) * 16.0f;
                    table->Codes[i] = static_cast<std::uint8_t>(static_cast<std::int32_t>(scaled) - 0x11);
                }
                table->Gaps[i] = static_cast<std::uint8_t>(leaf::Clamped_Count_Gap(self));
            } else {
                table->Codes[i] = 0xff;
                table->Gaps[i] = 0;
            }
        }
    }
    if (table->Uses[i] != 0xffff) ++table->Uses[i];
}
REIMPL_REPLACE(0x1404c0f40,leaf::Record_Index_Code_JM);
}
