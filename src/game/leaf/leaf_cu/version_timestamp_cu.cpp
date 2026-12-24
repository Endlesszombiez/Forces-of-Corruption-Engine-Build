#include "game/application/build_version.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
namespace leaf {
char* Format_Game_Build_Timestamp_CU(std::uint8_t timeOnly,std::uint8_t dateOnly) {
    return engine::build::Current().Timestamp(timeOnly,dateOnly);
}
REIMPL_REPLACE(0x14021d7e0,Format_Game_Build_Timestamp_CU);
}
