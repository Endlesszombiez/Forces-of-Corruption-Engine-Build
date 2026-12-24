#include "game/players/required_players.hpp"
namespace players {
void*& Required_Players() noexcept {static void* selected=nullptr;return selected;}
Required_Players_Override::Required_Players_Override(void* replacement) noexcept:saved_(Required_Players()){Required_Players()=replacement;}
Required_Players_Override::~Required_Players_Override() noexcept {Required_Players()=saved_;}
}
