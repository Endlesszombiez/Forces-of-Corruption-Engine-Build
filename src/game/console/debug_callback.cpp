#include "debug_callback.hpp"
namespace engine::console {
Debug_Callback& Debug_Text_Callback() noexcept {static Debug_Callback callback=nullptr;return callback;}
void Dispatch_Debug_Text(const char* text){if(auto callback=Debug_Text_Callback())callback(text);}
}
