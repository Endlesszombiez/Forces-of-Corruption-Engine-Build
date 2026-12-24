#pragma once
#include "game/application/development_session.hpp"
namespace engine::application {
// Keep development validation hidden while preserving every normal show command.
inline int Background_Show_Window_Command(int command) noexcept {
 return engine::development::Background()?SW_HIDE:command;
}
}
