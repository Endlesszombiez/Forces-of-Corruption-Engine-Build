#pragma once
namespace foundation {
// Byte delimiters and continuation state belong to this engine's native CRT.
// Delimiters must be nonnull. Nonnull text starts/restarts a sequence; nullptr
// continues a live sequence on the same thread, as required by strtok.
char* Tokenize(char* text, const char* delimiters);
}
