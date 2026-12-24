#include "component_texture.hpp"
#include "core/hook.hpp"
namespace engine::ui {
namespace {
struct Prefix_Owner {
 game_stl::String Value{};
 Prefix_Owner(){game_stl::Construct_Empty(&Value);}
 ~Prefix_Owner(){game_stl::Tidy(&Value);}
};
Prefix_Owner& Owner(){static Prefix_Owner owner;return owner;}
}
game_stl::String& Component_Texture_Prefix(){return Owner().Value;}
int Initialize_Component_Texture_Prefix(){(void)Owner();return 0;}
void Shutdown_Component_Texture_Prefix() noexcept{game_stl::Tidy(&Owner().Value);}
REIMPL_REPLACE(0x140017b00,Initialize_Component_Texture_Prefix);
REIMPL_REPLACE(0x1407efd80,Shutdown_Component_Texture_Prefix);
}
