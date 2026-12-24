#pragma once
#include "grid.hpp"
namespace engine::visibility {
// One shared persistent vector, matching YB's original lifetime. Not thread-local.
// Calls reset Last before collecting and retain capacity between objects/updates.
Indices& Cell_Scratch();
void Release_Cell_Scratch();
}
