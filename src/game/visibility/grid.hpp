#pragma once
#include "game/statics/msvc_stl.hpp"
#include <bit>
namespace engine::visibility {
struct Grid {
    std::uint8_t* Codes;std::uint16_t* Uses;std::uint8_t* Gaps;std::uint8_t* Mask;
    std::int32_t Count,Columns,Rows;float CellWidth,CellHeight,Top,Left,Bottom,Right;
    std::int32_t Timestamp;std::uint8_t Padding48[8];std::uint8_t Flag50;
};
struct Span {std::int32_t First,Last;};
using Indices=game_stl::Vector<std::uint32_t>;
static_assert(offsetof(Grid,Uses)==8 && offsetof(Grid,Mask)==0x18 && offsetof(Grid,Count)==0x20);
static_assert(offsetof(Grid,Columns)==0x24 && offsetof(Grid,Rows)==0x28 && offsetof(Grid,CellWidth)==0x2c);
static_assert(offsetof(Grid,CellHeight)==0x30 && offsetof(Grid,Top)==0x34 && offsetof(Grid,Left)==0x38 && offsetof(Grid,Bottom)==0x3c && offsetof(Grid,Right)==0x40 && offsetof(Grid,Timestamp)==0x44 && offsetof(Grid,Flag50)==0x50);
// Original integer instructions wrap. Keep conversion bit patterns explicit.
inline std::int32_t Add(std::int32_t a,std::int32_t b) noexcept{return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a)+static_cast<std::uint32_t>(b));}
inline std::int32_t Sub(std::int32_t a,std::int32_t b) noexcept{return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a)-static_cast<std::uint32_t>(b));}
inline std::int32_t Mul(std::int32_t a,std::int32_t b) noexcept{return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a)*static_cast<std::uint32_t>(b));}
std::int32_t Count_Gap(std::int32_t timestamp,std::int32_t count) noexcept;
void Widen_Diamond_Extents(void* spans,std::int32_t base,std::int32_t x,std::int32_t y,std::int32_t dx,std::int32_t dy);
void Call_Ordered_Float_Pair(void* grid,void* center,float first,float second,std::uint64_t output);
void Forward_Range_Query_With_Defaults(void* grid,void* center,float radius,void* output);
void Decay_Table_At_Indices(void* grid,void* indices);
void Clear_Table_At_Indices(void* grid,void* indices);
}
namespace leaf {std::int32_t Clamped_Count_Gap(void* self);}
