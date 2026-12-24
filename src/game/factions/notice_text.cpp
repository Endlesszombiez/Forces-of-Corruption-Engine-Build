#include "notice_text.hpp"
namespace engine::factions {
namespace {
struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
}
game_stl::String& Empty_Notice_Text(){static Text text;return text.Value;}
void Clear_Empty_Notice_Text(){game_stl::Tidy(&Empty_Notice_Text());}
}
