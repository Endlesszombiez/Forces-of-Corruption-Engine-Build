#include "game/ui/command_history.hpp"
namespace engine::ui {
foundation::IdentityMap& Command_Object_Timestamps(){
    struct Owner {
        foundation::IdentityMap Map{};
        Owner(){foundation::Initialize_Identity_Map(&Map);}
        ~Owner(){foundation::Destroy_Identity_Map(&Map);}
    };
    static Owner owner;return owner.Map;
}
}
