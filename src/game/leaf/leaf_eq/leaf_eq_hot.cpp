#include "game/render/lens_flare_database.hpp"
#include "game/render/light_database.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/camera/tactical_runtime.hpp"
// Leaf group eq: hot-reload hooks and static-table shutdown helpers. Original
// names are unknown for the shutdown pair; the hot-reload routines are named
// after the debug text they print.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"

namespace leaf_eq {
namespace {

// Std::string as the game lays it out (MSVC): the buffer or heap pointer at
// +0, size at +0x10 and capacity at +0x18. The text is the heap pointer when
// the capacity is above 15, otherwise the inline buffer.
struct GameText {
    std::uint8_t Buffer00[0x10];
    std::size_t Size10;
    std::size_t Capacity18;
};
static_assert(sizeof(GameText) == 0x20);

const char* Text_Of(const GameText* text) {
    if (text->Capacity18 > 0xf) {
        return *reinterpret_cast<const char* const*>(text->Buffer00);
    }
    return reinterpret_cast<const char*>(text->Buffer00);
}

// Movie manager object: an enable flag at +0 and its name at +8.
struct MovieManagerObject {
    std::uint8_t Enabled00;
    std::uint8_t Unknown01[0x7];
    GameText Name08;
};
static_assert(offsetof(MovieManagerObject, Enabled00) == 0x0);
static_assert(offsetof(MovieManagerObject, Name08) == 0x8);

// Hot reload of the movie manager (original name unknown; the debug text is
// "Hot reloading MovieManager - %s"). Does nothing unless the flag is set; the
// reload itself runs through 0x140480560 with the object and its name.
void Hot_Reload_Movie_Manager(void* self_void) {auto& self=*static_cast<engine::resources::Movie_Database*>(self_void);if(self.Enabled){Debug_Printf("Hot reloading MovieManager - %s\n",self.Filename.c_str());engine::resources::Load_Movies(self,self.Filename);}}

// Hot reload of the tactical camera constants. The flag and the name are
// globals: the flag byte at 0x140b31238 and the name string at 0x140a2a7f0 (read
// at run time, they are writable data). Nothing happens when the flag is 0 or
// the name is empty. Otherwise it prints the name and tail-jumps to 0x14047ffe0
// with the name, so the result is that call's rax. When nothing runs the
// original leaves rax as it found it; this returns 0 there.
std::uint64_t Hot_Reload_Tactical_Camera_Constants() {return engine::camera::Reload_Tactical_Database();}

// Static table shutdown helpers (original names unknown). Each one calls a
// helper on its global table object (0x140b31280 and 0x140b312f0, read at run
// time) and reports success. The helpers 0x140483600 and 0x140048cc0 are not
// recovered.
bool Shutdown_Static_Table_280() {
    engine::graphics::Clear_Lens_Flares();
    return true;
}

bool Shutdown_Static_Table_2F0() {
    engine::graphics::Clear_Light_Types();
    return true;
}

}  // namespace
}  // namespace leaf_eq

REIMPL_REPLACE(0x140480430, leaf_eq::Hot_Reload_Movie_Manager);
REIMPL_REPLACE(0x14047fde0, leaf_eq::Hot_Reload_Tactical_Camera_Constants);
REIMPL_REPLACE(0x140483180, leaf_eq::Shutdown_Static_Table_280);
REIMPL_REPLACE(0x140489320, leaf_eq::Shutdown_Static_Table_2F0);
