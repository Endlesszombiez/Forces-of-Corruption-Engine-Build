#include "plan_reference_list.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/render/particle_constants.hpp"
#include <cstdint>
namespace engine::ai {
namespace {
const void* List_Identity() noexcept {
    return engine::graphics::Particle_List_Type_Identity();
}
struct Plan_Reference_List_Table {
    const void* (*Identity)() noexcept;
    void* (*Delete)(void*, std::uint32_t);
};
static_assert(sizeof(Plan_Reference_List_Table) == 2 * sizeof(void*));
const Plan_Reference_List_Table Table{List_Identity, leaf::Delete_Plan_Reference_List_SO};
}
void Install_Plan_Reference_List_Table(void* list) noexcept {
    *static_cast<const Plan_Reference_List_Table**>(list) = &Table;
}
}
