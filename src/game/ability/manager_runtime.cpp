#include "game/ability/manager_runtime.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include <cstdint>
namespace engine::ability {
namespace {
bool Enabled(void*) { return true; }
struct Table {
    void* (*Delete)(void*, std::uint32_t);
    void (*Receive)(void*, std::uintptr_t, std::int32_t, void*);
    bool (*Query)(void*);
};
static_assert(sizeof(Table) == 3 * sizeof(void*));
const Table Native_Table{leaf::Delete_Special_Ability_Manager_TH, leaf::Dispatch_Ability_Finished_UO, Enabled};
}
void Install_Manager_Table(void* manager) noexcept {
    *static_cast<const Table**>(manager) = &Native_Table;
}
}
