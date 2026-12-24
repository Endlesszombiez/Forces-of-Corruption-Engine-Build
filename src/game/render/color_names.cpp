#include "game/render/color_names.hpp"
#include <cstdio>
#include <cstring>
namespace engine::graphics {
std::array<const char*,28>& Color_Name_Table() noexcept {
 static std::array<const char*,28> names={"COLOR_NONE","COLOR_BLACK","COLOR_WHITE","COLOR_RED","COLOR_ORANGE","COLOR_YELLOW","COLOR_GREEN","COLOR_CYAN","COLOR_BLUE","COLOR_PURPLE","COLOR_GRAY","COLOR_BRIGHT_RED","COLOR_BRIGHT_ORANGE","COLOR_BRIGHT_YELLOW","COLOR_BRIGHT_GREEN","COLOR_BRIGHT_CYAN","COLOR_BRIGHT_BLUE","COLOR_BRIGHT_PURPLE","COLOR_BRIGHT_GRAY","COLOR_DARK_RED","COLOR_DARK_ORANGE","COLOR_DARK_YELLOW","COLOR_DARK_GREEN","COLOR_DARK_CYAN","COLOR_DARK_BLUE","COLOR_DARK_PURPLE","COLOR_DARK_GRAY","COLOR_TOTAL"};return names;
}
const char* Color_Name(std::int32_t index) noexcept {
 if(static_cast<std::uint32_t>(index)+1u<=26u)return Color_Name_Table()[static_cast<std::uint32_t>(index)+1u];
 // Recovered shared mutable result: later unknown calls overwrite earlier results.
 static char unknown[32]{};std::snprintf(unknown,sizeof unknown,"UNKNOWN(%d)",index);return unknown;
}
std::int32_t Color_Name_Index(const char* text,std::size_t size) noexcept {
 const auto& table=Color_Name_Table();
 for(std::size_t i=0;i<table.size();++i)if(std::strlen(table[i])==size&&!std::memcmp(text,table[i],size))return static_cast<std::int32_t>(i)-1;
 return -1;
}
}
