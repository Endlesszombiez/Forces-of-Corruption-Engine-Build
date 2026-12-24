#include "game/players/player_lifetime.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/players/registry.hpp"
#include "core/hook.hpp"

// Only the application owns the selection list and its borrowed vector.
// The network serializer uses the primary and default registries alone.
namespace {
struct AlternateRegistry {
    game_stl::Vector<void*> Owned{};
    DynamicVectorClass<void*> Indexed{};
    std::int32_t Current=0;
    AlternateRegistry(){leaf::Initialize_Player_Selection(this);}
    void Clear(){engine::players::Destroy_Borrowed_Player_Vector(&Indexed);players::Clear_Owners(Owned,true);}
    ~AlternateRegistry(){Clear();}
};
static_assert(sizeof(AlternateRegistry)==players::kRegistryBytes);
static_assert(offsetof(AlternateRegistry,Indexed)==0x18 && offsetof(AlternateRegistry,Current)==0x30);
}  // namespace

void* players::Alternate_Storage(){static AlternateRegistry registry;return &registry;}
void players::Initialize_Alternate_Registry(){(void)Alternate_Storage();}
void players::Shutdown_Alternate_Registry(){static_cast<AlternateRegistry*>(Alternate_Storage())->Clear();}
REIMPL_REPLACE(0x140013040,players::Initialize_Alternate_Registry);
