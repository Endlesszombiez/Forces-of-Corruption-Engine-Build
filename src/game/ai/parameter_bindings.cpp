#include "parameter_bindings.hpp"
#include "plan_manager.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
namespace {
struct Bindings_Table { void* (*Delete)(void*, std::uint32_t); };
static_assert(sizeof(Bindings_Table) == sizeof(void*));
const Bindings_Table bindings_table{Delete_Parameter_Bindings};
}
void Install_Parameter_Bindings_Table(void* p) noexcept {
    *static_cast<const Bindings_Table**>(p) = &bindings_table;
}
void* Delete_Parameter_Bindings(void* p, std::uint32_t flags) {
    leaf::Destroy_Perception_Bindings_VT(p);
    if (flags & 1) game_stl::Game_Delete(p, 0x58);
    return p;
}
void Destroy_Parameter_Bindings_Map(void* p) {
    Destroy_Plan_Reference_Map(p);
}
}
REIMPL_REPLACE(0x1403ef290, engine::ai::Delete_Parameter_Bindings);
