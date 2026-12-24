#pragma once
namespace engine::graphics {
// Font XML colors require four comma-separated signed decimal components.
// Extra components are ignored; incomplete input leaves output unchanged.
bool Parse_Font_Color(const char* text, float* output);
}
