#include "trivial_hash_cleanup.hpp"
#include "game/statics/static_templates.hpp"
namespace foundation {
void Destroy_Trivial_Hash_Map32(void* object) {
    statics::Destroy_Hash_Map_Trivial<0x20>(static_cast<std::uint8_t*>(object));
}
}
