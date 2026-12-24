#include "game/players/color_lookup.hpp"
#include "game/render/player_palette.hpp"
#include "game/players/player_colors.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include <array>
#include <cstring>
#include <stdexcept>
#include <utility>
namespace players {
namespace {
using Color=std::array<std::uint32_t,4>;
using Colors=foundation::OwnedTrivialVector<Color>;
Colors& colors(){static Colors value;return value;}
bool busy=false;
struct Guard{Guard(){if(busy)throw std::logic_error("Player color synchronous reentry");busy=true;}~Guard(){busy=false;}};
void readable(){if(busy)throw std::logic_error("Player color synchronous reentry");}
}
std::int32_t Color_Count(){readable();return colors().Count();}
std::uint32_t* Color_At(std::int32_t index){readable();auto& value=colors();if(index<0||index>=value.Count())throw std::out_of_range("Player color index");return value[index].data();}
void Reset_Colors(){
 Guard guard;Colors staged;
 const auto* source=engine::config::Game_Constants_Field<Color,0x11a7c>();
 foundation::resize_trivial_vector(staged.Storage(),10,false,false);
 std::memcpy(staged.Vector,source,9*sizeof(Color));staged.ActiveCount=9;
 std::swap(*colors().Storage(),*staged.Storage());
}
void Shutdown_Colors(){Guard guard;colors().Clear();}
float* Fallback_Color(std::int32_t index){
 // SHA-bound original a16e30: 32 DWORDs before relocated pointer data.
 static constexpr std::int32_t mapping[32]={
  7,2,5,3,6,8,4,9,10,11,12,13,14,15,16,17,
  2,7,5,3,6,8,4,9,10,11,12,13,14,15,16,17
 };
 if(index<0||index>=32)throw std::out_of_range("Player fallback color index");
 return engine::graphics::Palette_Color(mapping[index]);
}
}
