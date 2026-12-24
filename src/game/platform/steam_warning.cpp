#include "game/platform/steam_lifecycle.hpp"
#include "game/io/logging.hpp"
namespace engine::steam {
std::string Format_Warning_Message(int severity,const char* message) {
    std::string text=severity==1 ? "SteamAPI -- WARN: " : "SteamAPI -- MSG: ";
    text+=message?message:"(null)";text+='\n';return text;
}
void Warning_Message(int severity,const char* message) noexcept {
    try { const auto text=Format_Warning_Message(severity,message);engine::logging::Write_Debug(text.c_str()); }
    catch(...) {
        // Never propagate engine allocation/output exceptions through the SDK callback.
        OutputDebugStringA("SteamAPI diagnostic output failed: ");
        OutputDebugStringA(message?message:"(null)");OutputDebugStringA("\n");
    }
}
}
