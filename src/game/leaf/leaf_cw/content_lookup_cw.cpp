#include "game/maps/catalog.hpp"
#include "game/foundation/campaign_database.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
namespace leaf {
// Original name unknown. Kind1 selects the uppercase-keyed registry; kinds
// 2..4 select the linear, case-insensitive registry used by the lobby.
bool Does_Lobby_Content_Exist_CW(const std::wstring* name,std::int32_t kind) {
    if(kind!=1 && kind!=2 && kind!=3 && kind!=4)return false;
    alignas(std::string) std::byte storage[sizeof(std::string)];
    auto* converted=static_cast<std::string*>(Construct_Utf8_From_Wide_BV(storage,name->c_str()));
    bool found;
    if(kind==1)found=Lookup_Uppercase_Name_CA(engine::resources::Campaigns(),converted)!=nullptr;
    else found=static_cast<void*>(leaf::Find_Named_Record_KL(engine::maps::Get(),reinterpret_cast<std::string*>(storage)))!=nullptr;
    reinterpret_cast<std::string*>(storage)->~basic_string();return found;
}
REIMPL_REPLACE(0x140101290,Does_Lobby_Content_Exist_CW);
}
