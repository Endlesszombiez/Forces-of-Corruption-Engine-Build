#include "game/text/mutable_text.hpp"
#include <cstdio>
namespace game {
void Run_Hook_Progress_Selftest(FILE* out) {
    // Exercise the production path without replacing a process-global callback.
    HDC dc=CreateCompatibleDC(nullptr);
    if(!dc) { std::fprintf(out,"hook_progress CreateCompatibleDC failed\n");return; }
    engine::text::Buffer text{};text.DeviceContext=dc;
    engine::text::Construct(&text,1);
    engine::text::Assign(&text,L"Latin e\u0301 \u05d0\u05d1\u05d2");
    for(int pixel=-16;pixel<=256;pixel+=4) {
        int character,trailing;
        auto status=engine::text::Hit_Test(&text,static_cast<unsigned>(pixel),&character,&trailing);
        std::fprintf(out,"hook_progress %d %08x %d %d\n",pixel,static_cast<unsigned>(status),character,trailing);
    }
    engine::text::Destroy(&text);DeleteDC(dc);
}
}
