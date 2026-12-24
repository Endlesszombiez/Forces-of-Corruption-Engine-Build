#pragma once
#include <cstdint>
namespace behaviors {
// Typed bridges to existing native planetary update helpers.
void Refresh_Planet_Owner(void* behavior,void* object,void* data);
void Propagate_Planet_State(void* behavior,void* object,bool recurse);
}
namespace engine::ui {
void Set_Planet_Target_Flag(void* command_bar,std::uint64_t key,std::uint8_t flag);
}
namespace engine::graphics {
void Step_Link_Line_Child(void* line);
}
