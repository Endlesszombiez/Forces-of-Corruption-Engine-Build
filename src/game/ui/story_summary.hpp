#pragma once
#include <cstdint>
#include "game/story/dialog_runtime.hpp"

namespace engine::ui {
// One live story window. Its activity byte is shared with the input callbacks.
struct Story_Summary_State {
    std::int32_t Dialog=-1, Selected=-1, Record=-1;
    std::uint8_t Active_Filter=1;
    std::uint32_t Lines=0, Resume_At=0, Command=0;
    engine::story::Dialog_Record_Table* Goals=nullptr;
    void* Cache=nullptr;
};
inline Story_Summary_State& Story_Summary() noexcept {
    static constinit Story_Summary_State state;
    return state;
}
}
