#pragma once
#include "mesh_object.hpp"
namespace engine::graphics {
struct Query_Segment {float Start[3],End[3],Delta[3],Unit[3],Length_Squared,Length;};
struct Query_Hit {std::uint8_t Want_Normal=1,Inside=0,Padding[2]{};float Fraction=1;std::uint32_t Value08=0;float Normal[3]{0,0,1},Point[3]{};};
struct Mesh_Query {Query_Hit* Hit;void* Object;std::uint8_t Flag,Padding11[3];std::uint32_t Mask;Query_Segment Ray;};
static_assert(sizeof(Query_Segment)==0x38&&offsetof(Query_Segment,Delta)==0x18&&offsetof(Query_Segment,Unit)==0x24);
static_assert(sizeof(Query_Hit)==0x24&&offsetof(Query_Hit,Normal)==0xc&&offsetof(Query_Hit,Point)==0x18);
static_assert(sizeof(Mesh_Query)==0x50&&offsetof(Mesh_Query,Ray)==0x18);
void Set_Query_Segment(void*,const float*,const float*);
bool Query_Ray_Box(const float*,const float*,void*);
bool Query_Ray_Triangle(void*,void*,void*);
bool Query_Box_Candidate(void*);
void Invert_Query_Transform(const void*,void*);
std::uint32_t Query_Mesh_Triangles(void*,void*);
std::uint32_t Query_Mesh_If_Present(void*,void*);
}
