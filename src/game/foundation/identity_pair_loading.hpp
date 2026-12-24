#pragma once
#include "identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
class ChunkReaderClass;
namespace foundation {
struct Saved_Identity_Pair {std::uint64_t Identity;std::uint32_t Value;std::uint8_t Padding[4];};
struct Deferred_Identity_Pairs {game_stl::Vector<Saved_Identity_Pair> Pairs;IdentityMap* Map;};
static_assert(sizeof(Saved_Identity_Pair)==16 && offsetof(Saved_Identity_Pair,Value)==8);
static_assert(sizeof(Deferred_Identity_Pairs)==32 && offsetof(Deferred_Identity_Pairs,Map)==24);
bool load_identity_pairs(ChunkReaderClass* reader,IdentityMap* target,std::uint8_t legacy);
// Cancel pending pair contexts and retire their queued fixup destinations before
// freeing a borrowed target. Both mode lists and repeated loads are covered.
void cancel_identity_pairs_for_map(IdentityMap* target) noexcept;
// Original completion entry consumes its 32-byte deferred context on success.
void complete_identity_pairs(void* context);
}
