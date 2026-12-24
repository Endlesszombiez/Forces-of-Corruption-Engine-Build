#include "game/audio/speech_database.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "core/hook.hpp"
namespace foundation {
void Resolve_Primary_Speech_References(){Resolve_Speech_References(audio::Speech_Field<void,0x0>());}
void Resolve_Primary_Faction_References(){Resolve_Faction_References(&engine::factions::Primary());}
}
