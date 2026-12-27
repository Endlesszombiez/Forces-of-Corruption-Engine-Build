#pragma once
#include "game/foundation/story_flags.hpp"
#include <charconv>
#include <cstdio>
#include <cstring>

namespace engine::hyper_jump {
inline void Hero_Flag(char (&name)[32], int owner, std::uint32_t type) {
    std::snprintf(name,sizeof(name),"__FOC_HJ_%08X_%08X",unsigned(owner),type);
}

// The story save stores a 32-byte name and four-byte value. Leave unrelated
// flags and unresolved types intact. The callback must not mutate this map.
template<class Schedule>
void Release_Heroes(::story::Map& flags, int owner, Schedule schedule) {
    char prefix[24];
    const int length = std::snprintf(prefix,sizeof(prefix),"__FOC_HJ_%08X_",unsigned(owner));
    for (auto* node=flags.Head->Next; node!=flags.Head; node=node->Next) {
        const char* name = reinterpret_cast<const char*>(node->Value);
        if (std::memcmp(name,prefix,length) || name[length+8]) continue;
        std::int32_t pending;
        std::memcpy(&pending,node->Value+32,4);
        if (pending != 1) continue;
        std::uint32_t key;
        auto parsed = std::from_chars(name+length,name+length+8,key,16);
        if (parsed.ec != std::errc{} || parsed.ptr != name+length+8) continue;
        if (schedule(key)) std::memset(node->Value+32,0,4);
    }
}
}
