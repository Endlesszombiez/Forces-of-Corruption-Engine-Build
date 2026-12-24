#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::maps {
struct Marker {std::uint32_t Unknown,Id;float X,Y;};
static_assert(sizeof(Marker)==0x10);
using Markers=DynamicVectorClass<Marker>;
struct MarkerNode {
 MarkerNode* Left;MarkerNode* Parent;MarkerNode* Right;
 std::uint8_t Color,Nil,Padding[6];std::uintptr_t Key;
 float Width,Height;Markers* Values;
};
struct MarkerTree {MarkerNode* Head;std::uint64_t Size;};
static_assert(sizeof(MarkerNode)==0x38 && offsetof(MarkerNode,Values)==0x30);
void Install_Marker_Vector(Markers&) noexcept;
// Append complete records transactionally; missing input leaves output unchanged.
// Other child kinds stop the accepted prefix, matching the recovered parser.
bool Parse_Markers(const game_stl::String&,Markers&);
// Whole-tree staged rebuild. Map type keys are borrowed from the type directory.
void Load_Planet_Markers(void* commandBar);
// Retires vectors only; existing WR/XB routines own nodes/sentinel.
bool Marker_Operation_Active() noexcept;
// Reject synchronous teardown/repopulation while a staged load owns the destination.
void Detach_Marker_Borrowers(void* commandBar);
void Clear_Marker_Payloads(void* commandBar);
}
