#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <vector>
namespace {
struct SFXEntryCL { std::uint8_t Unknown00[0xa0];std::vector<std::string> Aliases; };
struct CinematicEntryCL { std::uint8_t Unknown00[0x28];std::vector<std::string> Aliases; };
struct SFXRegistryCL {
    std::uint8_t Unknown00[0x20];void* Loaded;
    std::uint8_t Unknown28[0x50-0x28];std::vector<SFXEntryCL*> Entries;
};
struct CinematicRegistryCL {
    std::uint8_t Unknown00[0x18];void* Loaded;
    std::uint8_t Unknown20[0x48-0x20];std::vector<CinematicEntryCL*> Entries;
};
static_assert(offsetof(SFXEntryCL, Aliases)==0xa0);
static_assert(offsetof(CinematicEntryCL, Aliases)==0x28);
static_assert(offsetof(SFXRegistryCL, Loaded)==0x20);
static_assert(offsetof(SFXRegistryCL, Entries)==0x50);
static_assert(offsetof(CinematicRegistryCL, Loaded)==0x18);
static_assert(offsetof(CinematicRegistryCL, Entries)==0x48);
template<class Registry> void* Find_Alias(Registry* self,const std::string* name) {
    if (!self->Loaded || self->Entries.empty()) return nullptr;
    const auto count=static_cast<std::int32_t>(self->Entries.size());
    for (std::int64_t i=0;i<count;++i) {
        auto* entry=self->Entries[static_cast<std::size_t>(i)];
        std::size_t offset=0;
        for (std::int32_t j=0;j<static_cast<std::int32_t>(entry->Aliases.size());++j,++offset) {
            const char* alias=entry->Aliases[offset].c_str();
            if (alias && foundation::Compare_Case_Insensitive(name->c_str(),alias)==0) return entry;
        }
    }
    return nullptr;
}
}
namespace leaf {
// Original class/method names unknown; aliases compare using the game's CRT locale.
void* Find_SFX_By_Alias_CL(void* self,const std::string* name) { return Find_Alias(static_cast<SFXRegistryCL*>(self),name); }
REIMPL_REPLACE(0x1402d4a00, Find_SFX_By_Alias_CL);
void* Find_Cinematic_By_Alias_CL(void* self,const std::string* name) { return Find_Alias(static_cast<CinematicRegistryCL*>(self),name); }
REIMPL_REPLACE(0x140320b90, Find_Cinematic_By_Alias_CL);
}
