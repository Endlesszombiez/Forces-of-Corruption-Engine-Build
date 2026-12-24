#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::profiling {
// Shared profiling node ABI. Names are borrowed; each node owns its children,
// and the root owner drains all top-level siblings with 0x40-byte sized frees.
struct Tree_Node {
    Tree_Node* Next;
    Tree_Node* Parent;
    Tree_Node* Children;
    const char* Name;
    std::int32_t Samples;
    std::uint32_t Padding24;
    std::int64_t Ticks;
    std::uint8_t Reserved30[0x10];
};
static_assert(sizeof(Tree_Node)==0x40 && offsetof(Tree_Node,Parent)==8 &&
    offsetof(Tree_Node,Children)==0x10 && offsetof(Tree_Node,Name)==0x18 &&
    offsetof(Tree_Node,Samples)==0x20 && offsetof(Tree_Node,Ticks)==0x28);
// Original 0x140a7cc28 is a zero-filled pointer. The application shutdown owns
// cleanup; cursor, report and reset routines all observe this same head.
inline Tree_Node*& Root() noexcept {static Tree_Node* root=nullptr;return root;}
template<class T=Tree_Node>T* Root_As() noexcept {return reinterpret_cast<T*>(Root());}
// Original a7cc34/38/3c/40 are separate zero-initialized static scalars.
struct Slow_Frame_State {
    std::uint8_t Enabled=0;
    std::int32_t Cooldown=0;
    float Previous_Elapsed=0.0f;
    std::uint32_t Output_Sequence=0;
};
inline Slow_Frame_State& Slow_Frame(){static Slow_Frame_State state;return state;}
}
