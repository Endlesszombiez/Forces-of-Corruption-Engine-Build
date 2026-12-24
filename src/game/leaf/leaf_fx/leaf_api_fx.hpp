#pragma once
#include <cstdint>
namespace statics { struct GameString; }
namespace leaf_fx {
// Existing3733f0: null key0,first case-insensitive named int,otherwise5.
std::int32_t Find_Named_Int_Or_Five_Entry(void* owner,const statics::GameString* key);
void Post_Planet_Conquered_Story_Entry(void* self, void* source);
void Post_Political_Control_Story_Entry(void* self, void* source, std::int32_t value);
}
