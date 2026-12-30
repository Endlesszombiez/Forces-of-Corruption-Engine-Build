#pragma once
#include "game/video/playback.hpp"
#include "game/foundation/movie_database.hpp"
#include <cstring>

namespace engine::video {
// A story can request exactly the same name and playback flags as the HUD.
// Only the session created by Update_Light_Loop_WS has a hint owner.
bool Play_Hud_Hint(void* bar);
bool Play_Bar_Loop(void* bar,const char* name,std::uint8_t loop);
bool Owns_Bar_Loop(void* bar,void* wrapper,const game_stl::String& displayed,bool updating);
bool Owns_Hud_Hint(void* bar, void* draw_wrapper, const game_stl::String& displayed);

inline bool Is_Cosmetic_Hint(const Playback_State& movie, const game_stl::String& playing,
                             const void* owner, const void* bar, const void* draw_wrapper,
                             const game_stl::String& displayed) {
    if (!bar || bar!=owner || !movie.Handle || !movie.Wrapper || movie.Wrapper!=draw_wrapper ||
        !movie.Loop || !movie.Suppress_Append || movie.Suspend_Gameplay || movie.Completion ||
        movie.Timed_Text) return false;
    const auto* definition=static_cast<const resources::Movie_Definition*>(movie.Definition);
    if (!definition || !definition->Alpha || definition->Pause || definition->Credits ||
        definition->Clear_Music || definition->Cannot_Skip || definition->Crawl ||
        definition->Crawl_Name.Size) return false;
    for (const auto& events:definition->Events) if (events.Size) return false;
    const auto hint=[](const game_stl::String& name) {
        return name.Size==sizeof(kLightLoopMovie)-1 &&
               !std::memcmp(name.c_str(),kLightLoopMovie,sizeof(kLightLoopMovie)-1);
    };
    return hint(playing) && hint(displayed);
}
}

namespace leaf {
bool Play_Command_Bar_Hint_WL(void* bar);
bool Command_Bar_Hint_Playing_WL(void* bar);
bool Recordable_Bar_Loop_WL(void* bar,bool updating);
}
