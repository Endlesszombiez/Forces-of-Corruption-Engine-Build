#include "game/io/content_root.hpp"
namespace engine_io {
namespace {
struct Root {
    game_stl::String Text{};
    Root(){game_stl::Construct_Empty(&Text);}
    ~Root(){game_stl::Tidy(&Text);}
};
}
game_stl::String& Base_Game_Path(){static Root root;return root.Text;}
void Clear_Base_Game_Path(){game_stl::Tidy(&Base_Game_Path());}
}
REIMPL_REPLACE(0x1407ed880,engine_io::Clear_Base_Game_Path);
