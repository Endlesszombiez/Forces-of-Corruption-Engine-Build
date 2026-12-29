#pragma once
#include "game/foundation/story_flags.hpp"
#include <charconv>
#include <cstdio>
#include <cstring>

namespace engine::hyper_jump {
inline void Hero_Flag(char (&name)[32], int owner, std::uint32_t type) {
    std::snprintf(name,sizeof(name),"__FOC_HJ_%08X_%08X",unsigned(owner),type);
}

// The original flag used 0 for cleared and 1 for a guaranteed return.
// Keep both meanings for old saves. Store the confirmed rate for future rolls.
inline constexpr int Guaranteed = 1;
inline constexpr int ChanceBase = 2;
inline constexpr int Pending_Hero(int percent) {
    return percent == 100 ? Guaranteed : ChanceBase + percent;
}

// Each conquest gives every missing hero a separate chance. Only a successful
// enqueue consumes the flag. Neither callback may change the story map.
template<class Roll, class Schedule>
void Release_Heroes(::story::Map& flags, int owner, Roll roll, Schedule schedule) {
    char prefix[24];
    const int length = std::snprintf(prefix,sizeof(prefix),"__FOC_HJ_%08X_",unsigned(owner));
    for (auto* node=flags.Head->Next; node!=flags.Head; node=node->Next) {
        const char* name = reinterpret_cast<const char*>(node->Value);
        if (std::memcmp(name,prefix,length) || name[length+8]) continue;
        std::int32_t pending;
        std::memcpy(&pending,node->Value+32,4);
        if (pending != Guaranteed && (pending < ChanceBase || pending >= ChanceBase + 100)) continue;
        std::uint32_t key;
        auto parsed = std::from_chars(name+length,name+length+8,key,16);
        if (parsed.ec != std::errc{} || parsed.ptr != name+length+8) continue;
        if (pending != Guaranteed && !roll(pending - ChanceBase)) continue;
        if (schedule(key)) std::memset(node->Value+32,0,4);
    }
}
}
