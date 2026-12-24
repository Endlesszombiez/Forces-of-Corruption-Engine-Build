#include "game/gameobject/hardpoint_runtime.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include <cstdint>
namespace gameobject {
namespace {
bool Listener_Enabled(void*) { return true; }
struct Table {
    void* (*Delete)(void*, std::uint32_t);
    void (*Receive)(void*, void*, std::int32_t, void*);
    bool (*Enabled)(void*);
};
static_assert(sizeof(Table) == 3 * sizeof(void*));
const Table Native_Table{leaf::HardPointClass_Delete_MW, leaf::HardPointClass_Receive_Signal, Listener_Enabled};
}
void Install_Hardpoint_Table(void* hardpoint) noexcept {
    *static_cast<const Table**>(hardpoint) = &Native_Table;
}
}
