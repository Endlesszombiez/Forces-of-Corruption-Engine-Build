#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace engine::pathfinding {
// The three dynamic searches pass the same record through callbacks without
// a context argument. The last field ends at +0x4c, before alignment padding.
struct Land_Query {
    float Start[3], End[3];
    void* Object;
    std::uint32_t Kind, Filter24, Filter28, Target;
    float Clearance;
    std::int32_t Margin;
    std::uint8_t Enabled, Pad39[3];
    std::uint32_t Mask, AlternateMask;
    std::uint8_t Flag44, Expand, Pad46[2];
    std::uint32_t Mode;
};
static_assert(offsetof(Land_Query,Object)==0x18 && offsetof(Land_Query,Target)==0x2c);
static_assert(offsetof(Land_Query,Clearance)==0x30 && offsetof(Land_Query,Expand)==0x45);
static_assert(offsetof(Land_Query,Mode)==0x48 && sizeof(Land_Query)==0x50);

struct Land_Search {
    Land_Query Query{};
    std::int32_t Bounds[4]{};
    game_stl::Vector<std::uint32_t> Excluded{};
    static inline thread_local Land_Search* Current=nullptr;
    Land_Search* Previous=Current;

    explicit Land_Search(const void* input=nullptr) {
        if(input) std::memcpy(&Query,input,0x4c);
        Current=this;
    }
    Land_Search(const Land_Search&)=delete;
    Land_Search& operator=(const Land_Search&)=delete;
    ~Land_Search() {
        Current=Previous;
        if(Excluded.First) game_stl::Free_Storage(&Excluded);
    }
};
inline Land_Search& Search() {
    if(!Land_Search::Current) throw std::logic_error("Land path callback outside a search");
    return *Land_Search::Current;
}
inline Land_Query& Query() {return Search().Query;}
}
