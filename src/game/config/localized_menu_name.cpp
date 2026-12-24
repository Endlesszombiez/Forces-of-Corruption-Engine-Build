#include "localized_menu_name.hpp"
#include <atomic>
namespace engine::config {
namespace {
struct Holder;
constinit std::atomic<Holder*> live{nullptr};
struct Holder {
 game_stl::String Text{};
 Holder(){game_stl::Construct_Empty(&Text);live.store(this,std::memory_order_release);}
 ~Holder(){live.store(nullptr,std::memory_order_release);game_stl::Tidy(&Text);}
};
Holder& State(){static Holder holder;return holder;}
}
game_stl::String* Empty_Localized_Menu_Name(){return &State().Text;}
const game_stl::String* Peek_Empty_Localized_Menu_Name() noexcept{auto* holder=live.load(std::memory_order_acquire);return holder?&holder->Text:nullptr;}
void Destroy_Empty_Localized_Menu_Name() noexcept{if(auto* holder=live.load(std::memory_order_acquire))game_stl::Tidy(&holder->Text);}
}
REIMPL_REPLACE(0x1407ef160,engine::config::Destroy_Empty_Localized_Menu_Name);
