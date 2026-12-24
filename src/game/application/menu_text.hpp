#pragma once
#include <cstdint>
namespace engine::application {
struct Runtime;
// The scene owns creation/deleting cleanup; the application owns the shared slot.
std::uintptr_t Position_Menu_Version_Text(Runtime&);
std::uintptr_t Position_Menu_Version_Text();
}
