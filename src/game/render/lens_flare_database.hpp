#pragma once
#include "game/foundation/identity_map.hpp"
#include <string>
namespace engine::graphics {
class Lens_Flare;
inline constexpr char Lens_Flare_Filename[]="./Data/XML/LensFlares.xml";
struct Lens_Flare_Database {foundation::IdentityMap Map{};std::string Filename;std::uint32_t Generation=0;bool Loaded=false;};
Lens_Flare_Database& Lens_Flares();
const Lens_Flare_Database* Peek_Lens_Flares()noexcept;
Lens_Flare* Find_Lens_Flare(const char*);
bool Load_Lens_Flares(const char*);
void Clear_Lens_Flares();
void Shutdown_Lens_Flares();
}
