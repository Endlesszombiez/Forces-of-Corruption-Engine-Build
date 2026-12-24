#include "build_task_reference_list.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/render/particle_constants.hpp"
#include <cstdint>
namespace engine::ai {
namespace {
const void* List_Identity() noexcept { return engine::graphics::Particle_List_Type_Identity(); }
struct Build_Task_Reference_List_Table {
 const void* (*Identity)() noexcept;
 void* (*Delete)(void*,std::uint32_t);
};
static_assert(sizeof(Build_Task_Reference_List_Table)==2*sizeof(void*));
const Build_Task_Reference_List_Table Table{List_Identity,leaf::Delete_AI_Build_Task_Reference_List_SP};
}
void Install_Build_Task_Reference_List_Table(void* list) noexcept {
 *static_cast<const Build_Task_Reference_List_Table**>(list)=&Table;
}
}
