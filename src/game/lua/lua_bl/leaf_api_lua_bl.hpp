#pragma once

#include "game/lua/lua50.hpp"

namespace leaf {
void read_string(lua50::LexState* ls, int delimiter, lua50::SemInfo* seminfo);  // 0x1407bf0b0
int llex(lua50::LexState* ls, lua50::SemInfo* seminfo);  // 0x1407be0c0
int statement(lua50::LexState* ls);  // 0x1407cac20
}  // namespace leaf
