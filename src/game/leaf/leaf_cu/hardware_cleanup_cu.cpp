#include "game/render/asset_manager_state.hpp"
#include "game/render/graphics_profiles.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
namespace {
struct HardwareProfileCU {std::uint8_t Unknown[0xa0];};
struct HardwareRegistryCU {statics::TreeNodeLayout* Head;std::uint64_t Count;HardwareProfileCU* Begin;HardwareProfileCU* End;HardwareProfileCU* Capacity;};
static_assert(offsetof(HardwareRegistryCU,Count)==8 && offsetof(HardwareRegistryCU,Begin)==0x10 && offsetof(HardwareRegistryCU,End)==0x18);
}
namespace leaf {
void Clear_Hardware_Profile_Registry_CU() {
    if(auto* db=engine::graphics::Existing_Graphics_Profiles())db->Clear();
    engine::graphics::Destroy_Startup_Asset_Manager();
    leaf::Release_Global_Object_And_Shutdown();
}
REIMPL_REPLACE(0x14025fd10,Clear_Hardware_Profile_Registry_CU);
}
